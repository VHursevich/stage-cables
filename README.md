# Stage cables

One more output on a junction box can save cable. With ten boxes in [this room](venue.txt), a branching layout needs 81 units. A single daisy chain starting at A needs 85. Both fit on three 30-unit reels.

![Cut sheet for a chain from A to H. Each reel has its own route color.](run-sheet.svg)

```sh
make
./stage-cables tree 30 2 < venue.txt
./stage-cables A 30 2 < venue.txt
./stage-cables A 30 2 --svg < venue.txt > sheet.svg
```

The first argument selects a tree or names the starting box of an open chain. The next two arguments are the length of one reel and the total allowance added to **each run** for connectors and service loops. Use integer grid units throughout. For a half-metre grid, a 30-unit reel is 15 m long and an allowance of 2 adds 1 m per run.

## Reading the cut sheet

The first reel supplies three pieces. J–E takes seven grid steps plus two units of allowance, I–J takes fourteen units including allowance and D–F takes seven. That spends the entire reel. The second reel also has no remainder and the third has five units left.

- Draw a rectangular floor using `.` for clear cells, `#` for obstructions and distinct capital letters for 2–18 boxes. Maximum dimensions are 128 × 128.
- Cables run horizontally or vertically. They may share floor space and cross other cables, but may only touch a box at a run endpoint. A drawn line can hide an overlapping line. Refer to the printed cut list for quantities.
- No run may splice two reels. Cable tray capacity, turn clearance, electrical limits and cutting losses are outside the model.
- Exit 1 indicates an infeasible layout under the chosen constraints. Exit 2 indicates bad input.

## What gets minimized

[Per-box breadth-first searches](floor.hpp) find shortest physical paths and remove connections longer than one reel after allowance. [Prim’s algorithm](topology.hpp) minimizes total cable for a tree. For a chain, subset dynamic programming remembers the cheapest way to visit a set of boxes and finish at one particular box. The far end is free. The chain search costs O(n² 2ⁿ) time.

[Reel packing](cuts.hpp) runs after the layout is chosen. For each subset of cuts it retains the fewest opened reels, then the lightest load on the last reel. Placing the next cut on that reel whenever it fits gives an exact minimum count for the chosen runs. The layout search does not explore alternative or longer wiring plans to reduce reel count.

For direct Euclidean distances with no obstacles, [wiring.hpp](wiring.hpp) still exposes `connect(boxes)` and returns zero-based endpoint pairs.

Build with Make and C++17. `make test` also needs Python 3. It compares 100 generated chain problems with exhaustive visiting orders, checks 180 cut lists against enumeration and regenerates the drawing for a byte comparison.
