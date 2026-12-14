#ifndef MCTSNODE_H
#define MCTSNODE_H
#pragma once

#include <cstdint>
#include <vector>
#include <utility>
#include <optional>

#include "Core/Game.h"
#include "Utils/Logger.h"
		

struct Node //min : 53 octets max : 319 octets
{
	uint16_t n_{};    //2 octets
	int16_t w_{};	 // 2 octets
	//float uct_{};	// 4 octets

	std::optional<std::uint16_t> parentIndex_ = std::nullopt; // 8 octets
	std::uint16_t firstChildIndex_{}; //2 octets
	std::uint8_t numChildrens_{}; // 1 octet

	std::vector<Move> possibleMoves_; // min 32 octet max : 298 octets
	Move currentMove_{}; // 2 octets
	std::uint8_t player_{};
	Game game_;
	std::uint16_t currentId_;
	bool isInitialize_ = false;

	//root Node
	Node(const Game game,std::uint16_t currentId, std::vector<Move>&& possibleMoves )
		: game_(game)
		, currentId_(currentId)
		, possibleMoves_(std::move(possibleMoves))
		, isInitialize_(true)
	{
	};

	//Children Node
	Node(Game game, std::uint16_t parent, std::uint16_t currentId, Move currentMove)
		: game_(game)
		, currentId_(currentId)
		, parentIndex_(parent)
		, currentMove_(currentMove)
	{
	};

	inline void Initialize() noexcept
	{
		LOG_INFO("ENTER IN Initialize");
		LOG_INFO("player : " + std::to_string(game_.GetCurrentPlayerId()));

		player_ = game_.GetCurrentPlayerId();
		game_.MakeMove(currentMove_);

		if (currentMove_.GetMoveType() == EMoveType::MovePawn)
		{
			LOG_INFO("Move Player : " + std::to_string(player_));
		}
		else
		{
			LOG_INFO("Place Wall");
		}
		

		game_.GetLegalsMoves(possibleMoves_);
		isInitialize_ = true;
	}
	inline void ClearPossibleMoves() noexcept
	{
		std::vector<Move>().swap(possibleMoves_);
	}

	bool operator==(const Node& other) const noexcept
	{
		return currentId_ == other.currentId_;
	}

};

#endif // !MCTSNODE_H