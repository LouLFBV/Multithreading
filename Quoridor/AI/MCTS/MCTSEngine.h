#pragma once
#include <cstdint>
#include <cmath>
#include <vector>
#include <stack>
#include <algorithm>
#include <iterator>
#include <random>
#include <optional>

#include "AI/MCTS/MCTSNode.h"
#include "Core/Game.h"
#include "Core/Cell.h"

//19 140 000 d'octets = 19.14 Mo  = tree_ 
//19,14 Mo + 59 octets MAX
//3 180 000 d'octets = 3.18 Mo = tree_
class MCTSEngine
{
private:
	// float = 4 octets
	static constexpr float UCT_CONST = 0.5f; // 0.2f std::sqrt(2);


	std::vector <Node> tree_;
	std::stack<std::uint16_t> history_;// 40 octets
	std::uint16_t currentIndex;// 2 octets

	// ptr = 8 octets
	Game* game_;

	std::uint16_t nbSimulations_;// 4 octets
	std::uint8_t maxMoves_;// 1 octets
	std::uint8_t movesPlayed_;
	
public:
	MCTSEngine(Game* game, std::uint16_t nbSimulations, std::uint8_t maxMove = 100)
		: game_(game)
		, nbSimulations_(nbSimulations)
		, maxMoves_(maxMove)
	{
		tree_.reserve(nbSimulations);
	}

	[[nodiscard]] float average(std::uint16_t numberVisits, std::int16_t sommResults)
	{
		return sommResults / static_cast<float>(numberVisits);
	}

	//Demander c'est quoi ln(NParent) et N (Nombre de Parent ou le N du parent)  ?
	[[nodiscard]] float uctSquare(uint16_t nParents, std::uint16_t numberVisits, std::int16_t sommResults)
	{
		float resultAverage = average(numberVisits, sommResults);
		return (resultAverage * resultAverage) + (UCT_CONST * UCT_CONST) * (std::log(nParents) / numberVisits);
	}

	[[nodiscard]] float uctDefault(uint16_t nParents, std::uint16_t numberVisits, std::int16_t sommResults)
	{
		return average(numberVisits, sommResults) + UCT_CONST * std::sqrtf(std::log(nParents) / numberVisits);
	}

	void selection()
	{

	}

	void expansion(Node* currentNode)
	{
		 
	}

	void simulation();

	

	void loop()
	{
		history_.push(
			GetId(
				tree_.emplace_back(game_->GetLegalsMoves())
				 )
					);

		currentIndex = history_.top();
		auto it = std::find(tree_.begin(), tree_.end(), GetNode(currentIndex));
		if (it == tree_.end())
		{
			// Exception
		}

		if (!nodeHasAllChildrens((*it)))
		{
			CreateAllChildrens((*it));
			ExecuteAllPlayouts(it->firstChildIndex_, it->numChildrens_);
			it->ClearPossibleMoves();
		}
		ExecuteAllBackPropagation(it->firstChildIndex_, it->numChildrens_);
		history_.push(EvaluateAllUCT(it->firstChildIndex_, it->numChildrens_).second);
		while ()
		{
			currentIndex = history_.top();
		}
	}

	bool nodeHasAllChildrens(const Node& nodeParent) const noexcept
	{
		return nodeParent.numChildrens_ == nodeParent.possibleMoves_.size();
	}

	[[nodiscard]] std::uint16_t GetId(const Node& currentNode) const
	{
		auto it = std::find(tree_.begin(), tree_.end(), currentNode);
		if (it == tree_.end())
		{
			//exception !!!
		}
		return std::distance(tree_.begin(), it);
	}

	[[nodiscard]] Node GetNode(std::uint16_t id) noexcept
	{
		return tree_[id];
	}

	[[nodiscard]] Node GetNode(std::uint16_t id) const noexcept
	{
		return tree_[id];
	}

