#include "Communication/ProtocolParser.h"
#include "Utils/Logger.h"
#include "Core/Move.h"

#include <sstream>
#include <iostream>
#include <cstdint>
#include <utility>
#include <memory>

ProtocolParser::ProtocolParser(std::unique_ptr<AIController> ai) : m_aiController(std::move(ai))
{
}

void ProtocolParser::ReadCommand() const
{
	std::string line;

	while (std::getline(std::cin, line))
	{
		std::istringstream stream(line);
		std::string command;
		stream >> command;

		if (command == "init")
		{
			int nbCores = 4;
			uint32_t budget = 1;
			if (stream >> nbCores >> budget)
			{
				InterpreteCommand(m_aiController.get(), ECommand::Init, static_cast<std::uint8_t>(nbCores), budget);
			}
			//Délai de 1 seconde donné par l'arbitre
		}
		else if (command == "start")
		{
			int id = 0;
			if (stream >> id)
			{
				InterpreteCommand(m_aiController.get(), ECommand::Start, static_cast<std::uint8_t>(id));
			}
		}
		else if (command == "move")
		{
			char tEnemy;
			int xEnemy;
			int yEnemy;

			if (stream >> tEnemy >> xEnemy >> yEnemy)
			{
				InterpreteCommand(m_aiController.get(), ECommand::Move, static_cast<std::uint8_t>(xEnemy), static_cast<std::uint32_t>(yEnemy), tEnemy);
			}
		}
	}
}

void ProtocolParser::InterpreteCommand(AIController* ai, ECommand command, std::uint8_t element1, std::uint32_t element2, char typeOfShot) const
{
	switch (command)
	{
	case ECommand::Init:
		ai->SetAIConfig({ element1, element2 });
		break;
	case ECommand::Start:
		ai->SetId(element1);
		break;
	case ECommand::Move:
	{
		EMoveType nextMove = EMoveType::MovePawn;
		switch (typeOfShot)
		{
		case 'P':
			nextMove = EMoveType::MovePawn;
			break;
		case 'H':
			nextMove = EMoveType::HorizontalWall;
			break;
		case 'V':
			nextMove = EMoveType::VerticalWall;
			break;
		default:
			LOG_ERROR("Type de coup invalide !");
			return;
		}
		// On modifie notre plateau en mémoire
		ai->OnOpponentMove({ nextMove, element1, static_cast<std::uint8_t>(element2) });
		break;
	}
	default:
		LOG_WARNING("Commande fournit incorrecte.");
		break;
	}
}