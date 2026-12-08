#include "Game.h"
#include "Utils/Timer.h"
#include "Utils/Logger.h"
#include <queue>

Game::Game() : m_players(( 4, 0 ),( 4,8 )), m_currentPlayerId(0), m_hWallsPosition(0), m_vWallsPosition(0), m_wallsLeft(10, 10)
{}


const Cell Game::GetPlayer1() const noexcept
{
	return m_players[0];
}

const Cell Game::GetPlayer2() const noexcept
{
	return m_players[1];
}

const std::array<Cell, 2> Game::GetPlayers() const noexcept
{
	return m_players;
}

bool Game::HasPlayer1Won() const noexcept
{
	return m_players[0].GetY() == 8;
}

bool Game::HasPlayer2Won() const noexcept
{
	return m_players[1].GetY() == 0;
}

bool Game::IsGameOver() const noexcept
{
	return HasPlayer1Won() || HasPlayer2Won();
}

bool Game::IsValidPawn(std::uint8_t positionIndex) const noexcept
{
	return !HasPawn(positionIndex);
}

bool Game::IsValidWall(Move moveWall) noexcept
{
	if (CanPlaceVWall(moveWall.GetPosition()))
	{
		UseWall(moveWall);
	}
}

std::uint8_t Game::GetCurrentPlayerId() const noexcept
{
	return m_currentPlayerId;
}

void Game::SetCurrentPlayerId(std::uint8_t newCurrentPlayerId) noexcept
{
	m_currentPlayerId = newCurrentPlayerId;
}

void Game::UseWall(Move wallMove) noexcept
{
	if (IsValidWall(wallMove) && WallCanBePlacable(wallMove))
	{
		std::uint64_t mask = 1ULL << wallMove.GetPosition();
		if (wallMove.GetMoveType() == EMoveType::VerticalWall)
		{
			m_vWallsPosition |= mask;
		}
		else
		{
			m_hWallsPosition |= mask;
		}
	}
}
bool Game::WallCanBePlacable(Move wallMove) noexcept
{
	bool result = false;
	std::uint64_t mask = 1ULL << wallMove.GetPosition();

	if (wallMove.GetMoveType() == EMoveType::VerticalWall)
	{
		m_vWallsPosition |= mask;
		result = HasPath(0) && HasPath(1);
		m_vWallsPosition &= ~mask;
	}
	else if (wallMove.GetMoveType() == EMoveType::HorizontalWall)
	{
		m_hWallsPosition |= mask;
		result = HasPath(0) && HasPath(1);
		m_hWallsPosition &= ~mask;
	}
	else
	{
		LOG_ERROR("Le deplacement mis en paramètre n'est pas un mur !");
	}
	return result;
}
void Game::UseWall(Move wallMove, std::uint8_t playerId) noexcept
{
	if (PlayerCanUseWall(playerId))
	{
		UseWall(wallMove);
		--m_wallsLeft[playerId];
	}
}

bool Game::PlayerCanUseWall(std::uint8_t playerId) const noexcept
{
	if (m_wallsLeft[playerId] <= 0)
	{
		LOG_WARNING("Impossible de placer un mur, tous les murs ont été placés !");
		return false;
	}
	return true;
}


void Game::ResetGame() noexcept
{
	m_players = { (4, 0), (4, 8) };

	m_currentPlayerId = 0;

	m_hWallsPosition = 0;
	m_vWallsPosition = 0; 

	m_wallsLeft = { 10, 10 };

	RESET_TIME;
}

std::vector<Move> Game::GetLegalsMoves() const
{
	std::vector<Move> legalsMoves;

	GetLegalsPawnMoves(legalsMoves);
	GetLegalsWallsMoves(legalsMoves);

	return legalsMoves;
}

void Game::GetLegalsWallsMoves(std::vector<Move>& moves) const noexcept
{
	for (std::uint8_t i = 0; i < 8; ++i)
	{
		for (std::uint8_t j = 0; j < 8; ++j)
		{
			if (CanPlaceHWall({ i, j }))
			{
				moves.emplace_back(EMoveType::HorizontalWall, i, j);
			}
			if (CanPlaceVWall({ i, j }))
			{
				moves.emplace_back(EMoveType::VerticalWall, i, j);
			}
		}
	}
}

