#include "Optimization/ZobristHasher.h"

#include <random>
#include <vector>
#include <unordered_set>
#include <algorithm>

#include "Core/Game.h"

ZobristHasher::ZobristHasher()
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::unordered_set<std::uint64_t> randomNumbers;
	auto capacity = 2 * 81 + 64 + 64 + 2 * 11 + 1;
	randomNumbers.reserve(capacity);
	/*std::uniform_int_distribution<> dist(0, randomNumbers.capacity());*/
	std::uniform_int_distribution<uint64_t> dist(0ULL, std::numeric_limits<std::uint64_t>::max());

	while (randomNumbers.size() < capacity)
	{
		std::uint64_t randomNumber = dist(gen);
		if (!randomNumbers.contains(randomNumber))
		{
			randomNumbers.insert(randomNumber);
		}
	}

	auto it = randomNumbers.begin();

	for (std::size_t i = 0; i < 2; ++i)
	{
		for (std::size_t j = 0; j < 81; ++j)
		{
			zPawn_[i][j] = randomNumbers.extract(it++).value();
		}
	}

	for (std::size_t i = 0; i < 64; ++i)
	{
		zHWall_[i] = randomNumbers.extract(it++).value();
	}

	for (std::size_t i = 0; i < 64; ++i)
	{
		zVWall_[i] = randomNumbers.extract(it++).value();
	}

	for (std::size_t i = 0; i < 2; ++i)
	{
		for (std::size_t j = 0; j < 11; ++j)
		{
			zWallsLeft_[i][j] = randomNumbers.extract(it++).value();
		}
	}

	zSide_ = randomNumbers.extract(it++).value();
}

std::uint64_t ZobristHasher::InitilializeHash(Game* game)
{
	std::uint64_t hash;
	hash = zPawn_[0][game->GetPlayers()[0].GetIndexPosition()] ^ zPawn_[1][game->GetPlayers()[1].GetIndexPosition()];
	hash ^= zWallsLeft_[0][10] ^ zWallsLeft_[1][10];
	hash ^= zSide_;

	return hash;
}

// MIS EN COMMENTAIRE POUR COMPILER
void ZobristHasher::MovePawn(Game* game, std::uint8_t from, std::uint8_t to)
{
	//game->m_hash ^= zPawn_[game->GetCurrentPlayerId()][from] ^ zPawn_[game->GetCurrentPlayerId()][to];
	//game->m_hash ^= zSide_;
}

// MIS EN COMMENTAIRE POUR COMPILER
void ZobristHasher::PlaceWallH(Game* game, std::uint8_t pos)
{
	std::uint8_t playerCurrent = game->GetCurrentPlayerId();
	std::uint8_t nWallsLeft = game->GetWallsLeft(playerCurrent);
	//game->m_hash ^= zHWall_[pos];
	//game->m_hash ^= zWallsLeft_[playerCurrent][nWallsLeft] ^ zWallsLeft_[playerCurrent][nWallsLeft - 1];
	//game->m_hash ^= zSide_;
}

// MIS EN COMMENTAIRE POUR COMPILER
void ZobristHasher::PlaceWallV(Game* game, std::uint8_t pos)
{
	std::uint8_t playerCurrent = game->GetCurrentPlayerId();
	std::uint8_t nWallsLeft = game->GetWallsLeft(playerCurrent);
	//game->m_hash ^= zVWall_[pos];
	//game->m_hash ^= zWallsLeft_[playerCurrent][nWallsLeft] ^ zWallsLeft_[playerCurrent][nWallsLeft - 1];
	//game->m_hash ^= zSide_;
}