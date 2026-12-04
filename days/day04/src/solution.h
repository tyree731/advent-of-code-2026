#pragma once

#include <cstddef>
#include <string_view>

bool is_subsequence(const std::string_view &sub, const std::string_view &str);

size_t solve_line(std::string_view line, int part);
