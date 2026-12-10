#include "Game.h"
#include "Utils/Timer.h"
#include "Utils/Logger.h"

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
	const Cell wallCell = { moveWall.GetX(), moveWall.GetY()};
	const bool espaceOK = (moveWall.GetMoveType() == EMoveType::HorizontalWall) ? CanPlaceHWall(wallCell) : CanPlaceVWall(wallCell);
	return espaceOK && WallCanBePlacable(moveWall);
}

std::uint8_t Game::GetCurrentPlayerId() const noexcept
{
	return m_currentPlayerId;
}

void Game::SetCurrentPlayerId(std::uint8_t newCurrentPlayerId) noexcept
{
	m_currentPlayerId = newCurrentPlayerId;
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
	if (PlayerCanUseWall(playerId))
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

	GetLegalsPawnMoves(legalsMoves);
	GetLegalsWallsMoves(legalsMoves);

	return legalsMoves;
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



bool Game::HasPath(std::uint8_t playerIndex) const noexcept
{
	const std::uint8_t startPos = m_players[playerIndex].GetIndexPosition();
	const std::uint8_t goalY = (playerIndex == 0) ? 8 : 0;

	if (startPos / 9 == goalY)
	{
		return true;
	}

	std::array<bool, 81> visited{};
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
