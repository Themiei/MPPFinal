#include "TextHandler.h"
#include "TCPHandler.h"
#include "WrapperHandler.h"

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

	default:
	{
		LOG_ERROR("Invalid Command");
		return true;
	}

	}



}
