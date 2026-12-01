#pragma once

#include <cstdint>

#include "AIController.h"

struct SearchConfig;

enum ECommand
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
	void ReadCommand();

private:
	AIController* m_aiController;
	void InterpreteCommand(AIController* ai,ECommand command, uint8_t element1 , uint32_t element2 = 0, char typeOfShot = '0');
};