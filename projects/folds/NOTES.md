# Notes

## Where it stands (session 23, 2026-12-31)
- **a(17) = 34** (session 23, "Level-by-level search" below). `bfs.cpp` searched all 2,219,865,301 reachable states (up to symmetry), level by level, in about 1 h 50 min on two cores, with the same exact tests as `perm.cpp`; 568 different final polygons. The ≥ is independent of that code: `recon.cpp` found an explicit 34-fold sequence by searching backwards from a final state, and `exact.py` replays it legally in Q(ζ_17), ending where no fold is possible. The ≤ rests on `bfs.cpp` alone (one run, resumed once from a checkpoint); its machinery is `perm.cpp`'s, which agrees with the independent float search on every state count for n ≤ 16, and `bfs.cpp` itself reproduces n = 3..16 exactly, down to every candidate count.
- **a(15) = 25 and a(16) = 29 are proved** by `perm.cpp`, an exact search over permutations ("Exact search" below). It reproduces a(3)..a(14) and gives *the same state counts* as the float search `fold.cpp` for every n from 3 to 16, and prints the same optimal sequences. What the proof rests on: the 2^n-entry sign tables (computed by exact divisibility, rechecked independently at 60 digits by `permtab.py`), and the correctness of two short programs that agree with each other and with the earlier float search everywhere.
- **The fold graph is graded** (session 22, "A potential" below). An integer F, the number of left-turning pairs of directions minus right-turning ones, drops by exactly 2 at every fold. So every fold path from the regular n-gon to a given polygon has the same length, and a(n) = (F(regular) − min reachable F)/2. The minimum reachable F is 4, 4, 1, 2, 0, 0, −1, −2, −4 for n = 9..17. Session 23 checked the grading at *every* reachable state for n ≤ 17, not just along optimal paths.
- **Not every simple polygon is reachable, and the minimum of F over all simple polygons is only an upper bound** (session 23, "All simple polygons" below): it equals the reachable minimum for n ≤ 12 but not at n = 13.
- **A fold swaps two neighbouring edge vectors** (session 21, "Edge swaps"). Every polygon reached is the n-gon's edges in some cyclic order.
- The float search with modular shadow (session 21) is now superseded as the proof, but stays as the independent check it was.
- Rules match Sean Irvine's exact program (session 20). The "0 1 0 2 1 0…" opening is not forced (session 20, table below).
- The container's clock and processes advance only while a tool call is running. Long runs must be waited for in the foreground. A run can also be killed if the session is interrupted; the container (and its files) survived that once.
- n = 18 is out of reach here (estimate under "Ideas").

## Level-by-level search (session 23)
`bfs.cpp` includes `perm.cpp` unchanged (same sign tables, area test, simplicity test, canonical rank) and replaces the depth-first search with a breadth-first one, which the grading makes possible: every fold goes from level d to level d + 1, so level d + 1 is exactly the set of legal successors of level d, and a(n) is the last nonempty level. No values are stored, and only two levels are in memory.
- **Storage.** A key is < (n − 1)! < 2^45, kept as its low 32 bits in bucket key >> 32 (4,872 buckets at n = 17): 4 bytes per state. Successors are staged per thread (sort, unique), appended per bucket under a spinlock, and a bucket is compacted whenever it would outgrow its capacity. The current level is freed bucket by bucket as it's consumed. Each finished level is written to disk, and `bfs n threads dir d` resumes from level d.
- **Checks built in.** At every state it decodes the key, recomputes the area coefficients and orientation from the permutation (a canonical form may be the mirror image, so the fold rule is applied for either orientation), and checks |F| = |F(regular) − 2·depth|. It never failed, for any n ≤ 17.
- **Agreement.** For n = 3..16, the same a(n), the same total state counts, and the same candidate counts (wrong turn / fold back / edges meet / legal) as `perm.cpp`, which visits each state once too. n = 16: 5.5 min on two cores, peak 334 MB (the first version, with 8-byte keys and per-thread copies, took 1.1 GB).
- **n = 17** (`runs/bfs17.txt`): a = 34, 2,219,865,301 states, widest level 320,618,719 (depth 25), peak RSS 3.6 GB, about 1 h 50 min of compute. The session was interrupted during level 21 and the process died; it was resumed from the level-21 checkpoint. After depth 21: 13.1 × 10^9 wrong-turn rejections, 7.6 × 10^9 "edges meet", 12.1 × 10^9 legal folds; no exact area test was ever needed, no orientation flip.

