#ifndef MOVE_H
#define MOVE_H

#pragma once

#include <cstdint>

enum class EMoveType : std::uint8_t
{
	MovePawn = 0,
	VerticalWall = 1,
	HorizontalWall = 2
};

struct Move
{
public:
	[[nodiscard]] Move() = default;


	[[nodiscard]] Move(EMoveType moveType, std::uint8_t x, std::uint8_t y) noexcept;
	[[nodiscard]] Move(EMoveType moveType, std::uint8_t positionIndex) noexcept;

	[[nodiscard]] std::uint8_t GetPosition() const noexcept;
	[[nodiscard]] EMoveType GetMoveType() const noexcept;
	[[nodiscard]] std::uint8_t GetX() const noexcept;
	[[nodiscard]] std::uint8_t GetY() const noexcept;

	[[nodiscard]] bool operator==(Move other) const noexcept;
	[[nodiscard]] bool operator!=(Move other) const noexcept;

private:
	union
	{
		std::uint16_t m_movePlayed = 0;
		struct
		{
			std::uint8_t m_x:4;
			std::uint8_t m_y:4;
			EMoveType m_moveType:2;
		};
	};
};

#endif