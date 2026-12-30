# 06 · Broadcast a sensor update (Medium)

A network has `n` sensors numbered from 0 to `n - 1`. Some are gateways
that already hold an update at second zero. Each informed sensor forwards
the update to **all** its neighbors simultaneously. Every bidirectional
link takes one second.

Return the earliest second when every sensor has the update, or `-1` if
any sensor is unreachable. An empty network takes zero seconds. Assume
valid sensor IDs, up to 100,000 sensors and gateway entries, and up to
200,000 links. Repeated links and gateway IDs are allowed.

| Sensors | Links | Gateways | Seconds |
| --- | --- | --- | --- |
| 5 | (0,1), (1,2), (2,3), (3,4) | 0, 4 | 2 |
| 4 | (0,1), (2,3) | 0 | -1 |
| 4 | (0,1), (2,3) | 1, 2 | 1 |

On the five-sensor chain, sensors 1 and 3 receive the update at second 1.
Both forward it to sensor 2 at second 2. Record that arrival only once.

## Run the [C++17 solution and tests](sensor_broadcast.cpp)

From the repository root, run

```sh
g++ -std=c++17 -Wall -Wextra -pedantic dsa/sensor_broadcast.cpp -o broadcast_test
./broadcast_test
```

Expected output is `9 cases passed`.

## Why one breadth-first search is enough

The cooldown exercise processed slots in a known order. A network can
contain cycles, so process sensors in order of arrival instead.

1. Set every distance to -1. Mark each distinct gateway with distance 0
   and enqueue all of them before exploring any links.
2. Remove the front sensor. Assign each unseen neighbor its distance plus
   one and mark it immediately when enqueuing it.
3. If any distance is still -1, return -1. Otherwise take the maximum
   distance, since the last arrival determines when the broadcast finishes.

The FIFO queue processes the entire current layer before the next layer.
A shorter route to a newly discovered sensor would have come through an
earlier layer and already reached it. Each distance therefore measures
the fewest hops from **any** gateway.

For n sensors, m links and g gateway entries, time is O(n + m + g).
Each sensor enters the queue at most once and each link is examined in both
directions. The adjacency list, queue and distances use O(n + m) space.

**Practice.** What would change if each link had its own positive delay?
