#include "AI/MCTS/MCTSEngine.h"

#include <algorithm>
#include <chrono>
#include <string>

#include "Utils/Logger.h"
#include "Utils/Timer.h"

std::mt19937& MCTSEngine::GetRng()
{
	thread_local std::mt19937 gen(std::random_device{}());
	return gen;
}

void MCTSEngine::Initialize(const Game& game)
{
	game_ = game;
	stopSearch_.store(false, std::memory_order_relaxed);

	if (arenas_.empty())
	{
		SetNbCores(static_cast<std::uint8_t>(numThreads_));
	}

	for (auto& arena : arenas_)
	{
		arena->reset();
	}

	root_ = arenas_[0]->allocate(1);
	if (root_)
	{
		root_->parent = nullptr;
		root_->player_ = 1 - game_.GetCurrentPlayerId();
		game_.GetCandidateMoves(root_->possibleMoves_);
		//if (root_->possibleMoves_.empty())
		//{
		//	game_.GetLegalsMoves(root_->possibleMoves_);
		//}
	}
}

Move MCTSEngine::MCTSSearch(std::uint32_t searchTime)
{
	const auto startTime = GET_CURRENT_TIME;
	const std::uint32_t effectiveTime = (searchTime > 20) ? searchTime : 20;
	const auto deadline = startTime + std::chrono::milliseconds(effectiveTime);

	if (!root_ || root_->possibleMoves_.empty())
	{
		return Move{};
	}
	if (root_->possibleMoves_.size() == 1)
	{
		return root_->possibleMoves_[0];
	}

	{
		std::vector<std::jthread> workers;
		workers.reserve(numThreads_);

		for (unsigned int i = 0; i < numThreads_; ++i)
		{
			workers.emplace_back([this, i, deadline](std::stop_token stoken)
				{
					WorkerLoop(i, deadline, stoken);
				});
		}
		// Bloque jusqu'à la fin réelle des threads (deadline ou stopSearch_)
		// AVANT que ~jthread() n'appelle request_stop()
		for (auto& w : workers)
		{
			if (w.joinable())
			{
				w.join();
			}
		}
	}

	Move selectedMove = BestNextMove();
	const auto timerMs = std::chrono::duration_cast<std::chrono::milliseconds>(
		GET_CURRENT_TIME - startTime).count();
	//LOG_INFO("Decision Time : " + std::to_string(timerMs) + " ms | Root visits : " + std::to_string(root_->n_.load()));

	LOG_INFO("t=" + std::to_string(timerMs) + "/" + std::to_string(effectiveTime)
		+ "ms | visits=" + std::to_string(root_->n_.load())
		+ " | moves=" + std::to_string(root_->possibleMoves_.size())
		+ " | stop=" + std::to_string(stopSearch_.load()));

	return selectedMove;
}

void MCTSEngine::SetNbCores(std::uint8_t nbCores) noexcept
{
	numThreads_ = (nbCores > 0) ? nbCores : 4u;

	arenas_.clear();
	arenas_.reserve(numThreads_);
	for (unsigned int i = 0; i < numThreads_; ++i)
	{
		arenas_.push_back(std::make_unique<ThreadArena>(NB_SIMULATIONS));
	}
}

