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


#pragma comment(lib, "Ws2_32.lib")

#define DEFAULT_BUFLEN 1024
#define DEFAULT_PORT 7890
#define MAX_SESSION_LIMIT 100

class TCPHandler
{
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

	public:
	bool Start();
	void Run();
	void End();
	bool IsRunning() const;

};

//TCPHandler main purpose is to provide the main loop for listening to the TCP channel and is in charge of actually sending the message out
//main should only need to call the TCP Handler to handler anything related to Winsock
//Only recieves and sends data
//TCP Handler should store message buffer data as a String in a session
//if the message buffer is longer than DEFAULT_BUFLEN characters, automatically discard the buffer and keep client connected
