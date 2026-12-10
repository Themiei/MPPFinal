#pragma once
#include <string>
#include <vector>
#include "Logger.h"

class TCPHandler;
class WrapperHandler;
class TextHandler
{

public:

	static bool ParseCommand(std::string& Packet, TCPHandler* pThis);
};

