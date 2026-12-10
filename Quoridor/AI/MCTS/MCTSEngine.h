#ifndef MCTSENGINE_H
#define MCTSENGINE_H
#pragma once

#include <cstdint>
#include <cmath>
#include <vector>
#include <stack>
#include <algorithm>
#include <iterator>
#include <random>
#include <optional>
#include <string>

#include "AI/MCTS/MCTSNode.h"
#include "Core/Game.h"
#include "Core/Cell.h"
#include "Utils/Logger.h"
#include "Utils/Timer.h"

//19 140 000 d'octets = 19.14 Mo  = tree_ 
//19,14 Mo + 59 octets MAX
//3 180 000 d'octets = 3.18 Mo = tree_
class MCTSEngine
{
private:
	// float = 4 octets
	static constexpr float UCT_CONST = 0.5f; // 0.2f std::sqrt(2);
	static constexpr std::uint16_t NB_SIMULATIONS = 60000;// 4 octets
	static constexpr std::uint8_t MAX_MOVE = 100;// 1 octets

	std::vector <Node> tree_;
	std::stack<std::uint16_t> history_;// 40 octets
	std::uint16_t currentIndex_;// 2 octets
	std::uint32_t budgetMs_;

	// ptr = 8 octets
	Game game_;
	std::uint8_t movesPlayed_;
	
public:
	MCTSEngine() = default;

	void Initialize(const Game& game, std::uint32_t budgetMS)
	{
		game_ = game;
		budgetMs_ = budgetMS;
		tree_.reserve(NB_SIMULATIONS);
		history_.push(
			GetId(
				tree_.emplace_back(game_.GetLegalsMoves())
			)
		);
	}

	Move MCTSSearch(std::uint8_t searchTime, std::uint8_t movesPlayed)
	{
		movesPlayed_ = movesPlayed;
		return loop(searchTime);
	}

	[[nodiscard]] float average(std::uint16_t numberVisits, std::int16_t sommResults)
	{
		return sommResults / numberVisits;
	}

	//TODO si possible utiliser la méthode Héron pour supprimer la racine
	/*[[nodiscard]] float uctSquare(float lnParent, std::uint16_t numberVisits, std::int16_t sommResults)
	{
		float resultAverage = average(numberVisits, sommResults);
		return (resultAverage * resultAverage) + (UCT_CONST * UCT_CONST) * (lnParent / numberVisits);
	}*/

	[[nodiscard]] float uctDefault(float lnParent, std::uint16_t numberVisits, std::int16_t sommResults)
	{
		return average(numberVisits, sommResults) + UCT_CONST * std::sqrtf(lnParent / numberVisits);
	}

	
	Move loop(std::uint8_t searchTime)
	{
		RESET_TIME;
		std::uint64_t started = GET_ELAPSED_MILLISECONDS;
		std::uint64_t currentTime;
		std::uint64_t TimerMs;
		std::uint64_t ProcessCreateALLChildrens;
		std::uint64_t ProcessALLPlayouts;
		std::uint64_t ProcessAllBackPropagation;
		std::uint64_t ProcessEvaluateUCT;

		Move selectedMove;
		while (HAVE_EXPIRED(budgetMs_) || tree_.size() < tree_.capacity())
		{
			currentIndex_ = history_.top();

			auto it = std::find(tree_.begin(), tree_.end(), GetNode(currentIndex_));
			if (it == tree_.end())
			{
				LOG_ERROR("Node not found");
				throw;
			}

			if (!nodeHasAllChildrens((*it)))
			{
				ProcessCreateALLChildrens = GET_ELAPSED_MILLISECONDS;
				CreateAllChildrens((*it));
				currentTime = GET_ELAPSED_MILLISECONDS;

				ProcessCreateALLChildrens = currentTime - ProcessCreateALLChildrens;
				LOG_INFO("ProcessCreateALLChildrens Time : " + std::to_string(ProcessCreateALLChildrens));
				

				ProcessALLPlayouts = GET_ELAPSED_MILLISECONDS;
				ExecuteAllPlayouts(it->firstChildIndex_, it->numChildrens_);
				currentTime = GET_ELAPSED_MILLISECONDS;
				ProcessALLPlayouts = currentTime - ProcessALLPlayouts;
				LOG_INFO("ProcessALLPlayouts Time : " + std::to_string(ProcessALLPlayouts));
				

				//frees the memory allocated for possibleMoves (its capacity and size are now 0; the vector is now only 32 bytes)
				it->ClearPossibleMoves();

				ProcessAllBackPropagation = GET_ELAPSED_MILLISECONDS;
				ExecuteAllBackPropagation(it->firstChildIndex_, it->numChildrens_);
				currentTime = GET_ELAPSED_MILLISECONDS;
				ProcessAllBackPropagation = currentTime - ProcessAllBackPropagation;
				LOG_INFO("ProcessAllBackPropagation Time : " + std::to_string(ProcessAllBackPropagation));
				
			}

			ProcessEvaluateUCT = GET_ELAPSED_MILLISECONDS;
			auto [bestUCT, bestChildrenIndex] = EvaluateAllUCT(it->firstChildIndex_, it->numChildrens_);
			currentTime = GET_ELAPSED_MILLISECONDS;
			ProcessEvaluateUCT = currentTime - ProcessEvaluateUCT;
			LOG_INFO("ProcessEvaluateUCT Time : " + std::to_string(ProcessEvaluateUCT));
			
			
			history_.push(bestChildrenIndex);

			selectedMove = BestNextMove(bestChildrenIndex);
		}

		currentTime = GET_ELAPSED_MILLISECONDS;
		TimerMs = currentTime - started;
		LOG_INFO("Decision Time : " + std::to_string(TimerMs));

		return selectedMove;
	}