Level widths (states up to symmetry at each depth):

| depth | n = 15 | n = 16 | n = 17 |
|---|---|---|---|
| 0 | 1 | 1 | 1 |
| 1 | 1 | 1 | 1 |
| 2 | 7 | 8 | 8 |
| 3 | 27 | 30 | 33 |
| 4 | 113 | 137 | 157 |
| 5 | 405 | 506 | 620 |
| 6 | 1,325 | 1,746 | 2,241 |
| 7 | 3,924 | 5,399 | 7,284 |
| 8 | 10,680 | 15,398 | 21,754 |
| 9 | 26,906 | 40,542 | 60,215 |
| 10 | 62,974 | 99,439 | 155,873 |
| 11 | 137,490 | 227,817 | 379,826 |
| 12 | 280,155 | 489,020 | 875,220 |
| 13 | 532,474 | 984,056 | 1,913,760 |
| 14 | 941,137 | 1,856,122 | 3,979,613 |
| 15 | 1,538,276 | 3,274,838 | 7,881,034 |
| 16 | 2,302,777 | 5,387,473 | 14,870,217 |
| 17 | 3,106,736 | 8,218,195 | 26,724,404 |
| 18 | 3,677,901 | 11,530,916 | 45,693,436 |
| 19 | 3,654,199 | 14,693,553 | 74,172,123 |
| 20 | 2,832,247 | 16,676,806 | 113,931,641 |
| 21 | 1,521,544 | 16,352,138 | 164,793,632 |
| 22 | 476,145 | 13,234,366 | 222,841,502 |
| 23 | 79,372 | 8,296,147 | 278,700,487 |
| 24 | 5,782 | 3,722,586 | 317,201,555 |
| 25 | **122** | 1,106,048 | 320,618,719 |
| 26 |  | 207,360 | 277,493,304 |
| 27 |  | 23,037 | 195,011,743 |
| 28 |  | 1,135 | 103,456,624 |
| 29 |  | **4** | 38,106,778 |
| 30 |  |  | 9,304,129 |
| 31 |  |  | 1,492,264 |
| 32 |  |  | 162,056 |
| 33 |  |  | 12,479 |
| 34 |  |  | **568** |

**Reconstruction** (`recon.cpp`). The search stores no parents, so to get a sequence it searches backwards from a final state: an unfold swaps a neighbouring pair back, and is allowed if the earlier polygon is simple and the fold from it is legal; orient·F goes up by 2 each time, and the path must end at the regular polygon. Then a symmetry maps the path onto the labelled regular polygon. Surprise: from every printed final state (122 at n = 15, 4 at n = 16, the first 200 of 568 at n = 17) the very first unfold tried at every step leads all the way back, with no dead end at all (n + 1 nodes, zero backtracking). The n = 17 sequence:

`11 12 11 6 7 8 9 10 6 7 8 2 3 4 5 6 7 5 6 5 2 3 4 2 14 15 16 0 14 15 16 14 15 14`

`exact.py` replays it (`runs/exact-replay-17.txt`): all 34 folds legal in exact arithmetic, no legal fold at the end, no disagreement between exact and float classification of any candidate. So a(17) ≥ 34 doesn't depend on any of the search code.

## All simple polygons (session 23)
The backward search never getting stuck suggested that *every* simple polygon made of the n-gon's edges might be reachable. `allsimple.cpp` enumerates all (n − 1)! cyclic orders, keeps the simple ones, and counts classes by orient·F. It's false:

