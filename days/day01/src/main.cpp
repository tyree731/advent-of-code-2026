#include "aoc-common/input.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <map>

int64_t multiply(std::vector<int64_t> items) {
    int64_t result = 1;
    for (auto item : items) {
        result *= item;
    }
    return result;
}

typedef std::pair<int64_t, int64_t> item_count_t;

int main(int argc, char** argv) {
    int part = 1;
    const auto& part_arg = parse_part(argc, argv);
    if (part_arg) {
        part = *part_arg;
    }

    const auto& input = read_all(std::cin);
    const auto& lines = split_lines(input);
    const auto& nums = parse_ints(lines);
    if (!nums) {
        std::println("error: day1: input contained a line that isn't an integer");
        return EXIT_FAILURE;
    } else if (nums->size() < 3) {
        std::println("error: day1: fewer than 3 numbers");
        return EXIT_FAILURE;
    }

    std::map<int64_t, int64_t> items_counts = {};
    for (const auto& num : *nums) {
        items_counts[num]++;
    }
    std::vector<item_count_t> items_counts_vec;
    items_counts_vec.reserve(items_counts.size());
    for (const auto& item_count : items_counts) {
        items_counts_vec.push_back(item_count);
    }

    std::sort(items_counts_vec.begin(), items_counts_vec.end(), [&part](item_count_t l, item_count_t r) {
        if (part == 1) {
            return l.second > r.second;
        }
        return l.second < r.second;
    });

    std::vector<int64_t> top_3;
    for (int i = 0; i < 3; ++i) {
        top_3.push_back(items_counts_vec[i].first);
    }

    std::println("{}", multiply(top_3));
    return EXIT_SUCCESS;
}
