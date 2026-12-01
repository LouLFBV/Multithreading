#include "Timer.h"

Timer::Timer() noexcept
{
    Reset();
}

void Timer::Reset() noexcept
{
    m_startTime = Clock::now();
}

const double Timer::GetElapseSeconds() const noexcept
{
    const auto now = Clock::now();
    const std::chrono::duration<double> elapsed = now - m_startTime;
    return elapsed.count();
}

const uint64_t Timer::GetElapsedMilliseconds() const noexcept
{
    const auto now = Clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(now - m_startTime).count();
}

const bool Timer::HaveExpired(const uint32_t budgetMs) const noexcept
{
    return GetElapsedMilliseconds() > budgetMs;
}
