cmake_minimum_required(VERSION 3.16)

project(lab4 LANGUAGES CXX)

find_package(Threads REQUIRED)

add_executable(lab4 main.cpp)
target_compile_features(lab4 PRIVATE cxx_std_20)
set_target_properties(lab4 PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(lab4 PRIVATE Threads::Threads)
