#include "TCPHandler.h"

bool TCPHandler::Start()
{
	//Initialized Empty Slots, Engaged Critical Lock
	InitializeCriticalSection(&m_csSessionList);
	for (int i = 0; i < MAX_SESSION_LIMIT; i++)
	{
		memset(&m_SessionList[i], 0, sizeof(Session));
		m_SessionList[i].Socket = INVALID_SOCKET;
	}

	//WSA Startup Init
	Result = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (NO_ERROR != Result)
	{
		LOG_ERROR("WSA Startup failed! %d", Result);
		return false;
	}

	LOG_INFO("WSA Startup Successful");

	//Socket Creation
	ListenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (INVALID_SOCKET == ListenSocket)
	{
		LOG_ERROR("Socket Failed with Error: %d", WSAGetLastError());
		WSACleanup();
		return false;
	}

	LOG_INFO("WSA Socket Created");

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
		return false;
	}

	LOG_INFO("Listening Socket Bind Successful");

	//Set Listen to Socket
	if (SOCKET_ERROR == listen(ListenSocket, SOMAXCONN))
	{
		LOG_ERROR("Socket Listening failed with Errors: %d", WSAGetLastError());
		closesocket(ListenSocket);
		WSACleanup();
		return false;
	}

	LOG_INFO("Socket Listening Successful");
	
	this->isRunning = true;

	return true;


}

void TCPHandler::Run()
{
	LOG_INFO("Waiting for client to connect...");


	ClientAddressLen = sizeof(ClientAddress);
	ClientSocket = accept(ListenSocket,
		(SOCKADDR*)&ClientAddress,
		&ClientAddressLen);
	if (INVALID_SOCKET == ClientSocket)
	{
		LOG_ERROR("Accept failed with error: %d\n", WSAGetLastError());
		return;
	}

	inet_ntop(AF_INET, &ClientAddress.sin_addr,
		IPAddress, sizeof(IPAddress));

	
	SessionIndex = AddSession(ClientSocket, IPAddress);
	if (SessionIndex < 0)
	{
		printf("Session list is full. Closing %s\n", IPAddress);
		closesocket(ClientSocket);
		return;
	}

	LOG_INFO("Client connected. IP Address:%s, Port Number:%d, ""SessionIndex:%d\n",IPAddress, ntohs(ClientAddress.sin_port),SessionIndex);

	
	DWORD dwThreadID;
	HANDLE hThread = CreateThread(NULL, 0, RecvThread ,&m_SessionList[SessionIndex].Data,CREATE_SUSPENDED, &dwThreadID);

	if (NULL == hThread)
	{
		printf("CreateThread failed: %lu\n", GetLastError());
		CloseSession(SessionIndex);
		return;
	}



	EnterCriticalSection(&m_csSessionList);
	m_SessionList[SessionIndex].hThread = hThread;
	m_SessionList[SessionIndex].dwThreadID = dwThreadID;
	RecvData data;
	data.SessionIndex = SessionIndex;
	data.pThis = this;
	m_SessionList[SessionIndex].Data = data;
	LeaveCriticalSection(&m_csSessionList);
	ResumeThread(hThread);
}




void TCPHandler::End()
{
	closesocket(ListenSocket);
	DeleteCriticalSection(&m_csSessionList);
	WSACleanup();
}

int TCPHandler::AddSession(SOCKET NewSocket, const char* IPAddress)
{
	int Found = -1;

	EnterCriticalSection(&m_csSessionList);
	for (int i = 0; i < MAX_SESSION_LIMIT; i++)
	{
		if (INVALID_SOCKET == m_SessionList[i].Socket)
		{
			m_SessionList[i].Socket = NewSocket;
			m_SessionList[i].MessageSize = 0;
			strcpy_s(m_SessionList[i].IPAddress,
				sizeof(m_SessionList[i].IPAddress), IPAddress);
			Found = i;
			break;

		}
	}
	LeaveCriticalSection(&m_csSessionList);

	return Found;
}

void TCPHandler::CloseSession(int SessionIndex)
{
	EnterCriticalSection(&m_csSessionList);
	Session* SessionInfo = &m_SessionList[SessionIndex];
	printf("Connection closed. SessionIndex:%d, ThreadID:%lu\n",
		SessionIndex, SessionInfo->dwThreadID);

	closesocket(SessionInfo->Socket);
	if (NULL != SessionInfo->hThread)
		CloseHandle(SessionInfo->hThread);


	memset(SessionInfo, 0, sizeof(Session));
	SessionInfo->Socket = INVALID_SOCKET;
	LeaveCriticalSection(&m_csSessionList);
}

DWORD WINAPI TCPHandler::RecvThread(LPVOID arg)
{
	RecvData* pData = (RecvData*)arg;
	int SessionIndex = pData->SessionIndex;
	TCPHandler* pThis = pData->pThis;
	char RecvBuffer[DEFAULT_BUFLEN];
	int RecvResult;
	SOCKET Socket;
	EnterCriticalSection(&pThis->m_csSessionList);
	Socket = pThis->m_SessionList[SessionIndex].Socket;
	LeaveCriticalSection(&pThis->m_csSessionList);

	printf("New thread created for SessionIndex:%d, ThreadID:%lu\n",
		SessionIndex, GetCurrentThreadId());

	while (true)
	{

		RecvResult = recv(Socket, RecvBuffer, DEFAULT_BUFLEN - 1, 0);
		if (0 == RecvResult)
		{
			printf("Client closed the connection\n");
			break;
		}
		if (SOCKET_ERROR == RecvResult)
		{
			printf("recv failed: %d\n", WSAGetLastError());
			break;
		}
		RecvBuffer[RecvResult] = '\0';

		int Pos = 0;
		while (Pos < RecvResult)
		{
			char* Message = &RecvBuffer[Pos];
			int Length = (int)strlen(Message) + 1;
			Pos += Length;
			if (Length == 1)
				continue;


			memcpy(pThis->m_SessionList[SessionIndex].MessageBuffer,
				Message, Length);
			pThis->m_SessionList[SessionIndex].MessageSize = Length;
			printf("Received from SessionIndex:%d : %s\n", SessionIndex, Message);


			if (SOCKET_ERROR == send(Socket, Message, Length, 0))
			{
				printf("send failed: %d\n", WSAGetLastError());
			}
		}
	}


	pThis->CloseSession(pThis->m_SessionList[SessionIndex].Data.SessionIndex);
	return 0;
}

bool TCPHandler::IsRunning() const
{
	return isRunning;
}