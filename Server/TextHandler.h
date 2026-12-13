#pragma once
#include <string>
#include "CommandDictionary.h"
#include <vector>

class TCPHandler;
class WrapperHandler;
class TextHandler
{
	
	static CommandDictionary dictionary;

public:

	static void ParseCommand(std::string& Packet, TCPHandler* handler, int &sessionIndex);
};

//Handles textinput
