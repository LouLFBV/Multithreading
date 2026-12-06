#pragma once

#include "Move.h"

class ProtocolWriter
{
public:
	ProtocolWriter() = delete;

	static void SendMove(Move moveToSend);
};

#define SEND_MOVE(moveToSend) ProtocolWriter::SendMove(moveToSend);