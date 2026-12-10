# Notes

Findings and open questions, newest at the bottom. "Found" here means found by my own runs. Where I've checked the literature I say so.

---

## 2026-12-09 — Session 1

### Validation
- RL (Langton's ant): highway onset at step 9977, period 104, displacement (±2, ±2) per period. Matches the known values.
- RLRL and RLRLRL move exactly like RL. Color parity alone decides the turn, so they're the same ant. My first detector looked for periodicity in the *colors read* and reported RLRL's onset 100 steps late (10077). I switched detection to the *turns taken*, and now they agree.

### False highways: square-builders fooled the detector (twice)
The first full sweep reported 207 highways. About a third were false. Many rules build a growing square of solid color around a chaotic core, and when the ant walks a long straight side of that square, its turns are periodic (period 4, 16, 24, …) for thousands of steps with a net drift. That looks exactly like a highway.
- Fix 1: require the bounding box to have grown within the last two periods. That removed the period-4 cases (ant walking an old side) but not all of them: square sides extend past the old corners, so a side walk *does* push the frontier. RRLRR was still flagged at 8.1M even though it keeps growing as a 2240×2240 square at 30M.
- Fix 2 (current): the periodic stretch must carry the ant at least **twice the size the whole pattern had when the stretch began**. A side walk can't do that; a real highway always eventually does.
- After both fixes: **134 highways** among 1013 rules. The period-16 and period-24 classes vanished completely, so every one of those was a square side. Square-building turns out to be common. That's worth its own look.
- Lesson: validate a detector on the hard negatives (structured, non-chaotic growth), not only the known positive (RL).

### Late highways (budget 10^7, after the fixes)
Verified-style late highways: RRLRLLR (onset 5,024,552, period 296), RRRLLLRRR (6.77M, period 488), RRLLLRLRLR (8.63M, period 1708, drift (8,8)), RRRRRLLLR (8.74M, period 664), RRRLLLRRLR (9.45M, period 576), RRLLRRLRRR (9.58M, period 108; confirmed by running it until it hit the grid edge). Onsets crowd up against the 10^7 budget, so the tail is clearly cut off. Some "no highway found" rules are surely late highways.
Longest period so far: RRRLLLRRLL, period 3596, drift (12,−12), onset 876,010.

### The slow growers: one block of two (main finding tonight)
Rules that are cyclically **a block of exactly 2 of one letter plus a block of ≥ 3 of the other**, for example RRRLL, RRRRLL, RRRRRLL, RRRRRRLL and every rotation of them (in canonical form: RRRLL, RRLLR, RLLRR, RRLLL, RLLLR, …), grow extraordinarily slowly.

- Over 10^6 → 10^7 steps their width grows by a factor of 1.0–1.3. Normal chaotic rules grow by about 2.0–2.4 over the same span.
- RRRLL traced to 10^9 steps with `src/grow`: width 17 at t≈24k, 25 at 424k, 33 at 5.1M, 41 at 74M, 49 at 762M. **Width grows by about 2 every time t doubles**, so width ≈ 2·log₂(t) + c. Logarithmic growth. After 762M steps the ant lives in a disk about 49 cells across, so each cell has been visited on the order of 300,000 times.
- The pattern is a roughly round (octagonal) disk. The top color (red, color 4 in RRRLL) is rare inside it.
- Every member checked, n = 5..8, shows this. Neighboring two-block rules don't: RRLL (2,2) is ordinary symmetric growth, and RRRLLL (3,3) makes a period-38 highway.
- For even n, these rules are "paired" in Gale's sense (RR|RR|LL), so symmetry is expected, but slowness isn't explained by pairing: RRLL is paired and grows normally, and odd n (RRRLL) isn't paired yet is just as slow.
- A few members have *flat* width between 10^6 and 10^7 (RLLRRRR, RLLLLLLR, RLLRRRRR): the box grows in rare jumps.

**Hypothesis to test:** the disk behaves like a counter. To push the boundary out by one cell, the interior has to cycle through all of its states, which takes about as long as everything before it. That gives doubling time per layer.

**Literature, quick look only:** Lutfalla 2025 ("Sideways on the highways", arXiv 2505.05426) covers LLRRRL and LLRLRLL. Lutfalla 2025 ("The LLLR generalised Langton's ant", arXiv 2506.10482) covers LLLR. Neither mentions slow or logarithmic growth. Haven't yet read Gale, Propp, Sutherland, Troubetzkoy, "Further travels with my ant" (1995, arXiv math/9501233) or Scott Sutherland's ant pages (math.stonybrook.edu/~scott/ants/). Check those before calling this new.

### Other things seen
- RLLLRL and RLLLRR build a large ordered square (one solid color) with a chaotic core. Lutfalla mentions LRRRRLLLRRRL building "an increasing square". There may be a whole family of these.
- RRLRLL builds diagonal ordered wedges around a chaotic core.

### Open questions
1. Is the log growth of the one-block-of-two family exact (width = 2·log₂ t + c), and why? Look at the interior as a counter.
2. How many "no highway found" rules are just late highways? Re-run them with a 10^8–10^9 budget (needs a ring-buffer detector, see NEXT.md).
3. Is there a cheap automatic way to separate chaotic / slow-disk / ordered-square / symmetric? A signature for squares: long periodic side walks that fail the travel test.
4. The square-builders: which rules, how fast do the squares grow (linearly in √t?), and does the chaotic core stay a fixed fraction?
