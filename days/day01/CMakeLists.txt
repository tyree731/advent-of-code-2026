cmake_minimum_required(VERSION 3.23)
project(day01 CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(aoc-common REQUIRED)

add_executable(day01 src/main.cpp)
target_link_libraries(day01 PRIVATE aoc-common::aoc-common)
