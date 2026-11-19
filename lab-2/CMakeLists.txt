cmake_minimum_required(VERSION 3.16)

project(lab2 LANGUAGES CXX)

find_package(Threads REQUIRED)

add_executable(lab2 exercise.cpp)
add_executable(lab2_without_mutex exercise.cpp)
target_compile_definitions(lab2_without_mutex PRIVATE WITHOUT_MUTEX)

foreach(exercise IN ITEMS lab2 lab2_without_mutex)
    target_compile_features(${exercise} PRIVATE cxx_std_20)
    set_target_properties(${exercise} PROPERTIES CXX_EXTENSIONS OFF)
    target_link_libraries(${exercise} PRIVATE Threads::Threads)
endforeach()
