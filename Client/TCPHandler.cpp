#include "TCPHandler.h"
#include <iostream>

bool TCPHandler::Start() {

	WSAData wsaData;
	sockaddr_in ServerAddress = { 0 };
	int Result = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (NO_ERROR != Result)
	{
		LOG_ERROR("WSA Startup failed! %d", Result);
		return false;
	}

	LOG_INFO("WSA Startup Successful");


	m_ServerSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (INVALID_SOCKET == m_ServerSocket)
	{
		LOG_ERROR("Socket Failed with Error: %d", WSAGetLastError());
		WSACleanup();
		return false;
	}

	LOG_INFO("WSA Socket Created");

	ServerAddress.sin_family = AF_INET;
	inet_pton(AF_INET, "127.0.0.1", &ServerAddress.sin_addr);
	ServerAddress.sin_port = htons(DEFAULT_PORT);

	if (SOCKET_ERROR == connect(m_ServerSocket, (SOCKADDR*)&ServerAddress,
	sizeof(ServerAddress)))
	{
		closesocket(m_ServerSocket);
		LOG_ERROR("Unable to connect to server: %d", WSAGetLastError());
		WSACleanup();
		return false;
	}

	LOG_INFO("Connected to the server.");

	isRunning = true; 

	return true;
}

void TCPHandler::Run() {
	std::cin >> m_SessionID;
}

void TCPHandler::End() {
	
}

bool TCPHandler::IsRunning() {
	return isRunning;
}