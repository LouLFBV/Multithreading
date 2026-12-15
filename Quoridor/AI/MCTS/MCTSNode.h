//temmp

#ifndef MCTSNODE_H
#define MCTSNODE_H
#pragma once

#include <cstdint>
#include <vector>
#include <atomic>
#include <iostream>
#include <cstdlib>
#include "Core/Game.h"

enum class ProvenState : uint8_t {
	Unknown = 0,
	Win = 1,
	Loss = 2
};

struct State {
	enum MyEnum : uint8_t {
		Free = 0,
		inWork = 1,
		Full = 2
	};
};

struct alignas(64) Node
{
	static constexpr int64_t SCORE_SCALE = 100000;
	std::atomic<ProvenState> provenState_{ ProvenState::Unknown };

	std::atomic<uint8_t> enu{ State::Free };
	std::atomic<uint32_t> n_{ 0 };
	std::atomic<int64_t> w_{ 0 };
	std::atomic<uint32_t> virtualLoss_{ 0 };

	Node* parent = nullptr;
	std::atomic<Node*> firstChild{ nullptr };
	std::uint8_t numChildrens_{ 0 };

	std::vector<Move> possibleMoves_;
	Move currentMove_{};
	std::uint8_t player_{ 0 };

	Node() = default;

	Node(Move move, Node* parentNode, std::uint8_t playerId, std::vector<Move>&& possibleMoves = {})
		: parent(parentNode)
		, possibleMoves_(std::move(possibleMoves))
		, currentMove_(move)
		, player_(playerId)
	{
	}

	~Node() = default;

	inline void ClearPossibleMoves() noexcept
	{
		std::vector<Move>().swap(possibleMoves_);
	}
};

class ThreadArena {
private:
	Node* buffer = nullptr;
	size_t capacity = 0;
	size_t offset = 0;

public:
	ThreadArena(const ThreadArena&) = delete;
	ThreadArena& operator=(const ThreadArena&) = delete;

	ThreadArena(size_t maxNodes) : capacity(maxNodes) {
#ifdef _WIN32
		buffer = static_cast<Node*>(_aligned_malloc(maxNodes * sizeof(Node), 64));
#else
		buffer = static_cast<Node*>(std::aligned_alloc(64, maxNodes * sizeof(Node)));
#endif
		if (!buffer) {
			std::cerr << "Erreur d'allocation memoire pour ThreadArena\n";
			std::exit(1);
		}
	}

	~ThreadArena() {
		reset();
#ifdef _WIN32
		_aligned_free(buffer);
#else
		std::free(buffer);
#endif
	}

	Node* allocate(size_t count) {
		if (offset + count > capacity)
			return nullptr;
		Node* ptr = &buffer[offset];
		offset += count;
		for (size_t i = 0; i < count; ++i) {
			new (&ptr[i]) Node();
		}
		return ptr;
	}

	void reset() {
		for (size_t nb = 0; nb < offset; ++nb) {
			buffer[nb].~Node();
		}
		offset = 0;
	}
};

#endif // !MCTSNODE_H
