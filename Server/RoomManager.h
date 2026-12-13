#pragma once
#include <string>
#include <map>
#include <vector>
#include "Logger.h"

#define INVALID_ID -1

class RoomManager
{

	struct VotingInfo {
		int sessionIndex;
		bool answer;
	};

	struct RoomInfo {
		int masterSessionIndex;
		std::string password;

		std::string poll;
		int creatorSessionIndex = -1;
		std::vector<VotingInfo> voted;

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

	std::string StartPoll(std::string RoomTag, std::string poll, int sessionIndex);
	std::string EndPoll(std::string RoomTag, int sessionIndex);
	std::string Vote(std::string RoomTag, int sessionIndex, bool answer);
	int PollResult(std::string RoomTag, int& yes, int& no);
	std::string InquirePoll(std::string RoomTag, int& yes, int& no);
};

//manages room