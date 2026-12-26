#include <algorithm>
#include <cstddef>
#include <iostream>
#include <unordered_map>
#include <vector>

// Return the longest contiguous run containing at most k different IDs.
std::size_t longestRun(const std::vector<int>& ids, std::size_t k) {
    if (k == 0) {
        return 0;
    }

    std::unordered_map<int, std::size_t> counts;
    std::size_t left = 0;
    std::size_t best = 0;
    for (std::size_t right = 0; right < ids.size(); ++right) {
        ++counts[ids[right]];
        while (counts.size() > k) {
            auto outgoing = counts.find(ids[left]);
            // An ID stops counting only when its last copy leaves the window.
            if (--outgoing->second == 0) {
                counts.erase(outgoing);
            }
            ++left;
        }
        best = std::max(best, right - left + 1);
    }
    return best;
}

int main() {
    struct Test {
        std::vector<int> ids;
        std::size_t k;
        std::size_t expected;
    };
    const std::vector<Test> tests{
        {{}, 2, 0},
        {{5, 5}, 0, 0},
        {{7}, 1, 1},
        {{7, 7, 2, 7, 3, 3, 3, 7}, 2, 5},
        {{1, 2, 1, 3}, 2, 3},
        {{-4, 0, -4, 0}, 2, 4},
        {{1, 2, 2, 2, 1}, 1, 3},
        {{9, 8, 7}, 10, 3},
        {std::vector<int>(100000, 42), 1, 100000},
    };
    for (std::size_t i = 0; i < tests.size(); ++i) {
        const auto& test = tests[i];
        const auto actual = longestRun(test.ids, test.k);
        if (actual != test.expected) {
            std::cerr << "Case " << i + 1 << ": expected " << test.expected
                      << ", got " << actual << '\n';
            return 1;
        }
    }
    std::cout << tests.size() << " cases passed\n";
    return 0;
}
