#include "AI/MCTS/MCTSEngine.h"

#include <algorithm>
#include <iterator>
#include <limits>
#include <optional>
#include <string>

#include "Utils/Logger.h"
#include "Utils/Timer.h"

void MCTSEngine::Initialize(const Game& game)
{
	game_ = game;
	std::random_device rd;
	gen_ = std::mt19937(rd());

	tree_.clear();
	while (!history_.empty())
	{
		history_.pop();
	}

	tree_.reserve(NB_SIMULATIONS);

	std::vector<Move> rootMoves;
	game_.GetCandidateMoves(rootMoves);
	if (rootMoves.empty())
	{
		game_.GetLegalsMoves(rootMoves);
	}

	tree_.emplace_back(game_, 0, std::move(rootMoves));
	history_.push(0);
}

Move MCTSEngine::MCTSSearch(std::uint8_t searchTime)
{
	return Loop(searchTime);
}

Move MCTSEngine::Loop(std::uint8_t searchTime)
{
	RESET_TIME;
	const std::uint64_t started = GET_ELAPSED_MILLISECONDS;

	if (tree_.empty() || tree_[0].possibleMoves_.empty())
	{
		return Move{};
	}
	if (tree_[0].possibleMoves_.size() == 1)
	{
		return tree_[0].possibleMoves_[0];
	}

	std::uint8_t depth = 0;

	// Marge de 140 nœuds pour éviter toute réallocation de tree_ pendant CreateAllChildrens
	while (!HAVE_EXPIRED(searchTime) && (tree_.size() + 140) < NB_SIMULATIONS)
	{
		LOG_INFO("ON EST DANS LA BOUCLE");
		currentNodeIdx_ = history_.top();

		// Si on atteint un état terminal dans l'arbre, on rétropropague directement
		if (tree_[currentNodeIdx_].game_.IsGameOver())
		{
			tree_[currentNodeIdx_].n_ += 1;
			tree_[currentNodeIdx_].w_ += tree_[currentNodeIdx_].game_.HasPlayerWon(tree_[currentNodeIdx_].player_) ? 1 : -1;
			ExecuteBackPropagation(currentNodeIdx_);
			SetToRootNode();
			depth = 0;
			continue;
		}

		if (!NodeHasAllChildrens(currentNodeIdx_))
		{
			CreateAllChildrens(currentNodeIdx_);
		}

		if (!NodeHasAllChildrenInit(currentNodeIdx_))
		{
			ProcessOneChildren(currentNodeIdx_, depth);
			SetToRootNode();
			depth = 0;
		}
		else
		{
			tree_[currentNodeIdx_].ClearPossibleMoves();

			if (tree_[currentNodeIdx_].numChildrens_ == 0)
			{
				SetToRootNode();
				depth = 0;
				continue;
			}

			auto [bestUCT, bestChildrenIndex] = EvaluateAllUCT(
				tree_[currentNodeIdx_].firstChildIndex_,
				tree_[currentNodeIdx_].numChildrens_
			);

			history_.push(bestChildrenIndex);
			++depth;
		}
	}

	const Move selectedMove = BestNextMove(0);
	const std::uint64_t timerMs = GET_ELAPSED_MILLISECONDS - started;
	LOG_INFO("Decision Time : " + std::to_string(timerMs) + " ms | Root visits : " + std::to_string(tree_[0].n_));

	return selectedMove;
}

void MCTSEngine::SetToRootNode() noexcept
{
	while (!history_.empty() && tree_[history_.top()].parentIndex_.has_value())
	{
		history_.pop();
	}
}

[[nodiscard]] std::uint16_t MCTSEngine::GetId(const Node& currentNode)
{
	auto it = std::find(tree_.begin(), tree_.end(), currentNode);
	if (it == tree_.end())
	{
		LOG_ERROR("CurrentNode not found");
		throw std::runtime_error("CurrentNode not found");
	}
	return static_cast<std::uint16_t>(std::distance(tree_.begin(), it));
}

void MCTSEngine::CreateAllChildrens(std::uint16_t parentIndex)
{
	Node& nodeParent = tree_[parentIndex];
	nodeParent.firstChildIndex_ = static_cast<std::uint16_t>(tree_.size());

	while (!NodeHasAllChildrens(parentIndex))
	{
		if (nodeParent.possibleMoves_.empty())
		{
			LOG_ERROR("possibleMoves_ empty on idx : " + std::to_string(parentIndex));
			break;
		}

		const std::uint16_t idChild = nodeParent.firstChildIndex_ + nodeParent.numChildrens_;
		tree_.emplace_back(nodeParent.game_, parentIndex, idChild, nodeParent.possibleMoves_.back());
		nodeParent.numChildrens_ += 1;
		nodeParent.possibleMoves_.pop_back();
	}
}

