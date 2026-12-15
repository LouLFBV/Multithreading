#ifndef MCTSENGINE_H
#define MCTSENGINE_H
#pragma once

#include <cstdint>
#include <vector>
#include <stack>
#include <cmath>
#include <random>

#include "AI/MCTS/MCTSNode.h"
#include "Core/Game.h"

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
	std::uint16_t currentNodeIdx_;

	Game game_;
	std::mt19937 gen_;
	
public:
	MCTSEngine() = default;

	void Initialize(const Game& game);

	Move MCTSSearch(std::uint32_t searchTime);

private:
	[[nodiscard]] inline float Average(std::uint16_t numberVisits, std::int16_t sommResults)
	{
		return sommResults / numberVisits;
	}

	//TODO si possible utiliser la méthode Héron pour supprimer la racine
	/*[[nodiscard]] float uctSquare(float lnParent, std::uint16_t numberVisits, std::int16_t sommResults)
	{
		float resultAverage = average(numberVisits, sommResults);
		return (resultAverage * resultAverage) + (UCT_CONST * UCT_CONST) * (lnParent / numberVisits);
	}*/

	[[nodiscard]] inline float UCTDefault(float lnParent, std::uint16_t numberVisits, std::int16_t sommResults)
	{
		return Average(numberVisits, sommResults) + UCT_CONST * std::sqrtf(lnParent / numberVisits);
	}

	
	Move Loop(std::uint32_t searchTime);

	inline Move BestNextMove(std::uint16_t bestChildrenIndex) noexcept
	{
		return tree_[bestChildrenIndex].currentMove_;
	}

	inline bool NodeHasAllChildrens(std::uint16_t nodeIndex) const noexcept
	{
		return tree_[nodeIndex].numChildrens_ == tree_[nodeIndex].possibleMoves_.size();
	}

	inline bool NodeHasAllChildrenInit(std::uint16_t nodeIndex) const noexcept
	{
		std::uint16_t currentChildrenIndex;
		for (std::uint16_t childrenIndex = 0; childrenIndex < tree_[nodeIndex].numChildrens_; ++childrenIndex)
		{
			currentChildrenIndex = tree_[nodeIndex].firstChildIndex_ + childrenIndex;
			if (!tree_[currentChildrenIndex].isInitialize_)
			{
				return false;
			}
		}
		return true;
	}

	void SetToRootNode() noexcept;

	[[nodiscard]] std::uint16_t GetId(const Node& currentNode);

	
	//avant d'appeler cette fonction le dernier node qui devra être sur l'historique ça devra être le node qui appelle cette fonction
	void CreateAllChildrens(std::uint16_t parentIndex);

	std::int16_t ExecutePlayout(std::uint32_t nodeIndex, std::uint8_t depth);

	void ExecuteAllPlayouts(std::uint16_t firstChildrenIndex, std::uint8_t numChildrens, std::uint8_t depth);

	
	void ExecuteBackPropagation(std::uint16_t nodeIndex);

	void ExecuteAllBackPropagation(std::uint16_t firstChildrenIndex, std::uint8_t numChildrens);

	
	std::pair<float, std::uint16_t> EvaluateAllUCT(std::uint16_t firstChildrenIndex, std::uint8_t numChildrens);

	void ProcessOneChildren(std::uint16_t nodeIndex, std::uint8_t depth);

	
};

#endif // !MCTSENGINE_H