	Move BestNextMove(std::uint16_t bestChildrenIndex) noexcept
	{
		return tree_[bestChildrenIndex].currentMove_;
	}

	bool nodeHasAllChildrens(const Node& nodeParent) const noexcept
	{
		return nodeParent.numChildrens_ == nodeParent.possibleMoves_.size();
	}

	[[nodiscard]] std::uint16_t GetId(const Node& currentNode) 
	{
		auto it = std::find(tree_.begin(), tree_.end(), currentNode);
		if (it == tree_.end())
		{
			LOG_ERROR("CurrentNode not found");
			throw;
			// Exception
		}
		return std::distance(tree_.begin(), it);
	}

	[[nodiscard]] Node GetNode(std::uint16_t id) noexcept
	{
		return tree_[id];
	}

	/*[[nodiscard]] Node GetNode(std::uint16_t id)  noexcept
	{
		return tree_[id];
	}*/

	//avant d'appeler cette fonction le dernier node qui devra être sur l'historique ça devra être le node qui appelle cette fonction
	void CreateAllChildrens(Node& nodeParent) noexcept // =  le currentNode
	{
		// first child Index because the id begin at 0 so endIndex = size
		nodeParent.firstChildIndex_ = tree_.size();
		std::uint8_t numFuturChildren = nodeParent.possibleMoves_.size();
		std::uint16_t indexParent = GetId(nodeParent);
		
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_int_distribution<> dist(0, numFuturChildren - 1);
		std::vector<std::uint8_t> numFuturChildrens;
		numFuturChildrens.reserve(numFuturChildren);

		while (!nodeHasAllChildrens(nodeParent))
		{
			std::uint8_t randomMove = dist(gen);
			auto it = std::find(numFuturChildrens.begin(), numFuturChildrens.end(), randomMove);

			while (it != numFuturChildrens.end())
			{
				std::uint8_t randomMove = dist(gen);
				it = std::find(numFuturChildrens.begin(), numFuturChildrens.end(), randomMove);
			}

			numFuturChildrens.push_back(randomMove);

			Move currentMoveChild = nodeParent.possibleMoves_[randomMove];
			
			Node nodeChild(game_, indexParent);
			nodeChild.game_.MakeMove(currentMoveChild);
			nodeChild.player_ = nodeChild.game_.GetCurrentPlayerId();
			nodeChild.currentMove_ = currentMoveChild;
			nodeChild.possibleMoves_ = std::move(nodeChild.game_.GetLegalsMoves());

			nodeParent.numChildrens_ += 1;
			tree_.push_back(nodeChild);
		}
	}

