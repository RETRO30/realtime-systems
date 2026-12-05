#include <iostream>
#include <string>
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

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(54000);

    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    SOCKET out = socket(AF_INET, SOCK_DGRAM, 0);

    std::string msg = "";
    while (true)
    {
        msg.clear();
        std::cin >> msg;

        int sendOk = sendto(out, msg.c_str(), msg.size() + 1, 0, (sockaddr *)&server, sizeof(server));
        if (sendOk == SOCKET_ERROR)
        {
            std::cout << "that didn't work!" << WSAGetLastError() << std::endl;
        }
    }
    closesocket(out);
    WSACleanup();
}