bool Game::CanPlaceHWall(Cell cellTested) const noexcept
{
	const std::uint8_t x = cellTested.GetX();
	const std::uint8_t y = cellTested.GetY();

	if (x >= 8 || y >= 8)
	{
		return false;
	}

	std::uint8_t bitIndex = y * 8 + x;

	if ((m_hWallsPosition & (1ULL << bitIndex)) != 0)
	{
		return false;
	}
	if ((m_vWallsPosition & (1ULL << bitIndex)) != 0)
	{
		return false;
	}

	if (x < 7 && (m_hWallsPosition & (1ULL << (bitIndex + 1))) != 0)
	{
		return false;
	}
	if (x > 0 && (m_hWallsPosition & (1ULL << (bitIndex - 1))) != 0)
	{
		return false;
	}
	return true;
}


bool Game::CanPlaceVWall(Cell cellTested) const noexcept
{
	const std::uint8_t x = cellTested.GetX();
	const std::uint8_t y = cellTested.GetY();

	if (x >= 8 || y >= 8)
	{
		return false;
	}

	std::uint8_t bitIndex = cellTested.GetY() * 8 + cellTested.GetX();

	if ((m_vWallsPosition & (1ULL << bitIndex)) != 0)
	{
		return false;
	}
	if ((m_hWallsPosition & (1ULL << bitIndex)) != 0)
	{
		return false;
	}

	if (y > 0 && (m_vWallsPosition & (1ULL << bitIndex - 8)) != 0)
	{
		return false;
	}
	if (y < 7 && (m_vWallsPosition & (1ULL << bitIndex + 8)) != 0)
	{
		return false;
	}

	return true;
}


bool Game::IsValid(Move candidateMove) noexcept
{
	const std::uint8_t indexPositionCandidateMove = candidateMove.GetPosition();
	if (candidateMove.GetMoveType() == EMoveType::MovePawn)
	{
		return IsValidPawn(indexPositionCandidateMove);
	}
	else
	{
		return IsValidWall(candidateMove);
	}
}

bool Game::HasHWall(std::uint8_t bitIndex) const noexcept
{
	if (bitIndex >= 64)
	{
		return false;
	}
	if ((m_hWallsPosition & (1ULL << bitIndex)) != 0)
	{
		return true;
	}
	return false;
}

bool Game::HasVWall(std::uint8_t bitIndex) const noexcept
{
	if (bitIndex >= 64)
	{
		return false;
	}
	if ((m_vWallsPosition & (1ULL << bitIndex)) != 0)
	{
		return true;
	}
	return false;
}

bool Game::HasPawn(std::uint8_t positionIndex) const noexcept
{
	if (positionIndex == m_players[0].GetIndexPosition() || positionIndex == m_players[1].GetIndexPosition())
	{
		return true;
	}
	return false;
}

bool Game::IsBlocked(std::uint8_t position, EDirection direction) const noexcept
{
	Cell cellPosition = { position };
	const std::uint8_t x = cellPosition.GetX();
	const std::uint8_t y = cellPosition.GetY();

	switch (direction)
	{
	case EDirection::Left:
		if (x == 0)
		{
			return true;
		}
		if (y > 0 && HasVWall((y - 1) * 8 + (x - 1)))
		{
			return true;
		}
		if (y < 8 && HasVWall(y * 8 + (x - 1)))
		{
			return true;
		}
		break;
	case EDirection::Right:
		if (x == 8)
		{
			return true;
		}
		if (y < 8 && HasVWall(y * 8 + (x + 1)))
		{
			return true;
		}
		if (y > 0 && HasVWall((y -1) * 8 +(x + 1)))
		{
			return true;
		}
		break;
	case EDirection::Top:
		if (y == 0)
		{
			return true;
		}
		if (x > 0 && HasHWall((y - 1) * 8 + (x - 1)))
		{
			return true;
		}
		if (x < 8 && HasHWall((y - 1) * 8 + x))
		{
			return true;
		}
		break;
	case EDirection::Down:
		if (y == 8)
		{
			return true;
		}
		if (x > 0 && HasHWall(y * 8 + (x - 1)))
		{

		}
		if (x < 8 && HasHWall(y * 8 + x))
		{
			return true;
		}
		break;
	}
	return false;
}

