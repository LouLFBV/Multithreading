#pragma once

#include "SearchConfig.h";

class AIController
{
public :
	void Play();
	void Analyze();

	void SetAIConfig(SearchConfig newSearchConfig);
	void SetId(size_t newId);

private :
	SearchConfig m_aiConfig;
	size_t m_id;
};