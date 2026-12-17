#include "Game.h"
#include "Utils/Timer.h"
#include "Utils/Logger.h"

#include <utility>


bool Game::IsValidWall(Move moveWall) const noexcept
{
	const std::uint8_t wallPosition =  moveWall.GetPosition();
	const bool espaceOK = (moveWall.GetMoveType() == EMoveType::HorizontalWall) ? CanPlaceHWall(wallPosition) : CanPlaceVWall(wallPosition);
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

bool Game::WallCanBePlacable(Move wallMove) const noexcept
{
	std::uint64_t mask = 1ULL << wallMove.GetPosition();
	Game gameCopy = *this;

	if (wallMove.GetMoveType() == EMoveType::VerticalWall)
	{
		gameCopy.m_vWallsPosition |= mask;
		return gameCopy.HasPath(0) && gameCopy.HasPath(1);

	}
	else if (wallMove.GetMoveType() == EMoveType::HorizontalWall)
	{
		gameCopy.m_hWallsPosition |= mask;
		return gameCopy.HasPath(0) && gameCopy.HasPath(1);
	}
	else
	{
		LOG_ERROR("Le deplacement mis en paramètre n'est pas un mur !");
	}
	return false;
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
		//LOG_WARNING("Pas possile de placer un mur ici !");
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

//std::vector<Move> Game::GetLegalsMoves()
//{
//	std::vector<Move> legalsMoves;
//
//	GetLegalsMoves(legalsMoves);
//
//	return legalsMoves;
//}
//
//void Game::GetLegalsMoves(std::vector<Move>& moves)
//{
//	moves.clear();
//	GetLegalsPawnMoves(moves);
//	GetLegalsWallsMoves(moves);
//}

void Game::GetCandidateMoves(std::vector<Move>& moves)
{
	moves.clear();

	const std::uint8_t myId = m_currentPlayerId;
	const std::uint8_t oppId = 1 - m_currentPlayerId;

	const PathAnalysis myPath = AnalyzePlayerPath(myId);
	const PathAnalysis oppPath = AnalyzePlayerPath(oppId);

	GetLegalsPawnMoves(moves);
	if (moves.size() > 1)
	{
		std::array<int, 5> pawnDist{};
		for (std::size_t i = 0; i < moves.size(); ++i)
		{
			Game copy = *this;
			copy.m_players[myId].SetPosition(moves[i].GetPosition());
			pawnDist[i] = copy.AnalyzePlayerPath(myId).distance;
		}

		// Place le coup de pion qui réduit le plus la distance en moves[0]
		for (std::size_t i = 0; i < moves.size() - 1; ++i)
		{
			std::size_t best = i;
			for (std::size_t j = i + 1; j < moves.size(); ++j)
			{
				if (pawnDist[j] < pawnDist[best]) best = j;
			}
			if (best != i)
			{
				std::swap(moves[i], moves[best]);
				std::swap(pawnDist[i], pawnDist[best]);
			}
		}

		// Élimine les coups de pion qui reculent (distance strictement supérieure à la position actuelle)
		while (moves.size() > 1 && pawnDist[moves.size() - 1] > static_cast<int>(myPath.distance))
		{
			moves.pop_back();
		}
	}
	
	if (!PlayerCanUseWall(myId))
	{
		return;
	}

	const std::size_t wallStartIdx = moves.size();

	for (std::uint8_t position = 0; position < 64; ++position)
	{
		const std::uint64_t mask = 1ULL << position;
		const std::uint8_t x = position % 8;
		const std::uint8_t y = position / 8;

		if ((oppPath.cutH & mask) != 0 && CanPlaceHWall(position))
		{
			m_hWallsPosition |= mask;
			const PathAnalysis newMe = AnalyzePlayerPath(myId);
			const PathAnalysis newOpp = AnalyzePlayerPath(oppId);
			m_hWallsPosition &= ~mask;

			if (newMe.hasPath && newOpp.hasPath)
			{
				const int oppGain = static_cast<int>(newOpp.distance) - static_cast<int>(oppPath.distance);
				const int myGain = static_cast<int>(newMe.distance) - static_cast<int>(myPath.distance);

				if (oppGain >= 1 && myGain <= 0)
				{
					if (oppGain >= 2)
						moves.insert(moves.begin() + wallStartIdx, Move{ EMoveType::HorizontalWall, x, y });
					else
						moves.emplace_back(EMoveType::HorizontalWall, x, y);
				}
			}
		}
		if ((oppPath.cutV & mask) != 0 && CanPlaceVWall(position))
		{
			m_vWallsPosition |= mask;
			const PathAnalysis newMe = AnalyzePlayerPath(myId);
			const PathAnalysis newOpp = AnalyzePlayerPath(oppId);
			m_vWallsPosition &= ~mask;

			if (newMe.hasPath && newOpp.hasPath)
			{
				const int oppGain = static_cast<int>(newOpp.distance) - static_cast<int>(oppPath.distance);
				const int myGain = static_cast<int>(newMe.distance) - static_cast<int>(myPath.distance);

				if (oppGain >= 1 && myGain <= 0)
				{
					if (oppGain >= 2)
						moves.insert(moves.begin() + wallStartIdx, Move{ EMoveType::VerticalWall, x, y });
					else
						moves.emplace_back(EMoveType::VerticalWall, x, y);
				}
			}
		}
	}
}

bool Game::TryPlayRandomCuttingWall(std::uint64_t cutH, std::uint64_t cutV, std::mt19937& range) noexcept
{
	if (!PlayerCanUseWall(m_currentPlayerId) || (cutH == 0 && cutV == 0))
	{
		return false;
	}

	std::array<Move, 128> candidates{};
	std::uint8_t count = 0;

	for (std::uint8_t position = 0; position < 64; ++position)
	{
		std::uint64_t mask = (1ULL << position);
		std::uint8_t x = position % 8;
		std::uint8_t y = position / 8;

		if ((cutH & mask) != 0 && CanPlaceHWall(position))
		{
			candidates[count++] = Move{ EMoveType::HorizontalWall, x, y };
		}
		if ((cutV & mask) != 0 && CanPlaceVWall(position))
		{
			candidates[count++] = Move{ EMoveType::VerticalWall, x, y };
		}
	}

	if (count == 0)
	{
		return false;
	}

	std::uniform_int_distribution<unsigned int> dist(0, count - 1);
	return MakeMove(candidates[dist(range)]);
}

PathAnalysis Game::AnalyzePlayerPath(std::uint8_t playerIndex) const noexcept
{
	PathAnalysis info{};
	const std::uint8_t startPosition = m_players[playerIndex].GetIndexPosition();
	const std::uint8_t goalY = playerIndex == 0 ? 8 : 0;

	if (startPosition / 9 == goalY)
	{
		info.hasPath = true;
		return info;
	}

	std::array<bool, 81> visited{}; // remplacer par un bitset
	std::array<std::uint8_t, 81> parent{};
	std::array<std::uint8_t, 81> queue{};
	std::uint8_t head = 0;
	std::uint8_t tail = 0;

	visited[startPosition] = true;
	parent[startPosition] = startPosition;
	queue[tail++] = startPosition;

	std::uint8_t goalPosition = 255;

	static constexpr std::array<DirOffset, 4> dirsP0 = { {
		{ EDirection::Down, 9 },{ EDirection::Left, -1 },{ EDirection::Right, 1 },{ EDirection::Top, -9 }
	} };
	static constexpr std::array<DirOffset, 4> dirsP1 = { {
		{ EDirection::Top, -9 },{ EDirection::Left, -1 },{ EDirection::Right, 1 },{ EDirection::Down, 9 }
	} };

	while (head < tail && goalPosition == 255)
	{
		const std::uint8_t current = queue[head++];
		const auto& directions = (playerIndex == 0) ? dirsP0 : dirsP1;

		for (const auto& [direction, offset] : directions)
		{
			if (IsBlocked(current, direction))
			{
				continue;
			}

			const std::uint8_t nextPosition = static_cast<std::uint8_t>(current + offset);
			if (visited[nextPosition])
			{
				continue;
			}

			visited[nextPosition] = true;
			parent[nextPosition] = current;

			if (nextPosition / 9 == goalY)
			{
				goalPosition = nextPosition;
				break;
			}

			queue[tail++] = nextPosition;
		}
	}

	if (goalPosition == 255)
	{
		return info;
	}
	info.hasPath = true;

	std::uint8_t current = goalPosition;
	while (current != startPosition)
	{
		const std::uint8_t previous = parent[current];
		++info.distance;

		if (previous == startPosition)
		{
			info.nextStep = current;
		}

		const std::uint8_t x1 = previous % 9;
		const std::uint8_t y1 = previous / 9;

		const std::uint8_t x2 = current % 9;
		const std::uint8_t y2 = current / 9;

		if (y1 == y2)
		{
			const std::uint8_t minX = (x1 < x2) ? x1 : x2;
			if (y1 < 8)
			{
				info.cutV |= (1ULL << (y1 * 8 + minX));
			}
			if (y1 > 0)
			{
				info.cutV |= (1ULL << ((y1 - 1) * 8 + minX));
			}
		}
		else
		{
			const std::uint8_t minY = (y1 < y2) ? y1 : y2;
			if (x1 < 8)
			{
				info.cutH |= (1ULL << (minY * 8 + x1));
			}
			if (x1 > 0)
			{
				info.cutH |= (1ULL << (minY * 8 + (x1 - 1)));
			}
		}

		current = previous;
	}

	return info;
}

//void Game::GetLegalsWallsMoves(std::vector<Move>& moves)
//{
//	if (!PlayerCanUseWall(m_currentPlayerId))
//	{
//		return;
//	}
//
//	for (std::uint8_t x = 0; x < 8; ++x)
//	{
//		for (std::uint8_t y = 0; y < 8; ++y)
//		{
//			const Move hMove = { EMoveType::HorizontalWall, x, y };
//			if (CanPlaceHWall(hMove.GetPosition()) && WallCanBePlacable(hMove))
//			{
//				moves.emplace_back(EMoveType::HorizontalWall, x, y);
//			}
//
//			const Move vMove = { EMoveType::VerticalWall, x, y };
//			if (CanPlaceVWall(vMove.GetPosition()) && WallCanBePlacable(vMove))
//			{
//				moves.emplace_back(EMoveType::VerticalWall, x, y);
//			}
//		}
//	}
//}

void Game::GetLegalsWallsMoves(std::vector<Move>& moves)
{
	if (!PlayerCanUseWall(m_currentPlayerId))
	{
		return;
	}

	PathAnalysis p0 = AnalyzePlayerPath(0);
	PathAnalysis p1 = AnalyzePlayerPath(1);

	for (std::uint8_t x = 0; x < 8; ++x)
	{
		for (std::uint8_t y = 0; y < 8; ++y)
		{
			const std::uint64_t mask = 1ULL << (y * 8 + x);
			const std::uint8_t position = y * 8 + x;

			if (CanPlaceHWall(position))
			{
				const Move hMove = { EMoveType::HorizontalWall, x, y };
				const bool isLegal = (((p0.cutH & mask) == 0) && ((p1.cutH & mask) == 0)) || WallCanBePlacable(hMove);
				if (isLegal)
				{
					moves.emplace_back(hMove);
				}
			}

			if (CanPlaceVWall(position))
			{
				const Move vMove = { EMoveType::VerticalWall, x, y };
				const bool isLegal = (((p0.cutV & mask) == 0) && ((p1.cutV & mask) == 0)) || WallCanBePlacable(vMove);
				if (isLegal)
				{
					moves.emplace_back(vMove);
				}
			}
		}
	}
}


bool Game::IsValid(Move candidateMove) const noexcept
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
	if ((m_hWallsPosition & (1ULL << bitIndex)) != 0)
	{
		return true;
	}
	return false;
}

bool Game::HasVWall(std::uint8_t bitIndex) const noexcept
{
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

	std::array<bool, 81> visited{}; // remplacer par un bitset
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
