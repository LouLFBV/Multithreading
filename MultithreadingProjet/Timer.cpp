#include "Timer.h"

void Timer::Reset() noexcept
{
    m_startTime = Clock::now();
}

const double Timer::GetElapsedSeconds() noexcept
{
    const auto now = Clock::now();
    const std::chrono::duration<double> elapsed = now - m_startTime;
    return elapsed.count();
}

const uint64_t Timer::GetElapsedMilliseconds() noexcept
{
    const auto now = Clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(now - m_startTime).count();
}

const bool Timer::HaveExpired(const uint32_t budgetMs) noexcept
{
    return GetElapsedMilliseconds() > budgetMs;
}
