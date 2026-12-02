#include "aoc-common/input.h"
#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <ranges>

constexpr std::string pattern = "roygbv";

constexpr std::vector<std::vector<size_t>>
build_jump_table(const std::string &pattern) {
  std::vector<std::vector<size_t>> jump_table;
  if (pattern.empty()) {
    return jump_table;
  }

  jump_table.resize(static_cast<size_t>('z'));
  for (auto &row : jump_table) {
    row.resize(static_cast<size_t>('z'));
  }
  const auto &psize = pattern.size();
  for (auto i : std::views::iota(0UZ, psize)) {
    for (auto j : std::views::iota(i + 1, psize) | std::views::reverse) {
      const auto jump = j - i;
      jump_table[static_cast<size_t>(pattern[i])]
                [static_cast<size_t>(pattern[j])] = jump;
    }
    for (auto j : std::views::iota(0UZ, i) | std::views::reverse) {
      const auto jump = psize - (i - j);
      jump_table[static_cast<size_t>(pattern[i])]
                [static_cast<size_t>(pattern[j])] = jump;
    }
  }
  return jump_table;
}

int main(int argc, char **argv) {
  int part = 1;
  if (auto part_arg = parse_part(argc, argv); part_arg) {
    part = *part_arg;
  }

  auto program = read_all(std::cin);
  if (program.ends_with('\n')) {
    program.resize(program.size() - 1);
  }
  const auto &jump_table = build_jump_table(pattern);

  if (part == 2) {
    std::ranges::sort(program, [&jump_table](char i, char j) {
      const size_t i_distance = jump_table[static_cast<size_t>('r')][i];
      const size_t j_distance = jump_table[static_cast<size_t>('r')][j];
      return i_distance > j_distance;
    });
  }

  size_t total_steps = 0;
  char position = 'r';
  for (auto instruction : program) {
    total_steps += jump_table[static_cast<size_t>(position)]
                             [static_cast<size_t>(instruction)];
    position = instruction;
  }

  std::println("{}", total_steps);
  return EXIT_SUCCESS;
}
