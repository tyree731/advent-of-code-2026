cmake_minimum_required(VERSION 3.23)
project(day02 CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(aoc-common REQUIRED)

add_executable(day02 src/main.cpp)
target_link_libraries(day02 PRIVATE aoc-common::aoc-common)
