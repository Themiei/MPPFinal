#include "TCPHandler.h"
#include <iostream>
#include <string>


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
		LOG_ERROR("Unable to connect to server: %d", WSAGetLastError());
		closesocket(m_ServerSocket);
		WSACleanup();
		return false;
	}

	LOG_INFO("Connected to the server.");

	m_hThread = CreateThread(NULL, 0, RecvThread, this, 0, &m_ThreadID);

	if (NULL == m_hThread)
	{
		LOG_ERROR("CreateThread failed: %lu", GetLastError());
		return false;
	}

	isRunning = true; 

	return true;
}

void TCPHandler::Run() {

	std::string input;

	if (!std::getline(std::cin, input)) {
		isRunning = false;
		return;
	}

	if (input.empty()) {
		return;
	}

	bool Success = TextHandler::ParseCommand(input, this);

	if(!Success)
	{
		LOG_ERROR("Failed to send data to server.");
	}
}

void TCPHandler::End() {

	
	closesocket(m_ServerSocket);

	if (NULL != m_hThread)
	{
		WaitForSingleObject(m_hThread, INFINITE);
		CloseHandle(m_hThread);
	}

	WSACleanup();

}

bool TCPHandler::IsRunning() {
	return isRunning;
}

DWORD WINAPI TCPHandler::RecvThread(LPVOID arg) {

	TCPHandler* pThis = (TCPHandler*)arg;

	char RecvBuffer[DEFAULT_BUFLEN];
	int RecvResult;

	while (true)
	{
		RecvResult = recv(pThis->m_ServerSocket, RecvBuffer, DEFAULT_BUFLEN - 1, 0);

		if (0 == RecvResult)
		{
			LOG_INFO("Server closed the connection");
			break;
		}

		if (SOCKET_ERROR == RecvResult)
		{
			if (pThis->isRunning) {
				LOG_ERROR("Recv failed: %d", WSAGetLastError());
			}

			break;
		}
		std::string newRecvData(RecvBuffer, RecvResult);
		std::vector<std::string> Packets = WrapperHandler::ParseMessage(pThis->messageBuffer, newRecvData);
		for (auto& packet : Packets) {

			LOG_INFO("Received: %s", TextHandler::ParseText(packet).c_str());
			if (packet == "QUIT \"SUCCESS\"")
			{
				pThis->SetRun(false);
				return 0;
			}
		}
		
	}
	return 0;
}

bool TCPHandler::SendData(const char* data, int length) {
	int Result;

	if (SOCKET_ERROR == (Result = send(m_ServerSocket, data, length, 0))) {
		LOG_ERROR("Send failed: %d", WSAGetLastError());
		isRunning = false;
		return false;
	}

	LOG_INFO("Bytes sent: %d", Result);
	return true;
}

void TCPHandler::SetRun(bool runStatus) {
	isRunning = runStatus;
	return;
}

HANDLE TCPHandler::GetThread() const {
	return m_hThread;
}