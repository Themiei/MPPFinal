#include "CommandDictionary.h"


CommandDictionary::CommandDictionary() {
	commandMap["CHAT"] = { CommandDictionary::Commands::Chat, "Sends a message to everyone in the room", "CHAT [message]" };
	commandMap["USERLIST"] = { CommandDictionary::Commands::UserList, "Lists how many users are online and their IDs", "USERLIST" };
	commandMap["QUIT"] = { CommandDictionary::Commands::Quit, "Disconnects you from the server", "QUIT"};
	commandMap["WHISPER"] = { CommandDictionary::Commands::Whisper, "Sends a private message to one user by their ID", "WHISPER [id] [message]" };
	commandMap["HELP"] = { CommandDictionary::Commands::Help, "Shows this list of commands", "HELP" };
	commandMap["JOIN"] = { CommandDictionary::Commands::Join, "Joins a room", "JOIN [room] [password]" };
	commandMap["PASS"] = { CommandDictionary::Commands::Pass, "If a room master, sets a password for the room. Passing empty clears password", "PASS [password]" };
	commandMap["KICK"] = { CommandDictionary::Commands::Kick, "If a room master, kicks user, moves him to lobby", "KICK [id]" };
	commandMap["ENDPOLL"] = { CommandDictionary::Commands::EndPoll, "If a room master or poll creator, ends the poll", "ENDPOLL"};
	commandMap["POLL"] = { CommandDictionary::Commands::Poll, "Starts a poll if there are no polls up. Per room, yes/no", "POLL [pollquestion]"};
	commandMap["VOTE"] = { CommandDictionary::Commands::Vote, "Votes in a poll if not voted yet", "VOTE [Y/N]"};

}
bool CommandDictionary::Lookup(const std::string& name, Commands& out) {

	auto it = commandMap.find(name);

	if (it == commandMap.end()) {
		LOG_WARN("No appropriate command found, dumping: %s", name.c_str());
		return false;
	}

	out = it->second.command;
	return true;

}

std::string CommandDictionary::ReturnDescriptions() const{
	std::string Description = "Available commands: \n";
	for (const auto& entry : commandMap) {
		std::string entryDescription = entry.second.description + " : " + entry.second.usage + '\n';
		Description.append(entryDescription);
	}

	return Description;
}