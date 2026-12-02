#include "aoc-common/input.h"

#include <charconv>
#include <cstdint>
#include <optional>
#include <ranges>
#include <sstream>
#include <string>
#include <system_error>
#include <string_view>
#include <vector>

std::string trim_newlines(std::string input) {
    const auto last_one = input.find_last_not_of("\r\n");
    if (last_one == std::string::npos) {
        return std::move(input);
    }
    input.resize(input.find_last_not_of("\r\n") + 1);
    return std::move(input);
}

std::optional<int> parse_part(int argc, char** argv) {
    std::vector<std::string_view> args(argv + 1, argv + argc);
    auto it = std::ranges::find(args, "--part");
    if (it == args.end()) return 1;
    if (std::next(it) == args.end()) return std::nullopt;
    std::string_view value = *std::next(it);
    if (value == "1") return 1;
    if (value == "2") return 2;
    return std::nullopt;
}

std::string read_all(std::istream& in) {
    std::ostringstream out;
    out << in.rdbuf();
    return std::move(out).str();
}

std::vector<std::string_view> split_lines(std::string_view input) {
    if (input.ends_with('\n')) {
        input.remove_suffix(1);  // avoid an empty last line
    }
    std::vector<std::string_view> lines;
    for (auto part : input | std::views::split('\n')) {
        std::string_view line(part.begin(), part.end());
        if (line.ends_with('\r')) {
            line.remove_suffix(1);
        }
        lines.push_back(line);
    }
    return lines;
}

std::optional<std::vector<int64_t>> parse_ints(const std::vector<std::string_view>& input_lines) {
    std::vector<int64_t> ints;
    ints.reserve(input_lines.size());
    for (const auto& line : input_lines) {
        int64_t i;
        const char* end = line.data() + line.size();
        auto [ptr, ec] = std::from_chars(line.data(), end, i);
        if (ec != std::errc{} || ptr != end) {
            return std::nullopt;
        }
        ints.push_back(i);
    }
    return ints;
}
