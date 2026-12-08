#pragma once
#include <string>
#include <map>
#include "CommandDictionary.h"
#include <Windows.h>
#include "Logger.h"
#include "TCPHandler.h"
class TCPHandler;
class TextHandler
{
	
	static CommandDictionary dictionary;

public:

	static void ParseCommand(std::string& Packet, LPVOID arg);
};

//Texthandler will interpret the text accordingly and perform the actions
//Texthandler will pull a list of commands from another file to use as a dictionary
//use std::string.find first of to cut at first space

