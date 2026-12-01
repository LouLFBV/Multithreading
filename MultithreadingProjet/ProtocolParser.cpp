#include "ProtocolParser.h"
#include "Logger.h"

#include <sstream>
#include <iostream>
#include <cstdint>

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
			stream >> nbCores >> budget;
			//Délai de 1 seconde
		}
		else if (command == "start") {
			stream >> id;

			if (id == 1)
			{
				std::cin >> tEnemy >> xEnemy >> yEnemy;
			}
			else
			{
				tPlayer = 'P';
				xPlayer = 1;
				yPlayer = 1;

				std::cout << tPlayer << xPlayer << yPlayer << std::endl;
			}
		}
		else if (command == "move") {
			std::cin >> tEnemy >> xEnemy >> yEnemy;
		}
	}
}

void ProtocolParser::InterpreteCommand(AIController& ai, ECommand command, char typeOfShot, uint8_t x, uint8_t y)
{
	switch (command)
	{
		case ECommand::Init:

			break;
		case ECommand::Start:

			break;
		case ECommand::Move:

			break;
		default :
			//LOG
			break;
	}
}
