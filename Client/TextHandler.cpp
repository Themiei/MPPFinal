#include "TextHandler.h"
#include "TCPHandler.h"
#include "../Server/WrapperHandler.h"

bool TextHandler::ParseCommand(std::string& Packet, TCPHandler* pThis)
{
	bool isCommand = Packet[0] == '/' ? true : false;
	if (isCommand == false) {
		Packet.insert(0, "CHAT ");
		Packet = WrapperHandler::Wrap(Packet);
		return pThis->SendData(Packet.c_str(), (int)Packet.size());
	}

	Packet.erase(0, 1);
	char command = std::tolower(Packet[0]);

	

	switch (command) {
	case 'w':
	{
		size_t commandWord = Packet.find_first_of(" ");
		if (commandWord != 1)
		{
			LOG_ERROR("Invalid Command");
			return true;
		}
		Packet.erase(0, commandWord + 1);
		std::string Buffer = Packet;
		Buffer.insert(0, "WHISPER ");
		Buffer = WrapperHandler::Wrap(Buffer);
		return pThis->SendData(Buffer.c_str(), (int)Buffer.size());
	}
		
	case 'h':
	{
		if ((int)Packet.size() != 1)
		{
			LOG_ERROR("Invalid Command");
			return true;
		}
		std::string Buffer = WrapperHandler::Wrap("HELP");
		return pThis->SendData(Buffer.c_str(), (int)Buffer.size());
	}
	case 'l':
	{
		if ((int)Packet.size() != 1)
		{
			LOG_ERROR("Invalid Command");
			return true;
		}
		std::string Buffer = WrapperHandler::Wrap("USERLIST");
		return pThis->SendData(Buffer.c_str(), (int)Buffer.size());

	}

	case 'q':
	{
		if ((int)Packet.size() != 1)
		{
			LOG_ERROR("Invalid Command");
			return true;
		}
		std::string Buffer = WrapperHandler::Wrap("QUIT");
		HANDLE Thread = pThis->GetThread();
		bool status = pThis->SendData(Buffer.c_str(), (int)Buffer.size());
		if (NULL != Thread)
		{
			WaitForSingleObject(Thread, 1000);
		}
		return status;
	}
	case 'j':
	{
		size_t commandWord = Packet.find_first_of(" ");
		if (commandWord != 1)
		{
			LOG_ERROR("Invalid Command");
			return true;
		}
		Packet.erase(0, commandWord + 1);
		std::string Buffer = Packet;
		Buffer.insert(0, "JOIN ");
		Buffer = WrapperHandler::Wrap(Buffer);
		return pThis->SendData(Buffer.c_str(), (int)Buffer.size());
	}
	case 'k':
	{
		size_t commandWord = Packet.find_first_of(" ");
		if (commandWord != 1)
		{
			LOG_ERROR("Invalid Command");
			return true;
		}
		Packet.erase(0, commandWord + 1);
		std::string Buffer = Packet;
		Buffer.insert(0, "KICK ");
		Buffer = WrapperHandler::Wrap(Buffer);
		return pThis->SendData(Buffer.c_str(), (int)Buffer.size());
	}
	case 'p':
	{
		size_t commandWord = Packet.find_first_of(" ");

		if (commandWord != 1)
		{
			if (Packet.size() != 1)
			{
				LOG_ERROR("Invalid input");
				return true;
			}

			std::string Buffer = "PASS";
			Buffer = WrapperHandler::Wrap(Buffer);
			return pThis->SendData(Buffer.c_str(), (int)Buffer.size());
		}

		Packet.erase(0, commandWord + 1);
		std::string Buffer = Packet;
		Buffer.insert(0, "PASS ");
		Buffer = WrapperHandler::Wrap(Buffer);
		return pThis->SendData(Buffer.c_str(), (int)Buffer.size());

	}
	case 'o':
	{
		size_t commandWord = Packet.find_first_of(" ");
		if (commandWord != 1)
		{
			LOG_ERROR("Invalid Command");
			return true;
		}
		Packet.erase(0, commandWord + 1);
		std::string Buffer = Packet;
		Buffer.insert(0, "POLL ");
		Buffer = WrapperHandler::Wrap(Buffer);
		return pThis->SendData(Buffer.c_str(), (int)Buffer.size());
	}
	case 'v':
	{
		size_t commandWord = Packet.find_first_of(" ");
		if (commandWord != 1)
		{
			LOG_ERROR("Invalid Command");
			return true;
		}
		Packet.erase(0, commandWord + 1);
		Packet[0] = (char)std::toupper((unsigned char)Packet[0]);
		std::string Buffer = Packet;
		Buffer.insert(0, "VOTE ");
		Buffer = WrapperHandler::Wrap(Buffer);
		return pThis->SendData(Buffer.c_str(), (int)Buffer.size());
	}
	case 'e':
	{
		if ((int)Packet.size() != 1)
		{
			LOG_ERROR("Invalid Command");
			return true;
		}
		std::string Buffer = WrapperHandler::Wrap("ENDPOLL");
		bool status = pThis->SendData(Buffer.c_str(), (int)Buffer.size());
		return status;
	}
	default:
	{
		LOG_ERROR("Invalid Command");
		return true;
	}

	}



}

