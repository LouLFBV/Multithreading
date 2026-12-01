#include <iostream>
#include <thread>
#include <string>
#include <sstream>

#include "Logger.h"

int main()
{
	std::string commande;
	uint8_t nbCores = 4;
	uint32_t budget = 1;


	size_t id = 0;


	char tPlayer, tEnemy;
	uint8_t xPlayer, xEnemy;
	uint8_t yPlayer ,yEnemy;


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
	return 0;
}