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
	float uct_{};	// 4 octets

	std::optional<std::uint16_t> parentIndex_ = std::nullopt; // 8 octets
	std::uint16_t firstChildIndex_; //2 octets
	std::uint8_t numChildrens_; // 1 octet

	std::vector<Move> possibleMoves_; // min 32 octet max : 298 octets
	Move currentMove_{}; // 2 octets
	bool isplayer1Turn_ = false;

	//root Node
	Node(bool isplayer1Turn, std::vector<Move>&& possibleMoves )
		: isplayer1Turn_(isplayer1Turn)
		, possibleMoves_(std::move(possibleMoves))
	{
	};

	//Children Node
	Node(std::uint16_t parent,bool isPlayer1Turn, Move currentMove, std::vector<Move>&& possibleMoves)
		: parentIndex_(parent)
		, isplayer1Turn_(!isPlayer1Turn)
		, currentMove_(currentMove)
		, possibleMoves_(std::move(possibleMoves))

	{
	};

	inline void ClearPossibleMoves() noexcept
	{
		std::vector<Move>().swap(possibleMoves_);
	}

};
