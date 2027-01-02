# C++17 interview practice

## 01 · Count subarrays with a target sum (Medium)

Given up to 100,000 signed 32-bit integers and a signed 32-bit target,
count the non-empty contiguous subarrays that sum to the target.
Overlapping subarrays count separately.

**Example.** For `[1, -1, 2, 3]` and target `2`, the answer is **2**.
The matches are `[1, -1, 2]` and `[2]`.

**Try it first.** Why can a sliding window that shrinks whenever its sum
exceeds the target miss the match in `[4, -2]` with target `2`?

### Run the [solution and tests](dsa/subarray_sum.cpp)

From the repository root with a C++17 compiler, run

```sh
g++ -std=c++17 -Wall -Wextra -pedantic dsa/subarray_sum.cpp -o ./subarray_sum
./subarray_sum
```

Expected output is `8 cases passed`. Add your own cases to the test table in
`main` as `{values, target, expected}`.

### How the solution works

A negative number can bring an oversized sum back down. Instead of discarding
the start of the window, keep a frequency map of all earlier prefix sums.

If the current sum is `P`, each earlier prefix with sum `P - target` gives
one valid start. In the example, the prefix sum is zero both before the array
and after `[1, -1]`. When the sum reaches two, both starts count.

Look up matches **before** recording the current prefix. Otherwise a zero
target would count empty subarrays. Use 64-bit sums and counts because
100,000 zeros give 5,000,050,000 matches for a zero target.

**Complexity.** Expected O(n) time with a hash map and O(n) extra space.

## 02 · Longest sensor run with at most k distinct IDs (Medium)

A receiver logs one sensor ID per message, in arrival order. Find the length
of the longest continuous stretch of messages from at most `k` different
sensors. You cannot skip messages. Return zero for an empty log or `k = 0`.
The log has at most 100,000 entries. IDs are signed integers and `k` is
nonnegative.

| Sensor IDs | k | Answer | One longest stretch |
| --- | --- | --- | --- |
| `[7, 7, 2, 7, 3, 3, 3, 7]` | 2 | 5 | `[7, 3, 3, 3, 7]` |
| `[1, 2, 2, 2, 1]` | 1 | 3 | `[2, 2, 2]` |

**Try it first.** In the first example, when the first 3 arrives, how
many messages must leave the window before only two IDs remain?

### Run the [solution and tests](dsa/longest_sensor_run.cpp)

```sh
g++ -std=c++17 -Wall -Wextra -pedantic dsa/longest_sensor_run.cpp -o ./longest_sensor_run
./longest_sensor_run
```

Expected output is `9 cases passed`.

### Why a sliding window works here

Exercise 01 counted earlier sums. Here the map counts each ID in the
current window. Adding a message cannot reduce the number of distinct IDs,
even when the ID is negative. Once a starting position breaks the limit,
extending the window can never make that start valid again.

Move the right edge forward one message at a time. While the map holds
more than `k` keys, remove the leftmost message and erase its key only when
its count reaches zero. This leaves the longest valid window ending at
each right edge. Keep the largest length seen.

For example, `[7, 7, 2, 7, 3]` contains three IDs. Removing the first
two 7s still leaves one 7. Removing the 2 finally restores the limit,
leaving `[7, 3]`. The next three messages extend that window to length 5.

**Complexity.** Both edges advance at most n times, so the expected time
is O(n) with a hash map. At most min(n, k + 1) keys are stored, including
the extra ID just before shrinking.

## 03 · Wait for a higher sensor reading (Medium)

A sensor records one signed integer every second. For each sample, return
the number of seconds until the **first strictly higher** reading. Use zero
if no later reading qualifies. The log can contain up to 100,000 samples.

| Readings | Waits in seconds |
| --- | --- |
| `[6, 3, 3, 5, 7]` | `[4, 2, 1, 1, 0]` |
| `[-2, -4, -2, 0]` | `[3, 1, 1, 0]` |

**Try it first.** The two 3s both wait for the 5. What information do
you need to keep so they get different answers?

### Run the [solution and tests](dsa/waits_for_higher.cpp)

```sh
g++ -std=c++17 -Wall -Wextra -pedantic dsa/waits_for_higher.cpp -o ./waits_for_higher
./waits_for_higher
```

Expected output is `8 cases passed`.

### Why a monotonic stack works

The previous exercise tracked one window. Now several samples can be waiting
at once. Push their **indices** onto a stack. The corresponding readings
stay in non-increasing order from bottom to top.

When 5 arrives at index 3, pop index 2 and record a wait of 1. Pop index 1
and record a wait of 2. Stop at index 0 because its reading is 6. Push
index 3. When 7 arrives, it resolves both 5 and 6.

Each popped index has just seen its first higher reading. Any earlier
higher reading would already have popped it, since all readings above it
are smaller or equal. Unresolved indices keep their initial zero.

**Complexity.** Each index is pushed once and popped at most once, giving
O(n) time. A decreasing log keeps every index pending, using O(n) extra space.

## More C++17 exercises

- [04 · Minimum frame capacity](dsa/minimum_frame_capacity.md) — binary search and greedy packing
- [05 · Schedule sensor readings with cooldowns](dsa/sensor_cooldown.md) — dynamic programming
- [06 · Broadcast a sensor update](dsa/sensor_broadcast.md) — multi-source breadth-first search
- [07 · Merge timestamped sensor logs](dsa/merge_sensor_logs.md) — min-heap and k-way merge
- [08 · Peak simultaneous transmissions](dsa/peak_load.md) — sweep line and interval endpoints
- [09 · When can all sensors communicate?](dsa/first_connected.md) — Union-Find and connectivity

## Original C warm-up

Use a terminal on Linux or macOS with a C compiler such as GCC or Clang
available as `cc`. From the directory containing `hello.c`, run

```sh
cc -std=c11 -Wall -Wextra hello.c -o hello
./hello
```

The first command compiles `hello.c` into an executable named `hello`.
The second runs it and prints `hello world` without a trailing newline,
so your shell prompt may appear on the same line.

After editing `hello.c`, run both commands again. Running `./hello` alone
will still use the previous build.
