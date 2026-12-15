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

	void SetAIConfig(std::uint8_t nbCores, std::uint32_t budget) noexcept;
	void SetId(std::uint8_t newId);

private:
	std::uint8_t m_aiId;
	std::uint32_t m_aiBudget = 0;
	std::uint32_t m_searchStartTime = 0;

	Game m_firstGame; 
	MCTSEngine m_aiMCTS;

	[[nodiscard]] const Move Analyze();
	void AIMove(Move newMove) noexcept;
	void inline AIProcess() { AIMove(Analyze()); }

};

#endif