#include "Game.h"

#include <queue>
#include <algorithm>

Game::Game() : m_player1({ 4, 0 }), m_player2({ 4,8 })
{}


const Cell Game::GetPlayer1() const noexcept
{
	return m_player1;
}

const Cell Game::GetPlayer2() const noexcept
{
	return m_player2;
}

const std::array<Cell, 2> Game::GetPlayers() const noexcept
{
	return m_players;
}

bool Game::IsValidPawn(std::uint8_t positionIndex) const noexcept
{
	return false;
}

bool Game::IsValidWall(std::uint8_t positionIndex) const noexcept
{
	return false;
}

std::vector<Move> Game::GetLegalsMoves() const noexcept
{
	std::vector<Move> legalsMoves;

	GetLegalsPawnMoves(legalsMoves);
	GetLegalsWallsMoves(legalsMoves);

	return legalsMoves;
}

void Game::GetLegalsWallsMoves(std::vector<Move>& moves) const noexcept
{
	for (std::size_t i = 0; i < 8; ++i)
	{
		for (std::size_t j = 0; j < 8; ++j)
		{
			if (CanPlaceHWall(Cell( static_cast<std::uint8_t>(i), static_cast<std::uint8_t>(j) )))
			{
				moves.emplace_back(EMoveType::HorizontalWall, static_cast<std::uint8_t>(i), static_cast<std::uint8_t>(j));
			}
			if (CanPlaceVWall(Cell(static_cast<std::uint8_t>(i), static_cast<std::uint8_t>(j) )))
			{
				moves.emplace_back(EMoveType::VerticalWall, static_cast<std::uint8_t>(i), static_cast<std::uint8_t>(j));
			}
		}
	}
}

bool Game::CanPlaceHWall(Cell cellTested) const noexcept
{
	if (cellTested.GetX() >= 8 || cellTested.GetY() >= 8)
	{
		return false;
	}
	//OU
	if (cellTested.GetIndexPosition() > 80)
	{
		return false;
	}

	std::uint8_t bitIndex = cellTested.GetY() * 8 + cellTested.GetX();

	if ((m_hWallsPosition & (1ULL << bitIndex)) != 0)
	{
		if (cellTested.GetX() < 7 && (m_hWallsPosition && (1ULL << bitIndex + 1)) != 0)
		{
			return false;
		}
		if (cellTested.GetX() > 0 && (m_hWallsPosition && (1ULL << bitIndex - 1)) != 0)
		{
			return false;
		}
		if ((m_vWallsPosition && (1ULL << bitIndex)) != 0)
		{
			// TO DO
			return false;
		}
	}

	return true;
}


bool Game::CanPlaceVWall(Cell cellTested) const noexcept
{
	if (cellTested.GetX() < 0 || cellTested.GetX() > 8 || cellTested.GetY() < 0 || cellTested.GetY() > 8)
	{
		return false;
	}
	// Verifie si la cellule testée n'est pas sur un autre wall, il faut qu'on cherche le bit correspondant à la case étuditée
	for (std::size_t i = 0; i < 64; ++i)
	{

	}
	return false;
}


bool Game::IsValid(Move candidateMove) const noexcept
{
	return false;
}

bool Game::HasHWall() const noexcept
{
	return false;
}

bool Game::HasVWall() const noexcept
{
	return false;
}

bool Game::HasPawn() const noexcept
{
	return false;
}

bool Game::IsBlocked(std::uint8_t position, EDirection direction) const noexcept
{
	return false;
}



bool Game::HasPath(std::uint8_t playerIndex)
{
	std::array<std::uint8_t, 81> discovered;
	std::queue<std::uint8_t> toDiscover;
	std::uint8_t currentPos;
	if (playerIndex == 0)
	{
		currentPos = m_player1.GetIndexPosition();
	}
	else
	{
		currentPos = m_player2.GetIndexPosition();
	}

	auto HasVisited = [&discovered](std::uint8_t posIndex)
		{
			auto it = std::find(discovered.begin(), discovered.end(), posIndex);
			return it != discovered.end();
		};
	
	auto EDirectionToUint8_t = [this, currentPos](EDirection move)
		{
			std::uint8_t result;
			switch (move)
			{
			case EDirection::Left:
				result = currentPos - 1;
				break;
			case EDirection::Right:
				result = currentPos + 1;
				break;
			case EDirection::Top:
				result = currentPos - 9;
				break;
			case EDirection::Down:
				result = currentPos + 9;
				break;
			default:
				break;
			}
			return result;
		};

	auto IsGoalPlayer = [](std::uint8_t playerIndex, std::uint8_t posIndex)
		{
			return (playerIndex == 0 && posIndex / 9 >= 8) || (playerIndex == 1 && posIndex / 9 < 1);
		};

	auto TestMove = [this, &toDiscover, &EDirectionToUint8_t](std::uint8_t posIndex, EDirection move)
		{
			if (IsBlocked(posIndex, move) ||
				posIndex % 9 == 0 && move == EDirection::Left ||
				posIndex % 9 == 8 && move == EDirection::Right ||
				posIndex / 9 >= 8 && move == EDirection::Down ||
				posIndex / 9 < 1 && move == EDirection::Top)
			{
				return;
			}
			
			toDiscover.push(EDirectionToUint8_t(move));
		};
	
	toDiscover.push(currentPos);
	std::uint8_t i = 0;
	bool hasGoalAchievedPlayer = false;


	while (!HasVisited(currentPos) && !hasGoalAchievedPlayer)
	{
		TestMove(currentPos, EDirection::Top);
		TestMove(currentPos, EDirection::Down);
		TestMove(currentPos, EDirection::Left);
		TestMove(currentPos, EDirection::Right);

		discovered[i] = currentPos;
		i += 1;
		toDiscover.pop();
		currentPos = toDiscover.front();

		hasGoalAchievedPlayer = IsGoalPlayer(playerIndex, currentPos);
	}

	return hasGoalAchievedPlayer;
}

void Game::GetLegalsPawnMoves(std::vector<Move>& moves) const noexcept
{}
