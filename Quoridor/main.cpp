// main.cpp
#include "Communication/ProtocolParser.h"
#include "Application/AIController.h"
#include "Utils/Logger.h"

#include <exception>

#include <cstdint>
#include <array>
#include <print>
#include <ranges>

int main()
{
	std::array<std::uint8_t, 18 + 9 * 2> toto = { 0, 1, 2, 3, 4, 5, 6, 7, 8,
												 72, 73, 74, 75, 76, 77, 78, 79, 80,
												  0, 9, 18, 27, 36, 45, 54, 63, 72,
												  8, 17, 26, 35, 44, 53, 62, 71, 80 };
	std::array<std::uint8_t, 18> POS_GOALS_ = { 0, 1, 2, 3, 4, 5, 6, 7, 8,    72, 73, 74, 75, 76, 77, 78, 79, 80 };
	std::array<std::uint8_t, 9> LIMIT_LEFT = { 0, 9, 18, 27, 36, 45, 54, 63, 72 };
	std::array<std::uint8_t, 9> LIMIT_RIGHT = { 8, 17, 26, 35, 44, 53, 62, 71, 80 };

	std::println("size on bytes (octets) : toto : {}", sizeof(toto));
	std::println("size on bytes (octets) : POS_GOALS_ : {}", sizeof(POS_GOALS_));
	std::println("size on bytes (octets) : LIMIT_LEFT : {}", sizeof(LIMIT_LEFT));
	std::println("size on bytes (octets) : LIMIT_RIGHT : {}", sizeof(LIMIT_RIGHT));

	for (auto x : POS_GOALS_ | std::views::reverse | std::views::take(9))
	{
		std::println("{}", x);
	}

	//try
	//{
	//	// Obligatoire : new car ~ProtocolParser() appelle delete m_aiController
	//	ProtocolParser parser(new AIController());
	//	parser.ReadCommand();
	//}
	//catch (const std::exception& e)
	//{
	//	LOG_ERROR(e.what());
	//	return 1;
	//}



	return 0;
}