#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

using Interval = std::pair<std::int64_t, std::int64_t>;
using Peak = std::pair<int, std::int64_t>;  // Count, earliest time.

// Every transmission is active on [start, end), with start < end.
Peak peakLoad(const std::vector<Interval>& transmissions) {
    std::vector<std::pair<std::int64_t, int>> events;
    events.reserve(2 * transmissions.size());
    for (const auto& [start, end] : transmissions) {
        events.emplace_back(start, 1);
        events.emplace_back(end, -1);
    }
    // Pair ordering puts ends (-1) before starts (+1) at equal times.
    std::sort(events.begin(), events.end());

    Peak best{0, -1};
    int active = 0;
    for (const auto& [time, change] : events) {
        active += change;
        if (active > best.first) {
            best = {active, time};
        }
    }
    return best;
}

int main() {
    struct Test {
        std::vector<Interval> transmissions;
        Peak expected;
    };
    const std::vector<Test> tests{
        {{}, {0, -1}},
        {{{0, 1}}, {1, 0}},
        {{{1, 4}, {4, 7}}, {1, 1}},
        {{{6, 9}, {1, 5}, {3, 7}, {5, 8}}, {3, 6}},
        {{{2, 8}, {2, 8}, {2, 8}}, {3, 2}},
        {{{0, 10}, {1, 3}, {4, 9}}, {2, 1}},
        {{{1, 3}, {2, 3}, {3, 8}, {3, 5}}, {2, 2}},
        {{{0, 6000000000LL}, {5000000000LL, 6000000000LL}}, {2, 5000000000LL}},
    };
    for (std::size_t i = 0; i < tests.size(); ++i) {
        const auto actual = peakLoad(tests[i].transmissions);
        if (actual != tests[i].expected) {
            std::cerr << "Case " << i + 1 << " returned " << actual.first
                      << " at " << actual.second << '\n';
            return 1;
        }
    }
    std::cout << tests.size() << " cases passed\n";
    return 0;
}
