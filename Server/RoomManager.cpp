#include "RoomManager.h"

RoomManager::RoomManager() {
	RoomMap["Lobby"] = { -1 };
}

int RoomManager::GetOwner(std::string RoomTag) {
	std::map<std::string, RoomInfo> &info = RoomManager::Get().RoomMap;
	auto it = info.find(RoomTag);

	if (it == info.end()) {
		LOG_INFO("No Room as %s", RoomTag.c_str());
		return INVALID_ID;
	}

	int owner = it->second.masterSessionIndex;

	return owner;
}

bool RoomManager::LookUpRoom(std::string RoomTag) {
	std::map<std::string, RoomInfo> &info = RoomManager::Get().RoomMap;
	auto it = info.find(RoomTag);

	if (it == info.end()) {
		LOG_INFO("No Room as %s", RoomTag.c_str());
		return false;
	}

	return true;
}

bool RoomManager::MakeRoom(std::string RoomTag, int sessionIndex) {
	std::map<std::string, RoomInfo> &info = RoomManager::Get().RoomMap;

	auto it = info.find(RoomTag);

	if (it != info.end()) {
		LOG_INFO("Room already Exists");
		return false;
	}

	RoomManager::Get().RoomMap[RoomTag] = { sessionIndex };
	RoomManager::Get().RoomMap[RoomTag].creatorSessionIndex = -1;
	return true;
}

bool RoomManager::RemoveRoom(std::string RoomTag) {
	std::map<std::string, RoomInfo> &info = RoomManager::Get().RoomMap;
	auto it = info.find(RoomTag);

	if (it == info.end()) {
		LOG_INFO("No Room as %s", RoomTag.c_str());
		return false;
	}

	RoomManager::Get().RoomMap.erase(RoomTag);
	return true;
}

bool RoomManager::SetOwner(std::string RoomTag, int sessionIndex) {
	std::map<std::string, RoomInfo>& info = RoomManager::Get().RoomMap;
	auto it = info.find(RoomTag);

	if (it == info.end()) {
		LOG_INFO("No Room as %s", RoomTag.c_str());
		return false;
	}

	it->second.masterSessionIndex = sessionIndex;
	return true;
}

bool RoomManager::SetPassword(std::string RoomTag, std::string password) {
	std::map<std::string, RoomInfo>& info = RoomManager::Get().RoomMap;
	auto it = info.find(RoomTag);

	if (it == info.end()) {
		LOG_INFO("No Room as %s", RoomTag.c_str());
		return false;
	}

	it->second.password = password;
	return true;
}

std::string RoomManager::GetPassword(std::string RoomTag) {
	std::map<std::string, RoomInfo>& info = RoomManager::Get().RoomMap;
	auto it = info.find(RoomTag);

	if (it == info.end()) {
		LOG_INFO("No Room as %s", RoomTag.c_str());
		return "";
	}

	return it->second.password;
}

std::string RoomManager::StartPoll(std::string RoomTag, std::string poll, int sessionIndex) {

	std::map<std::string, RoomInfo>& info = RoomManager::Get().RoomMap;
	auto it = info.find(RoomTag);

	if (it == info.end()) {
		LOG_INFO("No Room as %s", RoomTag.c_str());
		return "FAIL NOROOM";;
	}
	if (!it->second.poll.empty()) {
		LOG_INFO("No Poll Active");
		return "FAIL POLLACTIVE";
	}

	it->second.poll = poll;
	it->second.creatorSessionIndex = sessionIndex;
	return "SUCCESS";
}

std::string RoomManager::EndPoll(std::string RoomTag, int sessionIndex) {

	std::map<std::string, RoomInfo>& info = RoomManager::Get().RoomMap;
	auto it = info.find(RoomTag);

	if (it == info.end()) {
		LOG_INFO("No Room as %s", RoomTag.c_str());
		return "FAIL NOROOM";
	}

	if (it->second.masterSessionIndex != sessionIndex && it->second.creatorSessionIndex != sessionIndex) {
		LOG_INFO("Unauthorised End Poll");
		return "FAIL NOACCESS";
	}

	if (it->second.poll.empty()) {
		LOG_INFO("No Poll Active");
		return "FAIL NOPOLL";
	}

	it->second.poll.clear();
	it->second.creatorSessionIndex = -1;
	it->second.voted.clear();

	return "SUCCESS";
}

std::string RoomManager::Vote(std::string RoomTag, int sessionIndex, bool answer) {
	std::map<std::string, RoomInfo>& info = RoomManager::Get().RoomMap;
	auto it = info.find(RoomTag);

	if (it == info.end()) {
		LOG_INFO("No Room as %s", RoomTag.c_str());
		return "FAIL NOROOM";
	}

	for (auto& vote : it->second.voted) {
		if (vote.sessionIndex == sessionIndex)
			return "FAIL ALRVOTED";
	}

	if (it->second.poll.empty()) {
		LOG_INFO("No Poll Active");
		return "FAIL NOPOLL";
	}

	VotingInfo vote = { sessionIndex, answer };
	it->second.voted.push_back(vote);

	return "SUCCESS";
}

int RoomManager::PollResult(std::string RoomTag, int& Yes, int& No) {
	std::map<std::string, RoomInfo>& info = RoomManager::Get().RoomMap;
	auto it = info.find(RoomTag);

	if (it == info.end()) {
		LOG_INFO("No Room as %s", RoomTag.c_str());
		return 999;
	}

	Yes = 0;
	No = 0;

	for (auto& vote : it->second.voted) {
		vote.answer ? Yes++ : No++;
	}

	if (Yes > No) {
		return 1;
	}

	else if (No > Yes) {
		return -1;
	}

	else {
		return 0;
	}
 
}

std::string RoomManager::InquirePoll(std::string RoomTag, int& yes, int& no) {
	std::map<std::string, RoomInfo>& info = RoomManager::Get().RoomMap;
	auto it = info.find(RoomTag);

	if (it == info.end()) {
		LOG_INFO("No Room as %s", RoomTag.c_str());
		return "";
	}

	for (auto& vote : it->second.voted) {
		vote.answer ? yes++ : no++;
	}

	return it->second.poll;
}