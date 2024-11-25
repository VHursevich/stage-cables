# Stage cables

```text
A (0,0) ---- 3 ---- B (3,0)
                      |
                      4
                      |
                    C (3,4)
```

For these three boxes the cable budget is seven units. Direct runs are allowed between every pair. No new junctions may be added.

`connect` returns the total and the pairs of zero-based box indices to connect. Prim’s algorithm evaluates distances only when a box joins the tree. That uses linear auxiliary space without building a complete graph. The estimate ignores slack, obstacles and connector limits.

Compile and check the examples with `g++ -std=c++17 -Wall -Wextra -pedantic test.cpp -o check && ./check`.
