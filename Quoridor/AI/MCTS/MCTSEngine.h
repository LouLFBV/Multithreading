#ifndef MCTSENGINE_H
#define MCTSENGINE_H
#pragma once
#include <array>
#include <cstdint>
#include <memory>
#include <cmath>

struct Tree;
class MCTSEngine
{
private:
	std::array<uint8_t, 9 * 9> board_;
	std::unique_ptr<Tree> tree_;
	static constexpr float UCT_CONST = 0.5f; // 0.2f std::sqrt(2);
public:
	MCTSEngine()
		:tree_(std::make_unique<Tree>())
	{ }

	[[nodiscard]] float average(uint16_t numberVisits, float sommResults)
	{
		return sommResults / static_cast<float>(numberVisits);
	}

	[[nodiscard]] float uctSquare(uint16_t nParents, uint16_t numberVisits, float sommResults)
	{
		float resultAverage = average(numberVisits, sommResults);
		return (resultAverage * resultAverage) + (UCT_CONST * UCT_CONST) * (std::log(nParents) / numberVisits);
	}

	[[nodiscard]] float uctDefault(uint16_t nParents, uint16_t numberVisits, float sommResults)
	{
		return average(numberVisits, sommResults) + UCT_CONST * std::sqrtf(std::log(nParents) / numberVisits);
	}

	void selection();

	void expansion();

	void simulation();

	void backPropagation();

	void loop();

};

#endif // !MCTSENGINE_H