#pragma once

#include <cstdint>
#include <array>

#include "Core/Pawn.h"
#include "Core/Move.h"

class Game
{
public:
	Game();

	[[nodiscard]] std::array<Move, 6> GetNextPosition(std::uint8_t positionIndex) const noexcept;
	[[nodiscard]] bool IsValidPawn(std::uint8_t positionIndex) const noexcept;
	[[nodiscard]] bool IsValidWall(std::uint8_t positionIndex) const noexcept;
	[[nodiscard]] bool IsValid(Move candidateMove) const noexcept;

private:
	[[nodiscard]] bool HasHWall() const noexcept;
	[[nodiscard]] bool HasVWall() const noexcept;

	std::uint64_t m_hWallsPosition = 0;
	std::uint64_t m_vWallsPosition = 0;

	Pawn m_player1 = { 4, 0 };
	Pawn m_player2 = { 4, 8 };
};