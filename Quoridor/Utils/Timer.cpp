#include "Timer.h"

void Timer::Reset() noexcept
{
    m_startTime = Clock::now();
}

double Timer::GetElapsedSeconds() noexcept
{
    const auto now = Clock::now();
    const std::chrono::duration<double> elapsed = now - m_startTime;
    return elapsed.count();
}

std::uint64_t Timer::GetElapsedMilliseconds() noexcept
{
    const auto now = Clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(now - m_startTime).count();
}

float Timer::GetElapsedMillisecondsF() noexcept
{
    const auto now = Clock::now();
    return std::chrono::duration<float, std::milli>(now - m_startTime).count();
}

bool Timer::HaveExpired(const std::uint32_t budgetMs) noexcept
{
    return GetElapsedMilliseconds() > budgetMs;
}
