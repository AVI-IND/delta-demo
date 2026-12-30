#include <algorithm>
#include <cstddef>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using Link = std::pair<int, int>;

// Sensors are numbered 0 to n-1. All gateways transmit at time zero.
int broadcastTime(int n, const std::vector<Link>& links, const std::vector<int>& gateways) {
    std::vector<std::vector<int>> neighbors(n);
    for (const auto& [u, v] : links) {
        neighbors[u].push_back(v);
        neighbors[v].push_back(u);
    }

    std::queue<int> pending;
    std::vector<int> distance(n, -1);
    for (int gateway : gateways) {
        if (distance[gateway] == -1) {
            distance[gateway] = 0;
            pending.push(gateway);
        }
    }

    while (!pending.empty()) {
        const int u = pending.front();
        pending.pop();
        for (int v : neighbors[u]) {
            if (distance[v] != -1) continue;
            // The first arrival is the shortest path from any gateway.
            distance[v] = distance[u] + 1;
            pending.push(v);
        }
    }

    int seconds = 0;
    for (int d : distance) {
        if (d == -1) return -1;
        seconds = std::max(seconds, d);
    }
    return seconds;
}

int main() {
    struct Test {
        int n;
        std::vector<Link> links;
        std::vector<int> gateways;
        int expected;
    };
    const std::vector<Test> tests{
        {0, {}, {}, 0},
        {1, {}, {}, -1},
        {1, {}, {0, 0}, 0},
        {5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}}, {0, 4}, 2},
        {4, {{0, 1}, {2, 3}}, {0}, -1},
        {4, {{0, 1}, {2, 3}}, {1, 2}, 1},
        {3, {}, {0, 1, 2}, 0},
        {4, {{0, 1}, {1, 2}, {2, 0}, {2, 3}}, {0}, 2},
        {3, {{1, 0}, {1, 0}, {1, 1}, {1, 2}}, {0}, 2},
    };
    for (std::size_t i = 0; i < tests.size(); ++i) {
        const auto& test = tests[i];
        const int actual = broadcastTime(test.n, test.links, test.gateways);
        if (actual != test.expected) {
            std::cerr << "Case " << i + 1 << ": expected " << test.expected
                      << ", got " << actual << '\n';
            return 1;
        }
    }
    std::cout << tests.size() << " cases passed\n";
    return 0;
}
