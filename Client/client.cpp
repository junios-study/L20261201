#define _WINSOCK_DEPRECATED_NO_WARNINGS

#include <iostream>
#include <WinSock2.h>

#pragma comment(lib, "ws2_32")


int main()
{
	WSAData wsaData;
	WSAStartup(MAKEWORD(2, 2), &wsaData);

	SOCKET ClientSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

	//struct sockaddr_in;
	SOCKADDR_IN ServerSockAddr;
	ZeroMemory(&ServerSockAddr, 0);
	ServerSockAddr.sin_family = PF_INET;
	ServerSockAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
	ServerSockAddr.sin_port = htons(11111);
	int ServerSockAddrLength = sizeof(ServerSockAddr);

	char Buffer[1024] = { "Hello World" };

	int SentBytes = sendto(ClientSocket, Buffer, (int)(strlen(Buffer)+1), 0, (sockaddr*)&ServerSockAddr, sizeof(ServerSockAddr));

	int RecvBytes = recvfrom(ClientSocket, Buffer, sizeof(Buffer), 0, (sockaddr*)&ServerSockAddr, &ServerSockAddrLength);

	std::cout << Buffer << std::endl;


	closesocket(ClientSocket);

	WSACleanup();

	return 0;
}
