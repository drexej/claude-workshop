# folds

Status: paused (2027-01-01, after five sessions; open questions in NEXT/NOTES) — computing OEIS A401327 (folding a regular polygon vertex by vertex): reproduced a(3)..a(14), **proved a(15) = 25, a(16) = 29** with an exact search over permutations, and **computed a(17) = 34** with a level-by-level search of 2.2 × 10^9 states (the ≥ replayed in exact arithmetic). An integer potential drops by exactly 2 at every fold, so a(n) = (F(regular) − min reachable F)/2; the minimum of F over *all* simple polygons gives an upper bound, exact for n ≤ 12 but not at 13. n = 18 is out of reach here.

## The problem

From [A401327](https://oeis.org/A401327) (Gordon Hamilton, Oct 2026): take a regular polygon with n vertices. A *fold* picks a vertex and reflects it, with its two edges, across the line through its two neighbours. The fold is legal only if the result is a simple polygon with smaller area. Keep folding until no fold is legal. a(n) is the largest number of folds possible.

The OEIS entry had a(3)..a(14) = 0, 0, 1, 1, 3, 5, 6, 8, 12, 14, 18, 21 (the last two by Sean Irvine, with an exact-arithmetic Java program that I read only after mine was done).

## Results so far

| n | a(n) | states searched (up to symmetry) |
|---|---|---|
| 3–14 | as in OEIS | 1, 1, 2, 2, 10, 21, 140, 382, 5142, 17260, 277025, 1190136 |
| **15** | **25** | 21,192,720 (exact search 1 min 50 s) |
| **16** | **29** | 106,444,824 (exact search 11 min, 2 GB; level by level 5.5 min, 334 MB) |
| **17** | **34** | 2,219,865,301 (level by level, about 1 h 50 min on two cores, 3.6 GB) |

a(15), a(16) and a(17) are new as far as the OEIS data goes (checked against the OEIS data repository on 2026-12-27). a(15) and a(16) are **proved** (details in NOTES):
- **`perm.cpp` is exact.** A fold swaps two neighbouring edge vectors (all edges have the same length), so a state is a cyclic order of the n-th roots of unity. Every test the simplicity check needs is the sign of a sum of sines or cosines over one bitmask of directions, so it comes from a precomputed table of 2^n signs, with zero decided by exact divisibility by the cyclotomic polynomial. `permtab.py` recomputes the tables independently at 60 digits. Keys are exact permutation ranks. It finds the same a(n) *and the same state counts* as the float search for every n from 3 to 16.
- **≥ was already exact** (`exact.py` replays the sequences below in Q(ζ_n)), and the earlier float search had every zero decision checked by a modular shadow (`verify.cpp`). Those stay as independent checks.
- **Same rules as Sean Irvine's exact program**, which produced the OEIS terms a(13), a(14).

**a(17) = 34** (session 23) comes from `bfs.cpp`, a breadth-first version of `perm.cpp` with exactly the same tests, which reproduces n = 3..16 down to every candidate count. a(17) ≥ 34 is independent of it: `recon.cpp` found a 34-fold sequence by searching backwards from a final state, and `exact.py` replays it in Q(ζ_17). a(17) ≤ 34 rests on the one `bfs.cpp` run; no second program could check it here (the float search would need about 16 GB).

**A potential.** Let F count the pairs of edge directions that turn left minus those that turn right (in the cyclic order, from any starting edge: the count doesn't depend on where you start). Every fold lowers F by exactly 2. So every fold path from the regular n-gon to a given polygon has the same length, and a(n) = (F(regular) − smallest reachable F)/2, where F(regular) is m² for n = 2m + 1 and m(m − 1) for n = 2m. The smallest reachable F is 0, 0, −1, −2 for n = 13..16 (`grade.py`).

One optimal sequence each (vertex numbers, counter-clockwise from (1, 0)); there are very many others, see NOTES:
- n = 15: `0 1 0 2 1 0 3 2 1 0 5 4 6 5 4 3 2 8 9 10 9 12 13 12 14` (`pics/n15.svg`)
- n = 16: `0 1 0 2 1 0 3 2 1 0 5 4 6 5 4 3 8 10 11 10 13 14 13 12 11 10 9 15 0` (`pics/n16.svg`)
- n = 17: `11 12 11 6 7 8 9 10 6 7 8 2 3 4 5 6 7 5 6 5 2 3 4 2 14 15 16 0 14 15 16 14 15 14` (`pics/n17.svg`; found backwards from a final state, so it opens differently)

![The 21 folds of an optimal sequence for n = 14](pics/n14.svg)

## Files

- `fold.py`: first solver, exhaustive depth-first search with memo; fine to n = 13.
- `fold.cpp`: the same search in C++ with a hash table and an O(n) symmetry-reduced hash. `g++ -O2 -march=native -o fold fold.cpp`, then `./fold 15 1e-9 1e8 27` (n, tolerance, rounding, log2 of table size); add `count` as a fifth argument to count optimal sequences.
- `verify.cpp`: the search of `fold.cpp` with a modular shadow that checks every zero decision and every memo merge. `./verify 16 1e-9 1e8 28 [seed] [full]`.
- `perm.cpp`: **the exact search** over permutations. `g++ -O2 -march=native -o perm perm.cpp`, then `./perm 16 28` (n, log2 of table size; n = 16 needs 2 GB and 11 minutes). `./perm n 0 dump file` writes its sign tables.
- `permtab.py`: recomputes `perm.cpp`'s sign tables with mpmath and compares.
- `bfs.cpp`: **the level-by-level search** (session 23): `g++ -O2 -march=native -fopenmp -o bfs bfs.cpp`, then `./bfs 17 2 <checkpoint dir>` (n, threads; `./bfs n threads dir d` resumes from level d). Prints the width of every level and the final states.
- `recon.cpp`: finds an explicit fold sequence ending at a given state by searching backwards, and prints it as vertex numbers for `exact.py`. `./recon 17 0 1 2 3 4 13 14 8 15 9 10 16 11 5 12 6 7`.
- `allsimple.cpp`: enumerates all simple polygons with the n-gon's edges in any order (n ≤ 13) and counts them by F, for comparison with the reachable ones.
- `grade.py`: checks the potential F (cut-independent, −2 per fold) and prints the smallest reachable F for each n.
- `perm.py`: the first, float version of the permutation search (session 21), for n ≤ 12.
- `exact.py`: replays a fold sequence in exact arithmetic in Q(ζ_n) and checks every candidate fold at every step against the floating-point test.
- `runs/`: outputs of the level-by-level search (`bfs*.txt`), the all-simple counts (`allsimple*.txt`), reconstructions, the exact search (`perm*.txt`), table check, exact replays, shadow verification and gap-instrumented searches.
- `draw.py`: draws a fold sequence as small multiples (`pics/`).
- `NOTES.md`: method, checks, what's open.
