# 09 · When can all sensors communicate? (Medium)

A field team installs `n` sensors numbered from `0` to `n - 1`. Each log
entry `(time, u, v)` opens a permanent two-way link between sensors `u`
and `v`. Sensors can relay messages through other sensors.

The log arrives out of order. Return the earliest timestamp when every
sensor can reach every other sensor, or `-1` if this never happens.
A single sensor is connected at time `0`.

There are 1 to 100,000 sensors and up to 200,000 entries. Times are
integers from 0 to 10^12. All IDs are valid. Entries can share a time,
repeat a link or connect a sensor to itself.

| Sensors | Log | Answer |
| --- | --- | --- |
| 4 | `[(9,1,2), (2,0,1), (5,2,3), (3,1,0)]` | `9` |
| 3 | `[(4,0,1), (4,1,2)]` | `4` |
| 4 | `[(1,0,1), (2,1,2), (3,2,0)]` | `-1` |

In the first log, time 2 joins 0 and 1. Time 3 repeats that link in
reverse. At time 5 there are two groups, `{0,1}` and `{2,3}`. The link
from 1 to 2 at time 9 finally joins them. In the last log, sensor 3
stays isolated even though there are three links.

## Run the [C++17 solution and tests](first_connected.cpp)

From the repository root, run

```sh
g++ -std=c++17 -Wall -Wextra -pedantic dsa/first_connected.cpp -o connected_test
./connected_test
```

Expected output is `9 cases passed`.

## Track connected groups with Union-Find

Sort by time as in exercise 08. A fresh breadth-first search after every
link would revisit old paths. Since links stay open, we can remember
which sensors already communicate using a disjoint-set forest.

1. Start with one group per sensor. Each sensor is its own root.
2. Find the two roots for each link. Equal roots mean a path already
   exists, so the group count stays unchanged.
3. Otherwise attach the smaller tree under the larger root and subtract
   one group. During root lookups, point each visited node to its
   grandparent to make future lookups faster.

After each entry, two sensors share a root exactly when the processed
links give them a path. A new link can only join its endpoints' groups.
So the first time one group remains is the earliest possible answer.
Tied entries can be processed in any order because every merge in that
batch has the same timestamp.

**Complexity.** For n sensors and m entries, initialization takes O(n),
sorting takes O(m log m), and all Union-Find operations together take
O(m α(n)) amortized time. The inverse Ackermann function α grows very
slowly. Extra space is O(n + m), including the copy of the log for sorting.

**Practice.** What would you change to return the first time at most
`k` groups remain? Consider `k = n` before processing any links.