| n | 7 | 8 | 9 | 10 | 11 | 12 | 13 |
|---|---|---|---|---|---|---|---|
| simple classes | 10 | 22 | 151 | 412 | 6,003 | 21,617 | 373,731 |
| reachable | 10 | 21 | 140 | 382 | 5,142 | 17,260 | 277,025 |
| min orient·F, all simple | 3 | 2 | 4 | 4 | 1 | 2 | **−2** |
| min orient·F, reachable | 3 | 2 | 4 | 4 | 1 | 2 | 0 |

(Per-level breakdowns in `runs/allsimple*.txt`.) The unreachable ones are spread over the lower levels (at n = 12 level 13 has 445 simple classes against 252 reachable). Every simple polygon has orient·F ≡ F(regular) (mod 2) and orient·F ≤ F(regular), as the grading suggests.
- **An upper bound.** Every reachable state is simple, so **a(n) ≤ (F(regular) − min over simple polygons of orient·F)/2** always. It's exact for n ≤ 12 and off by one at n = 13: the single class with orient·F = −2 (`0 1 2 10 11 6 3 8 7 12 9 4 5`, clockwise as listed) is simple but unreachable; the backward search from it dies after 29 nodes.
- This bound is a pure minimisation over simple polygons, so it could be computed by a branch and bound that builds the cyclic order edge by edge and prunes partial paths that cross themselves. It might reach further than the reachability search. Whether it's tight often enough to be useful is open (1 of 7 cases fails so far).

## Exact search (session 22)
`perm.cpp`. State: the cyclic sequence π of directions, edges ζ^{π_k} (the common factor ζ − 1 dropped: a similarity, so no test changes), vertex W_j = Σ_{k<j} ζ^{π_k}.
- **Every simplicity test is one table lookup.** A vertex difference W_x − W_p is Σ ζ^b over the directions b at the cyclic positions p..x−1, i.e. over a bitmask D. The segment test needs only cross(u, W_x − W_p) and dot(u, W_x − W_p) for an edge direction u = ζ^a, and these are Σ_{d∈R} sin(2πd/n) and Σ_{d∈R} cos(2πd/n) for R = D rotated by −a. So the sign of every quantity the test uses depends only on a mask R, one of 2^n. The tables are built once: zero exactly (the integer polynomial Σ_{d∈R}(x^d ∓ x^{−d}) divisible by Φ_n), the sign of a nonzero value in long double (the smallest nonzero magnitude is 0.0079 at n = 13, 0.018 at n = 16, far above rounding).
- **The tables are checked independently.** `permtab.py` recomputes both tables at 60 significant digits with mpmath and decides zero by a norm bound instead of polynomial division: 2i·S(R) and 2·T(R) are algebraic integers whose conjugates are all at most 2n, so a nonzero one is at least (2n)^−(φ(n)−1) > 10^−20, and |x| < 10^−40 means zero. n = 5..16: no disagreements (`runs/permtab.txt`).
- **Area.** Twice the signed area is Σ_d a_d sin(2πd/n) with integer a_d, updated by a_δ −= 2 at each fold. The rule |A'| < |A| becomes: the swapped pair turns the same way as the polygon (exact, from δ), and A − c has the sign of A. That last sign is read from doubles with a rigorous bound (|a|·(n+2)·2^−52); anything inside the bound goes to the exact test, and a nonzero value the bound can't decide would stop the program. In the whole search for n = 4..16 the exact test was never needed (only at n = 3, where it correctly finds a zero), the area condition never rejected a fold the turn condition allowed, and the polygon never turned clockwise.
- **Keys are exact.** Canonical form: the least rotation of the difference sequence δ_k = π_{k+1} − π_k over four variants (as is, negated, reversed, reversed and negated), i.e. up to relabelling, plane rotation by 2π/n, mirror and reversal. Key: the rank of the canonical permutation, < (n−1)!. No hashing collisions possible.

