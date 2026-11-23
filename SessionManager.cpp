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

	Result = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (NO_ERROR != Result)
	{
		printf("WSAStartup failed: %d\n", Result);
		return;
	}
	printf("WSAStartup success.\n");

}