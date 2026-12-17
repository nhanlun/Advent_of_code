
cmake_minimum_required(VERSION 3.20)

project(AdventOfCode_2024)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS true)

add_executable(day01 day01.cpp)
add_executable(day02 day02.cpp)
add_executable(day04 day04.cpp)
add_executable(day07 day07.cpp)
add_executable(day23 day23.cpp)
