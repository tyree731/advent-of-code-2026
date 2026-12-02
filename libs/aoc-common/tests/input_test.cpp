#include "aoc-common/input.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

TEST_CASE("split_lines: drops the trailing newline and keeps blank lines") {
  auto lines = split_lines("a\n\nb\n");
  REQUIRE(lines.size() == 3);
  CHECK(lines[0] == "a");
  CHECK(lines[1] == "");
  CHECK(lines[2] == "b");
}

TEST_CASE("trim_newlines: test cases") {
  auto [input, expected] = GENERATE(
      table<std::string, std::string>({{"a\r\n\r\nb\r\n\n", "a\r\n\r\nb"},
                                       {"abc", "abc"},
                                       {"abc\r\n", "abc"},
                                       {"\rabc", "\rabc"},
                                       {"", ""}}));
  CAPTURE(input);
  CHECK(trim_newlines(input) == expected);
}
