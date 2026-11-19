cmake_minimum_required(VERSION 3.16)

project(lab1 LANGUAGES CXX)

find_package(Threads REQUIRED)

foreach(exercise IN ITEMS exercise-1.1 exercise-1.2 exercise-1.3)
    add_executable(${exercise} ${exercise}.cpp)
    target_compile_features(${exercise} PRIVATE cxx_std_20)
    set_target_properties(${exercise} PROPERTIES CXX_EXTENSIONS OFF)
endforeach()

target_link_libraries(exercise-1.3 PRIVATE Threads::Threads)
