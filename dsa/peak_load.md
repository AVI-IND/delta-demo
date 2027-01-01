# 08 · Peak simultaneous transmissions (Medium)

A receiver logs up to 200,000 transmissions in arbitrary order. Each
pair `[start, end)` means the transmitter is active at `start` and stops
just before `end`. Times are integer microseconds with
`0 <= start < end <= 10^12`. Identical records represent separate signals.

Return the maximum number of simultaneous signals and the **earliest**
time that count occurs. Return `(0, -1)` for an empty log.

| Intervals | Result | Reason |
| --- | --- | --- |
| `[(6,9), (1,5), (3,7), (5,8)]` | `(3,6)` | At 6, the signals that started at 3, 5 and 6 overlap. |
| `[(1,4), (4,7)]` | `(1,1)` | At 4, one signal replaces the other. |
| `[(0,10), (1,3), (4,9)]` | `(2,1)` | The peak occurs at both 1 and 4. Keep the first. |

## Run the [C++17 solution and tests](peak_load.cpp)

From the repository root, run

```sh
g++ -std=c++17 -Wall -Wextra -pedantic dsa/peak_load.cpp -o peak_test
./peak_test
```

Expected output is `8 cases passed`.

## Sweep the event times

Exercise 07 merged sorted streams. Here the input is unsorted, but the
only moments when the count can change are the endpoints. Emit a pair
`(time, +1)` for each start and `(time, -1)` for each end, then sort.

C++ compares pairs by time and then by change. At the same timestamp,
all departures happen before arrivals. This avoids a false peak when
one transmission stops exactly as another starts. After all events at
a timestamp, the running count equals the number of active signals.
Within a timestamp the count first falls and then rises, so checking
after every event cannot introduce a larger intermediate peak.

Update the best answer only when the count strictly increases beyond
the previous record. This keeps the earliest time on ties.

**Complexity.** Sorting 2n events takes O(n log n) time and storing them
takes O(n) extra space, independent of the gaps between timestamps.

**Practice.** If both endpoints were inclusive, which events should
come first at a shared timestamp?
