#include "Application/AIController.h"
#include "Utils/Logger.h"
#include "Utils/Timer.h"
#include "Communication/ProtocolWriter.h"

#include <cstdint>

void AIController::SetAIConfig(std::uint8_t nbCores, std::uint32_t budget) noexcept
{
	m_aiMCTS.SetNbCores(nbCores);
	m_aiBudget = budget;
}

void AIController::SetId(std::uint8_t newId)
{
	m_aiId = newId;
	if (newId == 0)
	{
		AIProcess();
	}
}

void AIController::MoveAction(Move newMove) noexcept
{
	//switch (newMove.GetMoveType())
	//{
	//case EMoveType::MovePawn:
	//	LOG_INFO("Deplacement du pion");
	//	break;
	//case EMoveType::HorizontalWall:
	//	LOG_INFO("Placement d'un mur horizontal.");
	//	break;
	//case EMoveType::VerticalWall:
	//	LOG_INFO("Placement d'un mur vertical.");
	//	break;
	//default:
	//	LOG_WARNING("Type de coup inconnu !");
	//	break;
	//}
	if (!m_firstGame.MakeMove(newMove))
	{
		LOG_WARNING("Coup illégal tenté !");
	}
}

void AIController::OnOpponentMove(Move oppMove) 
{
	MoveAction(oppMove);
	if (!m_firstGame.IsGameOver())
	{
		AIProcess();
	}
}

const Move AIController::Analyze()
{
	const auto turnStart = std::chrono::steady_clock::now();

	// Gère m_aiBudget == 0 (défaut 1s), en secondes (1 -> 1000 ms), ou déjà en ms (>= 100)
	const std::uint32_t budgetVal = (m_aiBudget > 0u) ? m_aiBudget : 1u;
	const std::uint32_t rawBudgetMs = (budgetVal >= 100u) ? budgetVal : (budgetVal * 1000u);
	const std::uint32_t safeBudgetMs = (rawBudgetMs > 150u) ? (rawBudgetMs - 150u) : 50u;

	m_aiMCTS.Initialize(m_firstGame);

	const auto initElapsedMs = static_cast<std::uint32_t>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - turnStart).count());
	const std::uint32_t remainingBudgetMs = (safeBudgetMs > initElapsedMs) ? (safeBudgetMs - initElapsedMs) : 5u;

	return m_aiMCTS.MCTSSearch(remainingBudgetMs);
}

void AIController::AIMove(Move newMove) noexcept
{
	//LOG_INFO("L'IA joue !");
	SEND_MOVE(newMove);
	MoveAction(newMove);
}
