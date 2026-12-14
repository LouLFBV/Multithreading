#ifndef TIMER_H
#define TIMER_H

#pragma once
 
#include <cstdint>
#include <chrono>

class Timer
{
public:
	Timer() = delete;

	static void Reset() noexcept;

	[[nodiscard]] static double GetElapsedSeconds() noexcept;
	[[nodiscard]] static std::uint64_t GetElapsedMilliseconds() noexcept;
	[[nodiscard]] static float GetElapsedMillisecondsf() noexcept;

	[[nodiscard]] static bool HaveExpired(const uint32_t budgetMs) noexcept;

private :
	using Clock = std::chrono::steady_clock;
	inline static Clock::time_point m_startTime = Clock::now();
};

#define RESET_TIME Timer::Reset()
#define GET_ELAPSED_SECONDS Timer::GetElapsedSeconds()
#define GET_ELAPSED_MILLISECONDS Timer::GetElapsedMilliseconds()
#define GET_ELAPSED_MILLISECONDSF Timer::GetElapsedMillisecondsf()
#define HAVE_EXPIRED(budgetMs) Timer::HaveExpired(budgetMs)

#endif