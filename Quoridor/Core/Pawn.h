#pragma once

#include <cstdint>

struct Pawn
{
	constexpr Pawn() noexcept = default;
	constexpr Pawn(std::uint8_t pawnPosition) : pawnIndexPosition(pawnPosition)
	{}
	constexpr Pawn(std::uint8_t pawnX, std::uint8_t pawnY) : pawnIndexPosition(static_cast<std::uint8_t>(pawnY * 9 + pawnX))
	{}

	[[nodiscard]] constexpr std::uint8_t GetPawnX() const noexcept
	{
		return static_cast<std::uint8_t>(pawnIndexPosition % 9);
	}
	[[nodiscard]] constexpr std::uint8_t GetPawnY() const noexcept
	{
		return static_cast<std::uint8_t>(pawnIndexPosition / 9);
	}

	constexpr void SetPosition(std::uint8_t newPos) noexcept
	{
		pawnIndexPosition = newPos;
	}
	constexpr void SetPosition(std::uint8_t newX, std::uint8_t newY) noexcept
	{
		pawnIndexPosition = static_cast<std::uint8_t>(newY * 9 + newX);
	}


	std::uint8_t pawnIndexPosition = 0;
};