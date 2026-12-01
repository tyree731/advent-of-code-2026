cmake_minimum_required(VERSION 3.23)
project(aoc-common CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(aoc-common src/input.cpp)
target_include_directories(aoc-common PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)

install(TARGETS aoc-common)
install(DIRECTORY include/ DESTINATION include)
