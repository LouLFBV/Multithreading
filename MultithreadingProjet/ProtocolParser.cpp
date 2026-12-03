#include "ProtocolParser.h"
#include "Logger.h"

#include <sstream>
#include <iostream>
#include <cstdint>

ProtocolParser::ProtocolParser(AIController* ai)
{
	m_aiController = ai;
}

ProtocolParser::~ProtocolParser()
{
	if (m_aiController != nullptr)
	{
		delete m_aiController;
	}
}

void ProtocolParser::ReadCommand()
{
	std::string commande;
	uint8_t nbCores = 4;
	uint32_t budget = 1;


	size_t id = 0;


	char tPlayer, tEnemy;
	uint8_t xPlayer, xEnemy;
	uint8_t yPlayer, yEnemy;


	std::string line;

	while (std::getline(std::cin, line)) {
		std::istringstream stream(line);

		std::string command;
		stream >> command;

		if (command == "init") {
			int tempCores, tempX, tempY;
			stream >> nbCores >> budget;
			InterpreteCommand(m_aiController, Init, nbCores, budget);
			//Délai de 1 seconde
		}
		else if (command == "start") {
			stream >> id;
			InterpreteCommand(m_aiController, Start, id);
		}
		else if (command == "move") {
			stream >> tEnemy >> xEnemy >> yEnemy;
			InterpreteCommand(m_aiController, Move, tEnemy, xEnemy, yEnemy);
		}
	}
}

void ProtocolParser::InterpreteCommand(AIController* ai, ECommand command, uint8_t element1, uint32_t element2, char typeOfShot)
{
	switch (command)
	{
		case Init:
			ai->SetAIConfig({ element1, element2 });
			break;
		case Start:
			ai->SetId(element1);
			break;
		case Move:
			ai->MoveAction(typeOfShot, element1, static_cast<uint8_t>(element2));
			break;
		default :
			LOG_WARNING("Commande fournit incorrecte.");
			break;
	}
}