std::int16_t MCTSEngine::ExecutePlayout(std::uint32_t nodeIndex, std::uint8_t depth)
{
	const Node& node = tree_[nodeIndex];
	Game game = node.game_;

	std::vector<Move> possibleMoves;
	possibleMoves.reserve(32);

	while (!game.IsGameOver() && depth < MAX_MOVE)
	{
		game.GetCandidateMoves(possibleMoves);
		if (possibleMoves.empty())
		{
			game.GetLegalsMoves(possibleMoves);
		}
		if (possibleMoves.empty())
		{
			break;
		}

		// 60 % du temps : jouer possibleMoves[0] (le coup de pion du plus court chemin)
		std::size_t chosenIdx = 0;
		if (possibleMoves.size() > 1 && std::uniform_int_distribution<int>(0, 99)(gen_) >= 60)
		{
			chosenIdx = std::uniform_int_distribution<std::size_t>(1, possibleMoves.size() - 1)(gen_);
		}

		game.MakeMove(possibleMoves[chosenIdx]);
		++depth;
	}
	
	if (game_.HasPlayerWon(0)) return 1.0f;
	if (game_.HasPlayerWon(1)) return 0.0f;

	const PathAnalysis p0 = game_.AnalyzePlayerPath(0);
	const PathAnalysis p1 = game_.AnalyzePlayerPath(1);
	const std::uint8_t turnPlayer = game_.GetCurrentPlayerId();

	// Score continu : récompense chaque pas d'avance ET la conservation des murs
	const float adv0 = static_cast<float>(p1.distance) - static_cast<float>(p0.distance)
		+ (turnPlayer == 0 ? 0.5f : -0.5f)
		+ 0.4f * (static_cast<float>(game_.GetWallsLeft(0)) - static_cast<float>(game_.GetWallsLeft(1)));

	return 1.0f / (1.0f + std::exp(-0.5f * adv0));
}

void MCTSEngine::ExecuteAllPlayouts(std::uint16_t firstChildrenIndex, std::uint8_t numChildrens, std::uint8_t depth)
{
	for (std::uint16_t i = 0; i < numChildrens; ++i)
	{
		const std::uint16_t currentChildrenIndex = firstChildrenIndex + i;
		Node& child = tree_[currentChildrenIndex];

		child.n_ = 1;
		child.w_ = ExecutePlayout(currentChildrenIndex, depth);
	}
}

void MCTSEngine::ExecuteBackPropagation(std::uint16_t nodeIndex)
{
	const std::uint8_t leafPlayer = tree_[nodeIndex].player_;
	const std::int16_t leafResult = tree_[nodeIndex].w_;

	std::optional<std::uint16_t> currentIndex = tree_[nodeIndex].parentIndex_;
	while (currentIndex.has_value())
	{
		Node& ancestor = tree_[*currentIndex];
		ancestor.n_ += 1;
		ancestor.w_ += (ancestor.player_ == leafPlayer) ? leafResult : -leafResult;
		currentIndex = ancestor.parentIndex_;
	}
}

void MCTSEngine::ExecuteAllBackPropagation(std::uint16_t firstChildrenIndex, std::uint8_t numChildrens)
{
	for (std::uint16_t i = 0; i < numChildrens; ++i)
	{
		ExecuteBackPropagation(firstChildrenIndex + i);
	}
}

std::pair<float, std::uint16_t> MCTSEngine::EvaluateAllUCT(std::uint16_t firstChildrenIndex, std::uint8_t numChildrens)
{
	float bestUCT = std::numeric_limits<float>::lowest();
	std::uint16_t bestIndex = firstChildrenIndex;

	const std::uint16_t parentId = tree_[firstChildrenIndex].parentIndex_.value();
	const float lnNparent = std::logf(static_cast<float>(std::max<std::uint16_t>(1, tree_[parentId].n_)));

	for (std::uint16_t i = 0; i < numChildrens; ++i)
	{
		const std::uint16_t currentChildrenIndex = firstChildrenIndex + i;
		const Node& child = tree_[currentChildrenIndex];

		const float uct = UCTDefault(lnNparent, child.n_, child.w_);
		if (uct > bestUCT)
		{
			bestUCT = uct;
			bestIndex = currentChildrenIndex;
		}
	}

	return { bestUCT, bestIndex };
}

void MCTSEngine::ProcessOneChildren(std::uint16_t nodeIndex, std::uint8_t depth)
{
	std::vector<std::uint16_t> childNotInit;
	childNotInit.reserve(tree_[nodeIndex].numChildrens_);

	for (std::uint16_t childIdx = 0; childIdx < tree_[nodeIndex].numChildrens_; ++childIdx)
	{
		const std::uint16_t currentChildIdx = tree_[nodeIndex].firstChildIndex_ + childIdx;
		if (!tree_[currentChildIdx].isInitialize_)
		{
			childNotInit.push_back(currentChildIdx);
		}
	}

	if (childNotInit.empty())
	{
		return;
	}

	std::uniform_int_distribution<std::size_t> dist(0, childNotInit.size() - 1);
	const std::uint16_t randomChildIdx = childNotInit[dist(gen_)];
	Node& child = tree_[randomChildIdx];

	child.Initialize();
	child.n_ = 1;
	child.w_ = ExecutePlayout(randomChildIdx, depth);

	ExecuteBackPropagation(randomChildIdx);
}

Move MCTSEngine::BestNextMove(std::uint16_t rootIdx) const noexcept
{
	const Node& root = tree_[rootIdx];
	if (root.numChildrens_ == 0)
	{
		return Move{};
	}

	std::uint16_t bestChildIdx = root.firstChildIndex_;
	std::uint32_t bestVisits = 0;

	for (std::uint16_t i = 0; i < root.numChildrens_; ++i)
	{
		const std::uint16_t childIdx = root.firstChildIndex_ + i;
		if (tree_[childIdx].n_ > bestVisits)
		{
			bestVisits = tree_[childIdx].n_;
			bestChildIdx = childIdx;
		}
	}

	return tree_[bestChildIdx].currentMove_;
}