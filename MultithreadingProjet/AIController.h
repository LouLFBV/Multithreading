#pragma once

#include "SearchConfig.h";

#include <cstdint>

class AIController
{
public :
	void Move(char typeShot, uint8_t element1, uint8_t element2);

	void SetAIConfig(SearchConfig newSearchConfig) noexcept;
	void SetId(uint8_t newId) noexcept;

private :
	SearchConfig m_aiConfig;
	uint8_t m_id;
	uint32_t m_searchStartTime = 0;

	void Analyze();
	void AIMove(char typeShot, uint8_t element1, uint8_t element2);
	void AIProcess();
};