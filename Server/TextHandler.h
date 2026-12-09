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

//Texthandler will interpret the text accordingly and perform the actions
//Texthandler will pull a list of commands from another file to use as a dictionary
//use std::string.find first of to cut at first space

