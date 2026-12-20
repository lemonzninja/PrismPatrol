cmake_minimum_required(VERSION 3.22)
project(PrismPatrol)

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(libs/raylib)

add_executable(Raylibcpptemplit main.cpp
        Valkyrie.hpp)
target_link_libraries(Raylibcpptemplit PRIVATE raylib)