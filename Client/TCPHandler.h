#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <winsock2.h>
#include <ws2tcpip.h> 
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <atomic>

#include "../Server/Logger.h"
#include "TextHandler.h"
#include "../Server/WrapperHandler.h"

#pragma comment(lib, "Ws2_32.lib")

#define DEFAULT_BUFLEN 1024
#define DEFAULT_PORT 7890

class TCPHandler
{

	SOCKET m_ServerSocket = INVALID_SOCKET;
	HANDLE m_hThread = 0;
	DWORD m_ThreadID = 0;
	int m_SessionID = 0;
	std::string messageBuffer;
	std::atomic<bool> isRunning = false;

	static DWORD WINAPI RecvThread(LPVOID arg);


public:
	bool Start();
	void Run();
	void End();

	bool IsRunning();
	bool SendData(const char* data, int length);
	void SetRun(bool runStatus);
	HANDLE GetThread() const;
};

