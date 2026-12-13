#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <winsock2.h>
#include <ws2tcpip.h> 
#include <windows.h>
#include <stdio.h>
#include <string>

#include "Logger.h"
#include "WrapperHandler.h"
#include "TextHandler.h"
#include "RoomManager.h"

#pragma comment(lib, "Ws2_32.lib")

#define DEFAULT_BUFLEN 1024
#define DEFAULT_PORT 7890
#define MAX_SESSION_LIMIT 100
#define SELECT_ALL -1

class TCPHandler
{

private:
	struct RecvData
	{
		int SessionIndex;
		TCPHandler* pThis;
	};

	struct Session
	{
		SOCKET Socket;
		char IPAddress[INET_ADDRSTRLEN];
		HANDLE hThread;
		DWORD dwThreadID;
		RecvData Data;
		std::string MessageRecv;
		std::string RoomTag;
	}


	m_SessionList[MAX_SESSION_LIMIT];
	CRITICAL_SECTION m_csSessionList;

	WSADATA wsaData;
	SOCKET ListenSocket = INVALID_SOCKET;
	SOCKET ClientSocket = INVALID_SOCKET;
	sockaddr_in ServerAddress;
	sockaddr_in ClientAddress;
	int ClientAddressLen;
	char IPAddress[INET_ADDRSTRLEN];
	int Result = 0;
	int SessionIndex;

	bool isRunning = false;

	int AddSession(SOCKET NewSocket, const char* IPAddress);
	void CloseSession(int SessionIndex);
	static DWORD WINAPI RecvThread(LPVOID arg);
	void ResetSession(int SessionIndex);
	static void SendWelcomeText(int SessionIndex, TCPHandler* pThis);
	static void SendQuitMessage(int SessionIndex, TCPHandler* pThis);
	static void SendDisconnectMessage(int SessionIndex, TCPHandler* pThis);
	

public:


	bool Start();
	void Run();
	void End();
	bool IsRunning() const;

	void SendToTarget(int SessionIndex, std::string message);
	void SendToAll(int SessionIndex, std::string message);
	void SendToRoom(int SessionIndex, std::string message, bool includeSender);
	std::string JoinRoom(int SessionIndex, std::string RoomTag, std::string Password);
	std::vector<SOCKET> CollectIDs();
	SOCKET GetSocket(int SessionIndex) const;
	int GetSessionIndex(SOCKET socket) const;
	void RoomHandOff(int SessionIndex, std::string Roomtag);
	std::string SetRoomPassword(int SessionIndex, std::string NewPassword);
	std::string KickUser(int SessionIndex, int user);
	std::string StartRoomPoll(int SessionIndex, std::string Question);
	std::string VoteRoomPoll(int SessionIndex, bool Answer);
	std::string EndRoomPoll(int SessionIndex);
};

//TCPHandler main purpose is to provide the main loop for listening to the TCP channel and is in charge of actually sending the message out
//main should only need to call the TCP Handler to handler anything related to Winsock
//Only recieves and sends data
//TCP Handler should store message buffer data as a String in a session