void MCTSEngine::WorkerLoop(unsigned int threadId, std::chrono::steady_clock::time_point deadline, std::stop_token stoken)
{
	ThreadArena& myArena = *arenas_[threadId];
	std::uint32_t iters = 0;
	while (!stoken.stop_requested()
		&& !stopSearch_.load(std::memory_order_relaxed)
		&& GET_CURRENT_TIME < deadline)
	{
		++iters;
		Game localGame = game_;
		auto [node, foundImmediateWin] = Selection1(root_, localGame);
		if (foundImmediateWin)
		{
			stopSearch_.store(true, std::memory_order_relaxed);
			break;
		}

		// Nettoie virtualLoss_ et propage l'état au parent si le nœud est déjà prouvé
		const ProvenState selState = node->provenState_.load(std::memory_order_acquire);
		if (selState != ProvenState::Unknown)
		{
			const std::uint8_t provenWinner = (selState == ProvenState::Win) ? node->player_ : (1 - node->player_);
			ExecuteBackPropagation(node, provenWinner);
			continue;
		}

		node = Expansion(node, localGame, myArena);

		const ProvenState expState = node->provenState_.load(std::memory_order_acquire);
		if (expState != ProvenState::Unknown)
		{
			const std::uint8_t provenWinner = (expState == ProvenState::Win) ? node->player_ : (1 - node->player_);
			ExecuteBackPropagation(node, provenWinner);
			if (expState == ProvenState::Win && node->parent == root_)
			{
				stopSearch_.store(true, std::memory_order_relaxed);
				break;
			}
			continue;
		}

		std::uint8_t winnerId = ExecutePlayout(localGame, deadline);
		ExecuteBackPropagation(node, winnerId);
	}
	if (threadId == 0)
	{
		const auto remMs = std::chrono::duration_cast<std::chrono::milliseconds>(
			deadline - GET_CURRENT_TIME).count();
		LOG_INFO("W0 exit | iters=" + std::to_string(iters)
			+ " | rem=" + std::to_string(remMs) + "ms"
			+ " | stoken=" + std::to_string(stoken.stop_requested())
			+ " | stop=" + std::to_string(stopSearch_.load()));
	}
}

std::pair<Node*, bool> MCTSEngine::Selection1(Node* root, Game& localGame)
{
	Node* current = root;

	while (current->enu.load(std::memory_order_acquire) == State::Full && current->numChildrens_ > 0)
	{
		if (current->provenState_.load(std::memory_order_acquire) != ProvenState::Unknown)
			break;

		Node* children = current->firstChild.load(std::memory_order_acquire);
		std::uint8_t count = current->numChildrens_;
		if (!children || count == 0)
			break;

		Node* bestChild = nullptr;
		float bestUCT = -1e9f;
		uint32_t parentVisits = current->n_.load(std::memory_order_relaxed);
		float lnNparent = std::logf(static_cast<float>(std::max(1u, parentVisits)));

		for (std::uint8_t i = 0; i < count; ++i)
		{
			Node* child = &children[i];
			ProvenState pState = child->provenState_.load(std::memory_order_acquire);

			if (pState == ProvenState::Win)
			{
				child->n_.fetch_add(1000000, std::memory_order_relaxed);
				if (current == root)
				{
					return { child, true };
				}
				// L'adversaire a un coup gagnant depuis current -> current est perdant
				current->provenState_.store(ProvenState::Loss, std::memory_order_release);
				return { current, false };
			}
			if (pState == ProvenState::Loss)
			{
				continue;
			}

			uint32_t visits = child->n_.load(std::memory_order_relaxed);
			uint32_t vLoss = child->virtualLoss_.load(std::memory_order_relaxed);
			uint32_t effectiveVisits = visits + vLoss;
			float uct;

			if (effectiveVisits == 0)
			{
				uct = 1e9f + std::uniform_real_distribution<float>(0.0f, 1.0f)(GetRng());
			}
			else
			{
				float score = static_cast<float>(child->w_.load(std::memory_order_relaxed)) / Node::SCORE_SCALE;
				float exploitation = (score - static_cast<float>(vLoss)) / static_cast<float>(effectiveVisits);
				float exploration = UCT_CONST * std::sqrtf(lnNparent / static_cast<float>(effectiveVisits));
				uct = exploitation + exploration;
			}

			if (uct > bestUCT)
			{
				bestUCT = uct;
				bestChild = child;
			}
		}

		// Tous les enfants de current sont perdants -> current est une victoire forcée
		if (!bestChild)
		{
			current->provenState_.store(ProvenState::Win, std::memory_order_release);
			return { current, (current == root) };
		}

		bestChild->virtualLoss_.fetch_add(1, std::memory_order_relaxed);
		current = bestChild;
		localGame.MakeMove(current->currentMove_);
	}

	return { current, false };
}