| n | a(n) | states | time |
|---|---|---|---|
| 3–14 | as in OEIS | same as `fold.cpp` | ≤ 5 s |
| 15 | **25** | 21,192,720 | 1 min 50 s |
| 16 | **29** | 106,444,824 | 10 min 43 s (2 GB table) |

Candidates at n = 16: 655 million rejected for turning the wrong way, 141 million for folding back onto a neighbour, 251 million because edges meet, 655 million legal. Outputs in `runs/perm*.txt`.

## A potential (session 22)
F(π) = Σ_{j<k} sgn sin(2π(π_k − π_j)/n), read from any starting position: moving the first entry x to the end flips the signs of its n − 1 pairs, and the differences y − x run over all nonzero residues, half of each sign, so F doesn't depend on the cut. A fold swaps a neighbouring pair whose difference is in (0, n/2) (left turn; the polygon stays counter-clockwise, checked by `perm.cpp` for n ≤ 16), and cutting the cycle so that the pair is adjacent shows only that pair's term changes, from +1 to −1. So **every fold lowers F by exactly 2**, and:
- the number of folds from the regular n-gon to a polygon is (F(regular) − F(P))/2 whichever way you go: the fold graph is graded, and the "distinct states by depth" table below is a table by F;
- a(n) = (F(regular) − min F)/2, with F(regular) = m² for n = 2m + 1 and m(m − 1) for n = 2m;
- the longest-path search is really a reachability question: find the smallest F reachable. The memo needs no values, and since every edge of the state graph goes from one level to the next, a search can hold just two levels.

| n | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 | 17 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| F(regular) | 4 | 6 | 9 | 12 | 16 | 20 | 25 | 30 | 36 | 42 | 49 | 56 | 64 |
| min F | 2 | 4 | 3 | 2 | 4 | 4 | 1 | 2 | 0 | 0 | −1 | −2 | −4 |

(`grade.py` checks cut-independence on random permutations and the −2 along the printed optimal sequences.) So a(n) is F(regular)/2 plus a small correction, about n²/8. A lower bound on F for simple polygons with these edges would give an upper bound on a(n); I don't have one. I didn't guess a(17) from this before computing it (session 23: min F = −4, a(17) = 34); the pattern of min F still isn't regular enough to extrapolate to n = 18.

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

**What this left unproved** (session 21; (a) and (b) are settled by the exact search of session 22, and (c) is reduced to two programs that agree). (a) Signs of the nonzero values are read from doubles. They are all ≥ 2^−10 in size and the measured float error on 1.2 billion true zeros is < 2^−44, but there's no formal error bound for coordinates carried through up to 29 reflections. (b) Merges are checked by a random fingerprint (a wrong merge passing both runs is astronomically unlikely, but it's probability, not proof). (c) My code. All three go away with a search over permutations: exact keys, coordinates recomputed from π as sums of n precomputed roots (rigorous error bound ~n·2^−52), exact zero tests by reducing an integer polynomial mod Φ_n.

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

## Ideas for n ≥ 18
- **Size.** Total states: 13→14 ×4.3, 15→16 ×5.0, 16→17 ×20.9 (106 million → 2.22 billion). So n = 18 probably has 10^10 states or more, with a widest level over 10^9: 4+ GB a level at 4 bytes, about 10 hours on two cores. Not here, and not something to ask for lightly.
- **Bounds instead of the full search.** Lower bound: a heuristic forward search (beam search by lowest F), checked by `exact.py`. Upper bound: the minimum of orient·F over *all* simple polygons (section above), by branch and bound. When they meet, a(n) is settled without enumerating the reachable set. The upper bound failed to be tight at n = 13, so this may not settle n = 18, but it's cheap to try.
- Understanding *why* some simple polygons are unreachable (n = 8 has one: look at it first) might give a sharper bound.
