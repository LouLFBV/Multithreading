#ifndef PROTOCOLWRITER_H
#define PROTOCOLWRITER_H

#pragma once

#include "Core/Move.h"

class ProtocolWriter
{
public:
	ProtocolWriter() = delete;

	static void SendMove(Move moveToSend);
};

#define SEND_MOVE(moveToSend) ProtocolWriter::SendMove(moveToSend);

#endif