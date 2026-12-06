#include "Game.h"

Game::Game() : m_player1({ 4, 0 }), m_player2({ 4,8 })
{}

std::array<Move, 6> Game::GetNextPosition(std::uint8_t positionIndex) const noexcept
{
	std::array<Move, 6> nextMoves{}; 

	// nextMoves[0] = Move(EMoveType::MovePawn, x, y);

	return nextMoves;
}

bool Game::IsValidPawn(std::uint8_t positionIndex) const noexcept
{
	return false;
}

bool Game::IsValidWall(std::uint8_t positionIndex) const noexcept
{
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
