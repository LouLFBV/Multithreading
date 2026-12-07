#include "Game.h"

Game::Game() : m_player1({4, 0}), m_player2({4,8})
{}

bool Game::IsValid(std::uint8_t positionIndex) const noexcept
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

