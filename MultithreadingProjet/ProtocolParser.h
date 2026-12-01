#pragma once

#include <cstdint>

class AIController;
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
	void ReadCommand();

private:
	void InterpreteCommand(AIController& ai,ECommand command, char typeOfShot, uint8_t x, uint8_t y);
};