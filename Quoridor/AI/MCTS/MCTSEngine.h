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
#include <mutex>
#include <condition_variable>

#include "AI/MCTS/MCTSNode.h"
#include "Core/Game.h"

class MCTSEngine
{
public:
	MCTSEngine() = default;
	~MCTSEngine();


	void Initialize(const Game& game);

	void SetNbCores(std::uint8_t nbCores) noexcept;

	Move MCTSSearch(std::uint32_t searchTime);

private:

	static constexpr float UCT_CONST = 1.414f;
	static constexpr std::uint32_t NB_SIMULATIONS = 60000;
	static constexpr std::uint8_t MAX_MOVE = 150;
	static std::mt19937& GetRng();

	std::pair<Node*, bool> Selection(Node* root, Game& localGame);
	Node* Expansion(Node* leaf, Game& localGame, ThreadArena& arena);
	std::uint8_t ExecutePlayout(Game& localGame, std::chrono::steady_clock::time_point deadline);
	void ExecuteBackPropagation(Node* leaf, std::uint8_t winnerId);
	Move BestNextMove() const noexcept;

	void StopWorkers() noexcept;
	void WorkerLoop(std::uint32_t threadId);


	Game game_;
	std::uint32_t numThreads_ = 4;

	Node* root_ = nullptr;

	std::vector<std::unique_ptr<ThreadArena>> arenas_;
	std::atomic<bool> stopSearch_{ false };
	std::vector<std::jthread> workers_;
	std::mutex syncMutex_;
	std::condition_variable startCv_;
	std::condition_variable doneCv_;
	std::uint64_t searchEpoch_ = 0;
	std::uint32_t activeWorkers_ = 0;
	bool shuttingDown_ = false;
	std::chrono::steady_clock::time_point currentDeadline_{};
};

#endif // !MCTSENGINE_H