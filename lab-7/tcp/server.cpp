#include <winsock2.h>
#include <ws2tcpip.h>

#include <iostream>
#include <string>
#include <string_view>

#include "config.hpp"

bool serve_client(SOCKET client_socket, const char* client_ip)
{
    // Ограничиваем ожидание данных в каждом recv на сокете клиента.
    constexpr DWORD receive_timeout_ms = 30'000;
    if (setsockopt(client_socket, SOL_SOCKET, SO_RCVTIMEO,
                   reinterpret_cast<const char*>(&receive_timeout_ms),
                   sizeof(receive_timeout_ms)) == SOCKET_ERROR)
    {
        std::cerr << "can't set receive timeout: " << WSAGetLastError() << std::endl;
        return false;
    }

    char buf[1024];
    std::string pending;

    while (true)
    {
        int bytesIn = recv(client_socket, buf, sizeof(buf), 0);
        if (bytesIn == SOCKET_ERROR)
        {
            const int error_code = WSAGetLastError();
            if (error_code == WSAETIMEDOUT)
            {
                std::cout << "client disconnected: receive timeout" << std::endl;
            }
            else
            {
                std::cerr << "can't receive: " << error_code << std::endl;
            }

            // run_server закроет сокет этого клиента и снова вызовет accept.
            return false;
        }

        if (bytesIn == 0)
        {
            std::cout << "client disconnected" << std::endl;
            return false;
        }

        pending.append(buf, static_cast<std::size_t>(bytesIn));
        std::size_t line_start = 0;
        std::size_t line_end;

        while ((line_end = pending.find('\n', line_start)) != std::string::npos)
        {
            std::string_view line(pending.data() + line_start, line_end - line_start);
            if (line == tcp_config::quit_command)
            {
                std::cout << "client requested disconnect" << std::endl;
                return false;
            }

            if (line == tcp_config::shutdown_command)
            {
                std::cout << "client requested server shutdown" << std::endl;
                return true;
            }

            std::cout << "message recv from " << client_ip << " : " << line << std::endl;
            line_start = line_end + 1;
        }

        pending.erase(0, line_start);
    }
}

int run_server(SOCKET in)
{
    sockaddr_in serverHint{};
    serverHint.sin_family = AF_INET;
    serverHint.sin_port = htons(tcp_config::port);

    if (inet_pton(AF_INET, tcp_config::server_address, &serverHint.sin_addr) != 1)
    {
        std::cerr << "invalid IPv4 address: " << tcp_config::server_address << std::endl;
        return -1;
    }

    if (bind(in, reinterpret_cast<const sockaddr*>(&serverHint), sizeof(serverHint)) == SOCKET_ERROR)
    {
        std::cerr << "can't bind socket: " << WSAGetLastError() << std::endl;
        return -1;
    }

    if (listen(in, SOMAXCONN) == SOCKET_ERROR)
    {
        std::cerr << "can't listen: " << WSAGetLastError() << std::endl;
        return -1;
    }

    while (true)
    {
        std::cout << "waiting for a client on " << tcp_config::server_address
                  << ':' << tcp_config::port << std::endl;

        sockaddr_in client{};
        int clientLength = sizeof(client);
        SOCKET client_socket = accept(in, reinterpret_cast<sockaddr*>(&client), &clientLength);
        if (client_socket == INVALID_SOCKET)
        {
            std::cerr << "can't accept client: " << WSAGetLastError() << std::endl;
            return -1;
        }

        char clientIp[INET_ADDRSTRLEN]{};
        inet_ntop(AF_INET, &client.sin_addr, clientIp, sizeof(clientIp));

        const bool shutdown_requested = serve_client(client_socket, clientIp);
        closesocket(client_socket);

        if (shutdown_requested)
        {
            return 0;
        }
    }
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

    SOCKET in = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (in == INVALID_SOCKET)
    {
        std::cerr << "can't create socket: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return -1;
    }

    const int exit_code = run_server(in);
    closesocket(in);
    WSACleanup();
    return exit_code;
}
