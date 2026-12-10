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

	[[nodiscard]] const inline Cell GetPlayer1() const noexcept	{ return m_players[0];}
	[[nodiscard]] const inline Cell GetPlayer2() const noexcept { return m_players[1]; }
	[[nodiscard]] const inline std::array<Cell,2> GetPlayers() const noexcept { return m_players; }

	[[nodiscard]] bool inline HasPlayer1Won() const noexcept { return m_players[0].GetY() == 8; }
	[[nodiscard]] bool inline HasPlayer2Won() const noexcept { return m_players[1].GetY() == 0; }

	[[nodiscard]] bool inline IsGameOver() const noexcept { return HasPlayer1Won() || HasPlayer2Won(); }

	[[nodiscard]] bool IsValid(Move candidateMove) noexcept;
	[[nodiscard]] bool inline IsValidPawn(std::uint8_t positionIndex) const noexcept { return !HasPawn(positionIndex);	}
	// Verifie si le mur peut être pausé et s'il ne bloque personne
	[[nodiscard]] bool IsValidWall(Move moveWall) noexcept;

	[[nodiscard]] std::uint8_t inline GetCurrentPlayerId() const noexcept { return m_currentPlayerId; }
	void inline SetCurrentPlayerId(std::uint8_t newCurrentPlayerId) noexcept { m_currentPlayerId = newCurrentPlayerId; }

	[[nodiscard]] bool UseWall(Move wallMove, std::uint8_t playerId) noexcept;
	[[nodiscard]] bool UseWall(Move wallMove) noexcept;
	// Verifie si on peut placer le mur sans bloquer le chemin d'un des deux joueurs
	[[nodiscard]] bool WallCanBePlacable(Move wallMove) noexcept;

	[[nodiscard]] bool PlayerCanUseWall(std::uint8_t playerId) const noexcept;

	void ResetGame() noexcept;

	bool MakeMove(Move newMove) noexcept;

	[[nodiscard]] std::vector<Move> GetLegalsMoves(); 
	[[nodiscard]] void GetLegalsMoves(std::vector<Move>& moves); 

private:

	[[nodiscard]] void GetLegalsWallsMoves(std::vector<Move>& moves);
	[[nodiscard]] bool CanPlaceHWall(Cell cellTested) const noexcept;
	[[nodiscard]] bool CanPlaceVWall(Cell cellTested) const noexcept; 

	[[nodiscard]] bool HasPath(std::uint8_t playerIndex) const noexcept;

	[[nodiscard]] void GetLegalsPawnMoves(std::vector<Move>& moves) const;

	[[nodiscard]] bool HasHWall(std::uint8_t bitIndex) const noexcept;
	[[nodiscard]] bool HasVWall(std::uint8_t bitIndex) const noexcept;
	[[nodiscard]] bool HasPawn(std::uint8_t positionIndex) const noexcept;

	[[nodiscard]] bool IsBlocked(std::uint8_t position, EDirection direction) const noexcept;

	static constexpr std::array<DirOffset, 4> m_directions = { {
		{EDirection::Down, 9},
		{EDirection::Left, -1},
		{EDirection::Right, 1},
		{EDirection::Top, -9}
	} };

	std::uint64_t m_hWallsPosition = 0;
	std::uint64_t m_vWallsPosition = 0;

	std::array<Cell, 2> m_players { (4, 0), (4, 8) }; // peut être un uint8_t _pawn[2]

	std::array<std::uint8_t, 2> m_wallsLeft{ 10, 10 }; // peut être un uint8_t _pawn[2]
	

	std::uint8_t m_currentPlayerId = 0;
};
         
#endif