Node* MCTSEngine::Expansion(Node* leaf, Game& localGame, ThreadArena& arena)
{
	if (localGame.IsGameOver())
	{
		if (localGame.HasPlayerWon(leaf->player_))
			leaf->provenState_.store(ProvenState::Win, std::memory_order_release);
		else
			leaf->provenState_.store(ProvenState::Loss, std::memory_order_release);
		return leaf;
	}

	uint8_t expected = State::Free;
	if (leaf->enu.compare_exchange_strong(expected, State::inWork, std::memory_order_acquire))
	{
		if (leaf->possibleMoves_.empty())
		{
			localGame.GetCandidateMoves(leaf->possibleMoves_);
			//if (leaf->possibleMoves_.empty())
			//{
			//	localGame.GetLegalsMoves(leaf->possibleMoves_);
			//}
		}

		size_t count = leaf->possibleMoves_.size();
		if (count > 0)
		{
			if (count > 1)
			{
				std::shuffle(leaf->possibleMoves_.begin() + 1, leaf->possibleMoves_.end(), GetRng());
			}

			std::uint8_t moverId = localGame.GetCurrentPlayerId();
			Node* childrenBlock = arena.allocate(count);
			if (childrenBlock)
			{
				Node* immediateWinChild = nullptr;

				for (size_t i = 0; i < count; ++i)
				{
					childrenBlock[i].parent = leaf;
					childrenBlock[i].currentMove_ = leaf->possibleMoves_[i];
					childrenBlock[i].player_ = moverId;

					Game testGame = localGame;
					testGame.MakeMove(leaf->possibleMoves_[i]);
					if (testGame.IsGameOver() && testGame.HasPlayerWon(moverId))
					{
						childrenBlock[i].provenState_.store(ProvenState::Win, std::memory_order_release);
						immediateWinChild = &childrenBlock[i];
					}
				}

				leaf->ClearPossibleMoves();
				leaf->numChildrens_ = static_cast<std::uint8_t>(count);
				leaf->firstChild.store(childrenBlock, std::memory_order_release);
				leaf->enu.store(State::Full, std::memory_order_release);

				if (immediateWinChild)
				{
					leaf->provenState_.store(ProvenState::Loss, std::memory_order_release);
					immediateWinChild->virtualLoss_.fetch_add(1, std::memory_order_relaxed);
					localGame.MakeMove(immediateWinChild->currentMove_);
					return immediateWinChild;
				}

				Node* chosenChild = &childrenBlock[0];
				chosenChild->virtualLoss_.fetch_add(1, std::memory_order_relaxed);
				localGame.MakeMove(chosenChild->currentMove_);
				return chosenChild;
			}
		}

		leaf->enu.store(State::Free, std::memory_order_release);
	}

	return leaf;
}

std::uint8_t MCTSEngine::ExecutePlayout(Game& localGame, std::chrono::steady_clock::time_point deadline)
{
	std::uint8_t depth = 0;
	thread_local std::vector<Move> pawnMoves;
	pawnMoves.reserve(5);
	auto& gen = GetRng();
	std::uniform_int_distribution<int> actionDist(0, 99);

	while (!localGame.IsGameOver() && depth < MAX_MOVE)
	{
		if ((depth & 3) == 0 && GET_CURRENT_TIME >= deadline)
		{
			break;
		}

		const std::uint8_t me = localGame.GetCurrentPlayerId();
		const std::uint8_t opp = 1 - me;
		const int roll = actionDist(gen);
		bool moved = false;

		if (roll < 80)
		{
			const PathAnalysis myPath = localGame.AnalyzePlayerPath(me);
			if (myPath.nextStep != 255 && localGame.IsValidPawn(myPath.nextStep))
			{
				moved = localGame.MakeMove(Move{ EMoveType::MovePawn, myPath.nextStep });
			}
		}
		else if (roll < 95 && localGame.PlayerCanUseWall(me))
		{
			const PathAnalysis oppPath = localGame.AnalyzePlayerPath(opp);
			moved = localGame.TryPlayRandomCuttingWall(oppPath.cutH, oppPath.cutV, gen);
		}

		if (!moved)
		{
			pawnMoves.clear();
			localGame.GetLegalsPawnMoves(pawnMoves);
			if (pawnMoves.empty())
			{
				break;
			}
			std::uniform_int_distribution<size_t> pawnDist(0, pawnMoves.size() - 1);
			localGame.MakeMove(pawnMoves[pawnDist(gen)]);
		}

		++depth;
	}

	if (localGame.HasPlayerWon(0)) return 0;
	if (localGame.HasPlayerWon(1)) return 1;

	const PathAnalysis p0 = localGame.AnalyzePlayerPath(0);
	const PathAnalysis p1 = localGame.AnalyzePlayerPath(1);
	const std::uint8_t turnPlayer = localGame.GetCurrentPlayerId();

	const int score0 = static_cast<int>(p0.distance) * 2 + (turnPlayer == 0 ? 0 : 1) - static_cast<int>(localGame.GetWallsLeft(0));
	const int score1 = static_cast<int>(p1.distance) * 2 + (turnPlayer == 1 ? 0 : 1) - static_cast<int>(localGame.GetWallsLeft(1));

	if (score0 < score1) return 0;
	if (score1 < score0) return 1;
	return 2;
}

