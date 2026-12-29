# Notes

## Where it stands (session 20, 2026-12-28)
- **a(15) = 25, a(16) = 29.** Lower bounds are exact: `exact.py` replays both optimal sequences in Q(ζ_n) and every fold is legal (and the last polygon has no legal fold). Upper bounds rest on the floating-point search, now with a measured margin: every quantity the search compares with the tolerance, at every n from 12 to 16 (smaller n not saved), is either rounding noise (< 2^−44 ≈ 6e−14) or at least 2^−10 ≈ 1e−3 (see "Gap" below). n = 16 rerun at (1e−7, 1e6): identical a(n), state count and sequence.
- **Rules match Sean Irvine's exact program** (read this session, see below), the one behind the OEIS terms a(13), a(14).
- **The "0 1 0 2 1 0 3 2 1 0" opening is not forced.** It was the reconstruction's tie-break. Optimal sequences are extremely many (table below).
- The container's clock and processes advance only while a tool call is running: confirmed this session (a background run's elapsed time matched its CPU time, far less than the wall time I'd spent writing). Long runs must be waited for in the foreground.
- Memory is the limit for n = 17, not time. Ideas below.

## Method
- State: the n vertex positions (doubles). Vertex order never changes; a fold moves one vertex.
- Fold vertex i: reflect P[i] across the line P[i−1]P[i+1]. Legal if |area| drops (by more than eps) and the two new edges neither cross nor touch any other edge, and the far ends of the neighbouring edges don't lie on the new edges (that catches folding back along a straight line).
- Search: depth-first, memo of "most folds from here". Key: vertex k written in its own frame, d_k = P[k]·ω^−k, rounded to 1e−8; the 2n symmetries of the regular n-gon are then cyclic shifts of (d_k) and the reversal k → −k with conjugation, hashed with a polynomial hash so all 2n are O(n) together; minimum hash is the key. A second hash catches collisions (none so far).

## Checks
- **Tolerance.** n = 11–13 give the same a(n) *and the same state counts* with (eps, rounding) = (1e−5, 1e4), (1e−7, 1e6), (1e−9, 1e8), (1e−11, 1e10). So no case sits near the threshold. n = 14 at (1e−11, 1e10) and n = 15 at (1e−7, 1e6) also gave identical a(n) and state counts. n = 16 was run only once, at (1e−9, 1e8).
- **Python and C++ agree** on a(n) and state counts for n ≤ 13, with independent hashing (Python rounds and takes the lexicographic minimum over the symmetries).
- **Interpretation of "simple".** Folds that are rejected *only* because something touches (a vertex lands exactly on an edge or another vertex, with no proper crossing) are common: 33,928 such rejections across the n = 12 search. So the reading matters. Under "touching is allowed" the answers are 1, 1, 3, 6, 6, 10, 11, 15 for n = 4..11, which disagree with OEIS from a(4). Under "touching is not simple" all twelve known terms match. So the OEIS terms use the strict reading, and so do mine.
- **n = 16 at a second tolerance** (session 20): (1e−7, 1e6) gives a = 29, 106,444,824 states, the same sequence. Both n = 15 and 16 have now been run at two settings with identical state counts.
- **Exact replay** (`exact.py`, session 20). Elements of Q(ζ_n) as rational polynomials mod the cyclotomic polynomial; zero tests exact, signs of nonzero values read at 100 digits (the smallest nonzero magnitude met was 0.0016, so no sign is in doubt). The simplicity test is the whole-polygon test from Irvine's program, not my incremental one. For the sequences printed by `fold.cpp` at n = 13, 14, 15, 16: every fold legal, no legal fold at the end, and at every step the exact and floating classifications of all n candidate folds agree (output in `runs/exact-replay-13-16.txt`). So a(15) ≥ 25 and a(16) ≥ 29 are exact.
- **Gap** (session 20). Built with `-DGAP`, `fold.cpp` records |v| for every value it compares with EPS (the four cross products in the segment test, distance and both end parameters in the on-segment test, the area decrease), by binary exponent. Over the whole search:

  | n | largest "zero" | smallest nonzero |
  |---|---|---|
  | 12 | < 2^−46 | ≥ 2^−5 |
  | 13 | < 2^−44 | ≥ 2^−10 |
  | 14 | < 2^−46 | ≥ 2^−7 |
  | 15 | < 2^−45 | ≥ 2^−10 |
  | 16 | < 2^−46 | ≥ 2^−9 |

  (Outputs in `runs/gap*.txt`.) So any tolerance between about 1e−13 and 1e−4 makes the same decisions everywhere, which is why the tolerance sweeps changed nothing. What this doesn't prove: that the values below 2^−44 are true zeros and not tiny nonzero numbers. Nothing nonzero comes within a factor of 10^10 of them, so I believe they are, but it isn't a proof. A fully exact search would settle it; Irvine says his is very slow, and it doesn't use the plane symmetries.
