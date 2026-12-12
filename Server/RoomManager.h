#pragma once
#include <string>
#include <map>
#include "Logger.h"

#define INVALID_ID -1

class RoomManager
{
	struct RoomInfo {
		int masterSessionIndex;
		std::string password;
	};

	RoomManager();


	std::map<std::string, RoomInfo> RoomMap;

public:
	static RoomManager& Get() {
		static RoomManager instance;
		return instance;
	}

	bool LookUpRoom(std::string RoomTag);
	bool MakeRoom(std::string RoomTag, int sessionIndex);
	bool RemoveRoom(std::string RoomTag);
	int GetOwner(std::string RoomTag);
	bool SetOwner(std::string RoomTag, int sessionIndex);
	bool SetPassword(std::string RoomTag, std::string password);
	std::string GetPassword(std::string RoomTag);

};

