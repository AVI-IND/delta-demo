#include <cstddef>
#include <iostream>
#include <stack>
#include <vector>

// For each sample, return the distance to its first strictly higher successor.
std::vector<std::size_t> waitsForHigher(const std::vector<int>& readings) {
    std::vector<std::size_t> waits(readings.size(), 0);
    std::stack<std::size_t> pending;

    for (std::size_t i = 0; i < readings.size(); ++i) {
        // Equal readings stay pending. Both need a strictly higher sample.
        while (!pending.empty() && readings[i] > readings[pending.top()]) {
            const auto earlier = pending.top();
            pending.pop();
            waits[earlier] = i - earlier;
        }
        pending.push(i);
    }
    return waits;
}

int main() {
    struct Test {
        std::vector<int> readings;
        std::vector<std::size_t> expected;
    };
    const std::vector<Test> tests{
        {{}, {}},
        {{7}, {0}},
        {{5, 5, 5}, {0, 0, 0}},
        {{1, 2, 3, 4}, {1, 1, 1, 0}},
        {{4, 3, 2, 1}, {0, 0, 0, 0}},
        {{6, 3, 3, 5, 7}, {4, 2, 1, 1, 0}},
        {{-2, -4, -2, 0}, {3, 1, 1, 0}},
        {{2, 5, 1, 4, 6}, {1, 3, 1, 1, 0}},
    };
    for (std::size_t i = 0; i < tests.size(); ++i) {
        if (waitsForHigher(tests[i].readings) != tests[i].expected) {
            std::cerr << "Case " << i + 1 << " failed\n";
            return 1;
        }
    }
    std::cout << tests.size() << " cases passed\n";
    return 0;
}