	//avant d'appeler cette fonction le dernier node qui devra être sur l'historique ça devra être le node qui appelle cette fonction
	void CreateAllChildrens(Node& nodeParent) noexcept // =  le currentNode
	{
		// first child Index because the id begin at 0 so endIndex = size
		nodeParent.firstChildIndex_ = tree_.size();
		std::uint8_t numFuturChildren = nodeParent.possibleMoves_.size();
		std::uint16_t indexParent = GetId(nodeParent);
		bool isPlayer1Turn = nodeParent.isplayer1Turn_;
		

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


			std::stack<Move> moveHistory;
			std::stack<std::uint16_t> copyHistory = history_;

			moveHistory.push(currentMoveChild);
			while (GetNode(copyHistory.top()).parentIndex_ != std::nullopt)
			{
				moveHistory.push(GetNode(copyHistory.top()).currentMove_);
				copyHistory.pop();
			}

			//Voir si on va pas changer pour un std::uint8_t au lieu d'un bool
			Node nodeChild(indexParent, isPlayer1Turn, currentMoveChild, game_->GetLegalsMoves(moveHistory, !isPlayer1Turn));

			nodeParent.numChildrens_ += 1;

			tree_.push_back(nodeChild);
		}

		//frees the memory allocated for possibleMoves (its capacity and size are now 0; the vector is now only 32 bytes)
		nodeParent.ClearPossibleMoves();
	}

	std::int16_t ExecutePlayout(std::uint32_t nodeIndex)
	{
		auto it = std::find(tree_.begin(), tree_.end(), GetNode(nodeIndex));
		if (it == tree_.end())
		{
			// EXCEPTION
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
					//Exception
				}

				return (*it);
			};

		Cell player1 = game_->GetPlayer1();
		Cell player2 = game_->GetPlayer2();
		std::uint8_t countMove = movesPlayed_;
		const std::uint8_t goalPlayer1 = 8;
		const std::uint8_t goalPlayer2 = 0;

		std::stack<Move> movePlayed;
		bool isPlayer1Turn = it->isplayer1Turn_;
		movePlayed.push(moveToMake(it->possibleMoves_));//P1


		while (player1.GetY() != goalPlayer1 || player2.GetY() != goalPlayer2 || countMove != maxMoves_)
		{
			movePlayed.push(moveToMake(game_->GetLegalsMoves(movePlayed, !isPlayer1Turn)));//P2
			countMove += 1;
			movePlayed.push(moveToMake(game_->GetLegalsMoves(movePlayed, isPlayer1Turn)));//P1
		}
		
		std::int16_t result;

		//Demander au prof c'est par rapport à quoi qu'on sait si notre Node à gagné ou non
		if (countMove == maxMoves_)
		{
			result = 0;
		}
		else if(/*player1 win*/)
		{
			result = 1;
		}
		else if(/*player 2 win*/)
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
				// Exception
			}

			it->n_ = 1;
			it->w_ = ExecutePlayout(currentChildrenIndex);

		}
	}

	//On commence au noeud enfant
	void ExecuteBackPropagation(std::uint32_t nodeIndex)
	{
		auto itChild = std::find(tree_.begin(), tree_.end(), GetNode(nodeIndex));
		if (itChild == tree_.end())
		{
			//exception
		}
		std::uint16_t n;
		std::int16_t w;
		n = itChild->n_;
		w = itChild->w_;

		while (GetNode(currentIndex).parentIndex_.has_value())
		{
			history_.pop();
			currentIndex = history_.top();
			auto itParent = std::find(tree_.begin(), tree_.end(), GetNode(currentIndex));
			if (itParent == tree_.end())
			{
				//exception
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

	//Si plusieurs UCT sont égaux ?
	std::pair<float, std::uint16_t> EvaluateAllUCT(std::uint16_t firstChildrenIndex, std::uint8_t numChildrens)
	{
		float bestUCT = 0.0f;
		std::uint16_t bestIndex;
		for (std::uint16_t childrenIndex = 0; childrenIndex < numChildrens; ++childrenIndex)
		{
			std::uint16_t currentChildrenIndex = firstChildrenIndex + childrenIndex;
			auto it = std::find(tree_.begin(), tree_.end(), GetNode(currentChildrenIndex));
			if (it == tree_.end())
			{
				//Exception
			}
			
			if (it->uct_ > bestUCT)
			{
				bestUCT = it->uct_;
				bestIndex = currentChildrenIndex;
			}
		}

		return std::make_pair(bestUCT, bestIndex);
	}

};

