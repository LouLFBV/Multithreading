#ifndef PATHFINDING_H
#define PATHFINDING_H
#pragma once

#include <array>
#include <queue>
#include <cstdint>
#include <vector>
#include <ranges>
#include <algorithm>

#include "Core/Game.h"
//utiliser IsValid pour savoir si le chemin est disponible ou pas 
// faire modulo de 9 si ça retourne 0 peut pas  aller à droite ou à gauche
//si il a tteint la coordonnée y (0 ou 8 selon le joueur) il va dire si le joueur peut atteindre son objectif
// diviser par 9 pour avoir la rangé , faire modulo 8 pour avoir la colonne 
class Pathfinding
{
private:
	///*static constexpr std::size_t COUNT_POS_GOALS_ = 18;
	//static constexpr std::array<std::uint8_t, COUNT_POS_GOALS_> POS_GOALS_ = { 0, 1, 2, 3, 4, 5, 6, 7, 8,    72, 73, 74, 75, 76, 77, 78, 79, 80 };
	//static constexpr std::array<std::uint8_t, 9> LIMIT_LEFT = { 0, 9, 18, 27, 36, 45, 54, 63, 72 };
	//static constexpr std::array<std::uint8_t, 9> LIMIT_RIGHT = { 8, 17, 26, 35, 44, 53, 62, 71, 80 };*/
	//std::queue<std::uint8_t> toDiscover_;
	//std::vector<std::uint8_t> discovered_;
	//Game* game_ = nullptr;
	//std::uint8_t posPlayer1_;
	//std::uint8_t posPlayer2_;

private:
	//Appeler 2 fois :
	// Player 1 : HasAPath(posPlayer1, false)
	//Player 2 : HasAPath(posPlayer2, true)
	bool HasAPath(std::uint8_t posPlayer, bool player)
	{
		std::array<std::uint8_t, 81> discovered;
		std::queue<std::uint8_t> toDiscover;
		
		auto HasVisited = [&discovered](std::uint8_t posIndex)
			{
				auto it = std::find(discovered.begin(), discovered.end(), posIndex);
				return it != discovered.end();
			};
		auto IsGoalPlayer = [](bool player, std::uint8_t posIndex)
			{
				return (player == false && posIndex / 9 >= 8) || (player == true && posIndex / 9 < 1);
			};

		auto testMove = [&toDiscover](std::uint8_t posIndex, std::uint8_t move)
			{
				if (!game_->IsValid(move)					 || 
					posIndex % 9 == 0 && posIndex - 1 == move ||
					posIndex % 9 == 8 && posIndex + 1 == move ||
					posIndex / 9 >= 8 && posIndex + 9 == move ||
					posIndex / 9 < 1 && posIndex - 9 == move)
				{
					return;
				}
				toDiscover.push(move);
			};

		std::uint8_t currentPos = posPlayer;
		toDiscover.push(currentPos);
		std::uint8_t i = 0;
		bool hasGoalAchievedPlayer = false;

		
		while (!HasVisited(currentPos) && !hasGoalAchievedPlayer)
		{
			std::uint8_t up = currentPos - 9;
			std::uint8_t down = currentPos + 9;
			std::uint8_t left = currentPos - 1;
			std::uint8_t right = currentPos + 1;

			testMove(currentPos, up);
			testMove(currentPos, down);
			testMove(currentPos, left);
			testMove(currentPos, right);
			
			discovered[i] = currentPos;
			i += 1;
			toDiscover.pop();
			currentPos = toDiscover.front();

			hasGoalAchievedPlayer = IsGoalPlayer(player, currentPos);
		}

		return hasGoalAchievedPlayer;
	}

	//Player 1 = false (0), Player 2 = true (1)
	/*bool PlayerHasAPath(bool player)
	{
		std::uint8_t currentPos;

		if (static_cast<std::uint8_t>(player) == 0)
		{
			currentPos = posPlayer1_;
		}
		else
		{
			currentPos = posPlayer2_;
		}
		
		toDiscover_.push(currentPos);

		bool hasGoalAchieved = false;

		while (!HasVisited(currentPos) && !hasGoalAchieved)
		{
			TestAllNeighboorIsValid(currentPos);
			discovered_.push_back(currentPos);
			toDiscover_.pop();
			currentPos = toDiscover_.front();

			hasGoalAchieved = IsGoalPlayer(player, currentPos);
		}

		discovered_.clear();
		toDiscover_ = std::queue<std::uint8_t>();

		return hasGoalAchieved;
	}*/

