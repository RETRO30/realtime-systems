#include <iostream>
#include <WS2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

int main()
{
    // winsock init

    WSADATA data;

    WORD version = MAKEWORD(2, 2);

    int wsOk = WSAStartup(version, &data);
    if (wsOk != 0)
    {
        std::cout << "can't start winsock" << wsOk;
        return wsOk;
    }

    SOCKET in = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverHint;
    serverHint.sin_addr.S_un.S_addr = ADDR_ANY;
    serverHint.sin_family = AF_INET;

    serverHint.sin_port = htons(54000);

    if (bind(in, (sockaddr *)&serverHint, sizeof(serverHint)) == SOCKET_ERROR)
    {
        std::cout << "can't bind socket" << WSAGetLastError() << std::endl;
        return -1;
    }

    sockaddr_in client;
    int clientLength = sizeof(client);
    char buf[1024];

    while (true)
    {
        ZeroMemory(&client, clientLength);
        ZeroMemory(buf, 1024);

        int bytesIn = recvfrom(in, buf, 1024, 0, (sockaddr *)&client, &clientLength);
        if (bytesIn == SOCKET_ERROR)
        {
            std::cout << "Error receiving from client " << WSAGetLastError() << std::endl;
            continue;
        }
        char clientIp[256];
        ZeroMemory(clientIp, 256);

        inet_ntop(AF_INET, &client.sin_addr, clientIp, 256);
        std::cout << "message recv from " << clientIp << " : " << buf << std::endl;
    }

    closesocket(in);
    WSACleanup();
}