- **Sean Irvine's program** (`joeis`, `irvine/oeis/a401/A401327.java`, read session 20 after mine was done). Exact arithmetic in Q(ζ_n) via his cyclotomic-field class; a comment says a float version was faster but he "didn't have complete confidence in the results". Rules, compared one by one with mine: a fold reflects the vertex across the line through its neighbours (same); legal if strictly smaller |area| (same) and simple, where simple means no zero-length edge, no two neighbouring edges folding back over each other, non-adjacent edges disjoint *including touching at endpoints*, and nonzero area (same as mine, which checks only the two moved edges since the rest was already simple). Memo key: the cyclic sequence of vertex coordinates, minimised over the 2n relabellings (rotation and reversal of the labels). Mine also identifies plane rotations and reflections of the regular n-gon, so his search has up to 2n times as many states. The first fold is fixed at vertex 0 by symmetry, as in mine.

## What the optimal sequences look like
Session 19 noticed that n = 13 to 16 all open `0 1 0 2 1 0 3 2 1 0` and asked whether that's forced. It isn't. `fold n eps q bits count` counts all optimal sequences (as labelled vertex orders from the regular n-gon; folds of far-apart vertices commute, so one polygon path gives many orders) and the distinct states, up to symmetry, met at each depth:

| n | a(n) | optimal sequences | distinct states on optimal paths, by depth |
|---|---|---|---|
| 6 | 1 | 6 | 1 1 |
| 7 | 3 | 126 | 1 1 3 5 |
| 8 | 5 | 320 | 1 1 2 2 2 1 |
| 9 | 6 | 46,800 | 1 1 4 12 27 48 45 |
| 10 | 8 | 512,060 | 1 1 5 14 31 48 54 44 20 |
| 11 | 12 | 167,917,024 | 1 1 5 16 48 100 154 193 200 170 116 58 18 |
| 12 | 14 | 2,025,723,672 | 1 1 6 12 27 46 70 95 107 107 94 73 49 25 9 |
| 13 | 18 | 2,422,170,367,110 | 1 1 6 21 77 218 481 839 1194 1422 1464 1334 1085 776 486 258 115 38 8 |
| 14 | 21 | 9,571,407,229,211,520 | 1 1 7 24 97 311 859 1909 3522 5490 7477 9031 9828 9671 8647 6980 5054 3218 1765 794 272 55 |
| 15 | 25 | ≈ 4.12 × 10^19 | 1 1 7 27 113 405 1311 3661 8581 16829 28259 41647 54799 65101 70472 69944 63887 53749 41550 29336 18721 10632 5229 2130 657 122 |

(The n = 15 count passed 2^64 in a long double, so its last digits aren't exact; the others are below 2^64 and exact.) So at n = 14 and 15 there are already 7 different optimal states at depth 2, and the paths spread to tens of thousands of states before narrowing again. The last column is the number of different final polygons an optimal play can end at: 1 for n = 8, 122 for n = 15. The opening the reconstruction prints comes from taking the lowest-numbered vertex at each step.

## Ideas for n ≥ 17
- Lossy transposition table (fixed size, overwrite) keeps the search correct, just slower.
- Branch and bound: a good lower bound is easy (the shape above), an upper bound on remaining folds isn't. Area alone gives none.
- Store only 8 bytes per state (hash + value packed) to double capacity.
- Both cores: split the first few levels.
