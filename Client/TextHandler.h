#pragma once
#include <string>
#include <vector>
#include "../Server/Logger.h"

class TCPHandler;
class WrapperHandler;
class TextHandler
{

public:

	static bool ParseCommand(std::string& Packet, TCPHandler* pThis);
	static std::string ParseText(std::string Packet);
	static std::string OpenText(std::string Packet);
};

