cmake_minimum_required(VERSION 3.22)
project(PrismPatrol)

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(libs/raylib)

add_executable(PrismPatrol main.cpp
        Valkyrie.hpp
        SpriteBuilder.hpp
        EnemySprites.hpp
        Particles.hpp)
target_link_libraries(PrismPatrol PRIVATE raylib)