cmake_minimum_required(VERSION 3.23)
project(aoc-common CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(BUILD_TESTING "Build the unit tests" ON)
if(BUILD_TESTING)
  enable_testing()
  find_package(Catch2 3 REQUIRED)
  add_executable(aoc-common-tests tests/input_test.cpp)
  target_link_libraries(aoc-common-tests PRIVATE aoc-common Catch2::Catch2WithMain)
  include(Catch)
  catch_discover_tests(aoc-common-tests)   # registers each TEST_CASE with CTest
endif()

add_library(aoc-common src/input.cpp)
target_include_directories(aoc-common PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)

install(TARGETS aoc-common)
install(DIRECTORY include/ DESTINATION include)
