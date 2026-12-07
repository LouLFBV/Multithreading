#ifndef PROTOCOLPARSER_H
#define PROTOCOLPARSER_H

#pragma once

#include <cstdint>

#include "Application/AIController.h"

struct SearchConfig;

enum class ECommand : std::uint8_t
{
	Init,
	Start,
	Move
};

class ProtocolParser
{
public:
	ProtocolParser(AIController* ai);
	~ProtocolParser();
	void ReadCommand() const;

private:
	AIController* m_aiController;

	void InterpreteCommand(AIController* ai, ECommand command, std::uint8_t element1, std::uint32_t element2 = 0, char typeOfShot = '0') const;
};

#endif