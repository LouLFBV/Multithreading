#include "AI/MCTS/MCTSEngine.h"

#include <algorithm>
#include <iterator>

#include <optional>
#include <string>


#include "Utils/Logger.h"
#include "Utils/Timer.h"

void MCTSEngine::Initialize(const Game& game)
{
	LOG_INFO("enter in MCTS INITIALIZE");
	game_ = game;
	std::random_device rd;
	gen_ = std::move(std::mt19937(rd()));

	tree_.reserve(NB_SIMULATIONS);
	history_.push(
		GetId(
			tree_.emplace_back(game_, 0, game_.GetLegalsMoves())
		)
	);
}

Move MCTSEngine::MCTSSearch(std::uint32_t searchTime)
{
	LOG_INFO("enter in MCTS SEARCH");
	return Loop(searchTime);
}

Move MCTSEngine::Loop(std::uint32_t searchTime)
{
	LOG_INFO("enter in LOOP");
	RESET_TIME;
	float started = GET_ELAPSED_MILLISECONDS;
	float currentTime;
	float TimerMs;
	float ProcessCreateALLChildrens;
	float ProcessOneChildrenTime;
	float ProcessEvaluateUCT;

	Move selectedMove;
	std::uint8_t depth = 0;
	while (HAVE_EXPIRED(searchTime) || tree_.size() < tree_.capacity())
	{
		LOG_INFO("enter in while");
		currentNodeIdx_ = history_.top();
		if (tree_.empty() || history_.empty())
		{
			LOG_INFO("enter in tree_.empty() or history_.empty()");
		}
		//Node& currentnode = tree_[currentIndex_];

		//if (!nodeHasAllChildrens(currentIndex_))
		//{
		//	ProcessCreateALLChildrens = GET_ELAPSED_MILLISECONDS;
		//	CreateAllChildrens(currentIndex_);
		//	currentTime = GET_ELAPSED_MILLISECONDS;

		//	ProcessCreateALLChildrens = currentTime - ProcessCreateALLChildrens;
		//	LOG_INFO("ProcessCreateALLChildrens Time : " + std::to_string(ProcessCreateALLChildrens));


		//	ProcessALLPlayouts = GET_ELAPSED_MILLISECONDS;
		//	ExecuteAllPlayouts(currentnode.firstChildIndex_, currentnode.numChildrens_, depth);
		//	currentTime = GET_ELAPSED_MILLISECONDS;
		//	ProcessALLPlayouts = currentTime - ProcessALLPlayouts;
		//	LOG_INFO("ProcessALLPlayouts Time : " + std::to_string(ProcessALLPlayouts));


		//	//frees the memory allocated for possibleMoves (its capacity and size are now 0; the vector is now only 32 bytes)
		//	currentnode.ClearPossibleMoves();

		//	ProcessAllBackPropagation = GET_ELAPSED_MILLISECONDS;
		//	ExecuteAllBackPropagation(currentnode.firstChildIndex_, currentnode.numChildrens_);
		//	currentTime = GET_ELAPSED_MILLISECONDS;
		//	ProcessAllBackPropagation = currentTime - ProcessAllBackPropagation;
		//	LOG_INFO("ProcessAllBackPropagation Time : " + std::to_string(ProcessAllBackPropagation));

		//}

		if (!NodeHasAllChildrens(currentNodeIdx_))
		{
			ProcessCreateALLChildrens = GET_ELAPSED_MILLISECONDSF;
			CreateAllChildrens(currentNodeIdx_);
			currentTime = GET_ELAPSED_MILLISECONDSF;

			ProcessCreateALLChildrens = currentTime - ProcessCreateALLChildrens;
			LOG_INFO("ProcessCreateALLChildrens Time : " + std::to_string(ProcessCreateALLChildrens) + " Childrens :" + std::to_string(tree_[currentNodeIdx_].numChildrens_));
		}
		
		if(!NodeHasAllChildrenInit(currentNodeIdx_))
		{
			ProcessOneChildrenTime = GET_ELAPSED_MILLISECONDSF;
			ProcessOneChildren(currentNodeIdx_, depth);
			currentTime = GET_ELAPSED_MILLISECONDSF;

			ProcessOneChildrenTime = currentTime - ProcessOneChildrenTime;
			LOG_INFO("ProcessOneChildren Time : " + std::to_string(ProcessOneChildrenTime));
			SetToRootNode();
			currentNodeIdx_ = history_.top();
		}
		else
		{
			tree_[currentNodeIdx_].ClearPossibleMoves();

			ProcessEvaluateUCT = GET_ELAPSED_MILLISECONDSF;
			auto [bestUCT, bestChildrenIndex] = EvaluateAllUCT(tree_[currentNodeIdx_].firstChildIndex_, tree_[currentNodeIdx_].numChildrens_);
			currentTime = GET_ELAPSED_MILLISECONDSF;

			ProcessEvaluateUCT = currentTime - ProcessEvaluateUCT;
			LOG_INFO("ProcessEvaluateUCT Time : " + std::to_string(ProcessEvaluateUCT));

			history_.push(bestChildrenIndex);
			selectedMove = BestNextMove(bestChildrenIndex);
			depth++;
		}
		
		
		

		/*ProcessEvaluateUCT = GET_ELAPSED_MILLISECONDS;
		auto [bestUCT, bestChildrenIndex] = EvaluateAllUCT(currentnode.firstChildIndex_, currentnode.numChildrens_);
		currentTime = GET_ELAPSED_MILLISECONDS;
		ProcessEvaluateUCT = currentTime - ProcessEvaluateUCT;
		LOG_INFO("ProcessEvaluateUCT Time : " + std::to_string(ProcessEvaluateUCT));


		history_.push(bestChildrenIndex);

		selectedMove = BestNextMove(bestChildrenIndex);
		depth++;*/
	}

	currentTime = GET_ELAPSED_MILLISECONDSF;
	TimerMs = currentTime - started;
	LOG_INFO("Decision Time : " + std::to_string(TimerMs));

	return selectedMove;
}

