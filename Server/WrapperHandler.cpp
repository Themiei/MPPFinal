#include "WrapperHandler.h"


std::vector<std::string> WrapperHandler::ParseMessage(std::string& Buffer, const std::string& newData)
{
	std::vector<std::string> Packets;

	Buffer.append(newData);

	while (true) {

		size_t MessageBegin = Buffer.find_first_of('<');
		
		if (MessageBegin == std::string::npos)
		{
			Buffer.clear();
			if(Packets.empty())
				LOG_WARN("Buffer dumped due to a lack of <");
			break;
		}
		else {
			Buffer.erase(0, MessageBegin);
		}

		size_t MessageEnd = Buffer.find_first_of('>');

		if (MessageEnd == std::string::npos) {
			if (Buffer.length() > MAX_PACKET_LEN)
			{
				Buffer.clear();
				LOG_WARN("Recieved message length exceeds max packet data, discarded");
				break;
			}
			LOG_DEBUG("Message End not detected, sending text to buffer");
			break;
		}
		else {
			std::string Packet = Buffer.substr(1, MessageEnd - 1);
			Buffer.erase(0, MessageEnd + 1);

			if(!Packet.empty())
				Packets.push_back(Packet);
		}
	}

	return Packets;
}
