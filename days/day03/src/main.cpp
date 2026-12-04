#include "aoc-common/input.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <ranges>
#include <vector>

const char tree = '#';

struct Point {
  size_t x;
  size_t y;
};

struct ThreeCorners {
  Point tr_point;
  Point bl_point;
  Point br_point;
};

bool in_bounds(Point p, size_t grid_size, size_t line_size) {
  if (p.x < 0 || p.x >= line_size) {
    return false;
  }
  return p.y >= 0 && p.y < grid_size;
}

std::vector<ThreeCorners>
generate_corners(const std::vector<std::string_view> &grid, size_t distance,
                 size_t line_size, size_t x, size_t y, int part) {
  if (part == 1) {
    if ((x + distance) >= line_size || (y + distance) >= line_size) {
      return {};
    }
    const ThreeCorners t = {
        .tr_point =
            {
                .x = x + distance,
                .y = y,
            },
        .bl_point =
            {
                .x = x,
                .y = y + distance,
            },
        .br_point =
            {
                .x = x + distance,
                .y = y + distance,
            },
    };
    return {t};
  }

  const auto &grid_size = grid.size();
  std::vector<ThreeCorners> valid_corners;
  valid_corners.reserve(distance * std::max(line_size, grid_size));
  for (auto i : std::views::iota(0UZ, distance + 1)) {
    for (auto j : std::views::iota(0UZ, distance)) {
      if ((i + j) < distance) {
        continue;
      }
      const Point tr_point = {.x = x + i, .y = y + j};
      if (!in_bounds(tr_point, grid_size, line_size)) {
        break;
      }
      const Point bl_point = {.x = x - j, .y = y + i};
      if (!in_bounds(bl_point, grid_size, line_size)) {
        break;
      }
      const Point br_point = {.x = x + i - j, .y = y + i + j};
      if (in_bounds(br_point, grid_size, line_size)) {
        valid_corners.emplace_back(ThreeCorners{
            .tr_point = tr_point,
            .bl_point = bl_point,
            .br_point = br_point,
        });
      }
      break;
    }
  }
  return valid_corners;
}

int visit(const std::vector<std::string_view> &grid, size_t line_size, size_t i,
          size_t j, int part) {
  if (grid[i][j] != tree) {
    return 0;
  }

  int total_squares = 0;
  for (auto k : std::views::iota(1UZ, std::max(grid.size(), line_size))) {
    const auto &corners = generate_corners(grid, k, line_size, i, j, part);
    if (corners.empty()) {
      continue;
    }
    for (const auto &corner : corners) {
      if (grid[corner.tr_point.x][corner.tr_point.y] != tree) {
        continue;
      }
      if (grid[corner.bl_point.x][corner.bl_point.y] != tree) {
        continue;
      }
      if (grid[corner.br_point.x][corner.br_point.y] == tree) {
        ++total_squares;
      }
    }
  }
  return total_squares;
}

int main(int argc, char **argv) {
  int part = 1;
  if (auto part_arg = parse_part(argc, argv); part_arg) {
    part = *part_arg;
  }

  const auto &input = read_all(std::cin);
  if (input.empty()) {
    std::println(stderr, "error: day3: grid is empty");
    return EXIT_FAILURE;
  }

  const auto &input_lines = split_lines(input);
  if (input_lines.size() <= 1) {
    std::println(stderr, "error: day3: too few lines in grid");
    return EXIT_FAILURE;
  }

  const auto &line_size = input_lines.begin()->size();
  for (const auto &line : input_lines) {
    if (line.size() != line_size) {
      std::println(stderr, "error: day3: grid is not a rectangle");
      return EXIT_FAILURE;
    }
  }

  int total = 0;
  for (auto i : std::views::iota(0UZ, line_size)) {
    for (auto j : std::views::iota(0UZ, input_lines.size())) {
      total += visit(input_lines, line_size, i, j, part);
    }
  }

  std::println("{}", total);
  return EXIT_SUCCESS;
}
