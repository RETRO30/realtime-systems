cmake_minimum_required(VERSION 3.16)

project(lab6 LANGUAGES CXX)

foreach(exercise IN ITEMS exercise-1 exercise-2-progress-bar)
    add_executable(${exercise} ${exercise}.cpp)
    target_compile_features(${exercise} PRIVATE cxx_std_20)
    set_target_properties(${exercise} PROPERTIES CXX_EXTENSIONS OFF)
endforeach()
