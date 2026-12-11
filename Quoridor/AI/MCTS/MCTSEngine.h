#pragma once
#include <cstdint>
#include <memory>
#include <cmath>
#include <vector>
#include <stack>

#include "AI/MCTS/MCTSNode.h"
//#include "Core/GameState.h"


class GameState;
class MCTSEngine
{
private:
	std::vector <std::unique_ptr<Node>> tree_;
	std::stack<Node*> history_;
	Node* currentNode_;
	GameState* board_;
	static constexpr float UCT_CONST = 0.5f; // 0.2f std::sqrt(2);
public:
	MCTSEngine(GameState* board)
		:board_(board)
	{ }

	[[nodiscard]] float average(uint16_t numberVisits, float sommResults)
	{
		return sommResults / static_cast<float>(numberVisits);
	}

	[[nodiscard]] float uctSquare(uint16_t nParents, uint16_t numberVisits, float sommResults)
	{
		float resultAverage = average(numberVisits, sommResults);
		return (resultAverage * resultAverage) + (UCT_CONST * UCT_CONST) * (std::log(nParents) / numberVisits);
	}

	[[nodiscard]] float uctDefault(uint16_t nParents, uint16_t numberVisits, float sommResults)
	{
		return average(numberVisits, sommResults) + UCT_CONST * std::sqrtf(std::log(nParents) / numberVisits);
	}

	void selection()
	{

	}

	void expansion(Node* currentNode)
	{
		tree_.emplace_back(std::make_unique<Node>());
	}

	void simulation();

	void backPropagation();

	void loop()
	{
		if (!nodeHasAllChildrens(currentNode_))
		{
			expansion(currentNode_);
		}
	}

	[[nodiscard]] int8_t playout();

	bool nodeHasAllChildrens(Node* nodeParent)
	{
		return nodeParent->childrens_.size() == nodeParent->possibleMoves_.size();
	}

	MCTSEngine() = default;
	void Initialize(Game game) {};
	Move MCTSSearch(std::uint8_t searchTime) { return Move(); } // Macro HAVE_EXPIRED du Logger à utiliser pour la boucle de recherche while
};

