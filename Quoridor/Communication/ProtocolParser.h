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
	explicit ProtocolParser(std::unique_ptr<AIController> ai);
	~ProtocolParser() = default;
	void ReadCommand() const;

private:
	std::unique_ptr<AIController> m_aiController;

	void InterpreteCommand(AIController* ai, ECommand command, std::uint8_t element1, std::uint32_t element2 = 0, char typeOfShot = '0') const;
};

#endif