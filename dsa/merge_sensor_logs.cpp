#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <queue>
#include <tuple>
#include <vector>

using Logs = std::vector<std::vector<std::int64_t>>;
// Lexicographic order gives the timestamp, sensor and offset tie-breaks.
using Event = std::tuple<std::int64_t, std::size_t, std::size_t>;

std::vector<Event> mergeLogs(const Logs& logs) {
    std::priority_queue<Event, std::vector<Event>, std::greater<Event>> ready;
    for (std::size_t sensor = 0; sensor < logs.size(); ++sensor) {
        if (!logs[sensor].empty()) {
            ready.emplace(logs[sensor][0], sensor, 0);
        }
    }

    std::vector<Event> result;
    while (!ready.empty()) {
        const auto [time, sensor, offset] = ready.top();
        ready.pop();
        result.emplace_back(time, sensor, offset);

        // Only this sensor's first unread event has changed.
        const auto next = offset + 1;
        if (next < logs[sensor].size()) {
            ready.emplace(logs[sensor][next], sensor, next);
        }
    }
    return result;
}

int main() {
    struct Test {
        Logs logs;
        std::vector<Event> expected;
    };
    const std::vector<Test> tests{
        {{}, {}},
        {{{}, {}, {}}, {}},
        {{{4, 4}}, {{4, 0, 0}, {4, 0, 1}}},
        {{{2, 6}, {}, {1, 6}}, {{1, 2, 0}, {2, 0, 0}, {6, 0, 1}, {6, 2, 1}}},
        {{{5, 5}, {5}}, {{5, 0, 0}, {5, 0, 1}, {5, 1, 0}}},
        {{{}, {0, 9, 12}, {3}}, {{0, 1, 0}, {3, 2, 0}, {9, 1, 1}, {12, 1, 2}}},
        {{{5000000000LL}, {1}}, {{1, 1, 0}, {5000000000LL, 0, 0}}},
    };
    for (std::size_t i = 0; i < tests.size(); ++i) {
        if (mergeLogs(tests[i].logs) != tests[i].expected) {
            std::cerr << "Case " << i + 1 << " failed\n";
            return 1;
        }
    }
    std::cout << tests.size() << " cases passed\n";
    return 0;
}
