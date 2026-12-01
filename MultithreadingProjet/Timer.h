#pragma once
 
#include <cstdint>
#include <chrono>

class Timer
{
public:
	Timer() noexcept;
	void Reset() noexcept;

	[[nodiscard]] const double GetElapseSeconds() const noexcept;
	[[nodiscard]] const uint64_t GetElapsedMilliseconds() const noexcept;

	const bool HaveExpired(const uint32_t budgetMs) const noexcept;

private :
	using Clock = std::chrono::steady_clock;
	Clock::time_point m_startTime;
};