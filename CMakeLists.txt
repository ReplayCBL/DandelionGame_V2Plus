cmake_minimum_required(VERSION 3.26)
project(DandelionGame_V2Plus)

set(CMAKE_CXX_STANDARD 17)

find_package(SDL3 REQUIRED)

add_executable(DandelionGame_V2Plus
        main.cpp
        Cell.cpp
        Board.cpp
        Game.cpp
)

target_link_libraries(DandelionGame_V2Plus PRIVATE SDL3::SDL3)