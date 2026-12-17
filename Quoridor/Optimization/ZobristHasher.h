#ifndef ZOBRISTHASHER_H
#define ZOBRISHASHER_H
#pragma once
#include <cstdint>


class Game;

struct ZobristHasher
{
	std::uint64_t zPawn_[2][81];
	std::uint64_t zHWall_[64];
	std::uint64_t zVWall_[64];
	std::uint64_t zWallsLeft_[2][11];
	std::uint64_t zSide_;

	ZobristHasher();

	std::uint64_t InitilializeHash(Game* game);

	void MovePawn(Game* game, std::uint8_t from, std::uint8_t to);

	void PlaceWallH(Game* game, std::uint8_t pos);

	void PlaceWallV(Game* game, std::uint8_t pos);
};

static ZobristHasher& ZobristSingleton()
{
	static ZobristHasher instance;
	return instance;
}

#endif // !ZOBRISTHASHER_H