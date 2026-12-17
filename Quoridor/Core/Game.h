#ifndef GAME_H
#define GAME_H

#pragma once

#include <cstdint>
#include <array>
#include <vector>
#include <random>

#include "Core/Cell.h"
#include "Core/Move.h"
#include "Optimization/ZobristHasher.h"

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

struct PathAnalysis
{
	bool hasPath = false;
	std::uint64_t cutV = 0;
	std::uint64_t cutH = 0;
	std::uint8_t nextStep = 255;
	std::uint8_t distance = 0;
};


namespace GameHelpers
{
	static consteval std::array<std::uint64_t, 64> BuildHOverlap() noexcept
	{
		std::array<std::uint64_t, 64> table{};
		for (std::uint8_t x = 0; x < 8; ++x)
		{
			for (std::uint8_t y = 0; y < 8; ++y)
			{
				const std::uint8_t indexPosition = y * 8 + x;
				std::uint64_t mask = (1ULL << indexPosition);
				if (x > 0)
				{
					mask |= (1ULL << (indexPosition - 1));
				}
				if (x < 7)
				{
					mask |= (1ULL << (indexPosition + 1));
				}
				table[indexPosition] = mask;
			}
		}
		return table;
	};

	static consteval std::array<std::uint64_t, 64> BuildVOverlap() noexcept
	{
		std::array<std::uint64_t, 64> table{};
		for (std::uint8_t x = 0; x < 8; ++x)
		{
			for (std::uint8_t y = 0; y < 8; ++y)
			{
				const std::uint8_t indexPosition = y * 8 + x;
				std::uint64_t mask = (1ULL << indexPosition);
				if (y < 7)
				{
					mask |= (1ULL << (indexPosition + 8));
				}
				if (y > 0)
				{
					mask |= (1ULL << (indexPosition - 8));
				}
				table[indexPosition] = mask;
			}
		}
		return table;
	}
}

class Game
{
public:
	Game() = default;


	[[nodiscard]] const std::array<Cell, 2> GetPlayers() const noexcept { return m_players; }
	void GetCandidateMoves(std::vector<Move>& moves);
	void GetLegalsPawnMoves(std::vector<Move>& moves) const;
	[[nodiscard]] std::uint8_t GetWallsLeft(std::uint8_t playerId) const noexcept { return m_wallsLeft[playerId]; }
	[[nodiscard]] std::uint8_t inline GetCurrentPlayerId() const noexcept { return m_currentPlayerId; }

	[[nodiscard]] bool HasPlayerWon(std::uint8_t playerId) const noexcept { return playerId == 0 ? m_players[0].GetY() == 8 : m_players[1].GetY() == 0; }

	[[nodiscard]] bool inline IsGameOver() const noexcept { return HasPlayerWon(0) || HasPlayerWon(1); }
	[[nodiscard]] bool inline IsValidPawn(std::uint8_t positionIndex) const noexcept { return !HasPawn(positionIndex); }
	[[nodiscard]] bool IsValidWall(Move moveWall) const noexcept;

	[[nodiscard]] bool UseWall(Move wallMove, std::uint8_t playerId) noexcept;
	[[nodiscard]] bool UseWall(Move wallMove) noexcept;
	[[nodiscard]] bool WallCanBePlacable(Move wallMove) const noexcept;
	[[nodiscard]] inline bool PlayerCanUseWall(std::uint8_t playerId) const noexcept { return !(m_wallsLeft[playerId] <= 0); }

	bool TryPlayRandomCuttingWall(std::uint64_t cutH, std::uint64_t cutV, std::mt19937& range) noexcept;
	PathAnalysis AnalyzePlayerPath(std::uint8_t playerIndex) const noexcept;
	bool MakeMove(Move newMove) noexcept;

	std::uint64_t m_hWallsPosition = 0;
	std::uint64_t m_vWallsPosition = 0;
	std::uint64_t m_hash = ZobristSingleton().InitilializeHash(this);

private:
	static constexpr std::array<DirOffset, 4> m_directions = { {
		{ EDirection::Down, 9 },
		{ EDirection::Left, -1 },
		{ EDirection::Right, 1 },
		{ EDirection::Top, -9 }
	} };
	static constexpr std::array<std::uint64_t, 64> m_hOverlap = GameHelpers::BuildHOverlap();
	static constexpr std::array<std::uint64_t, 64> m_vOverlap = GameHelpers::BuildVOverlap();


	void GetLegalsWallsMoves(std::vector<Move>& moves);

	[[nodiscard]] inline bool CanPlaceHWall(std::uint8_t wallPosition) const noexcept {	return !((m_hWallsPosition & m_hOverlap[wallPosition]) || HasVWall(wallPosition)); }
	[[nodiscard]] inline bool CanPlaceVWall(std::uint8_t wallPosition) const noexcept {	return !((m_vWallsPosition & m_vOverlap[wallPosition]) || HasHWall(wallPosition)); }


	[[nodiscard]] inline bool HasHWall(std::uint8_t bitIndex) const noexcept { return (m_hWallsPosition & (1ULL << bitIndex)) != 0; }
	[[nodiscard]] inline bool HasVWall(std::uint8_t bitIndex) const noexcept { return (m_vWallsPosition & (1ULL << bitIndex)) != 0; }
	[[nodiscard]] inline bool HasPawn(std::uint8_t positionIndex) const noexcept { return positionIndex == m_players[0].GetIndexPosition() || positionIndex == m_players[1].GetIndexPosition(); }
	[[nodiscard]] bool HasPath(std::uint8_t playerIndex) const noexcept;

	[[nodiscard]] bool IsBlocked(std::uint8_t position, EDirection direction) const noexcept;

	
	std::uint8_t m_currentPlayerId = 0;

	std::array<Cell, 2> m_players{  Cell( 4, 0 ),Cell( 4, 8 ) }; 
	std::array<std::uint8_t, 2> m_wallsLeft{ 10, 10 }; 
};

#endif