#include "Game.h"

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
			if (CanPlaceHWall({ i, j }))
			{
				moves.emplace_back(EMoveType::HorizontalWall, i, j);
			}
			if (CanPlaceVWall({ i, j }))
			{
				moves.emplace_back(EMoveType::VerticalWall, i, j);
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
	return false;
}

void Game::GetLegalsPawnMoves(std::vector<Move>& moves) const noexcept
{}
