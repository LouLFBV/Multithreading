#pragma once
#include <cstdint>
#include <vector>
#include <utility>
#include <optional>
#include "Core/Game.h"
		

struct Node
{
	uint16_t n_{};
	int16_t w_{};
	float uct_{};

	std::optional<std::uint32_t> parentIndex_ = std::nullopt;
	std::uint32_t firstChildIndex_;
	std::uint32_t numChildrens_;

	std::vector<Move> possibleMoves_;
	Move currentMove_{};


	//root Node
	Node(std::vector<Move>&& possibleMoves)
		: possibleMoves_(std::move(possibleMoves))
	{
	};

	//Children Node
	Node(std::uint32_t parent, Move currentMove, std::vector<Move>&& possibleMoves)
		: parentIndex_(parent)
		, currentMove_(currentMove)
		, possibleMoves_(std::move(possibleMoves))

	{
	};
};
