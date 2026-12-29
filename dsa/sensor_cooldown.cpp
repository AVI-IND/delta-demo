#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

struct Sample {
    int score;
    std::size_t cooldown;  // Number of subsequent slots blocked if selected.
};

std::int64_t bestScore(const std::vector<Sample>& samples) {
    const auto n = samples.size();
    // best[i] is the maximum score if the sensor is ready at slot i.
    std::vector<std::int64_t> best(n + 1, 0);
    for (std::size_t end = n; end > 0; --end) {
        const auto i = end - 1;
        const auto next = end + std::min(samples[i].cooldown, n - end);
        const auto take = samples[i].score + best[next];
        const auto skip = best[i + 1];
        best[i] = std::max(take, skip);
    }
    return best[0];
}

int main() {
    struct Test {
        std::vector<Sample> samples;
        std::int64_t expected;
    };
    const std::vector<Test> tests{
        {{}, 0},
        {{{5, 100}}, 5},
        {{{8, 2}, {5, 0}, {5, 0}, {4, 0}}, 14},
        {{{4, 1}, {5, 1}, {4, 0}}, 8},
        {{{0, 2}, {0, 1}, {0, 0}}, 0},
        {{{2, 10}, {9, 10}, {4, 10}}, 9},
        {{{6, 1}, {3, 0}, {6, 1}, {3, 0}}, 12},
        {{{3, 1}, {3, 0}, {7, 0}}, 10},
        {std::vector<Sample>(100000, {1000000000, 0}), 100000000000000LL},
    };
    for (std::size_t i = 0; i < tests.size(); ++i) {
        const auto actual = bestScore(tests[i].samples);
        if (actual != tests[i].expected) {
            std::cerr << "Case " << i + 1 << ": expected " << tests[i].expected
                      << ", got " << actual << '\n';
            return 1;
        }
    }
    std::cout << tests.size() << " cases passed\n";
    return 0;
}
