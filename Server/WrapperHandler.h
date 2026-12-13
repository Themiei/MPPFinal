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

//wrapper handler wrpas and unwraps
