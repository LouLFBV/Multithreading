#pragma once

#include <cstdint>

struct SearchConfig
{
	[[nodiscard]] SearchConfig(uint8_t newNbCores, uint32_t newBudget);
	[[nodiscard]] SearchConfig();

	uint8_t nbCores;
	uint32_t budget;
};