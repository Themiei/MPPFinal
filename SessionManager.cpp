#include "SessionManager.h"


void SessionManager::Start()
{
	//Initialized Empty Slots, Engaged Critical Lock
	InitializeCriticalSection(&g_csSessionList);
	for (int i = 0; i < MAX_SESSION_LIMIT; i++)
	{
		memset(&g_SessionList[i], 0, sizeof(Session));
		g_SessionList[i].Socket = INVALID_SOCKET;
	}

	//WSA Startup Init
	Result = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (NO_ERROR != Result)
	{
		LOG_ERROR("WSA Startup failed! %d", Result);
		return;
	}

	LOG_INFO("WSA Startup Successful");

	//Socket Creation
	ListenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (INVALID_SOCKET == ListenSocket)
	{
		LOG_ERROR("Socket Failed with Error: %d", WSAGetLastError());
		WSACleanup();
		return;
	}

	LOG_INFO("WSA Startup Successful");

	//Serv Details Info
	memset(&ServerAddress, 0, sizeof(ServerAddress));
	ServerAddress.sin_family = AF_INET;
	ServerAddress.sin_port = htons(DEFAULT_PORT);
	ServerAddress.sin_addr.s_addr = htonl(INADDR_ANY);

	//Bind Listening Socket
	Result = bind(ListenSocket, (SOCKADDR*)&ServerAddress, sizeof(ServerAddress));
	if (SOCKET_ERROR == Result)
	{
		LOG_ERROR("Bind Failed With Error: %d", WSAGetLastError());
		closesocket(ListenSocket);
		WSACleanup();
		return;
	}
	
	LOG_INFO("Listening Socket Bind Successful");

	//Set Listen to Socket
	if (SOCKET_ERROR == listen(ListenSocket, SOMAXCONN))
	{
		LOG_ERROR("Socket Listening failed with Errors: %d", WSAGetLastError());
		closesocket(ListenSocket);
		WSACleanup();
		return;
	}

	LOG_INFO("Socket Listening Successful");

}