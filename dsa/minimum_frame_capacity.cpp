#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <vector>

// Blocks arrive in order and cannot be split. Each frame holds a contiguous
// group of blocks. Find the smallest capacity that fits the frame budget.
// Preconditions: all block sizes are positive and maxFrames >= 1.
bool fits(const std::vector<int>& blocks, std::size_t maxFrames,
          std::int64_t capacity) {
    std::size_t frames = 1;
    std::int64_t used = 0;
    for (int bytes : blocks) {
        if (bytes > capacity) {
            return false;
        }
        if (used + bytes > capacity) {
            if (++frames > maxFrames) {
                return false;
            }
            used = 0;
        }
        used += bytes;
    }
    return true;
}

std::int64_t minimumCapacity(const std::vector<int>& blocks, std::size_t maxFrames) {
    if (blocks.empty()) {
        return 0;
    }
    std::int64_t low = *std::max_element(blocks.begin(), blocks.end());
    std::int64_t high = std::accumulate(blocks.begin(), blocks.end(), std::int64_t{0});
    while (low < high) {
        const auto mid = low + (high - low) / 2;
        if (fits(blocks, maxFrames, mid)) {
            high = mid;  // This capacity might already be the minimum.
        } else {
            low = mid + 1;
        }
    }
    return low;
}

int main() {
    struct Test {
        std::vector<int> blocks;
        std::size_t maxFrames;
        std::int64_t expected;
    };
    const std::vector<Test> tests{
        {{}, 3, 0},
        {{9}, 1, 9},
        {{4, 2, 7, 3, 5}, 3, 8},
        {{4, 4, 2, 2}, 2, 8},
        {{5, 5, 5, 5}, 2, 10},
        {{2, 3, 1}, 6, 3},
        {{1, 8, 1}, 3, 8},
        {{1000000000, 1000000000, 1000000000}, 1, 3000000000LL},
    };
    for (std::size_t i = 0; i < tests.size(); ++i) {
        const auto& test = tests[i];
        const auto actual = minimumCapacity(test.blocks, test.maxFrames);
        if (actual != test.expected) {
            std::cerr << "Case " << i + 1 << ": expected " << test.expected
                      << ", got " << actual << '\n';
            return 1;
        }
    }
    std::cout << tests.size() << " cases passed\n";
    return 0;
}
