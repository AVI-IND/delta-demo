#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <vector>

// Count non-empty contiguous subarrays with sum equal to target.
std::int64_t countSubarrays(const std::vector<int>& values, int target) {
    // The empty prefix lets a match start at the first element.
    std::unordered_map<std::int64_t, std::int64_t> frequency{{0, 1}};
    std::int64_t prefix = 0;
    std::int64_t count = 0;
    for (int value : values) {
        prefix += value;
        // Only earlier prefixes qualify. Inserting first would count an
        // empty subarray at every position when the target is zero.
        auto it = frequency.find(prefix - target);
        if (it != frequency.end()) {
            count += it->second;
        }
        ++frequency[prefix];
    }
    return count;
}

int main() {
    struct Test {
        std::vector<int> values;
        int target;
        std::int64_t expected;
    };
    const std::vector<Test> tests{
        {{1, -1, 2, 3}, 2, 2},
        {{1, 1, 1}, 2, 2},
        {{-2, 1, -1}, -2, 2},
        {{0, 0, 0}, 0, 6},
        {{1, 2, 3}, 7, 0},
        {{}, 0, 0},
        {{1000000000, 1000000000, 1000000000, -1}, -1, 1},
        {std::vector<int>(100000, 0), 0, 5000050000LL},
    };
    int number = 0;
    for (const auto& test : tests) {
        ++number;
        const auto actual = countSubarrays(test.values, test.target);
        if (actual != test.expected) {
            std::cerr << "Case " << number << ": expected " << test.expected
                      << ", got " << actual << '\n';
            return 1;
        }
    }
    std::cout << tests.size() << " cases passed\n";
    return 0;
}
