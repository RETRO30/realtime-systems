cmake_minimum_required(VERSION 3.16)

project(lab5 LANGUAGES CXX)

find_package(Threads REQUIRED)

add_executable(lab5 main.cpp)
target_compile_features(lab5 PRIVATE cxx_std_20)
set_target_properties(lab5 PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(lab5 PRIVATE Threads::Threads)
