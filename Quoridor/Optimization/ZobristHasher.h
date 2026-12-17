#ifndef ZOBRISTHASHER_H
#pragma once
#include <cstdint>
#include <random>
#include <vector>
#include <algorithm>

struct ZobristHasher
{
	std::uint64_t zPawn_[2][81];
	std::uint64_t zHWall_[64];
	std::uint64_t zVWall_[64];
	std::uint64_t zWallsLeft_[2][11];
	std::uint64_t zSide_;

	ZobristHasher()
	{
		std::random_device rd;
		std::mt19937 gen(rd());
		std::vector<std::uint64_t> randomNumbers;
		randomNumbers.reserve(2 * 81 + 64 + 64 + 2 * 11 + 1);
		std::uniform_int_distribution<> dist(0, randomNumbers.capacity());

		while (randomNumbers.size() < randomNumbers.capacity())
		{
			std::uint64_t randomNumber = dist(gen);

			std::sort(randomNumbers.begin(), randomNumbers.end());
			if (!std::binary_search(randomNumbers.begin(), randomNumbers.end(), randomNumber))
			{
				randomNumbers.push_back(randomNumber);
			}
		}

		std::shuffle(randomNumbers.begin(), randomNumbers.end(), gen);

		for (std::size_t i = 0; i < 2; ++i)
		{
			for (std::size_t j = 0; j < 81; ++j)
			{
				zPawn_[i][j] = randomNumbers.back();
				randomNumbers.pop_back();
			}
		}

		for (std::size_t i = 0; i < 64; ++i)
		{
			zHWall_[i] = randomNumbers.back();
			randomNumbers.pop_back();
		}

		for (std::size_t i = 0; i < 64; ++i)
		{
			zVWall_[i] = randomNumbers.back();
			randomNumbers.pop_back();
		}

		for (std::size_t i = 0; i < 2; ++i)
		{
			for (std::size_t j = 0; j < 11; ++j)
			{
				zWallsLeft_[i][j] = randomNumbers.back();
				randomNumbers.pop_back();
			}
		}

		zSide_ = randomNumbers.back();
	}

};

#endif // !ZOBRISTHASHER_H