void MCTSEngine::SetToRootNode() noexcept
{
	LOG_INFO("ENTER IN SetToRootNode");
	while (tree_[history_.top()].parentIndex_.has_value() == true)
	{
		if (history_.empty())
		{
			LOG_INFO("HISTORIQUE VIDE ON DEVRAIT PAS ENTRER ICI");
		}
		history_.pop();
	}

	//Return index 0
	LOG_INFO("Return to Root Node, idxNode : " + std::to_string(history_.top()));
}

[[nodiscard]] std::uint16_t MCTSEngine::GetId(const Node& currentNode)
{
	auto it = std::find(tree_.begin(), tree_.end(), currentNode);
	if (it == tree_.end())
	{
		LOG_ERROR("CurrentNode not found");
		throw;
	}
	return std::distance(tree_.begin(), it);
}

void MCTSEngine::CreateAllChildrens(std::uint16_t parentIndex)
{
	// first child Index because the id begin at 0 so endIndex = size
	Node& nodeParent = tree_[parentIndex];
	nodeParent.firstChildIndex_ = tree_.size();

	std::uint64_t started;
	std::uint64_t currentTime;
	std::uint64_t Timer;
	while (!NodeHasAllChildrens(parentIndex))
	{
		std::uint16_t idChild = nodeParent.firstChildIndex_ + nodeParent.numChildrens_;
		tree_.emplace_back(nodeParent.game_, parentIndex, idChild, nodeParent.possibleMoves_.back());
		nodeParent.numChildrens_ += 1;

		nodeParent.possibleMoves_.pop_back();
	}
}

