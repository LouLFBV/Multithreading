#pragma once

#include "SearchConfig.h"
#include "Move.h"

#include <cstdint>

class AIController
{
public :
	void MoveAction(Move newMove);

	void SetAIConfig(SearchConfig newSearchConfig) noexcept;
	void SetId(uint8_t newId) noexcept;

private :
	SearchConfig m_aiConfig;
	uint8_t m_id;
	uint32_t m_searchStartTime = 0;

	[[nodiscard]] Move Analyze();
	void AIMove(Move newMove);
	void AIProcess();
};