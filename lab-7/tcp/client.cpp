#include <winsock2.h>
#include <ws2tcpip.h>

#include <algorithm>
#include <climits>
#include <iostream>
#include <string>
#include <string_view>

#include "config.hpp"

bool send_all(SOCKET out, std::string_view remaining)
{
    while (!remaining.empty())
    {
        const int chunk_size = static_cast<int>(std::min<std::size_t>(remaining.size(), INT_MAX));
        int sendOk = send(out, remaining.data(), chunk_size, 0);
        if (sendOk == SOCKET_ERROR)
        {
            std::cerr << "can't send: " << WSAGetLastError() << std::endl;
            return false;
        }

        if (sendOk == 0)
        {
            std::cerr << "no bytes sent" << std::endl;
            return false;
        }

        remaining.remove_prefix(static_cast<std::size_t>(sendOk));
    }

    return true;
}

int run_client(SOCKET out)
{
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(tcp_config::port);
    if (inet_pton(AF_INET, tcp_config::server_address, &server.sin_addr) != 1)
    {
        std::cerr << "invalid IPv4 address: " << tcp_config::server_address << std::endl;
        return -1;
    }

    if (connect(out, reinterpret_cast<const sockaddr*>(&server), sizeof(server)) == SOCKET_ERROR)
    {
        std::cerr << "can't connect: " << WSAGetLastError() << std::endl;
        return -1;
    }

    std::cout << "connected to " << tcp_config::server_address << ':' << tcp_config::port
              << ". Enter a message, " << tcp_config::quit_command << " or "
              << tcp_config::shutdown_command << std::endl;

    std::string msg;
    while (std::getline(std::cin, msg))
    {
        const bool exit_requested = msg == tcp_config::quit_command
                                    || msg == tcp_config::shutdown_command;

        msg.push_back('\n');
        if (!send_all(out, msg))
        {
            return -1;
        }

        if (exit_requested)
        {
            break;
        }
    }

    return 0;
}

int main()
{
    WSADATA data;
    WORD version = MAKEWORD(2, 2);
    int wsOk = WSAStartup(version, &data);
    if (wsOk != 0)
    {
        std::cerr << "can't start winsock: " << wsOk << std::endl;
        return wsOk;
    }

    SOCKET out = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (out == INVALID_SOCKET)
    {
        std::cerr << "can't create socket: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return -1;
    }

    const int exit_code = run_client(out);
    closesocket(out);
    WSACleanup();
    return exit_code;
}
