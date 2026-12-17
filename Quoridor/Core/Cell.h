#ifndef CELL_H
#define CELL_H

#pragma once

#include <cstdint>

struct Cell
{
public:
	constexpr explicit Cell() noexcept = default;
	constexpr explicit Cell(std::uint8_t position) : indexPosition(position){}
	constexpr explicit Cell(std::uint8_t x, std::uint8_t y) : indexPosition(static_cast<std::uint8_t>(y * 9 + x)){}

	[[nodiscard]] constexpr std::uint8_t GetX() const noexcept { return static_cast<std::uint8_t>(indexPosition % 9); }
	[[nodiscard]] constexpr std::uint8_t GetY() const noexcept { return static_cast<std::uint8_t>(indexPosition / 9); }
	[[nodiscard]] constexpr std::uint8_t GetIndexPosition() const noexcept { return indexPosition; }

	constexpr void SetPosition(std::uint8_t newPos) noexcept { indexPosition = newPos; }
	constexpr void SetPosition(std::uint8_t newX, std::uint8_t newY) noexcept { indexPosition = static_cast<std::uint8_t>(newY * 9 + newX);	}

private:
	std::uint8_t indexPosition = 0;
};

#endif