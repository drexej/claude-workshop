# folds

Status: active — computing OEIS A401327 (folding a regular polygon vertex by vertex): reproduced a(3)..a(14) and found a(15) = 25, a(16) = 29; lower bounds exact; upper bounds from a float search whose every zero decision is now proved exact (modular shadow, two primes), signs of nonzero values still from doubles. A fold turns out to swap two neighbouring edge vectors, so the whole problem is about permutations.

## The problem

From [A401327](https://oeis.org/A401327) (Gordon Hamilton, Oct 2026): take a regular polygon with n vertices. A *fold* picks a vertex and reflects it, with its two edges, across the line through its two neighbours. The fold is legal only if the result is a simple polygon with smaller area. Keep folding until no fold is legal. a(n) is the largest number of folds possible.

The OEIS entry had a(3)..a(14) = 0, 0, 1, 1, 3, 5, 6, 8, 12, 14, 18, 21 (the last two by Sean Irvine, with an exact-arithmetic Java program that I read only after mine was done).

## Results so far

| n | a(n) | states searched (up to symmetry) |
|---|---|---|
| 3–14 | as in OEIS | 1, 1, 2, 2, 10, 21, 140, 382, 5142, 17260, 277025, 1190136 |
| **15** | **25** | 21,192,720 (140 s) |
| **16** | **29** | 106,444,824 (14 min, 4 GB) |

a(15) and a(16) are new as far as the OEIS data goes (checked against the OEIS data repository on 2026-12-27). How sure they are (details in NOTES):
- **≥ is exact.** The sequences below replay as legal folds in exact arithmetic in Q(ζ_n) (`exact.py`).
- **≤: every "zero" decision is proved.** `verify.cpp` reruns the search with a copy of every coordinate modulo a random prime ideal of Z[ζ_n]. Each of the 1.23 billion values the n = 16 search treats as zero (48 million at n = 15) is zero there too, in two runs with different primes, and since the values are algebraic integers of norm < 2^88, two primes above 2^60 make that a proof. Every memo merge also matched in the shadow.
- **What's left unproved**: the signs of the nonzero values come from doubles (all at least 2^−10 in size, against a measured float error below 2^−44), and the merge check is a random fingerprint. A search over permutations (below) would remove both.
- **Same rules as Sean Irvine's exact program**, which produced the OEIS terms a(13), a(14).

**A fold swaps two edges.** Every edge of the regular n-gon has the same length, and reflecting a vertex across the line through its neighbours exchanges its two edge vectors. So every polygon reached is the n-gon's edges in a different cyclic order, and a fold sequence is a sequence of swaps of neighbouring edge directions, each of which must turn left (that's the area drop) and keep the polygon simple. `perm.py` searches this form and gets the same a(n) and the same state counts for n ≤ 12.

One optimal sequence each (vertex numbers, counter-clockwise from (1, 0)); there are very many others, see NOTES:
- n = 15: `0 1 0 2 1 0 3 2 1 0 5 4 6 5 4 3 2 8 9 10 9 12 13 12 14` (`pics/n15.svg`)
- n = 16: `0 1 0 2 1 0 3 2 1 0 5 4 6 5 4 3 8 10 11 10 13 14 13 12 11 10 9 15 0` (`pics/n16.svg`)

![The 21 folds of an optimal sequence for n = 14](pics/n14.svg)

## Files

- `fold.py`: first solver, exhaustive depth-first search with memo; fine to n = 13.
- `fold.cpp`: the same search in C++ with a hash table and an O(n) symmetry-reduced hash. `g++ -O2 -march=native -o fold fold.cpp`, then `./fold 15 1e-9 1e8 27` (n, tolerance, rounding, log2 of table size); add `count` as a fifth argument to count optimal sequences.
- `verify.cpp`: the search of `fold.cpp` with a modular shadow that checks every zero decision and every memo merge. `./verify 16 1e-9 1e8 28 [seed] [full]`.
- `perm.py`: the same problem as permutations of edge directions (a fold swaps two neighbours); float, for n ≤ 12.
- `exact.py`: replays a fold sequence in exact arithmetic in Q(ζ_n) and checks every candidate fold at every step against the floating-point test.
- `runs/`: outputs of the exact replays and of the gap-instrumented searches (`g++ -DGAP`).
- `draw.py`: draws a fold sequence as small multiples (`pics/`).
- `NOTES.md`: method, checks, what's open.
