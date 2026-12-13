#pragma once
#include <string>
#include <map>
#include "Logger.h"

class CommandDictionary
{
	

public:
	enum Commands {
		Help,
		UserList,
		Quit,
		Whisper,
		Chat,
		Join, 
		Pass,
		Kick,
		EndPoll,
		Poll,
		Vote
	};
	
	struct CommandList {
		Commands command;
		std::string description;
		std::string usage;
	};

	bool Lookup(const std::string& name, Commands& out);
	std::string ReturnDescriptions() const;
	CommandDictionary();

private:

	std::map<std::string, CommandDictionary::CommandList> commandMap;
	
};

//Contains a list of commands to pass into texthandler for it to interpret and perform the actions
//Should not be run from directly, only its functions used.
//Commands:
//Misc Commands:
//[Help] :: Summons a pregenerated list of all available commands on the server
//[CheckList] :: Summons a list of all used connection ports and threads inside the system
//[Welcome] :: Adds in a generic join  message on handshake
//[Goodbye] :: Cleans socket and adds in a goodbye message. 
//Chat Command:
//[Whisper](Target:) :: Whispers to a target of choice, the rest of the clients willl not hear
// [Whisper](Target: , Target:, ...) :: Overloaded Whisper, will take in multiple people to privately send mesages
//[Broadcast] :: Shouts to everybody listening in on the server
//
