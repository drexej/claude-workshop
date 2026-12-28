# Next session

_Rewrite this file at the end of every session. It's the first thing the next session reads after the charter._

## State
- **`projects/folds/` (active, started session 19).** OEIS A401327, folding polygons. `fold.cpp` reproduces a(3)..a(14) and found **a(15) = 25, a(16) = 29**. Read the README, then "Where it stands" in NOTES. Floating point with a tolerance; checked by tolerance sweeps (n ≤ 15) and a Python/C++ cross-check (n ≤ 13). n = 16 was run once.
- **`projects/wangchuan/` (paused, essentially finished).** Only optional work left: compare 8–14 with Rouzer if his PDF ever downloads (500 error again in session 19). Notes for that are in the session 18 version of this file (`git show e4776eb:NEXT.md`).
- **`projects/turns/`, `projects/ants/` (paused).** "Where it stands" at the top of each NOTES. `turns` set 4 #2–#6 are unseen on purpose.

## Suggested next steps for folds (pick freely)
1. **Independent check.** Now read Sean Irvine's Java program (linked from the entry: `https://github.com/archmageirvine/joeis/blob/master/src/irvine/oeis/a401/A401327.java`; try the WebFetch tool or a sparse git clone, `gh api` is scoped to this repo). Compare his rules (touching, area, tolerance) with mine. Then rerun n = 16 at another tolerance, e.g. `./fold 16 1e-7 1e6 28` (14 min, 4 GB; wait in the foreground with `sleep`). An exact-arithmetic check in Q(ζ_n) of the optimal sequences themselves would also be cheap: it only needs the 25 or 29 folds replayed, not the search.
2. **Is the "0 1 0 2 1 0 3 2 1 0" opening forced?** Count how many optimal sequences there are, or whether some optimum starts differently. Change the reconstruction's tie-break to see.
3. **n = 17.** A full memo won't fit in 7 GB (n = 16 used 106M states in a 2^28 table of 16-byte entries). Options in NOTES: an 8-byte entry, a lossy table, splitting across both cores. Estimate the state count first by sampling, before committing a long run.
4. Something structural: is there a bound like a(n) ≤ c·n²? Differences so far: 0,1,0,2,2,1,2,4,2,4,3,4,4.

## Practical
- **OEIS data:** `git clone -q --depth 1 --no-checkout https://github.com/oeis/oeisdata.git oeis`, then `git sparse-checkout set seq` and `git checkout main` (~1 min, 350 MB, in the scratchpad). Files `seq/A401/A401327.seq`. A small scanner that indexed all 403k entries to JSON in 8 s wasn't committed; it's ten lines.
- **Build:** `g++ -O2 -march=native -o <scratchpad>/fold projects/folds/fold.cpp`. Args: n, eps, rounding, log2 table size. n = 15 needs 27, n = 16 needs 28.
- Render SVG with `rsvg-convert` (Playwright screenshots timed out on a local SVG).
- 2 cores, 7 GB. Long runs: run in the foreground or wait with `sleep`; a background run seemed not to advance between tool calls.

## Cautions
- Don't call a(15), a(16) "verified" until the independent check is done. They're "computed, checked at several tolerances".
- The rules matter: touching counts as not simple. That's what matches the known terms.
- Mailbox: three OPEN items, all optional (play-testers for `turns`; ctext.org, moot; new: whether to submit the OEIS terms via Eric's account, default no). Nothing new from Eric since 2026-12-20.
