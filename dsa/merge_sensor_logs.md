# 07 · Merge timestamped sensor logs (Medium)

Each sensor keeps a log of nondecreasing 64-bit timestamps. Combine up to
100,000 logs containing at most 200,000 events in total. Preserve every
event, including duplicates. A sensor can have an empty log.

Return triples `(timestamp, sensor ID, offset)` ordered by time, breaking
ties by smaller sensor ID and then by earlier offset in that log. Both
indices start at zero.

| Logs | Merged events |
| --- | --- |
| `[[2, 6], [], [1, 6]]` | `[(1,2,0), (2,0,0), (6,0,1), (6,2,1)]` |
| `[[5, 5], [5]]` | `[(5,0,0), (5,0,1), (5,1,0)]` |

**Try it first.** After emitting the first 5 in the second example,
why should the next event also come from sensor 0?

## Run the [C++17 solution and tests](merge_sensor_logs.cpp)

From the repository root, run

```sh
g++ -std=c++17 -Wall -Wextra -pedantic dsa/merge_sensor_logs.cpp -o merge_test
./merge_test
```

Expected output is `7 cases passed`.

## Why a min-heap works

In exercise 06, a FIFO queue kept arrivals in order because each hop
took one second. Here a sensor can report twice before another reports
once. A priority queue chooses the earliest available event.

1. Insert the first event from each nonempty log into a min-heap.
2. Copy the smallest triple before popping it. Append it to the output.
3. Insert the next event from that same sensor, if one exists.

The heap holds exactly the first unread event of each unfinished log.
All later events in that log must sort after its head, even for equal
timestamps, because offsets increase. So the smallest head is the next
event in the entire timeline. C++ tuple comparison applies the three
ordering rules in sequence.

For k logs, n total events and h nonempty logs, the initial scan costs
O(k). Each event enters and leaves the heap once. Total time is
O(k + n log(h + 1)) and auxiliary space is O(h), excluding the O(n)
output.

**Practice.** If the display needs only the first 20 events, how would
you avoid processing the rest?