std::string TextHandler::ParseText(std::string Packet) {
	size_t commandSize = Packet.find_first_of(" ");
	std::string command = Packet.substr(0, commandSize);
	if (commandSize == std::string::npos)
		Packet.clear();
	else
		Packet.erase(0, commandSize + 1);

	if (command == "WELCOMEMSG") {
		
		std::string Message = OpenText(Packet);

		return Message;
	}
	else if (command == "WELCOMEINFO" || command == "USERLIST") {

		size_t userSize = Packet.find_first_of(" ");
		std::string userAmt = Packet.substr(0, userSize);
		if (userSize == std::string::npos)
			Packet.clear();
		else
			Packet.erase(0, userSize + 1);

		std::vector<std::string> tokens;
		size_t users = Packet.find(" ");
		size_t start = 0;
		while (users != std::string::npos) {
			tokens.push_back(Packet.substr(start, users - start));
			start = users + 1;
			users = Packet.find(" ", start);
		}

		tokens.push_back(Packet.substr(start));
		std::string Message;
		if(command == "USERLIST")
			Message = userAmt + " users online:";
		else
			Message = userAmt + " other users online:";
		for (auto& token : tokens) {
			Message.append(" " + token);
		}

		return Message;
	}
	else if (command == "CHAT") {
		
		size_t senderIDSize = Packet.find_first_of(" ");
		std::string senderIDString = Packet.substr(0, senderIDSize);

		if (Packet[0] == '"')
		{
			std::string Message = OpenText(Packet);

			if (Message == "FAIL EMPTYMESSAGE")
			{
				return "Chat failed: empty message";
			}
			else
			{
				return "Invalid Text Received";
			}
		}


		std::string Message = OpenText(Packet);
		std::string Info = "[";
		Info.append(senderIDString + "]: ");
		Message.insert(0, Info);

		return Message;
	}
	else if (command == "WHISPER") {

		size_t senderIDSize = Packet.find_first_of(" ");
		std::string senderIDString = Packet.substr(0, senderIDSize);

		if (Packet[0] == '"')
		{
			
			std::string Message = OpenText(Packet);
			

			if (Message == "SUCCESS")
			{
				return "Whisper sent";
			}
			else if(Message == "FAIL INVALIDID")
			{
				return "No user with that ID";
			} 
			else if(Message == "ERROR")
			{
				return "Whisper Failed";
			}
			else if(Message == "FAIL ID SAME AS SELF")
			{
				return "Tried to message self";
			}
			else if (Message == "FAIL NO BODY")
			{
				return "No message typed for whisper";
			}
			else
			{
				return "Invalid text received";
			}
		}

		std::string Message = OpenText(Packet);

		size_t recieverIDSize = Packet.find_first_of(" ");
		Packet.erase(0, senderIDSize + 1);
		Packet.erase(0, recieverIDSize + 1);

		std::string Info = "Whisper from ";
		Info.append(senderIDString + ": ");
		Message.insert(0, Info);

		return Message;
	}
	else if (command == "QUIT") {
		if (Packet[0] == '"')
		{
			return "Quit Success";
		}
		std::string Message = "User " + Packet;
		Message.append(" has left");
		return Message;
	}
	else if (command == "DISCONNECT") {
		return Packet;
	}
	else if (command == "HELP") {
		return OpenText(Packet);
	}
	else if (command == "JOIN") {

		size_t senderIDSize = Packet.find_first_of(" ");
		std::string senderIDString = Packet.substr(0, senderIDSize);

		if (Packet[0] == '"')
		{

			std::string Message = OpenText(Packet);


			if (Message == "SUCCESS")
			{
				return "Join Sent";
			}
			else if (Message == "FAIL ALREADYINROOM")
			{
				return "You cannot join a room you are already in";
			}
			else if (Message == "ERROR SESSIONINDEX OUT OF INDEX")
			{
				return "Session Index is invalid";
			}
			else if (Message == "ERROR")
			{
				return "Room name missing";
			}
			else if (Message == "FAIL WRONGPASSWORD")
			{
				return "Password is wrong";
			}
			else
			{
				return "Invalid text received";
			}
		}

		std::string Message = "User " + Packet;
		Message.append(" has joined the room");
		return Message;

	}
	else if (command == "LEAVE") {
		std::string Message = "User " + Packet;
		Message.append(" has left the room");
		return Message;
	}
	else if (command == "PASS") {

		if (Packet[0] == '"')
		{

			std::string Message = OpenText(Packet);


			if (Message == "SUCCESS")
			{
				return "Password change Successful";
			}
			else if (Message == "FAIL NOTMASTER")
			{
				return "You are not master of this room";
			}
			else
			{
				return "Invalid text received";
			}
		}


		std::string Message = ("The room password was changed");
		return Message;
	}
	else if (command == "KICK") {

		if (Packet[0] == '"')
		{

			std::string Message = OpenText(Packet);


			if (Message == "SUCCESS")
			{
				return "Kick Successful";
			}
			else if (Message == "FAIL NOTROOMMASTER")
			{
				return "You are not master of this room";
			}
			else if (Message == "FAIL SAMEUSER")
			{
				return "You cannot kick yourself";
			}
			else if (Message == "FAIL USERNOTINROOM")
			{
				return "This user is not in the room";
			}
			else if (Message == "ERROR USER OUT OF INDEX")
			{
				return "User is invalid";
			}
			else if (Message == "ERROR")
			{
				return "Kick failed due to error";
			}
			else
			{
				return "Invalid text received";
			}
		}


		
		if (Packet == "SELF")
		{
			return "You have been kicked from the room";
		}

		std::string Message = "User " + Packet;
		Message.append(" has been kicked from the room");
		return Message;

	}
	else if (command == "MASTER") {
		std::string Message = "User " + Packet;
		Message.append(" is promoted to room master");
		return Message;
	}
	else if (command == "POLL") {

		if (Packet[0] == '"')
		{

			std::string Message = OpenText(Packet);


			if (Message == "SUCCESS")
			{
				return "Poll Successful";
			}
			else if (Message == "FAIL POLLACTIVE")
			{
				return "Another poll is already active";
			}
			else if (Message == "ERROR")
			{
				return "Poll failed due to error";
			}
			else
			{
				return "Invalid text received";
			}
		}

		size_t senderIDSize = Packet.find_first_of(" ");
		std::string senderIDString = Packet.substr(0, senderIDSize);

		std::string Message = OpenText(Packet);

		std::string Info = "Poll from ";
		Info.append(senderIDString + ": ");
		Message.insert(0, Info);
		return Message;
	}
	else if (command == "VOTE") {

		if (Packet[0] == '"')
		{

			std::string Message = OpenText(Packet);


			if (Message == "SUCCESS")
			{
				return "Vote Successful";
			}
			else if (Message == "FAIL ALRVOTED")
			{
				return "Vote already casted";
			}
			else if (Message == "FAIL NOPOLL")
			{
				return "No poll active";
			}
			else if (Message == "ERROR")
			{
				return "Vote failed";
			}
			else
			{
				return "Invalid text received";
			}
		}

		return "Invalid text received";
	}
	else if (command == "ENDPOLL") {

		if (Packet[0] == '"')
		{

			std::string Message = OpenText(Packet);


			if (Message == "SUCCESS")
			{
				return "Poll Ended";
			}
			
			else if (Message == "FAIL NOPOLL")
			{
				return "No poll to end";
			}
			else if (Message == "FAIL NOACCESS")
			{
				return "Not allowed to end the poll";
			}
			else if (Message == "ERROR")
			{
				return "Pollend failed due to error";
			}
			else
			{
				return "Invalid text received";
			}
		}

		size_t yesSize = Packet.find_first_of(" ");
		std::string yes = Packet.substr(0, yesSize);
		Packet.erase(0, yesSize + 1);

		size_t noSize = Packet.find_first_of(" ");
		std::string no = Packet.substr(0, noSize);
		Packet.erase(0, noSize + 1);

		std::string Message = OpenText(Packet);
		std::string Info = "Poll Ended : ";
		Message.insert(0, Info);
		Message.append(": " + yes + " yes, " + no + " no");
		return Message;
	}
	else {
		return "Unknown Command Received";
	}

}

std::string TextHandler::OpenText(std::string Packet) {
	size_t startMessage = Packet.find_first_of("\"");
	size_t endMessage = Packet.find_last_of("\"");

	if (startMessage == std::string::npos || endMessage == std::string::npos)
		return "Invalid Text Received";
	if (startMessage == endMessage)
		return "Empty Text Recieved";

	std::string Message = Packet.substr(startMessage + 1, endMessage - (startMessage + 1));

	return Message;
}