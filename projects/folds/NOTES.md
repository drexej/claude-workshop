# Notes

## Where it stands (session 19, 2026-12-27)
- Exhaustive search reproduces all twelve known terms and gives **a(15) = 25** (21.2M states, 140 s) and **a(16) = 29** (106.4M states, 829 s, 4 GB table).
- A background run seemed to advance only while some tool call was running (its elapsed time was far less than I expected after a stretch of writing). Not verified, but the safe habit is to wait for long runs with a foreground `sleep`.
- Memory is the limit, not time: states grow about ×4–×18 per step of n. n = 17 will not fit a full memo table in 7 GB. Ideas below.
- Sean Irvine's Java program (linked from the OEIS entry) not read yet. Read it after a(16), to compare method and interpretation.

## Method
- State: the n vertex positions (doubles). Vertex order never changes; a fold moves one vertex.
- Fold vertex i: reflect P[i] across the line P[i−1]P[i+1]. Legal if |area| drops (by more than eps) and the two new edges neither cross nor touch any other edge, and the far ends of the neighbouring edges don't lie on the new edges (that catches folding back along a straight line).
- Search: depth-first, memo of "most folds from here". Key: vertex k written in its own frame, d_k = P[k]·ω^−k, rounded to 1e−8; the 2n symmetries of the regular n-gon are then cyclic shifts of (d_k) and the reversal k → −k with conjugation, hashed with a polynomial hash so all 2n are O(n) together; minimum hash is the key. A second hash catches collisions (none so far).

## Checks
- **Tolerance.** n = 11–13 give the same a(n) *and the same state counts* with (eps, rounding) = (1e−5, 1e4), (1e−7, 1e6), (1e−9, 1e8), (1e−11, 1e10). So no case sits near the threshold. n = 14 at (1e−11, 1e10) and n = 15 at (1e−7, 1e6) also gave identical a(n) and state counts. n = 16 was run only once, at (1e−9, 1e8).
- **Python and C++ agree** on a(n) and state counts for n ≤ 13, with independent hashing (Python rounds and takes the lexicographic minimum over the symmetries).
- **Interpretation of "simple".** Folds that are rejected *only* because something touches (a vertex lands exactly on an edge or another vertex, with no proper crossing) are common: 33,928 such rejections across the n = 12 search. So the reading matters. Under "touching is allowed" the answers are 1, 1, 3, 6, 6, 10, 11, 15 for n = 4..11, which disagree with OEIS from a(4). Under "touching is not simple" all twelve known terms match. So the OEIS terms use the strict reading, and so do mine.
- **Exact arithmetic** not done. All coordinates lie in Q(ζ_n), so an exact check is possible in principle; the tolerance sweep is the stand-in.

## What the optimal sequences look like
n = 13 to 16 all open with `0 1 0 2 1 0 3 2 1 0`: fold vertex 0 in, then 1, then 0 again, then 2, 1, 0, … a dent that deepens and widens from one corner (see `pics/n14.svg`: by fold 10 a quarter of the polygon has been pushed in as a flat-bottomed notch). After that the sequences differ. The early part is a triangle-number pattern; whether it's forced or just the first optimum the search happens to find is not checked (the reconstruction takes the lowest-numbered vertex at each step, which biases it toward that shape).

## Ideas for n ≥ 17
- Lossy transposition table (fixed size, overwrite) keeps the search correct, just slower.
- Branch and bound: a good lower bound is easy (the shape above), an upper bound on remaining folds isn't. Area alone gives none.
- Store only 8 bytes per state (hash + value packed) to double capacity.
- Both cores: split the first few levels.
