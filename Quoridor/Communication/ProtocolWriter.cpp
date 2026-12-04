#include "ProtocolWriter.h"

#include <iostream>

void ProtocolWriter::SendMove(Move moveToSend)
{
	char typeShot = '0';
	switch (moveToSend.GetMoveType())
	{
	case EMoveType::MovePawn :
		typeShot = 'P';
		break;
	case EMoveType::HorizontalWall:
		typeShot = 'H';
		break;
	case EMoveType::VerticalWall:
		typeShot = 'V';
		break;
	}

	std::cout << typeShot << " "
		<< static_cast<std::uint32_t>(moveToSend.GetX()) << " "
		<< static_cast<std::uint32_t>(moveToSend.GetY()) << std::endl;  
}
