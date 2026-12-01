#include "AIController.h"
#include "Logger.h"

#include <cstdint>
#include <chrono>

void AIController::Move(char typeShot, uint8_t element1, uint8_t element2)
{
	switch (typeShot)
	{
	case 'P':
		LOG_INFO("Deplacement du pion");
		break;
	case 'H':
		LOG_INFO("Placement d'un mur horizontal.");
		break;
	case 'V':
		LOG_INFO("Placement d'un mur vertical.");
		break;
	default:
		LOG_WARNING("Type de coup inconnu !");
		return;
	}
}

void AIController::Analyze()
{
	m_searchStartTime = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
	while (m_aiConfig.budget) // Tant qu'on a du temps, on analyse avant de jouer 
	{

	}
	return;
}

void AIController::AIMove(char typeShot, uint8_t element1, uint8_t element2)
{
	LOG_INFO("L'IA joue !");
	Move(typeShot, element1, element2);
}

void AIController::AIProcess()
{
	Analyze();
	//AIMove(); Créer la struct Move et la mettre en paramètre
}


void AIController::SetAIConfig(SearchConfig newSearchConfig) noexcept
{
	m_aiConfig = newSearchConfig;
}

void AIController::SetId(uint8_t newId) noexcept
{
	m_id = newId;
}
