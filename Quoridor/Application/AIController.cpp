#include "Application/AIController.h"
#include "Utils/Logger.h"
#include "Utils/Timer.h"
#include "Communication/ProtocolWriter.h"

#include <cstdint>

void AIController::SetId(std::uint8_t newId)
{
	m_aiId = newId;
	if (newId == 0)
	{
		AIProcess();
	}
}

//void AIController::Reset() noexcept
//{
//	//m_firstGame.ResetGame();
//	//m_aiMCTS.Reset();
//}

void AIController::MoveAction(Move newMove) noexcept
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
		break;
	}
	if (!m_firstGame.MakeMove(newMove))
	{
		LOG_WARNING("Coup illégal tenté !");
	}
}

void AIController::OnOpponentMove(Move oppMove) 
{
	MoveAction(oppMove);
	LOG_INFO("Enter in Opponent Move, next line is if !m_firstGame.IsGameOver()");
	AIProcess();
	if (!m_firstGame.IsGameOver())
	{
		LOG_INFO("if !m_firstGame.IsGameOver()");
		AIProcess();
	}
}

const Move AIController::Analyze()  
{
	RESET_TIME;

	const std::uint32_t rawBudgetMs = static_cast<std::uint32_t>(m_aiConfig.budget * 1000);
	const std::uint32_t safeBudgetMs = (rawBudgetMs > 300) ? rawBudgetMs - 300 : rawBudgetMs;
	LOG_INFO("L'IA est en train d'analyser !");
	m_aiMCTS.Initialize(m_firstGame);
	return  m_aiMCTS.MCTSSearch(safeBudgetMs);
}

void AIController::AIMove(Move newMove) noexcept
{
	LOG_INFO("L'IA joue !");
	SEND_MOVE(newMove);
	MoveAction(newMove);
}
