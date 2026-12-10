#ifndef MCTSNODE_H
#define MCTSNODE_H
#pragma once

#include <cstdint>
#include <vector>
#include <utility>
#include <optional>
#include "Core/Game.h"
		

struct Node //min : 53 octets max : 319 octets
{
	uint16_t n_{};    //2 octets
	int16_t w_{};	 // 2 octets
	//float uct_{};	// 4 octets

	std::optional<std::uint16_t> parentIndex_ = std::nullopt; // 8 octets
	std::uint16_t firstChildIndex_; //2 octets
	std::uint8_t numChildrens_; // 1 octet

	std::vector<Move> possibleMoves_; // min 32 octet max : 298 octets
	Move currentMove_{}; // 2 octets
	std::uint8_t player_{};
	Game game_;

	//root Node
	Node(const Game& game, std::vector<Move>&& possibleMoves )
		: game_(game), possibleMoves_(std::move(possibleMoves))
	{
	};

	//Children Node
	Node(Game game, std::uint16_t parent /*std::uint8_t player, Move currentMove, std::vector<Move>&& possibleMoves*/)
		: game_(game)
		, parentIndex_(parent)
		/*, parentIndex_(parent)
		, player_(player)
		, currentMove_(currentMove)
		, possibleMoves_(std::move(possibleMoves))*/

	{
	};

	inline void ClearPossibleMoves() noexcept
	{
		std::vector<Move>().swap(possibleMoves_);
	}

};

#endif // !MCTSNODE_H