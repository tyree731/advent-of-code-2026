#include "solution.h"

#include <map>
#include <string_view>

const char kWildcard = '?';

bool is_subsequence(const std::string_view &sub, const std::string_view &str) {
  const auto str_size = str.size();
  const auto sub_size = sub.size();
  if (sub_size > str_size) {
    return false;
  }
  if (sub_size <= 0) {
    return false;
  }
  if (str_size <= 0) {
    return false;
  }

  const auto &loop_count = (str_size + sub_size - 1) / sub_size;
  std::map<size_t, char> wildcard_map;
  for (size_t i = 1; i < loop_count; ++i) {
    const std::string_view slice = str.substr(sub.size() * i, sub.size());
    for (int j = 0; j < slice.size(); ++j) {
      if (slice[j] == kWildcard) {
        continue;
      }
      if (sub[j] == kWildcard) {
        auto it = wildcard_map.find(j);
        if (it == wildcard_map.end()) {
          wildcard_map[j] = slice[j];
          continue;
        }
        if (it->second != slice[j]) {
          return false;
        }
        continue;
      }
      if (slice[j] != sub[j]) {
        return false;
      }
    }
  }
  return true;
}

size_t solve_line(const std::string_view line, int part) {
  for (size_t i = 1; i < line.size(); ++i) {
    std::string_view sub = line.substr(0, i);
    if (is_subsequence(sub, line)) {
      return i;
    }
  }
  return line.size();
}
