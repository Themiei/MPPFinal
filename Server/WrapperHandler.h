#pragma once
#include <string>
#include <vector>
#include "Logger.h"

#define	MAX_PACKET_LEN 1024
class WrapperHandler
{
public:
	static std::vector<std::string> ParseMessage(std::string& Buffer, const std::string &newData);
	static std::string Wrap(std::string Buffer);
	static void ReplaceWord(std::string& text, std::string targetWord, std::string resultWord);
};

//Wrapperhandler will handle raw data from the TCP connection and unprocessed data from the screenn.
///It then packages and sends it down the TCP connection port
//"<" Start of string, open 
//">" End of string, close
//if the message buffer is longer than DEFAULT_BUFLEN characters, automatically discard the buffer and keep client connected
//print each <> as a separate line 
//buffer will wait till > is declared
//buffer will only record characters inside the <>
//check for a > before buffer length

//Steps:
//Recieve message 
//append with buffer, std::string(RecvBuffer, RecvResult)
// Find <, if none discard everything
//Discard everything before 
//Find >
//if no > and exceeds buffer limit discard everything, else if no > wait for recv
//record chars inside <>
//remove <word>
//send message
//back to <
