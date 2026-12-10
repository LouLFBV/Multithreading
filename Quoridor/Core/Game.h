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

struct DirOffset
{
	EDirection direction;
	std::int8_t offset;
};


class Game
{
public:
	Game();

	[[nodiscard]] const Cell GetPlayer1() const noexcept;
	[[nodiscard]] const Cell GetPlayer2() const noexcept;
	[[nodiscard]] const std::array<Cell,2> GetPlayers() const noexcept;

	[[nodiscard]] bool HasPlayer1Won() const noexcept;
	[[nodiscard]] bool HasPlayer2Won() const noexcept;

	[[nodiscard]] bool IsGameOver() const noexcept;

	[[nodiscard]] bool IsValid(Move candidateMove) noexcept; // A
	[[nodiscard]] bool IsValidPawn(std::uint8_t positionIndex) const noexcept; // B
	// Verifie si le mur peut être pausé et s'il ne bloque personne
	[[nodiscard]] bool IsValidWall(Move moveWall) noexcept; // C

	[[nodiscard]] std::uint8_t GetCurrentPlayerId() const noexcept;
	void SetCurrentPlayerId(std::uint8_t newCurrentPlayerId) noexcept;

	[[nodiscard]] bool UseWall(Move wallMove, std::uint8_t playerId) noexcept;
	[[nodiscard]] bool UseWall(Move wallMove) noexcept;
	// Verifie si on peut placer le mur sans bloquer le chemin d'un des deux joueurs
	[[nodiscard]] bool WallCanBePlacable(Move wallMove) noexcept;

	[[nodiscard]] bool PlayerCanUseWall(std::uint8_t playerId) const noexcept;

	void ResetGame() noexcept;

	bool MakeMove(Move newMove) noexcept;

private:
	[[nodiscard]] std::vector<Move> GetLegalsMoves(); // 1 avec l'iD du player qui joue

	[[nodiscard]] void GetLegalsWallsMoves(std::vector<Move>& moves) ; // 2
	[[nodiscard]] bool CanPlaceHWall(Cell cellTested) const noexcept; // 3
	[[nodiscard]] bool CanPlaceVWall(Cell cellTested) const noexcept; // 4

	[[nodiscard]] bool HasPath(std::uint8_t playerIndex) const noexcept;

	[[nodiscard]] void GetLegalsPawnMoves(std::vector<Move>& moves) const; // 5

	[[nodiscard]] bool HasHWall(std::uint8_t bitIndex) const noexcept; //6, 10
	[[nodiscard]] bool HasVWall(std::uint8_t bitIndex) const noexcept; //7, 11
	[[nodiscard]] bool HasPawn(std::uint8_t positionIndex) const noexcept; //8

	[[nodiscard]] bool IsBlocked(std::uint8_t position, EDirection direction) const noexcept; //9 

	[[nodiscard]] std::int8_t GetOffset(EDirection direction) const noexcept;

	static constexpr std::array<DirOffset, 4> m_directions = { {
		{EDirection::Down, 9},
		{EDirection::Left, -1},
		{EDirection::Right, 1},
		{EDirection::Top, -9}
	} };

	std::uint64_t m_hWallsPosition = 0;
	std::uint64_t m_vWallsPosition = 0;

	std::array<Cell, 2> m_players { (4, 0), (4, 8) };

	std::array<std::uint8_t, 2> m_wallsLeft{ 10, 10 };
	

	std::uint8_t m_currentPlayerId = 0;
};

#endif