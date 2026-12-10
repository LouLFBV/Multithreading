#include "Move.h"

Move::Move(EMoveType moveType, std::uint8_t x, std::uint8_t y) noexcept
	: m_movePlayed(
		static_cast<std::uint16_t>(moveType) << 8 |
		static_cast<std::uint16_t>(y & 0x0f) << 4 |
		static_cast<std::uint16_t>(x & 0x0f)
	)
{}

Move::Move(EMoveType moveType, std::uint8_t positionIndex) noexcept : Move(
	moveType,
	static_cast<std::uint8_t>((moveType == EMoveType::MovePawn) ? (positionIndex % 9) : (positionIndex % 8)),
	static_cast<std::uint8_t>((moveType == EMoveType::MovePawn) ? (positionIndex / 9) : (positionIndex / 8))
)
{}

std::uint8_t Move::GetPosition() const noexcept
{
	if (GetMoveType() == EMoveType::MovePawn)
	{
		return GetY() * 9 + GetX();
	}
	else
	{
		return GetY() * 8 + GetX();
	}
}

EMoveType Move::GetMoveType() const noexcept
{
	return static_cast<EMoveType>((m_movePlayed >> 8) & 0x03);
}

std::uint8_t Move::GetX() const noexcept
{
	return static_cast<std::uint8_t>(m_movePlayed & 0x0f);
}

std::uint8_t Move::GetY() const noexcept
{
	return static_cast<std::uint8_t>((m_movePlayed >> 4) & 0x0f);
}

bool Move::operator==(Move other) const noexcept
{
	return m_movePlayed == other.m_movePlayed;
}

bool Move::operator!=(Move other) const noexcept
{
	return m_movePlayed != other.m_movePlayed;
}