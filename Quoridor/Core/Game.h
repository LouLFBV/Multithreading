#pragma once

#include <cstdint>

#include "Pawn.h"

class Game
{
public :
	Game();

	[[nodiscard]] bool IsValid(std::uint8_t positionIndex) const noexcept;

private :
	[[nodiscard]] bool HasHWall() const noexcept;
	[[nodiscard]] bool HasVWall() const noexcept;

	std::uint64_t m_hWallsPosition = 0;
	std::uint64_t m_vWallsPosition = 0;

	Pawn m_player1 = { 4, 0 };
	Pawn m_player2 = { 4, 8 };
};