std::int8_t Game::GetOffset(EDirection direction) const noexcept
{
	switch (direction)
	{
	case EDirection::Left:
		return -1;
	case EDirection::Right:
		return 1;
	case EDirection::Top:
		return -9;
	case EDirection::Down:
		return 9;
	}
	return 0;
}



bool Game::HasPath(std::uint8_t playerIndex)
{
	std::array<std::uint8_t, 81> discovered;
	std::queue<std::uint8_t> toDiscover;
	std::uint8_t currentPos;
	if (playerIndex == 0)
	{
		currentPos = m_players[0].GetIndexPosition();
	}
	else
	{
		currentPos = m_players[1].GetIndexPosition();
	}

	auto HasVisited = [&discovered](std::uint8_t posIndex)
		{
			auto it = std::find(discovered.begin(), discovered.end(), posIndex);
			return it != discovered.end();
		};

	auto EDirectionToUint8_t = [this, currentPos](EDirection move)
		{
			std::uint8_t result = 0;
			switch (move)
			{
			case EDirection::Left:
				result = currentPos - 1;
				break;
			case EDirection::Right:
				result = currentPos + 1;
				break;
			case EDirection::Top:
				result = currentPos - 9;
				break;
			case EDirection::Down:
				result = currentPos + 9;
				break;
			default:
				break;
			}
			return result;
		};

	auto IsGoalPlayer = [](std::uint8_t playerIndex, std::uint8_t posIndex)
		{
			return (playerIndex == 0 && posIndex / 9 >= 8) || (playerIndex == 1 && posIndex / 9 < 1);
		};

	auto TestMove = [this, &toDiscover, &EDirectionToUint8_t](std::uint8_t posIndex, EDirection move)
		{
			if (IsBlocked(posIndex, move) ||
				posIndex % 9 == 0 && move == EDirection::Left ||
				posIndex % 9 == 8 && move == EDirection::Right ||
				posIndex / 9 >= 8 && move == EDirection::Down ||
				posIndex / 9 < 1 && move == EDirection::Top)
			{
				return;
			}

			toDiscover.push(EDirectionToUint8_t(move));
		};

	toDiscover.push(currentPos);
	std::uint8_t i = 0;
	bool hasGoalAchievedPlayer = false;


	while (!HasVisited(currentPos) && !hasGoalAchievedPlayer)
	{
		TestMove(currentPos, EDirection::Top);
		TestMove(currentPos, EDirection::Down);
		TestMove(currentPos, EDirection::Left);
		TestMove(currentPos, EDirection::Right);

		discovered[i] = currentPos;
		i += 1;
		toDiscover.pop();
		currentPos = toDiscover.front();

		hasGoalAchievedPlayer = IsGoalPlayer(playerIndex, currentPos);
	}

	return hasGoalAchievedPlayer;
}

void Game::GetLegalsPawnMoves(std::vector<Move>& moves) const 
{
	// A REVOIR, IL FAUT UNIQUEMENT VOIR DES LES 4 DIRECTIONS ET GERER LES SAUTS

	std::uint8_t myPos = m_players[m_currentPlayerId].GetIndexPosition();
	std::uint8_t oppPos = m_players[1 - m_currentPlayerId].GetIndexPosition();


	for (const auto& [dir, offset] : m_directions)
	{
		if (IsBlocked(myPos, dir))
		{
			continue;
		}

		const std::uint8_t nextPos = static_cast<std::uint8_t>(myPos + offset);

		// DIFFERENTS CAS A GERER
	}

	//if (IsValidPawn(j * 9 + i))
	//{
	//	moves.emplace_back(EMoveType::MovePawn, i, j);
	//}
}