void MCTSEngine::ExecuteBackPropagation(Node* leaf, std::uint8_t winnerId)
{
	Node* current = leaf;
	Node* childProven = nullptr;

	while (current != nullptr)
	{
		current->n_.fetch_add(1, std::memory_order_relaxed);

		int64_t points = 0;
		if (winnerId == 2)
		{
			points = Node::SCORE_SCALE / 2;
		}
		else if (winnerId == current->player_)
		{
			points = Node::SCORE_SCALE;
		}
		current->w_.fetch_add(points, std::memory_order_relaxed);

		if (childProven != nullptr && current->provenState_.load(std::memory_order_acquire) == ProvenState::Unknown)
		{
			ProvenState childState = childProven->provenState_.load(std::memory_order_acquire);

			if (childState == ProvenState::Win)
			{
				current->provenState_.store(ProvenState::Loss, std::memory_order_release);
			}
			else if (childState == ProvenState::Loss && current->enu.load(std::memory_order_acquire) == State::Full)
			{
				Node* children = current->firstChild.load(std::memory_order_acquire);
				std::uint8_t count = current->numChildrens_;
				bool allLoss = (children != nullptr && count > 0);

				for (std::uint8_t i = 0; i < count; ++i)
				{
					if (children[i].provenState_.load(std::memory_order_acquire) != ProvenState::Loss)
					{
						allLoss = false;
						break;
					}
				}
				if (allLoss)
				{
					current->provenState_.store(ProvenState::Win, std::memory_order_release);
				}
			}
		}

		if (current != root_)
		{
			current->virtualLoss_.fetch_sub(1, std::memory_order_relaxed);
		}

		childProven = current;
		current = current->parent;
	}
}

Move MCTSEngine::BestNextMove() const noexcept
{
	if (!root_)
		return Move{};

	if (root_->numChildrens_ == 0)
		return !root_->possibleMoves_.empty() ? root_->possibleMoves_[0] : Move{};

	Node* children = root_->firstChild.load(std::memory_order_acquire);
	if (!children)
		return !root_->possibleMoves_.empty() ? root_->possibleMoves_[0] : Move{};

	uint32_t bestVisits = 0;
	Move bestMove = children[0].currentMove_;
	bool foundNonLoss = false;

	for (std::uint8_t i = 0; i < root_->numChildrens_; ++i)
	{
		ProvenState pState = children[i].provenState_.load(std::memory_order_acquire);
		if (pState == ProvenState::Win)
		{
			return children[i].currentMove_;
		}

		uint32_t visits = children[i].n_.load(std::memory_order_relaxed);
		bool isLoss = (pState == ProvenState::Loss);

		if (!isLoss && (!foundNonLoss || visits > bestVisits))
		{
			foundNonLoss = true;
			bestVisits = visits;
			bestMove = children[i].currentMove_;
		}
		else if (!foundNonLoss && visits > bestVisits)
		{
			bestVisits = visits;
			bestMove = children[i].currentMove_;
		}
	}

	return bestMove;
}