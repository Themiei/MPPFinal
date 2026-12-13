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


