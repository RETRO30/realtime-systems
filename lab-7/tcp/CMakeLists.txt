foreach(role IN ITEMS server client)
    add_executable(tcp_${role} ${role}.cpp)
    target_link_libraries(tcp_${role} PRIVATE ws2_32)
endforeach()
