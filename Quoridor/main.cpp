// main.cpp
#include "Communication/ProtocolParser.h"
#include "Application/AIController.h"
#include "Utils/Logger.h"

#include <exception>

int main()
{
	try
	{
		// Obligatoire : new car ~ProtocolParser() appelle delete m_aiController
		ProtocolParser parser(std::make_unique<AIController>());
		parser.ReadCommand();
	}
	catch (const std::exception& e)
	{
		LOG_ERROR(e.what());
		return 1;
	}

	return 0;
}