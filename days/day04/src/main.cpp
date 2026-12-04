#include "aoc-common/input.h"
#include "solution.h"
#include <cstdlib>
#include <iostream>
#include <map>
#include <print>

int main(int argc, char **argv) {
  int part = 1;
  if (auto part_arg = parse_part(argc, argv); part_arg) {
    part = *part_arg;
  }

  auto input = read_all(std::cin);
  std::vector<std::string_view> lines;
  if (part == 1) {
      lines = split_lines(input);
  } else {
      std::erase_if(input, [](char c) { return c == '\n' || c == '\r';});
      lines.emplace_back(std::move(input));
  }
  size_t total = 0;
  for (const auto &line : lines) {
    auto count = solve_line(line, part);
    total += count;
    std::println("{} => {}", line, count);
  }
  std::println("{}", total);
  return EXIT_SUCCESS;
}
