cmake_minimum_required(VERSION 3.16)

project(lab7 LANGUAGES CXX)

if(NOT WIN32)
    message(STATUS "Skipping lab7: the socket examples use Windows Winsock")
    return()
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

foreach(role IN ITEMS server client)
    add_executable(udp_${role} udp/${role}.cpp)
    target_link_libraries(udp_${role} PRIVATE ws2_32)
endforeach()

add_subdirectory(tcp)