std::int16_t MCTSEngine::ExecutePlayout(std::uint32_t nodeIndex, std::uint8_t depth)
{
	Node& node = tree_[nodeIndex];

	auto moveToMake = [this](const std::vector<Move>& possibleMoves)
		{
			std::uniform_int_distribution<> dist(0, possibleMoves.size() - 1);
			std::uint8_t randomMove = dist(gen_);

			return possibleMoves[randomMove];
		};


	Game game = node.game_;
	std::vector<Move>possibleMove = node.possibleMoves_;
	std::uint8_t P1x = game.GetPlayer1().GetX();
	std::uint8_t P1y = game.GetPlayer1().GetY();
	std::uint8_t P2x = game.GetPlayer2().GetX();
	std::uint8_t P2y = game.GetPlayer2().GetY();
	LOG_INFO("Pos P1 : " + std::to_string(game.GetPlayer1().GetIndexPosition()));
	LOG_INFO("Pos P2 : " + std::to_string(game.GetPlayer2().GetIndexPosition()));
	LOG_INFO("Pos P1 : {" + std::to_string(P1x) + ", " + std::to_string(P1y) + "}");
	LOG_INFO("Pos P2 : {" + std::to_string(P2x) + ", " + std::to_string(P2y) + "}");
	LOG_INFO("node player : " + std::to_string(node.player_));

	while (!game.IsGameOver() && depth != MAX_MOVE)
	{
		
		LOG_INFO("nb moves play : " + std::to_string(depth));
		//P1
		game.GetLegalsMoves(possibleMove);
		game.MakeMove(moveToMake(possibleMove));
		possibleMove.clear();
		
		//P2
		game.GetLegalsMoves(possibleMove);
		game.MakeMove(moveToMake(possibleMove));
		possibleMove.clear();

		P1x = game.GetPlayer1().GetX();
		P1y = game.GetPlayer1().GetY();
		P2x = game.GetPlayer2().GetX();
		P2y = game.GetPlayer2().GetY();

		LOG_INFO("Pos P1 : {" + std::to_string(P1x) + ", " + std::to_string(P1y) + "}");
		LOG_INFO("Pos P2 : {" + std::to_string(P2x) + ", " + std::to_string(P2y) + "}");
		
		depth++;
	}

	LOG_INFO("PLayer 1 Won ? : " + std::to_string(game.HasPlayerWon(0)));
	LOG_INFO("PLayer 2 Won ? : " + std::to_string(game.HasPlayerWon(1)));

	std::int16_t result;
	if (depth == MAX_MOVE)
	{
		result = 0;
	}
	else if (game.HasPlayerWon(node.player_))
	{
		result = 1;
	}
	else //(!game.HasPlayerWon(node.player_))
	{
		result = -1;
	}
	LOG_INFO("RESULT PLAYOUT : " + std::to_string(result));
	//throw;
	
	return result;
}

void MCTSEngine::ExecuteAllPlayouts(std::uint16_t firstChildrenIndex, std::uint8_t numChildrens, std::uint8_t depth)
{
	Node& child = tree_[firstChildrenIndex];
	for (std::uint16_t childrenIndex = 0; childrenIndex < numChildrens; ++childrenIndex)
	{
		child = tree_[firstChildrenIndex + childrenIndex];
		std::uint16_t currentChildrenIndex = firstChildrenIndex + childrenIndex;


		child.n_ = 1;
		child.w_ = ExecutePlayout(currentChildrenIndex, depth);
	}
}

void MCTSEngine::ExecuteBackPropagation(std::uint16_t nodeIndex)
{
	std::uint16_t n = tree_[nodeIndex].n_;
	std::int16_t w = tree_[nodeIndex].w_;

	std::stack<std::uint16_t> copyHistory(history_);
	std::uint16_t currentIndex;


	while (tree_[copyHistory.top()].parentIndex_.has_value())
	{
		currentIndex = copyHistory.top();
		Node& parent = tree_[tree_[currentIndex].parentIndex_.value()];

		parent.n_ += n;
		parent.w_ += w;
		n = parent.n_;
		w = parent.w_;

		copyHistory.pop();
	}
}

