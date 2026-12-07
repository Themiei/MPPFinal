#include "TCPHandler.h"


bool TCPHandler::Start() {

	WSAData wsaData;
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

	return true;
}

void TCPHandler::Run() {
	
}

void TCPHandler::End() {
	
}