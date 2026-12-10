#include "Application/AIController.h"
#include "Utils/Logger.h"
#include "Utils/Timer.h"
#include "Communication/ProtocolWriter.h"

#include <cstdint>
#include <chrono>

void AIController::SetAIConfig(SearchConfig newConfig) noexcept
{
	m_aiConfig = newConfig;
}

void AIController::SetId(std::uint8_t newId) noexcept
{
	if (newId == 0)
	{
		MoveAction(Analyze());
	}
	m_aiId = newId;
}

void AIController::MoveAction(Move newMove) noexcept
{
	// Ajouter la réference à Game pour que Game soit au courant des changements 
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

const Move AIController::Analyze()
{
	Move result;
	m_searchStartTime = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
	while (!HAVE_EXPIRED(m_searchStartTime + m_aiConfig.budget)) // Tant qu'on a du temps, on analyse avant de jouer 
	{
		LOG_INFO("L'IA est en train d'analyser !");
		break;
	}
	return result;
}

void AIController::AIMove(Move newMove) noexcept
{
	LOG_INFO("L'IA joue !");
	SEND_MOVE(newMove);
	MoveAction(newMove);
}

void AIController::AIProcess() noexcept
{
	AIMove(Analyze());
}