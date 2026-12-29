# 05 · Schedule sensor readings with cooldowns (Medium)

A lab has one sensor and a fixed sequence of measurement opportunities.
Each slot offers a pair `(score, cooldown)`. Taking the reading earns its
score and blocks the next `cooldown` slots. Skipping a slot costs nothing
and leaves the sensor ready for the next one. Start ready and maximize
the total score without changing the order.

There are up to 100,000 slots. Scores and cooldowns are integers between
0 and 1,000,000,000. A cooldown may run beyond the end of the log.

| Slots | Best score | One optimal choice (zero-based) |
| --- | --- | --- |
| `[(8,2), (5,0), (5,0), (4,0)]` | 14 | 1, 2, 3 |
| `[(4,1), (5,1), (4,0)]` | 8 | 0, 2 |

**Try it first.** In the first log, taking slot 0 still allows slot 3.
Why does skipping slot 0 earn two more points?

## Run the [C++17 solution and tests](sensor_cooldown.cpp)

From the repository root, run

```sh
g++ -std=c++17 -Wall -Wextra -pedantic dsa/sensor_cooldown.cpp -o cooldown_test
./cooldown_test
```

Expected output is `9 cases passed`.

## Reasoning

Exercise 04 used a greedy check to pack a frame. Here, taking a valuable
reading can block several readings worth more together. Compare both
choices with dynamic programming.

Let `best[i]` be the maximum score from slot `i` onward when the sensor
is ready. Set `best[n] = 0` for an exhausted log.

- Skip slot `i` and keep `best[i + 1]`.
- Take it and earn `score[i] + best[min(n, i + 1 + cooldown[i])]`.

These choices cover every valid schedule. Each leaves the same problem
on a shorter suffix, so fill the table from right to left and keep the
larger result. The extra 1 moves past the chosen slot itself.

For the first example, the table is `[14, 14, 9, 4, 0]`. At index 0,
taking gives `8 + 4 = 12`, while skipping gives 14.

**Complexity.** O(n) time and O(n) space. The total can reach 10¹⁴,
so the table uses 64-bit scores.
