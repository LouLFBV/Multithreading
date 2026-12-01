#include "SearchConfig.h"

SearchConfig::SearchConfig(uint8_t newNbCores, uint32_t newBudget) : nbCores(newNbCores), budget(newBudget)
{}

SearchConfig::SearchConfig()
{
	nbCores = 2;
	budget = 1;
}
