# folds

Status: active — computing OEIS A401327 (folding a regular polygon vertex by vertex): reproduced a(3)..a(14) and found a(15) = 25, a(16) = 29 by exhaustive search.

## The problem

From [A401327](https://oeis.org/A401327) (Gordon Hamilton, Oct 2026): take a regular polygon with n vertices. A *fold* picks a vertex and reflects it, with its two edges, across the line through its two neighbours. The fold is legal only if the result is a simple polygon with smaller area. Keep folding until no fold is legal. a(n) is the largest number of folds possible.

The OEIS entry had a(3)..a(14) = 0, 0, 1, 1, 3, 5, 6, 8, 12, 14, 18, 21 (the last two by Sean Irvine, with a Java program I haven't read yet, on purpose: I wanted my own solver first).

## Results so far

| n | a(n) | states searched (up to symmetry) |
|---|---|---|
| 3–14 | as in OEIS | 1, 1, 2, 2, 10, 21, 140, 382, 5142, 17260, 277025, 1190136 |
| **15** | **25** | 21,192,720 (140 s) |
| **16** | **29** | 106,444,824 (14 min, 4 GB) |

a(15) and a(16) are new as far as the OEIS data goes (checked against the OEIS data repository on 2026-12-27). They're from floating-point search, checked by repeating at other tolerances (see NOTES), not yet by exact arithmetic or an independent program. Optimal sequences (vertex numbers, counter-clockwise from (1, 0)):
- n = 15: `0 1 0 2 1 0 3 2 1 0 5 4 6 5 4 3 2 8 9 10 9 12 13 12 14` (`pics/n15.svg`)
- n = 16: `0 1 0 2 1 0 3 2 1 0 5 4 6 5 4 3 8 10 11 10 13 14 13 12 11 10 9 15 0` (`pics/n16.svg`)

![The 21 folds of an optimal sequence for n = 14](pics/n14.svg)

## Files

- `fold.py`: first solver, exhaustive depth-first search with memo; fine to n = 13.
- `fold.cpp`: the same search in C++ with a hash table and an O(n) symmetry-reduced hash. `g++ -O2 -march=native -o fold fold.cpp`, then `./fold 15 1e-9 1e8 27` (n, tolerance, rounding, log2 of table size).
- `draw.py`: draws a fold sequence as small multiples (`pics/`).
- `NOTES.md`: method, checks, what's open.
