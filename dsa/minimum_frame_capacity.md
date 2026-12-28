# 04 · Minimum frame capacity (Medium)

A sensor sends a log in at most `k` frames. Each entry in `blocks` is the
size of one indivisible block in bytes. Preserve arrival order, so each
frame carries a contiguous group of blocks. All frames share one capacity.

Find the **smallest capacity** that can send the entire log. An empty log
needs zero bytes. There are at most 100,000 blocks, each between 1 and
1,000,000,000 bytes, and `k` is a positive integer.

| Blocks | k | Minimum capacity | One valid grouping |
| --- | --- | --- | --- |
| `[4, 2, 7, 3, 5]` | 3 | 8 | `[4, 2] [7] [3, 5]` |
| `[4, 4, 2, 2]` | 2 | 8 | `[4, 4] [2, 2]` |

**Try it first.** In the second example, the average load is 6. Why would
a capacity of 6 require three frames?

## Run the [C++17 solution and tests](minimum_frame_capacity.cpp)

From the repository root, run

```sh
g++ -std=c++17 -Wall -Wextra -pedantic dsa/minimum_frame_capacity.cpp -o frame_test
./frame_test
```

Expected output is `8 cases passed`.

## Binary search on the answer

The sliding-window exercise tracked a contiguous stretch. Here we scan
successive stretches to answer a yes-or-no question about a candidate
capacity. The block sizes can be in any order.

1. The largest block gives the lower bound. The sum fits in one frame
   and gives the upper bound. Use 64-bit arithmetic for accumulated sizes.
2. For a fixed capacity, fill the current frame as far as possible. After
   one frame, no valid packing can have sent more blocks. The same holds
   after each subsequent frame because the greedy scan starts at least
   as far along and all sizes are positive. Thus it uses the fewest frames.
3. If the scan succeeds, every larger capacity also works. Keep the
   midpoint as a possible answer. If it fails, discard it and all smaller
   capacities. Stop when the bounds meet.

In the first example, capacity 7 gives `[4, 2] [7] [3] [5]`, one frame
too many. At 8 the last two blocks fit together, proving that 8 is optimal.

For n blocks and R integer capacities in the initial range, the algorithm
takes O(n · (1 + log R)) time and O(1) auxiliary space.
