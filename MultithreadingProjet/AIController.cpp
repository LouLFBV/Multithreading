#include "AIController.h"
#include "Logger.h"
#include "Timer.h"
#include "Move.h"

#include <cstdint>
#include <chrono>

void AIController::MoveAction(Move newMove)
{
	switch (newMove.GetMoveType())
	{
	case EMoveType::MovePawn:
		LOG_INFO("Deplacement du pion");
		break;
	case EMoveType::HorizontalWall:
		LOG_INFO("Placement d'un mur horizontal.");
		break;
	case EMoveType::VerticalWall:
		LOG_INFO("Placement d'un mur vertical.");
		break;
	default:
		LOG_WARNING("Type de coup inconnu !");
		return;
	}
}

Move AIController::Analyze()
{
	Move result;
	m_searchStartTime = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
	while (!HAVE_EXPIRED(m_searchStartTime + m_aiConfig.budget)) // Tant qu'on a du temps, on analyse avant de jouer 
	{
		LOG_INFO("L'IA est en train d'analyser !");
	}
	return result;
}

void AIController::AIMove(Move newMove)
{
	LOG_INFO("L'IA joue !");
	MoveAction(newMove);
}

void AIController::AIProcess()
{
	AIMove(Analyze());
}


void AIController::SetAIConfig(SearchConfig newSearchConfig) noexcept
{
	m_aiConfig = newSearchConfig;
}

void AIController::SetId(uint8_t newId) noexcept
{
	m_id = newId;
}
