#include <iostream>
#include <WinSock2.h>

#pragma comment(lib, "ws2_32")


int main()
{
	WSAData wsaData;
	WSAStartup(MAKEWORD(2, 2), &wsaData);

	SOCKET ServerSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

	//struct sockaddr_in;
	SOCKADDR_IN ServerSockAddr;
	ZeroMemory(&ServerSockAddr, 0);
	ServerSockAddr.sin_family = PF_INET;
	ServerSockAddr.sin_addr.s_addr = INADDR_ANY;
	ServerSockAddr.sin_port = htons(11111);

	bind(ServerSocket, (sockaddr*)&ServerSockAddr, sizeof(ServerSockAddr));

	SOCKADDR_IN ClientSockAddr;
	ZeroMemory(&ClientSockAddr, 0);
	int ClientSockAddrLength = sizeof(ClientSockAddr);
	char Buffer[1024] = { 0, };
	//blocking
	int RecvBytes = recvfrom(ServerSocket, Buffer, sizeof(Buffer), 0, (sockaddr*)&ClientSockAddr, &ClientSockAddrLength);

	std::cout << Buffer << std::endl;

	int SentBytes = sendto(ServerSocket, Buffer, RecvBytes + 1, 0, (sockaddr*)&ClientSockAddr, sizeof(ClientSockAddr));

	closesocket(ServerSocket);

	WSACleanup();

	return 0;
}
