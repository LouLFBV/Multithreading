#pragma once

#include <cstdint>

class Game
{
public :
	bool IsValid(std::uint8_t positionIndex);
private :
	std::uint64_t m_hWallsPosition;
	std::uint64_t m_vWallsPosition;

	[[nodiscard]] bool HasHWall() const noexcept;
	[[nodiscard]] bool HasVWall() const noexcept;
};