void MCTSEngine::ExecuteAllBackPropagation(std::uint16_t firstChildrenIndex, std::uint8_t numChildrens)
{
	for (std::uint16_t childrenIndex = 0; childrenIndex < numChildrens; ++childrenIndex)
	{
		std::uint16_t currentChildrenIndex = firstChildrenIndex + childrenIndex;
		ExecuteBackPropagation(currentChildrenIndex);
	}
}

std::pair<float, std::uint16_t> MCTSEngine::EvaluateAllUCT(std::uint16_t firstChildrenIndex, std::uint8_t numChildrens)
{
	float bestUCT = 0.0f;
	std::uint16_t bestIndex;
	std::uint16_t parentId = tree_[firstChildrenIndex].parentIndex_.value();
	float lnNparent = std::logf(tree_[parentId].n_);

	Node& child = tree_[firstChildrenIndex];
	std::uint16_t currentChildrenIndex;
	for (std::uint16_t childrenIndex = 0; childrenIndex < numChildrens; ++childrenIndex)
	{
		currentChildrenIndex = firstChildrenIndex + childrenIndex;
		child = tree_[currentChildrenIndex];

		float uct = UCTDefault(lnNparent, child.n_, child.w_);

		if (uct > bestUCT)
		{
			bestUCT = uct;
			bestIndex = currentChildrenIndex;
		}
	}

	return std::make_pair(bestUCT, bestIndex);
}

void MCTSEngine::ProcessOneChildren(std::uint16_t nodeIndex, std::uint8_t depth)
{
	LOG_INFO("ENTER IN PROCESSONECHILDREN");
	
	float current;
	float timer;
	float processPlayout;
	float processInitilialize;
	float processRandom;
	float processBackPropagation;
	float started = GET_ELAPSED_MILLISECONDSF;

	processRandom = GET_ELAPSED_MILLISECONDSF;
	std::vector<std::uint16_t> childNotInit;
	childNotInit.reserve(tree_[nodeIndex].numChildrens_);

	for (std::uint16_t childIdx = 0; childIdx < tree_[nodeIndex].numChildrens_; ++childIdx)
	{
		std::uint16_t currentChildIdx = tree_[nodeIndex].firstChildIndex_ + childIdx;
		if (!tree_[currentChildIdx].isInitialize_)
		{
			childNotInit.push_back(currentChildIdx);
		}
	}

	std::uniform_int_distribution<> dist(0, childNotInit.size() - 1);
	std::uint16_t randomChildIdx = childNotInit[dist(gen_)];
	Node& child = tree_[randomChildIdx];
	current = GET_ELAPSED_MILLISECONDSF;
	LOG_INFO("processRandom time : " + std::to_string(current - processRandom));

	processInitilialize = GET_ELAPSED_MILLISECONDSF;
	child.Initialize();
	current = GET_ELAPSED_MILLISECONDSF;
	LOG_INFO("Initialize time : " + std::to_string(current - processInitilialize));

	child.n_ = 1;
	processPlayout = GET_ELAPSED_MILLISECONDSF;
	child.w_ = ExecutePlayout(randomChildIdx, depth);
	current = GET_ELAPSED_MILLISECONDSF;
	LOG_INFO("ExecutePlayout time : " + std::to_string(current - processPlayout));

	processBackPropagation = GET_ELAPSED_MILLISECONDSF;
	ExecuteBackPropagation(randomChildIdx);
	current = GET_ELAPSED_MILLISECONDSF;
	LOG_INFO("ExecuteBackPropagation time : " + std::to_string(current - processBackPropagation));

	current = GET_ELAPSED_MILLISECONDSF;
	timer = current - started;
	LOG_INFO("ProcessOneChildren time : " + std::to_string(timer));
}