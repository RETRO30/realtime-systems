#pragma once

#include <string_view>

namespace tcp_config
{
inline constexpr char server_address[] = "127.0.0.1";
inline constexpr unsigned short port = 54000;

inline constexpr std::string_view quit_command = "/quit";
inline constexpr std::string_view shutdown_command = "/shutdown";
}
