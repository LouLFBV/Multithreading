#pragma once

#include <cstdint>
#include <type_traits>

struct Pawn
{
	constexpr Pawn() noexcept = default;
	constexpr Pawn(std::uint8_t pawnPosition);
	constexpr Pawn(std::uint8_t pawnX, std::uint8_t pawnY);

	[[nodiscard]] constexpr std::uint8_t GetPawnX() const noexcept;
	[[nodiscard]] constexpr std::uint8_t GetPawnY() const noexcept;

	constexpr void SetPosition(std::uint8_t newPos) noexcept;
	constexpr void SetPosition(std::uint8_t newX, std::uint8_t newY) noexcept;


	std::uint8_t pawnIndexPosition = 0;
};