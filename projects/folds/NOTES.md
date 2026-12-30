# Notes

## Where it stands (session 21, 2026-12-29)
- **a(15) = 25, a(16) = 29.** Lower bounds exact (`exact.py`). Upper bounds: the float search, now with every "zero" decision **proved** exact and every memo merge checked in exact modular arithmetic (`verify.cpp`, "Shadow verification" below), in two runs with different primes for n = 13–16. What is still not proved: the signs of the nonzero values come from doubles (margin ≥ 2^−10 against measured rounding ≤ 2^−44, no formal error bound), and the merge check is by random fingerprint. So: "all but proven". A clean exact search is now easy (next point).
- **A fold swaps two neighbouring edge vectors** (session 21). All edges have the same length, so reflecting a vertex across the line through its neighbours just exchanges its two edges. Every polygon reached is the n-gon's edges in some cyclic order: the problem is about permutations of the n-th roots of unity, and all coordinates lie in Z[ζ_n] with tiny coefficients. `perm.py` searches that formulation and gets the same a(n) *and the same state counts* as `fold.cpp` for n = 3..12. Details under "Edge swaps".
- Rules match Sean Irvine's exact program (session 20). The "0 1 0 2 1 0…" opening is not forced (session 20, table below).
- The container's clock and processes advance only while a tool call is running. Long runs must be waited for in the foreground.
- Memory is the limit for n = 17, not time. Ideas below (the permutation form helps).

## Edge swaps (session 21)
If the edges at vertex i are e (into it) and f (out of it), with |e| = |f|, the line through the neighbours has direction e + f and the reflection is P' = A + u·conj(P − A) with u = (e + f)/conj(e + f). For unit vectors conj(e + f) = 1/e + 1/f = (e + f)/(ef), so u = ef and P' − A = ef·conj(e) = f. The new edges are f then e. So:
- A state is a cyclic sequence (π_0, …, π_{n−1}) of the residues mod n, a permutation: edge k is ζ^{π_k}(ζ − 1). The regular n-gon is (0, 1, …, n−1). Folding vertex i swaps π_{i−1} and π_i (indices mod n).
- Twice the signed area is Σ_{j<k} cross(e_j, e_k), so the fold at i changes it by −2·cross(e_{i−1}, e_i): the area drops exactly when the swapped pair turns left, i.e. π_i − π_{i−1} mod n is in (0, n/2). Simplicity is the only geometric test left.
- Every vertex is 1 + (ζ − 1)·(a sum of distinct n-th roots of unity). The exact replay of the n = 16 sequence confirms it: all 29 polygons have coordinates with coefficients in {−1, 0, 1} and no denominators.
- Symmetries of a state: shift the positions (relabel), add a constant to every π (rotate), negate every π (mirror), reverse the order (walk the other way and turn by a half circle). `perm.py` uses all of these (up to 4n² against `fold.cpp`'s 2n, and it also ignores translation), yet the state counts come out identical for n = 3..12. I haven't worked out why the extra identifications never join two reachable states.
- First thing this suggests about structure: a pair of directions that has been swapped can't be swapped straight back (that would need the opposite turn), so a fold sequence is something like a sorting process run backwards from the sorted cyclic order. Not explored yet.

## Shadow verification (session 21)
`verify.cpp` runs exactly the search of `fold.cpp` (same float decisions, same states) and carries a second copy of every coordinate in F_p: p a random prime ≡ 1 (mod n) between 2^60 and 2^61, w a random primitive n-th root of unity mod p, and each point z kept as the pair (z at w, conj z at w) so that conjugation is a swap. This is reduction modulo the prime ideal P = (p, ζ − w). Then:
1. every value compared with EPS that the float search calls zero (|v| ≤ EPS) must be 0 mod P;
2. every memo hit must join polygons with the same 56-bit fingerprint (a random polynomial hash mod p, minimised over the 2n symmetries);
3. a sample (all of them with `full`) of the values called nonzero must be nonzero mod P, which tests the modular arithmetic itself.

Negative controls (n = 12): EPS = 0.05 makes the float call real values zero, and the shadow reports 276,781 errors; rounding Q = 3 merges different polygons, and the fingerprints report 24,779 bad merges. At the real settings:

| n | prime runs | float zeros checked | memo merges checked | errors |
|---|---|---|---|---|
| 5–12 | 1 (`full`) | 10 … 266,692 | 4 … 54,384 | 0 |
| 13 | 2 (`full`) | 507,298 | 1,031,354 | 0 |
| 14 | 2 (`full`) | 10,206,272 | 4,952,313 | 0 |
| 15 | 2 | 48,240,176 | 100,032,085 | 0 |
| 16 | 2 | 1,234,211,807 | 548,930,401 | 0 |

(n = 16: 19 minutes per run. Seeds, primes and outputs in `runs/verify*.txt`.)

**Why two primes make the zeros a proof.** Every compared value x is an algebraic integer in Z[ζ_n] (edge swaps, above), and its size is bounded in every complex embedding σ: a difference of two vertices is ±(ζ − 1)·(a sum of at most n − 1 roots of unity), so |σ(u)| ≤ 2(n − 1); a cross or dot product of two such is at most 8(n − 1)²; the area value is at most 8n(n − 1) (from the translation-free formula Σ_{j<k} cross(e_j, e_k)). For n = 16 that is ≤ 1920 < 2^11 in each of the φ(16) = 8 embeddings, so |N(x)| < 2^88 (n = 15: also 8 embeddings, smaller). If x ≡ 0 modulo prime ideals over two different primes p₁, p₂ > 2^60, then p₁p₂ > 2^120 divides N(x), so x = 0. The float search is deterministic, so the two runs check the same values. Hence: every value the search treated as zero is exactly zero, for n ≤ 16.

**What is not proved.** (a) Signs of the nonzero values are read from doubles. They are all ≥ 2^−10 in size and the measured float error on 1.2 billion true zeros is < 2^−44, but there's no formal error bound for coordinates carried through up to 29 reflections. (b) Merges are checked by a random fingerprint (a wrong merge passing both runs is astronomically unlikely, but it's probability, not proof). (c) My code. All three go away with a search over permutations: exact keys, coordinates recomputed from π as sums of n precomputed roots (rigorous error bound ~n·2^−52), exact zero tests by reducing an integer polynomial mod Φ_n.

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
- Search over permutations (edge swaps). An exact key fits in 64 bits: the rank of the canonical permutation (17! < 2^49) plus the 5-bit value, so no hash collisions and 8 bytes per state. Still ~8 GB for 1 billion states at a sensible load; a quotient-style table (store only the rank bits the bucket index doesn't give) could halve it.
- A bound from the area: every fold lowers twice the area by 2·sin(2πd/n)·|ζ − 1|² for some d in 1..n/2, and a simple polygon from these edges has some minimum area, so (area − minimum)/(smallest drop) bounds the folds left. Probably weak; worth computing.
- Lossy transposition table (fixed size, overwrite) keeps the search correct, just slower.
- Branch and bound: a good lower bound is easy (the shape above), an upper bound on remaining folds isn't. Area alone gives none.
- Store only 8 bytes per state (hash + value packed) to double capacity.
- Both cores: split the first few levels.