	std::int16_t ExecutePlayout(std::uint32_t nodeIndex)
	{
		auto it = std::find(tree_.begin(), tree_.end(), GetNode(nodeIndex));
		if (it == tree_.end())
		{
			LOG_ERROR("CurrentChildrenNode not found");
			throw;
		}

		std::random_device rd;
		std::mt19937 gen(rd());

		auto moveToMake = [&gen](const std::vector<Move>& possibleMoves)
			{
				std::uniform_int_distribution<> dist(0, possibleMoves.size() - 1);
				std::uint8_t randomMove = dist(gen);
				auto it = std::find(possibleMoves.begin(), possibleMoves.end(), randomMove);
				if (it == possibleMoves.end())
				{
					LOG_ERROR("randomMove not found");
					throw;
				}

				return (*it);
			};

		
		std::uint8_t countMove = movesPlayed_;
		Game game = it->game_;
		std::vector<Move>possibleMove = it->possibleMoves_;

		while (it->game_.IsGameOver() || countMove != MAX_MOVE)
		{
			//P1
			game.MakeMove(moveToMake(possibleMove));
			game.GetLegalsMoves(possibleMove);
			//P2
			game.MakeMove(moveToMake(possibleMove));
			game.GetLegalsMoves(possibleMove);

			countMove += 1;
		}
		
		std::int16_t result;
		if (countMove == MAX_MOVE)
		{
			result = 0;
		}
		else if(it->game_.HasPlayerWon(it->player_))
		{
			result = 1;
		}
		else 
		{
			result = -1;
		}

		return result;
	}

	void ExecuteAllPlayouts(std::uint16_t firstChildrenIndex, std::uint8_t numChildrens)
	{
		for (std::uint16_t childrenIndex = 0; childrenIndex < numChildrens; ++childrenIndex)
		{
			std::uint16_t currentChildrenIndex = firstChildrenIndex + childrenIndex;
			auto it = std::find(tree_.begin(), tree_.end(), GetNode(firstChildrenIndex + childrenIndex));
			if (it == tree_.end())
			{
				LOG_ERROR("CurrentChildrenNode not found");
				throw;
			}

			it->n_ = 1;
			it->w_ = ExecutePlayout(currentChildrenIndex);

		}
	}

	
	void ExecuteBackPropagation(std::uint32_t nodeIndex)
	{
		auto itChild = std::find(tree_.begin(), tree_.end(), GetNode(nodeIndex));
		if (itChild == tree_.end())
		{
			LOG_ERROR("CurrentChildrenNode not found");
			throw;
		}
		std::uint16_t n;
		std::int16_t w;
		n = itChild->n_;
		w = itChild->w_;

		std::stack<std::uint16_t> copyHistory = history_;
		std::uint16_t currentIndex;

		while (GetNode(currentIndex).parentIndex_.has_value())
		{
			copyHistory.pop();
			currentIndex = copyHistory.top();
			auto itParent = std::find(tree_.begin(), tree_.end(), GetNode(currentIndex));
			if (itParent == tree_.end())
			{
				LOG_ERROR("CurrentParentNode not found");
				throw;
			}

			itParent->n_ += n;
			itParent->w_ += w;
			n = itParent->n_;
			w = itParent->w_;
		}
	}

	void ExecuteAllBackPropagation(std::uint16_t firstChildrenIndex, std::uint8_t numChildrens)
	{
		for (std::uint16_t childrenIndex = 0; childrenIndex < numChildrens; ++childrenIndex)
		{
			std::uint16_t currentChildrenIndex = firstChildrenIndex + childrenIndex;
			ExecuteBackPropagation(currentChildrenIndex);
		}
	}

	
	std::pair<float, std::uint16_t> EvaluateAllUCT(std::uint16_t firstChildrenIndex, std::uint8_t numChildrens)
	{
		float bestUCT = 0.0f;
		std::uint16_t bestIndex;
		auto itParent = std::find(tree_.begin(), tree_.end(), GetNode(GetNode(firstChildrenIndex).parentIndex_.value()));
		if (itParent == tree_.end())
		{
			LOG_ERROR("CurrentParentNode not found");
			throw;
		}

		float lnNparent = std::logf(itParent->n_);
		for (std::uint16_t childrenIndex = 0; childrenIndex < numChildrens; ++childrenIndex)
		{
			std::uint16_t currentChildrenIndex = firstChildrenIndex + childrenIndex;
			auto it = std::find(tree_.begin(), tree_.end(), GetNode(currentChildrenIndex));
			if (it == tree_.end())
			{
				LOG_ERROR("CurrentChildrenNode not found");
				throw;
			}

			float uct = uctDefault(lnNparent, it->n_, it->w_);
			
			if (uct > bestUCT)
			{
				bestUCT = uct;
				bestIndex = currentChildrenIndex;
			}
		}

		return std::make_pair(bestUCT, bestIndex);
	}

};

#endif // !MCTSENGINE_H