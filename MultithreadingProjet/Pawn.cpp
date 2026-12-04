#include "Pawn.h"

constexpr Pawn::Pawn(std::uint8_t pawnPosition) : pawnIndexPosition(pawnPosition)
{}

constexpr Pawn::Pawn(std::uint8_t pawnX, std::uint8_t pawnY) : pawnIndexPosition(static_cast<std::uint8_t>(pawnY * 9 + pawnX))
{}

std::uint8_t Pawn::GetPawnX() const noexcept
{
    return static_cast<std::uint8_t>(pawnIndexPosition % 9);
}

std::uint8_t Pawn::GetPawnY() const noexcept
{
    return static_cast<std::uint8_t>(pawnIndexPosition / 9);
}

void Pawn::SetPosition(std::uint8_t newPos) noexcept
{
    pawnIndexPosition = newPos;
}

void Pawn::SetPosition(std::uint8_t newX, std::uint8_t newY) noexcept
{
    pawnIndexPosition = static_cast<std::uint8_t>(newY * 9 + newX);
}
