#ifndef TIMER_H
#define TIMER_H

#pragma once
 
#include <cstdint>
#include <chrono>

// CLASSE DE TIME, À UTILISER AVEC SES MACRO !
class Timer
{
public:
	Timer() = delete;


	using Clock = std::chrono::steady_clock;

	static void Reset() noexcept;

	[[nodiscard]] static double GetElapsedSeconds() noexcept;
	[[nodiscard]] static std::uint64_t GetElapsedMilliseconds() noexcept;
	[[nodiscard]] static float GetElapsedMillisecondsF() noexcept;
	[[nodiscard]] static inline Clock::time_point GetCurrentTime() noexcept { return Clock::now(); }

	[[nodiscard]] static bool HaveExpired(const uint32_t budgetMs) noexcept;

private :
	inline static Clock::time_point m_startTime = Clock::now();
};

#define RESET_TIME Timer::Reset()
#define GET_ELAPSED_SECONDS Timer::GetElapsedSeconds()
#define GET_ELAPSED_MILLISECONDS Timer::GetElapsedMilliseconds()
#define GET_ELAPSED_MILLISECONDSF Timer::GetElapsedMillisecondsF()
#define HAVE_EXPIRED(budgetMs) Timer::HaveExpired(budgetMs)
#define GET_CURRENT_TIME Timer::GetCurrentTime()

#endif