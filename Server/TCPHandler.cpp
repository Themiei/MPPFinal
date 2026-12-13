#include "TCPHandler.h"

bool TCPHandler::Start()
{
	//Initialized Empty Slots, Engaged Critical Lock
	InitializeCriticalSection(&m_csSessionList);
	for (int i = 0; i < MAX_SESSION_LIMIT; i++)
	{
		ResetSession(i);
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
		LOG_ERROR("Accept failed with error: %d", WSAGetLastError());
		return;
	}

	inet_ntop(AF_INET, &ClientAddress.sin_addr,
		IPAddress, sizeof(IPAddress));

	
	SessionIndex = AddSession(ClientSocket, IPAddress);
	if (SessionIndex < 0)
	{
		LOG_WARN("Session list is full. Closing %s", IPAddress);
		closesocket(ClientSocket);
		return;
	}

	LOG_INFO("Client connected. IP Address:%s, Port Number:%d, ""SessionIndex:%d",IPAddress, ntohs(ClientAddress.sin_port),SessionIndex);

	
	DWORD dwThreadID;
	HANDLE hThread = CreateThread(NULL, 0, RecvThread ,&m_SessionList[SessionIndex].Data,CREATE_SUSPENDED, &dwThreadID);

	if (NULL == hThread)
	{
		LOG_ERROR("CreateThread failed: %lu", GetLastError());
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
			m_SessionList[i].RoomTag = "Lobby";
			strcpy_s(m_SessionList[i].IPAddress, sizeof(m_SessionList[i].IPAddress), IPAddress);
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
	std::string roomTag = SessionInfo->RoomTag;
	m_SessionList[SessionIndex].RoomTag.clear();
	LOG_INFO("Connection closed. SessionIndex:%d, ThreadID:%lu",
		SessionIndex, SessionInfo->dwThreadID);

	closesocket(SessionInfo->Socket);
	if (NULL != SessionInfo->hThread)
		CloseHandle(SessionInfo->hThread);


	ResetSession(SessionIndex);
	RoomHandOff(SessionIndex, roomTag);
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

	LOG_INFO("New thread created for SessionIndex:%d, ThreadID:%lu",
		SessionIndex, GetCurrentThreadId());
	SendWelcomeText(SessionIndex, pThis);

	while (true)
	{

		RecvResult = recv(Socket, RecvBuffer, DEFAULT_BUFLEN - 1, 0);
		if (0 == RecvResult)
		{
			LOG_INFO("Client closed the connection");
			SendQuitMessage(SessionIndex, pThis);
			break;
		}
		if (SOCKET_ERROR == RecvResult)
		{
			LOG_INFO("Recv failed: %d", WSAGetLastError());
			SendDisconnectMessage(SessionIndex, pThis);
			break;
		}
		std::string newRecvData(RecvBuffer, RecvResult);
		std::vector<std::string> Packets = WrapperHandler::ParseMessage(pThis->m_SessionList[SessionIndex].MessageRecv, newRecvData);


		for (auto& Packet : Packets)
		{
			TextHandler::ParseCommand(Packet, pThis, SessionIndex);
			LOG_INFO("Message Recieved from client, %s", Packet.c_str());

			
		}
	}


	pThis->CloseSession(pThis->m_SessionList[SessionIndex].Data.SessionIndex);
	return 0;
}

bool TCPHandler::IsRunning() const
{
	return isRunning;
}

void TCPHandler::ResetSession(int SessionIndex) {

	
	m_SessionList[SessionIndex].Socket = INVALID_SOCKET;
	m_SessionList[SessionIndex].MessageRecv.clear();
	m_SessionList[SessionIndex].hThread = 0;
	memset(m_SessionList[SessionIndex].IPAddress, 0, sizeof(m_SessionList[SessionIndex].IPAddress));
	m_SessionList[SessionIndex].dwThreadID = 0;
	m_SessionList[SessionIndex].Data.pThis = 0;
	m_SessionList[SessionIndex].Data.SessionIndex = 0;
	
}

void TCPHandler::SendToTarget(int SessionIndex, std::string message) {

	if (SessionIndex >= MAX_SESSION_LIMIT || SessionIndex < 0 || m_SessionList[SessionIndex].Socket == INVALID_SOCKET)
		return;

	EnterCriticalSection(&m_csSessionList);
	
	SOCKET targetSocket = m_SessionList[SessionIndex].Socket;
	if (SOCKET_ERROR == send(targetSocket, message.c_str(), (int)message.length(), 0))
	{
		LOG_ERROR("Send failed: %d", WSAGetLastError());
	}
	LeaveCriticalSection(&m_csSessionList);
}

void TCPHandler::SendToAll(int SessionIndex, std::string message) {
	if (SessionIndex >= MAX_SESSION_LIMIT)
		return;
	EnterCriticalSection(&m_csSessionList);
	for (int i = 0; i < MAX_SESSION_LIMIT; i++) {
		if (i == SessionIndex || m_SessionList[i].Socket == INVALID_SOCKET)
			continue;
		if (SOCKET_ERROR == send(m_SessionList[i].Socket, message.c_str(), (int)message.length(), 0))
		{
			LOG_ERROR("Send failed: %d", WSAGetLastError());
		}
	}
	LeaveCriticalSection(&m_csSessionList);
}

std::vector<SOCKET> TCPHandler::CollectIDs() {
	EnterCriticalSection(&m_csSessionList);
	std::vector<SOCKET> idArray;

	for (auto& Session : m_SessionList) {
		if (Session.Socket == INVALID_SOCKET)
			continue;
		idArray.push_back(Session.Socket);
	}
	LeaveCriticalSection(&m_csSessionList);
	return idArray;

}

SOCKET TCPHandler::GetSocket(int SessionIndex) const {
	if (SessionIndex >= MAX_SESSION_LIMIT || SessionIndex < 0)
		return INVALID_SOCKET;
	return m_SessionList[SessionIndex].Socket;
}

void TCPHandler::SendWelcomeText(int SessionIndex, TCPHandler* pThis) {
	std::string WelcomeMessage = "WELCOMEMSG \"Welcome to Server! Your ID is ";
	std::string WelcomeOthersMessage = "WELCOMEMSG \"New Connection! ";

	WelcomeMessage.append(std::to_string((int)pThis->m_SessionList[SessionIndex].Socket) + "\"");
	WelcomeMessage = WrapperHandler::Wrap(WelcomeMessage);

	
	WelcomeOthersMessage.append(std::to_string((int)pThis->m_SessionList[SessionIndex].Socket) + "\"");
	WelcomeOthersMessage = WrapperHandler::Wrap(WelcomeOthersMessage);
	pThis->SendToTarget(SessionIndex, WelcomeMessage);
	pThis->SendToAll(SessionIndex, WelcomeOthersMessage);

	std::string WelcomeInfo = "WELCOMEINFO ";
	std::vector<SOCKET> socketList = pThis->CollectIDs();
	WelcomeInfo.append(std::to_string(socketList.size() - 1));
	for (auto& socket : socketList) {
		if (pThis->GetSessionIndex(socket) == SessionIndex)
			continue;
		WelcomeInfo.append(" " + std::to_string((int)socket));
	}
	pThis->SendToTarget(SessionIndex, WrapperHandler::Wrap(WelcomeInfo));
}

void TCPHandler::SendQuitMessage(int SessionIndex, TCPHandler* pThis) {
	SOCKET targetSocket = pThis->GetSocket(SessionIndex);
	std::string Buffer = "QUIT " + std::to_string((int)targetSocket);
	Buffer = WrapperHandler::Wrap(Buffer);
	pThis->SendToAll(SessionIndex, Buffer);
	return;
}

void TCPHandler::SendDisconnectMessage(int SessionIndex, TCPHandler* pThis) {
	SOCKET targetSocket = pThis->GetSocket(SessionIndex);
	std::string Buffer = "DISCONNECT User " + std::to_string((int)targetSocket) + " has disconnected.";
	Buffer = WrapperHandler::Wrap(Buffer);
	pThis->SendToAll(SessionIndex, Buffer);
	return;
} 

int TCPHandler::GetSessionIndex(SOCKET targetSocket) const{
	if (targetSocket == INVALID_SOCKET)
		return -1;
	size_t i = 0;
	for (auto& socket : m_SessionList) {
		if (socket.Socket == targetSocket)
			return i;
		i++;
	}

	return -1;
}

void TCPHandler::SendToRoom(int SessionIndex, std::string message, bool includeSender) {
	if (SessionIndex >= MAX_SESSION_LIMIT || SessionIndex <= -1)
		return;
	EnterCriticalSection(&m_csSessionList);
	for (int i = 0; i < MAX_SESSION_LIMIT; i++) {
		if (m_SessionList[i].Socket == INVALID_SOCKET)
			continue;
		if (m_SessionList[i].RoomTag != m_SessionList[SessionIndex].RoomTag)
			continue;
		if (i == SessionIndex && !includeSender)
			continue;
		if (SOCKET_ERROR == send(m_SessionList[i].Socket, message.c_str(), (int)message.length(), 0))
		{
			LOG_ERROR("Send failed: %d", WSAGetLastError());
		}
	}
	LeaveCriticalSection(&m_csSessionList);
}

std::string TCPHandler::JoinRoom(int SessionIndex, std::string RoomTag, std::string Password) {

	if (SessionIndex >= MAX_SESSION_LIMIT || SessionIndex <= -1)
		return "ERROR SESSIONINDEX OUT OF INDEX";

	EnterCriticalSection(&m_csSessionList);
	Session &userSession = m_SessionList[SessionIndex];
	std::string oldRoom = userSession.RoomTag;

	if (RoomTag == oldRoom)
	{
		LOG_ERROR("User tried to join a room that they are already in");
		LeaveCriticalSection(&m_csSessionList);
		return "FAIL ALREADYINROOM";
	}
	

	bool lookable = RoomManager::Get().LookUpRoom(RoomTag) == true && RoomManager::Get().GetPassword(RoomTag) != Password;
	if(lookable && RoomManager::Get().GetPassword(RoomTag) != "")
	{
		LOG_ERROR("User tried to join with incorrect password");
		LeaveCriticalSection(&m_csSessionList);
		return "FAIL WRONGPASSWORD";
	}

	std::string leaveString = "LEAVE " + std::to_string((int)userSession.Socket);
	SendToRoom(SessionIndex, WrapperHandler::Wrap(leaveString), false);

	userSession.RoomTag = RoomTag;

	RoomHandOff(SessionIndex, oldRoom);

	if (!RoomManager::Get().LookUpRoom(RoomTag))
	{
		RoomManager::Get().MakeRoom(RoomTag, SessionIndex);
		RoomManager::Get().SetPassword(RoomTag, Password);

	}


	std::string joinMessage = "JOIN " + std::to_string((int)userSession.Socket);
	SendToRoom(SessionIndex, WrapperHandler::Wrap(joinMessage), false);

	LeaveCriticalSection(&m_csSessionList);

	return "SUCCESS";
}

//Function requires a Critical Section to be called
void TCPHandler::RoomHandOff(int SessionIndex, std::string RoomTag) {

	RoomManager& roomHandle = RoomManager::Get();
	if (roomHandle.LookUpRoom(RoomTag) == false || RoomTag == "Lobby")
		return;

	int newSessionIndex = -1;

	for (int i = 0; i < MAX_SESSION_LIMIT; i++) {
		if (m_SessionList[i].Socket == INVALID_SOCKET)
			continue;

		if (m_SessionList[i].RoomTag == RoomTag)
		{
			newSessionIndex = m_SessionList[i].Data.SessionIndex;
			break;
		}
	}

	if (newSessionIndex == -1)
	{
		roomHandle.RemoveRoom(RoomTag);
		return;
	}


	if (roomHandle.GetOwner(RoomTag) == SessionIndex)
	{
		roomHandle.SetOwner(RoomTag, newSessionIndex);
		std::string Buffer = "MASTER " + std::to_string(GetSocket(newSessionIndex));
		SendToRoom(newSessionIndex, WrapperHandler::Wrap(Buffer), true);
	}
	
	return;

}

std::string TCPHandler::SetRoomPassword(int SessionIndex, std::string NewPassword) {
	if (SessionIndex >= MAX_SESSION_LIMIT || SessionIndex <= -1)
		return "ERROR SESSIONINDEX OUT OF INDEX";

	EnterCriticalSection(&m_csSessionList);
	RoomManager& roomHandle = RoomManager::Get();
	Session& userSession = m_SessionList[SessionIndex];
	std::string currRoomTag = userSession.RoomTag;

	if (roomHandle.GetOwner(currRoomTag) != SessionIndex)
	{
		LeaveCriticalSection(&m_csSessionList);
		return "FAIL NOTMASTER";
	}

	roomHandle.SetPassword(currRoomTag, NewPassword);

	std::string Buffer = "PASS CHANGE";
	SendToRoom(SessionIndex, WrapperHandler::Wrap(Buffer), false);

	LeaveCriticalSection(&m_csSessionList);
	return "SUCCESS";
}

std::string TCPHandler::KickUser(int SessionIndex, int user) {
	if (SessionIndex >= MAX_SESSION_LIMIT || SessionIndex <= -1)
		return "ERROR SESSIONINDEX OUT OF INDEX";
	if (user >= MAX_SESSION_LIMIT || user <= -1)
		return "ERROR USER OUT OF INDEX";

	EnterCriticalSection(&m_csSessionList);
	RoomManager& roomHandle = RoomManager::Get();
	Session& userSession = m_SessionList[SessionIndex];
	Session& kickedSession = m_SessionList[user];

	if (SessionIndex == user) {
		LeaveCriticalSection(&m_csSessionList);
		return "FAIL SAMEUSER";
	}

	if (kickedSession.Socket == INVALID_SOCKET)
	{
		LeaveCriticalSection(&m_csSessionList);
		return "FAIL INVALIDID";
	}

	std::string userTag = userSession.RoomTag;
	std::string kickedTag = kickedSession.RoomTag;

	if (userTag != kickedTag)
	{
		LeaveCriticalSection(&m_csSessionList);
		return "FAIL USERNOTINROOM";
	}

	if (roomHandle.GetOwner(userTag) != SessionIndex)
	{
		LeaveCriticalSection(&m_csSessionList);
		return "FAIL NOTROOMMASTER";
	}

	std::string Message = "KICK SELF";
	SendToTarget(user, WrapperHandler::Wrap(Message));
	JoinRoom(user, "Lobby", "");

	std::string Buffer = "KICK " + std::to_string(GetSocket(user));
	SendToRoom(SessionIndex, WrapperHandler::Wrap(Buffer), true);

	LeaveCriticalSection(&m_csSessionList);
	return "SUCCESS";
}

std::string TCPHandler::StartRoomPoll(int SessionIndex, std::string Question) {
	if (SessionIndex >= MAX_SESSION_LIMIT || SessionIndex <= -1)
		return "ERROR SESSIONINDEX OUT OF INDEX";
	EnterCriticalSection(&m_csSessionList);
	RoomManager& roomHandle = RoomManager::Get();
	Session& userSession = m_SessionList[SessionIndex];
	std::string userTag = userSession.RoomTag;

	std::string Result = roomHandle.StartPoll(userTag, Question, SessionIndex);


	if (Result == "SUCCESS") {
		std::string Buffer = "POLL " + std::to_string(GetSocket(SessionIndex));
		Buffer.append(" \"" + Question + "\"");
		SendToRoom(SessionIndex, WrapperHandler::Wrap(Buffer), false);
	}

	LeaveCriticalSection(&m_csSessionList);
	return Result;
}

std::string TCPHandler::VoteRoomPoll(int SessionIndex, bool Answer) {
	if (SessionIndex >= MAX_SESSION_LIMIT || SessionIndex <= -1)
		return "ERROR SESSIONINDEX OUT OF INDEX";
	EnterCriticalSection(&m_csSessionList);
	RoomManager& roomHandle = RoomManager::Get();
	Session& userSession = m_SessionList[SessionIndex];
	std::string userTag = userSession.RoomTag;

	std::string Result = roomHandle.Vote(userTag, SessionIndex, Answer);
	LeaveCriticalSection(&m_csSessionList);
	return Result;
}

std::string TCPHandler::EndRoomPoll(int SessionIndex) {
	if (SessionIndex >= MAX_SESSION_LIMIT || SessionIndex <= -1)
		return "ERROR SESSIONINDEX OUT OF INDEX";

	EnterCriticalSection(&m_csSessionList);
	RoomManager& roomHandle = RoomManager::Get();
	Session& userSession = m_SessionList[SessionIndex];
	std::string userTag = userSession.RoomTag;

	int yes = 0;
	int no = 0;

	std::string Result = roomHandle.InquirePoll(userTag, yes, no);
	std::string End = roomHandle.EndPoll(userTag, SessionIndex);
	if (End == "SUCCESS") {
		std::string Buffer = "ENDPOLL " + std::to_string(yes) + " " + std::to_string(no);
		Buffer.append(" \"" + Result + "\"");
		SendToRoom(SessionIndex, WrapperHandler::Wrap(Buffer), true);
	}

	LeaveCriticalSection(&m_csSessionList);
	return End;
}