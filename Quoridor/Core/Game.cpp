#include "Game.h"
#include "Utils/Timer.h"
#include "Utils/Logger.h"

Game::Game() : m_players(( 4, 0 ),( 4,8 )), m_currentPlayerId(0), m_hWallsPosition(0), m_vWallsPosition(0), m_wallsLeft(10, 10)
{
	LOG_INFO(std::to_string(m_players.size()));
	LOG_INFO("POS PLAYER 1 : " + std::to_string(m_players[0].GetIndexPosition()));
	LOG_INFO("POS PLAYER 2 : " + std::to_string(m_players[1].GetIndexPosition()));
	LOG_INFO("ctor cell P1: " + std::to_string(static_cast<std::uint8_t>(0 * 9 + 4)));
	LOG_INFO("ctor cell P2: " + std::to_string(static_cast<std::uint8_t>(8 * 9 + 4)));
}

bool Game::IsValidWall(Move moveWall) noexcept
{
	const Cell wallCell = { moveWall.GetX(), moveWall.GetY()};
	const bool espaceOK = (moveWall.GetMoveType() == EMoveType::HorizontalWall) ? CanPlaceHWall(wallCell) : CanPlaceVWall(wallCell);
	return espaceOK && WallCanBePlacable(moveWall);
}

bool Game::UseWall(Move wallMove) noexcept
{
	if (IsValidWall(wallMove))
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
		return true;
	}
	return false;
}
bool Game::WallCanBePlacable(Move wallMove) noexcept
{
	bool result = false;
	std::uint64_t mask = 1ULL << wallMove.GetPosition();

	if (wallMove.GetMoveType() == EMoveType::VerticalWall)
	{
		// Créer une copie de game et faire le teste sur la copie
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
bool Game::UseWall(Move wallMove, std::uint8_t playerId) noexcept
{
	if (UseWall(wallMove))
	{
		--m_wallsLeft[playerId];
		return true;
	}
	else
	{
		LOG_WARNING("Pas possile de placer un mur ici !");
	}
	return false;
}

bool Game::PlayerCanUseWall(std::uint8_t playerId) const noexcept
{
	if (m_wallsLeft[playerId] <= 0)
	{
		//LOG_WARNING("Impossible de placer un mur, tous les murs ont été placés !");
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

bool Game::MakeMove(Move newMove) noexcept
{
	
	if (newMove.GetMoveType() == EMoveType::MovePawn)
	{
		LOG_INFO("JE SET LA POSITION DU PLAYERRRRRRRRRRR");
		m_players[m_currentPlayerId].SetPosition(newMove.GetPosition());
		
	}
	else
	{
		if (!UseWall(newMove, m_currentPlayerId))
		{
			return false;
		} 
	}

	m_currentPlayerId = 1 - m_currentPlayerId;
	return true;
}

std::vector<Move> Game::GetLegalsMoves()
{
	std::vector<Move> legalsMoves;

	GetLegalsMoves(legalsMoves);

	return legalsMoves;
}

void Game::GetLegalsMoves(std::vector<Move>& moves)
{
	GetLegalsPawnMoves(moves);
	GetLegalsWallsMoves(moves);
}

void Game::GetLegalsWallsMoves(std::vector<Move>& moves)
{
	if (!PlayerCanUseWall(m_currentPlayerId))
	{
		return;
	}
	for (std::uint8_t x = 0; x < 8; ++x)
	{
		for (std::uint8_t y = 0; y < 8; ++y)
		{
			const Move hMove = { EMoveType::HorizontalWall, x, y };
			if (CanPlaceHWall({ x, y }) && WallCanBePlacable(hMove))
			{
				moves.emplace_back(EMoveType::HorizontalWall, x, y);
			}

			const Move vMove = { EMoveType::VerticalWall, x, y };
			if (CanPlaceVWall({ x, y }) && WallCanBePlacable(vMove))
			{
				moves.emplace_back(EMoveType::VerticalWall, x, y);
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

	if (HasHWall(bitIndex) || HasVWall(bitIndex))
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

	if (HasHWall(bitIndex) || HasVWall(bitIndex))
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


bool Game::HasPlayerWon(std::uint8_t playerId) const noexcept
{
	if (playerId == 0)
	{
		return m_players[0].GetY() == 8; 
	}
	else
	{
		return m_players[1].GetY() == 0; 
	}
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
	//if (bitIndex >= 64)
	//{
	//	return false;
	//}
	if ((m_hWallsPosition & (1ULL << bitIndex)) != 0)
	{
		return true;
	}
	return false;
}

bool Game::HasVWall(std::uint8_t bitIndex) const noexcept
{
	//if (bitIndex >= 64)
	//{
	//	return false;
	//}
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
		if (y < 8 && HasVWall(y * 8 + x))
		{
			return true;
		}
		if (y > 0 && HasVWall((y -1) * 8 + x ))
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
			return true;
		}
		if (x < 8 && HasHWall(y * 8 + x))
		{
			return true;
		}
		break;
	}
	return false;
}


bool Game::HasPath(std::uint8_t playerIndex) const noexcept
{
	const std::uint8_t startPos = m_players[playerIndex].GetIndexPosition();
	const std::uint8_t goalY = (playerIndex == 0) ? 8 : 0;

	if (startPos / 9 == goalY)
	{
		return true;
	}

	std::array<bool, 81> visited{}; // remplacer par un uint128_t ou bitset
	std::array<std::uint8_t, 81> queue{};
	std::uint8_t head = 0;
	std::uint8_t tail = 0;

	visited[startPos] = true;
	queue[tail++] = startPos;

	while (head < tail)
	{
		const std::uint8_t curr = queue[head++];

		for (const auto& [dir, offset] : m_directions)
		{
			if (IsBlocked(curr, dir))
			{
				continue;
			}

			const std::uint8_t next = static_cast<std::uint8_t>(curr + offset);
			if (visited[next])
			{
				continue;
			}

			if (next / 9 == goalY)
			{
				return true;
			}

			visited[next] = true;
			queue[tail++] = next;
		}
	}

	return false;
}

void Game::GetLegalsPawnMoves(std::vector<Move>& moves) const 
{
	std::uint8_t myPos = m_players[m_currentPlayerId].GetIndexPosition();
	std::uint8_t oppPos = m_players[1 - m_currentPlayerId].GetIndexPosition();


	for (const auto& [dir, offset] : m_directions)
	{
		if (IsBlocked(myPos, dir))
		{
			continue;
		}

		const std::uint8_t nextPos = static_cast<std::uint8_t>(myPos + offset);

		if (nextPos != oppPos)
		{
			moves.emplace_back(EMoveType::MovePawn, nextPos);
			continue;
		}

		if (!IsBlocked(oppPos, dir))
		{
			moves.emplace_back(EMoveType::MovePawn, static_cast<std::uint8_t>(oppPos + offset));
		}
		else
		{
			if (dir == EDirection::Down || dir == EDirection::Top)
			{
				if (!IsBlocked(oppPos, EDirection::Left))
				{
					moves.emplace_back(EMoveType::MovePawn, static_cast<std::uint8_t>(oppPos - 1));
				}
				if (!IsBlocked(oppPos, EDirection::Right))
				{
					moves.emplace_back(EMoveType::MovePawn, static_cast<std::uint8_t>(oppPos + 1));
				}
			}
			else
			{
				if (!IsBlocked(oppPos, EDirection::Top))
				{
					moves.emplace_back(EMoveType::MovePawn, static_cast<std::uint8_t>(oppPos - 9));
				}
				if (!IsBlocked(oppPos, EDirection::Down))
				{
					moves.emplace_back(EMoveType::MovePawn, static_cast<std::uint8_t>(oppPos + 9));
				}
			}
		}
	}
}
