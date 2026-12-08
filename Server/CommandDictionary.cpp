#include "CommandDictionary.h"


CommandDictionary::CommandDictionary() {
	commandMap["CHAT"] = CommandDictionary::Commands::Chat;
	commandMap["USERLIST"] = CommandDictionary::Commands::UserList;
	commandMap["QUIT"] = CommandDictionary::Commands::Quit;
	commandMap["WHISPER"] = CommandDictionary::Commands::Whisper;
	commandMap["HELP"] = CommandDictionary::Commands::Help;

}
bool CommandDictionary::Lookup(const std::string& name, Commands& out) {

	auto it = commandMap.find(name);

	if (it == commandMap.end()) {
		LOG_WARN("No appropriate command found, dumping: %s", name.c_str());
		return false;
	}

	out = it->second;
	return true;

}