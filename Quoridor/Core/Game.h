#ifndef GAME_H
#define GAME_H

#pragma once

#include <cstdint>
#include <array>
#include <vector>

#include "Core/Cell.h"
#include "Core/Move.h"

enum class EDirection : std::uint8_t
{
	Left,
	Right,
	Top,
	Down,
};

class Game
{
public:
	Game();

	[[nodiscard]] const Cell GetPlayer1() const noexcept;
	[[nodiscard]] const Cell GetPlayer2() const noexcept;
	[[nodiscard]] const std::array<Cell,2> GetPlayers() const noexcept;

	[[nodiscard]] bool IsValid(Move candidateMove) const noexcept; // A
	[[nodiscard]] bool IsValidPawn(std::uint8_t positionIndex) const noexcept; // B
	[[nodiscard]] bool IsValidWall(std::uint8_t positionIndex) const noexcept; // C

	[[nodiscard]] std::vector<Move> GetLegalsMoves() const noexcept; // 1 avec l'iD du player qui joue
	[[nodiscard]] std::vector<Move> GetLegalsMoves(const std::stack<Move>& moveHistory, bool isPlayer1Turn) const noexcept;

private:
	

	[[nodiscard]] void GetLegalsWallsMoves(std::vector<Move>& moves) const noexcept; // 2
	[[nodiscard]] bool CanPlaceHWall(Cell cellTested) const noexcept; // 3
	[[nodiscard]] bool CanPlaceVWall(Cell cellTested) const noexcept; // 4

	[[nodiscard]] bool HasPath(std::uint8_t playerIndex);

	[[nodiscard]] void GetLegalsPawnMoves(std::vector<Move>& moves) const noexcept; // 5

	[[nodiscard]] bool HasHWall() const noexcept; //6, 10
	[[nodiscard]] bool HasVWall() const noexcept; //7, 11
	[[nodiscard]] bool HasPawn() const noexcept; //8

	[[nodiscard]] bool IsBlocked(std::uint8_t position, EDirection direction) const noexcept; //9 


	std::uint64_t m_hWallsPosition = 0;
	std::uint64_t m_vWallsPosition = 0;

	Cell m_player1 = { 4, 0 };
	Cell m_player2 = { 4, 8 };
	std::array<Cell, 2> m_players { m_player1, m_player2 };
	

	std::uint8_t m_currentPlayerId = 0;
};

#endif