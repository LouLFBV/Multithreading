#include "AI/MCTS/MCTSEngine.h"

#include <algorithm>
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
		if (root_->possibleMoves_.empty())
		{
			//game_.GetLegalsMoves(root_->possibleMoves_);
			game_.GetCandidateMoves(root_->possibleMoves_);
		}
	}
}

Move MCTSEngine::MCTSSearch(std::uint32_t searchTime)
{
	//LOG_INFO("enter in MCTS SEARCH");
	//RESET_TIME;
	//std::uint64_t started = GET_ELAPSED_MILLISECONDS;

	const auto startTime = std::chrono::steady_clock::now();
	const std::uint32_t effectiveTime = (searchTime > 20) ? searchTime : 20;
	const auto deadline = startTime + std::chrono::milliseconds(effectiveTime);
	if (!root_)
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
			workers.emplace_back([this, i, deadline](std::stop_token stoken) {WorkerLoop(i, deadline, stoken); });
		}
	}
	Move selectedMove = BestNextMove();
	//std::uint64_t timerMs = GET_ELAPSED_MILLISECONDS - started;

	const auto timerMs = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - startTime).count();
	LOG_INFO("Decision Time : " + std::to_string(timerMs) + " ms | Root visits : " + std::to_string(root_->n_.load()));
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

void MCTSEngine::WorkerLoop(unsigned int threadId, std::chrono::steady_clock::time_point deadline , std::stop_token stoken)
{
	ThreadArena& myArena = *arenas_[threadId];

	while (!stoken.stop_requested() && std::chrono::steady_clock::now() < deadline)
	{
		Game localGame = game_;
		Node* node = Selection(root_, localGame);
		node = Expansion(node, localGame, myArena);
		std::uint8_t winnerId = ExecutePlayout(localGame, deadline);
		ExecuteBackPropagation(node, winnerId);
	}
}

Node* MCTSEngine::Selection(Node* root, Game& localGame)
{
	Node* current = root;

	while (current->enu.load(std::memory_order_acquire) == State::Full && current->numChildrens_ > 0)
	{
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
		if (!bestChild)
			break;
		bestChild->virtualLoss_.fetch_add(1, std::memory_order_relaxed);
		current = bestChild;
		localGame.MakeMove(current->currentMove_);
	}

	return current;
}

Node* MCTSEngine::Expansion(Node* leaf, Game& localGame, ThreadArena& arena)
{
	if (localGame.IsGameOver())
		return leaf;

	uint8_t expected = State::Free;
	if (leaf->enu.compare_exchange_strong(expected, State::inWork, std::memory_order_acquire))
	{
		if (leaf->possibleMoves_.empty())
		{
			//leaf->possibleMoves_ = localGame.GetLegalsMoves();
			localGame.GetCandidateMoves(leaf->possibleMoves_);
		}

		size_t count = leaf->possibleMoves_.size();
		if (count > 0)
		{
			if (count > 1)
			{
				std::shuffle(leaf->possibleMoves_.begin() + 1, leaf->possibleMoves_.end(), GetRng());
			}
			//std::shuffle(leaf->possibleMoves_.begin(), leaf->possibleMoves_.end(), GetRng());
			std::uint8_t moverId = localGame.GetCurrentPlayerId();

			Node* childrenBlock = arena.allocate(count);
			if (childrenBlock)
			{
				for (size_t i = 0; i < count; ++i)
				{
					childrenBlock[i].parent = leaf;
					childrenBlock[i].currentMove_ = leaf->possibleMoves_[i];
					childrenBlock[i].player_ = moverId;
				}

				leaf->ClearPossibleMoves();
				leaf->numChildrens_ = static_cast<std::uint8_t>(count);
				leaf->firstChild.store(childrenBlock, std::memory_order_release);
				leaf->enu.store(State::Full, std::memory_order_release);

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
	//std::uint8_t depth = 0;
	//std::vector<Move> possibleMoves;
	//auto& gen = GetRng();

	//while (!localGame.IsGameOver() && depth < MAX_MOVE)
	//{
	//	localGame.GetCandidateMoves(possibleMoves);
	//	if (possibleMoves.empty())
	//		break;
	//	std::uniform_int_distribution<size_t> dist(0, possibleMoves.size() - 1);
	//	localGame.MakeMove(possibleMoves[dist(gen)]);
	//	++depth;
	//}

	std::uint8_t depth = 0;
	std::vector<Move> pawnMoves;
	pawnMoves.reserve(5);
	auto& gen = GetRng();
	std::uniform_int_distribution<int> actionDist(0, 99);

	while (!localGame.IsGameOver() && depth < MAX_MOVE)
	{
		if ((depth & 3) == 0 && std::chrono::steady_clock::now() >= deadline)
		{
			break;
		}

		const std::uint8_t me = localGame.GetCurrentPlayerId();
		const std::uint8_t opp = 1 - me;
		const int roll = actionDist(gen);
		bool moved = false;

		if (roll < 80)
		{
			// 80 % : avancer sur le plus court chemin (1 seul BFS)
			const PathAnalysis myPath = localGame.AnalyzePlayerPath(me);
			if (myPath.nextStep != 255 && localGame.IsValidPawn(myPath.nextStep))
			{
				moved = localGame.MakeMove(Move{ EMoveType::MovePawn, myPath.nextStep });
			}
		}
		else if (roll < 95 && localGame.PlayerCanUseWall(me))
		{
			// 15 % : poser un mur qui coupe réellement le chemin adverse
			const PathAnalysis oppPath = localGame.AnalyzePlayerPath(opp);
			moved = localGame.TryPlayRandomCuttingWall(oppPath.cutH, oppPath.cutV, gen);

		}

		// Repli (5 % aléatoire, face-à-face entre pions, ou mur bloquant)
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

	// Coupure par évaluation : distance restante + avantage du trait + murs conservés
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

		if (current != root_)
		{
			current->virtualLoss_.fetch_sub(1, std::memory_order_relaxed);
		}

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

	for (std::uint8_t i = 0; i < root_->numChildrens_; ++i)
	{
		uint32_t visits = children[i].n_.load(std::memory_order_relaxed);
		if (visits > bestVisits)
		{
			bestVisits = visits;
			bestMove = children[i].currentMove_;
		}
	}

	return bestMove;
}