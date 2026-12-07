#ifndef AICONTROLLER_H
#define AICONTROLLER_H

#pragma once

#include "Application/SearchConfig.h"
#include "Core/Move.h"

#include <cstdint>

class AIController
{
public:
	AIController() = default;
	void MoveAction(Move newMove) noexcept;
	void AIProcess() noexcept;

	void SetAIConfig(SearchConfig newConfig) noexcept;
	void SetId(std::uint8_t newId) noexcept;

private:
	SearchConfig m_aiConfig;
	uint8_t m_aiId;

	uint32_t m_searchStartTime = 0;

	[[nodiscard]] const Move Analyze();
	void AIMove(Move newMove) noexcept;

};

#endif