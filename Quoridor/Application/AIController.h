#ifndef AICONTROLLER_H
#define AICONTROLLER_H

#pragma once

#include "Application/SearchConfig.h"
#include "Core/Move.h"
#include "Core/Game.h"
#include "AI/MCTS/MCTSEngine.h"

#include <cstdint>


class AIController
{
public:
	AIController() = default;
	void MoveAction(Move newMove) noexcept;
	void OnOpponentMove(Move oppMove);

	void SetAIConfig(SearchConfig newConfig) noexcept { m_aiConfig = newConfig; }
	void SetId(std::uint8_t newId);

	void Reset() noexcept;

private:
	SearchConfig m_aiConfig;
	uint8_t m_aiId;

	uint32_t m_searchStartTime = 0;

	Game m_firstGame; 
	MCTSEngine m_aiMCTS;

	[[nodiscard]] const Move Analyze();
	void AIMove(Move newMove) noexcept;
	void AIProcess() { AIMove(Analyze()); }

};

#endif