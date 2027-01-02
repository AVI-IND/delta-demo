#include <algorithm>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <vector>

struct Link {
    std::int64_t time;
    int u;
    int v;
};

class DisjointSet {
    std::vector<int> parent;
    std::vector<int> size;

    int root(int node) {
        // Shorten the path by skipping one level on each step.
        while (parent[node] != node) {
            parent[node] = parent[parent[node]];
            node = parent[node];
        }
        return node;
    }

public:
    explicit DisjointSet(int n) : parent(n), size(n, 1) {
        std::iota(parent.begin(), parent.end(), 0);
    }

    bool unite(int u, int v) {
        int a = root(u);
        int b = root(v);
        if (a == b) {
            return false;
        }
        if (size[a] < size[b]) {
            std::swap(a, b);
        }
        parent[b] = a;
        size[a] += size[b];
        return true;
    }
};

std::int64_t firstConnected(int n, std::vector<Link> links) {
    if (n == 1) {
        return 0;
    }
    std::sort(links.begin(), links.end(), [](const Link& a, const Link& b) {
        return a.time < b.time;
    });

    DisjointSet groups(n);
    int remaining = n;
    for (const auto& link : links) {
        if (groups.unite(link.u, link.v)) {
            --remaining;
            if (remaining == 1) {
                return link.time;
            }
        }
    }
    return -1;
}

int main() {
    struct Test {
        int sensors;
        std::vector<Link> links;
        std::int64_t expected;
    };
    const std::vector<Test> tests{
        {4, {{9, 1, 2}, {2, 0, 1}, {5, 2, 3}, {3, 1, 0}}, 9},
        {3, {{4, 0, 1}, {4, 1, 2}}, 4},
        {4, {{1, 0, 1}, {2, 1, 2}, {3, 2, 0}}, -1},
        {1, {}, 0},
        {2, {}, -1},
        {2, {{0, 0, 1}}, 0},
        {3, {{1, 0, 0}, {2, 1, 2}, {2, 1, 2}, {8, 0, 2}}, 8},
        {3, {{99, 0, 1}, {6, 0, 2}, {1, 2, 1}}, 6},
        {2, {{1000000000000LL, 1, 0}}, 1000000000000LL},
    };
    for (std::size_t i = 0; i < tests.size(); ++i) {
        const auto& test = tests[i];
        const auto actual = firstConnected(test.sensors, test.links);
        if (actual != test.expected) {
            std::cerr << "Case " << i + 1 << " expected " << test.expected
                      << ", got " << actual << '\n';
            return 1;
        }
    }
    std::cout << tests.size() << " cases passed\n";
    return 0;
}
