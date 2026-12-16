#ifndef MCTSENGINE_H
#define MCTSENGINE_H
#pragma once

#include <cstdint>
#include <vector>
#include <memory>
#include <thread>
#include <atomic>
#include <cmath>
#include <random>
#include <chrono>

#include "AI/MCTS/MCTSNode.h"
#include "Core/Game.h"

class MCTSEngine
{
private:
	static constexpr float UCT_CONST = 1.414f;
	static constexpr std::uint32_t NB_SIMULATIONS = 60000;
	static constexpr std::uint8_t MAX_MOVE = 150;

	Node* root_ = nullptr;
	std::vector<std::unique_ptr<ThreadArena>> arenas_;
	unsigned int numThreads_ = 4;

	Game game_;

public:
	MCTSEngine() = default;

	void Initialize(const Game& game);

	Move MCTSSearch(std::uint32_t searchTime);

	void SetNbCores(std::uint8_t nbCores) noexcept;

private:
	std::atomic<bool> stopSearch_{ false };
	static std::mt19937& GetRng();

	void WorkerLoop(unsigned int threadId, std::chrono::steady_clock::time_point deadline, std::stop_token stoken);

	Node* Selection(Node* root, Game& localGame);

	std::pair<Node*, bool> Selection1(Node* root, Game& localGame);

	Node* Expansion(Node* leaf, Game& localGame, ThreadArena& arena);

	std::uint8_t ExecutePlayout(Game& localGame, std::chrono::steady_clock::time_point deadline);

	void ExecuteBackPropagation(Node* leaf, std::uint8_t winnerId);

	Move BestNextMove() const noexcept;
};

#endif // !MCTSENGINE_H