	/*bool IsPosLimit(std::uint8_t posIndex)
	{
		return posIndex % 9 == 0 || posIndex % 9 == 8;
	}

	bool HasPlayer(std::uint8_t posIndex)
	{
		return posIndex == posPlayer1_ || posIndex == posPlayer2_;
	}*/

//	void AddMoveUp(std::uint8_t posIndex, std::uint8_t move)
//	{
//		if (!game_->IsValid(move) || posIndex + move < 0)
//		{
//			return;
//		}
//		toDiscover_.push(move);
//
//		if (HasPlayer(move))
//		{
//			if (std::uint8_t upSecond = move - 9; !game_->IsValid(upSecond))
//			{
//				AddMoveLeft(posIndex, std::uint8_t{ move - 1 });
//				AddMoveRight(posIndex, std::uint8_t{ move + 1 });
//				return;
//			}
//			else
//			{
//				move = upSecond;
//			}
//			
//		}
//
//		toDiscover_.push(move);
//	}
//	void AddMoveDown(std::uint8_t posIndex, std::uint8_t move)
//	{
//		if (!game_->IsValid(move) || posIndex + move > 80)
//		{
//			return;
//		}
//		toDiscover_.push(move);
//
//		if (HasPlayer(move))
//		{
//			if(std::uint8_t downSecond = move + 9; !game_->IsValid(downSecond))
//			{
//				AddMoveLeft(posIndex, std::uint8_t{ move - 1 });
//				AddMoveRight(posIndex, std::uint8_t{ move + 1 });
//				return;
//			}
//			else
//			{
//				move = downSecond;
//			}
//			
//		}
//
//		toDiscover_.push(move);
//	}
//	void AddMoveLeft(std::uint8_t posIndex, std::uint8_t move)
//	{
//		if (!game_->IsValid(move) || IsPosLimit(posIndex))
//		{
//			return;
//		}
//		toDiscover_.push(move);
//
//		if (HasPlayer(move))
//		{
//			if (std::uint8_t leftSecond = move - 1 ; !game_->IsValid(leftSecond))
//			{
//				AddMoveUp(posIndex, std::uint8_t{ move - 9 });
//				AddMoveDown(posIndex, std::uint8_t{ move + 9 });
//				return;
//			}
//			else
//			{
//				move = leftSecond;
//			}
//		}
//
//		
//	}
//	void AddMoveRight(std::uint8_t posIndex, std::uint8_t move)
//	{
//		if (!game_->IsValid(move) || IsPosLimit(posIndex))
//		{
//			return;
//		}
//		toDiscover_.push(move);
//		if (HasPlayer(move))
//		{
//			if (std::uint8_t rightSecond = move + 1; !game_->IsValid(rightSecond))
//			{
//				AddMoveUp(posIndex, std::uint8_t{ move - 9 });
//				AddMoveDown(posIndex, std::uint8_t{ move + 9 });
//				return;
//			}
//			else
//			{
//				move = rightSecond;
//			}
//			
//		}
//
//		
//	}
//
//	void TestAllNeighboorIsValid(std::uint8_t posIndex)
//	{
//		std::uint8_t up = posIndex - 9;
//		std::uint8_t down = posIndex + 9;
//		std::uint8_t left = posIndex - 1;
//		std::uint8_t right = posIndex + 1;
//
//		AddMoveUp(posIndex, up);
//		AddMoveDown(posIndex, down);
//		AddMoveLeft(posIndex, left);
//		AddMoveRight(posIndex, right);
//	}
//
//	
//
//public:
//	Pathfinding(Game* game)
//		: game_(game)
//		, toDiscover_()
//		, discovered_()
//	{ }
//
//	//bool WallIsValid(std::uint8_t posPlayer1, std::uint8_t posPlayer2)
//	//{
//	//	posPlayer1_ = posPlayer1;
//	//	posPlayer2_ = posPlayer2;
//	//	// false = player 1 and true = player 2
//	//	return PlayerHasAPath(false) && PlayerHasAPath(true);
//	//}
//	
//	inline void SetPosPlayer1(std::uint8_t posPlayer1)
//	{
//		posPlayer1_ = posPlayer1;
//	}
//
//	inline void SetPosPlayer1(std::uint8_t posPlayer2)
//	{
//		posPlayer2_ = posPlayer2;
//	}

};
#endif // !PATHFINDING_H