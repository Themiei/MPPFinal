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