#include "AIController.h"

void AIController::Play()
{}

void AIController::Analyze()
{}

void AIController::SetAIConfig(SearchConfig newSearchConfig)
{
	m_aiConfig = newSearchConfig;
}

void AIController::SetId(size_t newId)
{
	m_id = newId;
}
