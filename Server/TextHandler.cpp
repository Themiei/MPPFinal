#include "TextHandler.h"
#include "TCPHandler.h"
#include "WrapperHandler.h"

void TextHandler::ParseCommand(std::string& Packet, TCPHandler* handler, int &sessionIndex)
{
	size_t commandSize = Packet.find_first_of(" ");
	std::string command = Packet.substr(0, commandSize);
	if (commandSize == std::string::npos)
		Packet.clear();
	else
		Packet.erase(0, commandSize + 1);

	
	CommandDictionary::Commands enumCommand;
	bool success = dictionary.Lookup(command, enumCommand);
	
	if (!success)
	{
		return;
	}

	switch (enumCommand) {
	case CommandDictionary::Commands::Chat:
		{
			if (Packet.empty())
			{
				LOG_WARN("Empty Chat Command used");
				handler->SendToTarget(sessionIndex, WrapperHandler::Wrap("CHAT \"FAIL EMPTYMESSAGE\""));
				return;
			}
			LOG_INFO("Chat Command used");
			std::string Buffer = "\"" + Packet + "\"";
			SOCKET targetSocket = handler->GetSocket(sessionIndex);
			Buffer.insert(0, "CHAT " + std::to_string((int)targetSocket) + " ");
			Buffer = WrapperHandler::Wrap(Buffer);
			handler->SendToRoom(sessionIndex, Buffer, true);
			break;
		}
	case CommandDictionary::Commands::UserList:

		{
			LOG_INFO("UserList Command used");
			std::vector<SOCKET> socketList = handler->CollectIDs();
			std::string Buffer = std::to_string(socketList.size());

			for (auto& socket : socketList) {
				Buffer.append(" " + std::to_string((int)socket));
			}
			Buffer.insert(0, "USERLIST ");
			Buffer = WrapperHandler::Wrap(Buffer);
			handler->SendToTarget(sessionIndex, Buffer);
			break;
		}

	case CommandDictionary::Commands::Quit:
		{
			LOG_INFO("Quit Command used");
			handler->SendToTarget(sessionIndex, WrapperHandler::Wrap("QUIT \"SUCCESS\""));
			break;
		}
		
	case CommandDictionary::Commands::Whisper:
	{
		LOG_INFO("Whisper Command used");
		size_t socketSize = Packet.find_first_of(" ");

		if (socketSize == std::string::npos)
		{
			handler->SendToTarget(sessionIndex, WrapperHandler::Wrap("WHISPER \"ERROR\""));
			return;
		}

		int address = 0;
		try {
			address = std::stoi(Packet.substr(0, socketSize));
		}
		catch (const std::exception& e) {
			handler->SendToTarget(sessionIndex, WrapperHandler::Wrap("WHISPER \"ERROR\""));
			return;
		}
		

		

		
		int targetIndex = handler->GetSessionIndex((SOCKET)address);

		if (targetIndex == -1)
		{
			handler->SendToTarget(sessionIndex, WrapperHandler::Wrap("WHISPER \"FAIL INVALIDID\""));
			return;
		}

		if (targetIndex == sessionIndex) 
		{
			handler->SendToTarget(sessionIndex, WrapperHandler::Wrap("WHISPER \"FAIL ID SAME AS SELF\""));
			return;
		}

		Packet.erase(0, socketSize + 1);

		if (Packet.empty()) {
			handler->SendToTarget(sessionIndex, WrapperHandler::Wrap("WHISPER \"FAIL NO BODY\""));
			return;
		}

		std::string Buffer = "\"" + Packet + "\"";
		SOCKET originSocket = handler->GetSocket(sessionIndex);
		Buffer.insert(0, "WHISPER " + std::to_string((int)originSocket) + " " + std::to_string(handler->GetSocket((int)targetIndex)) + " ");
		Buffer = WrapperHandler::Wrap(Buffer);
		handler->SendToTarget(targetIndex, Buffer);
		handler->SendToTarget(sessionIndex, WrapperHandler::Wrap("WHISPER \"SUCCESS\""));
		return;
	}

		break;
	case CommandDictionary::Commands::Help:
	{
		LOG_INFO("Help Command used");

		std::string Buffer = dictionary.ReturnDescriptions();
		Buffer.insert(Buffer.begin(), '"');
		Buffer.append("\"");
		Buffer.insert(0, "HELP ");
		Buffer = WrapperHandler::Wrap(Buffer);
		handler->SendToTarget(sessionIndex, Buffer);
		break;
	}
	case CommandDictionary::Commands::Join:
	{
		LOG_INFO("Join Command used");

		if (Packet.empty())
		{
			handler->SendToTarget(sessionIndex, WrapperHandler::Wrap("JOIN \"ERROR\""));
			return;
		}

		size_t roomtag = Packet.find_first_of(" ");
		std::string password;

		if (roomtag == std::string::npos) {
			password.clear();
		}
		else
		{
			password = Packet.substr(roomtag + 1, Packet.size());
			Packet.erase(roomtag, Packet.size());
		}

		if (Packet.empty())
		{
			handler->SendToTarget(sessionIndex, WrapperHandler::Wrap("JOIN \"ERROR\""));
			return;
		}


		std::string status = handler->JoinRoom(sessionIndex, Packet, password);

		std::string Buffer = "JOIN \"" + status;
		Buffer.append("\"");
		Buffer = WrapperHandler::Wrap(Buffer);
		handler->SendToTarget(sessionIndex, Buffer);
		break;
	}
	case CommandDictionary::Commands::Pass:
	{
		LOG_INFO("Pass Command used");

		std::string status = handler->SetRoomPassword(sessionIndex, Packet);

		std::string Buffer = "PASS \"" + status;
		Buffer.append("\"");
		Buffer = WrapperHandler::Wrap(Buffer);
		handler->SendToTarget(sessionIndex, Buffer);
		break;

	}
	case CommandDictionary::Commands::Kick:
	{
		LOG_INFO("Kick Command used");

		

		if (Packet.empty())
		{
			handler->SendToTarget(sessionIndex, WrapperHandler::Wrap("KICK \"ERROR\""));
			return;
		}

		int user = 0;
		try {
			user = std::stoi(Packet.substr(0, Packet.size()));
		}
		catch (const std::exception& e) {
			handler->SendToTarget(sessionIndex, WrapperHandler::Wrap("KICK \"ERROR\""));
			return;
		}

		int targetIndex = handler->GetSessionIndex((SOCKET)user);

		if (user == INVALID_SOCKET)
		{
			handler->SendToTarget(sessionIndex, WrapperHandler::Wrap("KICK FAIL USERNOTFOUND"));
			return;
		}
		
		std::string status = handler->KickUser(sessionIndex, targetIndex);
		std::string Buffer = "KICK \"" + status + "\"";
		Buffer = WrapperHandler::Wrap(Buffer);
		handler->SendToTarget(sessionIndex, Buffer);
		break;
	}
	case CommandDictionary::Commands::Poll:
	{
		LOG_INFO("Poll Command used");

		if (Packet.empty())
		{
			handler->SendToTarget(sessionIndex, WrapperHandler::Wrap("POLL \"ERROR\""));
			return;
		}

		std::string status = handler->StartRoomPoll(sessionIndex, Packet);
		std::string Buffer = "POLL \"" + status + "\"";
		Buffer = WrapperHandler::Wrap(Buffer);
		handler->SendToTarget(sessionIndex, Buffer);
		break;
	}
	case CommandDictionary::Commands::EndPoll:
	{
		LOG_INFO("EndPoll Command used");

		std::string status = handler->EndRoomPoll(sessionIndex);
		std::string Buffer = "ENDPOLL \"" + status + "\"";
		Buffer = WrapperHandler::Wrap(Buffer);
		handler->SendToTarget(sessionIndex, Buffer);
		break;
	}
	case CommandDictionary::Commands::Vote:
	{
		LOG_INFO("Vote Command used");

		bool answer = false;

		if (Packet == "Y") {
			answer = true;
		}
		else if (Packet == "N") {
			answer = false;
		}
		else {
			handler->SendToTarget(sessionIndex, WrapperHandler::Wrap("VOTE \"ERROR\""));
			return;
		}

		std::string status = handler->VoteRoomPoll(sessionIndex, answer);
		std::string Buffer = "VOTE \"" + status + "\"";
		Buffer = WrapperHandler::Wrap(Buffer);
		handler->SendToTarget(sessionIndex, Buffer);
		break;
	}
	}


}


CommandDictionary TextHandler::dictionary;