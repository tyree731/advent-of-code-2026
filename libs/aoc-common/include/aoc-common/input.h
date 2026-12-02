#pragma once

#include <cstdint>
#include <istream>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

// Trim newline characters from the end of a string
std::string trim_newlines(std::string input);

// Get `--part <1/2>` from argv
std::optional<int> parse_part(int argc, char **argv);

// Reads everything remaining in `in`.
std::string read_all(std::istream &in);

// Splits text into lines. The views point into `input`, which must outlive
// them.
std::vector<std::string_view> split_lines(std::string_view input);

// Parses each line as an integer; returns nullopt if any line isn't exactly one
// integer.
std::optional<std::vector<int64_t>>
parse_ints(const std::vector<std::string_view> &input_lines);
