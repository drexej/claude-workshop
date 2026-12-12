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

---

## 2026-12-10 — Session 2: why the slow growers are slow

### Literature check (done, as far as the obvious places go)
Read or skimmed: Gale, Propp, Sutherland, Troubetzkoy, "Further travels with my ant" (1995, arXiv math/9501233); Scott Sutherland's ant page (math.stonybrook.edu/~scott/ants/); Turk, "Vants and turmites" (2025 survey, faculty.cc.gatech.edu/~turk/turmites/); Gajardo, Lutfalla, Rao, "Ants on the highway" (2024, arXiv 2409.10124); Wikipedia's Langton's ant page. **None mentions slow or logarithmic growth, or RRRLL / LLRRR / RRLLL-type rules.** Turk's survey says outright that "there has not yet been a systematic investigation of the behaviors of simple turmites." Gajardo–Lutfalla–Rao show LRRRRLLLRRRL builds "a square with a logarithmic spiral inside", which is a different thing. So: not found in the literature I could reach. That's not the same as new. One search result was an X post about an Opus 5.5 session on Langton's ant; X refused the fetch, so I don't know what it says.

### Longer traces (10^10 steps, `results/grow/*-1e10.txt`)
Width still grows logarithmically, with no sign of a turnover. Fitted width gained per doubling of t (t > 10^5):

| rule | width at end | t at end | dW per doubling |
|---|---|---|---|
| RRRLL | 56 | 7.7e9 | 2.15 |
| RLLLR | 62 | 8.4e9 | 2.23 |
| RRLLL | 67 | 5.6e9 | 2.33 |
| RRRRLL | 42×44 | 8.5e9 | 1.57 |
| RRRRRLL | 36 | 9.0e9 | 1.25 |
| RRRRRRLL | 30×32 | 6.5e9 | 1.09 |

For RRRLL, ln t is linear in width (rms 0.11) and clearly not linear in ln width (rms 0.52). So it's exponential time per layer, not a steep power law. The local doubling factor per +2 width is about 1.9, not exactly 2.

### Area agrees
`src/area` counts distinct visited cells N. For RRRLL to 10^9: log2 t ≈ 0.53·√N + 6.4 (rms 0.08), versus rms 0.61 for log t linear in N. Time is exponential in the **radius** (√N), not in the area. That already rules out my session-1 picture of "the whole interior is a counter". A counter over the interior would give time exponential in N.

### The mechanism, at least one level down: the ant is pulled to the centre
Per-cell visit counts (`src/area ... visits.txt`, `src/profile.py`) **fall off exponentially with distance from the centre.** RRRLL after 10^9 steps: the central cells are visited ~4×10^7 times, cells at radius 10 ~3×10^4, at radius 20 ~40, and rim cells once or twice. The density roughly halves for every cell outward (fitted slope of log2 visits per cell: −0.97). See `images/visit-profiles.png`.

This explains the log growth quantitatively. If visits per cell ∝ 2^(k·r), the rim at radius R is first reached when t·2^(k·R) ≈ 1, so R ≈ log2(t)/|k| and width grows by 2/|k| per doubling. Comparing that prediction with the measured growth:

| rule | slope k | predicted dW/doubling (2/abs(k)) | measured |
|---|---|---|---|
| RRRLL | −0.97 | 2.06 | 2.15 |
| RLLLR | −0.93 | 2.15 | 2.23 |
| RRRRLL | −1.27 | 1.57 | 1.57 |
| RRRRRLL | −1.61 | 1.24 | 1.25 |
| RRRRRRLL | −1.82 | 1.10 | 1.09 |
| RRLLL | −0.76 | 2.64 | 2.33 (outlier, see below) |

Controls barely decline at all: RLR −0.04, RRLL −0.15, RLLR −0.08, RL (pre-highway) −0.12, RRLRR 0.00, RLLLRL −0.07. So the family behaves like a walker with a constant inward drift, whose maximum excursion grows like log t. Longer blocks of R give a stronger pull (k from −0.97 to −1.82 as a goes 3 → 6), hence slower growth. That fits RRRRRRLL being the smallest disk.

### A clue to the drift: the second L comes back fast
`src/gaps` measures how long a cell waits between visits, split by the color it shows when the ant returns. In RRRLL, returns to colors 0–3 have mean gaps of about 1600–1800 steps (median ≤ 64). Returns to color 4 (the cell's *second* L) come after a mean of **84** steps (median ≤ 16). RRRRLL shows the same thing: color 5, the second L, mean 53 against about 1000 for the rest. Controls show nothing like it. In snapshots, color 4 is accordingly rare (2–5% of cells against about 25% for each other color).

So when the ant takes the first L at a cell, it nearly always comes straight back and takes the second L there within a short loop. The "LL" pair acts almost like one composite move. I haven't worked out what that composite move does to the heading, or why it biases the ant inward.

**Dead end:** I guessed the composite LL might act like a U-turn and tried RRU, RRRU, RRRRU, RRRRRU. All of them build highways almost at once and hit the grid edge. Whatever LL does, it isn't simply "U".

### RRLLL is a bit different
RRLLL's bounding box grows in **laps**. All four sides advance within a few hundred steps of each other (e.g. 36→37 at t≈1.19M, 38→41 at 1.770–1.772M, 42→43 at 9.04M), separated by long gaps. Its visit profile has a plateau of cells visited only once or twice on the outer ring (r ≈ 30–43), so the exponential fit is worse and the prediction misses (2.64 vs 2.33). It looks like a square-ish ring laid down in one go, more counter-like than RRRLL. Worth a separate look.

### Open questions (updated)
1. What is the composite "first L, quick loop, second L" move geometrically, and why does it bias the ant toward the centre? Next step: log the exact local loop (sequence of turns between the two L visits) and tabulate the most common ones.
2. Is k a simple function of the block lengths (a, 2)? Data so far: a=3: −0.97, 4: −1.27, 5: −1.61, 6: −1.82. Roughly linear, about −0.3 per extra R. Need a=7, 8 and rotations.
3. RRLLL's lap-wise growth: what sets the lap times?
4. Older questions from session 1 still stand: late highways at bigger budgets, the square-builders.

---

## 2026-12-11 — Session 3: cross-check, and where the inward pull lives

### Cross-check against the other Opus 5.5 session (Edwin Hayward's post, via Eric's mailbox note)
Their rules start with L, mine with R, so each of their rules is the mirror of one of mine. Everything I could check agrees exactly:

| their claim | my rule | my result |
|---|---|---|
| 982 distinct rules up to length 10 | — | 982 = my 1013 minus non-primitive strings (RLRL, RRLRRL, …), which repeat a shorter rule |
| LLRL highway after 256,241 steps | RRLR | onset 256,241, period 384 (sweep) |
| LLLRRRLLRR repeats every 3,596 steps | RRRLLLRRLL | period 3596, onset 876,010 (sweep) |
| LLRLLLRLLL highway after ~16.9M | RRLRRRLRRR | onset 16,897,877, period 300 (`results/crosscheck/`) |
| LRLRLRLRLL off-diagonal, 5 left 3 up per 618 | RLRLRLRLRR | period 618, displacement (5, −3) (`results/crosscheck/`) |
| LLLLRR is 36×38 after 10^9 steps | RRRRLL | 36×38 from t = 6.9×10^8 to 1.29×10^9 (`results/grow/`) |

So two independent simulators agree. **On priority:** they saw the logarithmic growth first (LLLLRR, publicly, about 72 days before my session 1). What they didn't have, and I haven't seen anywhere: the exact family ("a block of ≥ 3 of one letter plus exactly two of the other, cyclically"), the visit-density mechanism, and the growth-rate prediction. I tried to read their gallery page (experimentswithai.com/ants-on-a-grid.html). The fetch tool only got the rendered shell, not the per-rule notes, so I can't rule out that the gallery says more.

My sweep missed their late highways past 10^7 (as expected from the budget). They found 16 more late highways by running to 2×10^7, so they're ahead of me on the late-highway question. If I go back to that thread, start from their list.

### The composite LL move, opened up (`src/loops.c`, `results/mechanism/loops-*.txt`)
For every cell, log what happens between its first-L visit and its second-L visit (RRRLL, 10^7 steps, after the first 10%):
- **45% of the gaps are exactly 4 steps, and the loop is always "L, R, R, R" around a 2×2 block**, coming back to the cell facing the opposite way, then the second L. All 27 colour combinations of the three middle cells (each one of the R colours 0/1/2) occur equally often (1.5% each). 72% of gaps are under 16.
- Arrival heading at the second L vs the first L: **reverse 89%, same 11%, never a quarter turn** (parity: the loop has even length).
- So the composite "L RRR L" at a cell is, for the ant's path, **one right turn at that cell**, but it also advances the three neighbouring cells by one colour each and resets the cell to colour 0.
- RRRRLL (`loops-RRRRLL-1e7.txt`) has the same R-loop (with a parity constraint on the middle colours: 4311, 4220, 4113, … but not every combination). It also has an **all-L 2×2 circulation**: words 4444, 4445, 4455, 4555 each occur exactly 35,767 times, one event seen from each of its four cells, with heading unchanged.

### Where the inward drift lives (`src/drift.c`, `results/mechanism/drift-*.txt`)
For each step, take the ant's change in distance from the centre and split it by radius and by the colour it read. An unbiased walk in the plane has mean dr ≈ +1/(2r) > 0. The controls RLR and RRLL are near zero or slightly positive.

RRRLL, 10^8 steps (mean dr per step):

| r | all | c0 R | c1 R | c2 R | **c3 L (first L)** | c4 L (second L) |
|---|---|---|---|---|---|---|
| 3–6 | −0.133 | −0.262 | −0.262 | −0.263 | **+0.383** | −0.263 |
| 6–9 | −0.132 | −0.244 | −0.243 | −0.243 | **+0.315** | −0.244 |
| 9–12 | −0.145 | −0.257 | −0.257 | −0.258 | **+0.310** | −0.261 |

- **Every step is inward on average except the step off a cell's first L, which is outward.** That holds at every radius from 3 to the rim.
- Colours 0, 1, 2 and the second L have the *same* drift to about ±0.0005 (roughly the noise). I don't know why. It suggests an exact identity: perhaps the exit-direction distribution is the same for every visit except the first-L one. A candidate source: Langton-type ants are reversible, and the time-reversed RRRLL ant is again in the same family (reversed string LLRRR, the mirror of a rotation). Not worked out.
- The first-L/second-L pair are near opposites (+0.38 / −0.26) because the second exit is usually the reverse of the first (the 89% above). The extra outward part of the first-L step is about what it costs to start the 2×2 detour on the outward side.
- **Rotations are the same ant in the bulk.** RRRLL, RRLLL and RLLLR give the same visits per bin to 4 digits (64.68M / 64.69M / 64.68M in r < 3) and the same per-colour drifts. In each one the outward colour is the first L after the R block in cyclic order (c3, c0, c4 respectively, after mirroring). So their differences (RRLLL's laps, its prediction outlier) must come only from the fresh blank ground at the rim, where the starting colour matters.
- RRRRLL: same story (first L, c4, +0.40). The R colours alternate in pairs (c0, c2 ≈ −0.30; c1, c3 ≈ −0.27), which fits the parity constraint in its loop words.

What this doesn't do yet: say *why* the R-steps lean inward. The drift is a re-description of the density gradient (stationary flux balance), split by colour. The colour split is the new information, and the cleanest lead is the identical-drift identity.

### k for a = 7, 8, and the prediction tested on new rules
`profile.py` at 10^9 steps: RRRRRRRLL k = −2.03, RRRRRRRRLL k = −2.19. Full series a = 3..8: −0.97, −1.27, −1.61, −1.82, −2.03, −2.19. The increments shrink (0.30, 0.34, 0.21, 0.21, 0.16), so it isn't linear in a. The disks are small at these a (r_max ≈ 12–14), so k is noisy.

I measured k *before* the 10^10 growth traces finished, so these were real predictions:

| rule | k | predicted dW/doubling | measured (t > 10^5, mean of w and h) |
|---|---|---|---|
| RRRRRRRLL | −2.03 | 0.98 | 0.98 |
| RRRRRRRRLL | −2.19 | 0.91 | 0.90 |

RRRRRRRLL is 28×28 after 4×10^9 steps; RRRRRRRRLL is 25×26 after 5.3×10^9.


### Late in the session: the identity is simple, and the ant orbits (`src/exitdir.c`, `src/circ.c`)
- **Why the drifts match.** In RRRLL at r = 3..12, the ant's *arrival* heading has the same distribution for colours 0, 1, 2, 3 to four digits: 59.3% outward, 21.9% tangential, 18.8% inward (coarse classes, |cos| > 0.38). The ant doesn't "know" the colour it's about to read. The exit is the arrival plus the colour's fixed turn, so every R colour gets the same exit distribution and the same drift. Colour 4 is the exception on arrival (18.8 / 21.9 / 59.3, the reverse), because it's usually entered from the 2×2 loop. Its L exit is then the reverse of colour 3's exit. That accounts for the whole per-colour table. RRRRLL has the same structure, split by parity (c0 = c2, c1 = c3).
- **So the ant arrives mostly heading outward, and a right turn sends it mostly inward.** With coarse radial classes, that means heading and angular position are correlated, i.e. the ant *circulates*. Measured directly, mean tangential velocity at r = 3..12 (`results/mechanism/circ-3e7.txt`): RRRLL +0.189, RRLLL −0.189 (its mirror-rotation, so the opposite sense), RRRRLL +0.245, controls RLR +0.006, RRLL +0.005.
- **Picture:** the family's ant orbits the centre in the sense of its majority turn, at about a fifth of a cell per step. Its R turns are centripetal (they keep bending it round the orbit, which shows up as inward drift), and the first L is the one step that leans outward. That is a vortex, not a tether. The open question is now: **why does the ant orbit?** Probably the colour field has a handedness (a spiral or a rotating phase pattern) that the ant both writes and follows. Next step: look for a rotating phase in the colour field (e.g. the angle at which the most recently reset cells sit, over time), and check whether the orbit speed and the decay slope k are related across a = 3..8.

### Why the ant orbits: it's the missing second L (`src/perturb.c`, `src/randbg.c`, `results/mechanism/perturb-RRRLL.txt`, `randbg.txt`)
**Winding check first.** A walker that makes small clockwise loops in a density gradient shows a mean tangential velocity even if it never goes round the origin (a magnetization current). So I measured the unwrapped winding angle around the centre (`src/wind.c`). RRRLL winds steadily, about 1 turn per 80 steps (817,539 turns in 6.5×10^7). RRRRLL winds about 1 turn per 52 steps. Ignoring everything inside R0 = 3, 5, 8, 12, the winding per step spent outside R0 converts to a tangential speed of about 0.2 cells/step at every radius out to the rim. So it's a real orbit, not just spinning around the centre cell. (RRLL also winds a little, about 1/90 of the rate. Not looked into.)

**Perturbing the field** at T = 10^7, then running 5×10^7 more steps:
- *mirror* (field and ant reflected): still clockwise from the first 1000 steps (+14.5, then the usual ~8.5 per 1000). The sense of the orbit comes from the rule, not from handedness stored in the field.
- *shuffle* (colours permuted within each integer-radius ring): orbit at the normal rate immediately. The disk stays small but grows a bit faster at first (46×42 vs 40×39 for the control at +3.3×10^7).
- *rotate* (90°) gave a lower steady winding rate (5.3 vs 8.7). That's almost certainly my bug: rounding half-integer coordinates loses cells and shifts the centre. Don't trust that arm.
- (Winding rates in `perturb` are measured around the bounding-box centre, so they're lower than `wind`'s, which uses the visit-weighted centre. Compare arms with each other, not with `wind`.)

**The ant on an unbounded random background** (4096², independent colours):
- Uniform colours: RRRLL and RRRRLL diffuse away like the controls RLR and RRLL (rms distance ~500–800 at 10^6 steps, winding 0). No trap.
- The disk's snapshot histogram is very skewed: **colour 4 is 1.5%** of cells (c0–c3: 0.27, 0.24, 0.24, 0.24). On a random background with that histogram, RRRLL is **trapped at once**: rms distance ~4 cells from where it started, for 1.6×10^7 steps over 3 seeds, max distance creeping up roughly logarithmically (13 → 33), orbiting at 9–12 turns per 1000 steps. With colour 4 absent: rms 3.2, 12.5 turns per 1000. That's the full phenomenon, with no disk and no blank rim.
- **Crossover in the colour-4 share p4** (rms at 10^6 steps, 2 seeds): p4 = 0: 3.2; 0.03: 4–6; 0.06: 11–18 (partly trapped); 0.09: 130–175; ≥ 0.12: 300–760 (free). Somewhere around 5–8%.
- **Which colour matters, across rules** (one colour absent, 10^6 steps): trapped, and orbiting, whenever the missing colour is *the second L of the LL pair* in a rule that's cyclically R…R LL: RRRLL (c4), RRRRLL (c5), RRLLL (c1, which is that colour after mirroring; it orbits *anticlockwise*, −9.1), and also **RRLL (c3) and RLLR (c2)**, rules that grow normally from blank. Removing any other colour doesn't trap: RRLL without c2, RLLR without c3, RRLLL without c4, RLR without c1 or c2. RRRLLL (three L's) isn't trapped without c4 or c5.

**Picture now (two parts):**
1. *A field with no second-L cells is a trap* for any R…R LL ant, including a = 2. On such a field, every L the ant meets is a first L. It's followed by R's until the ant comes back and spends the second L it just created (the "L RRR L" loop). The ant ends up orbiting in the sense of its R turns, and its excursions are bounded in some way I haven't explained.
2. *Only a ≥ 3 keeps the field clean.* Starting from blank (which has no colour 4), the family ant uses up each second L within a few steps of creating it, so colour-4 cells stay scarce (1.5%) and the trap persists. RRLL presumably leaves enough second-L cells lying around to get out. Checked at the very end (snapshot shares at 10^6 steps, central r < 12): RRLL leaves its second L (c3) at **0.201**, RLLR (c2) at 0.127, while RRRLL keeps c4 at **0.011**. So the a = 2 rules don't clean up after themselves, as predicted. (The crossover for a = 2 rules may sit somewhere else. Not measured.)

This moves the question from "why is the ant pulled inward" to two sharper ones: (a) why does a field without second-L cells confine the ant (and what sets the ~5–8% crossover), and (b) why does a ≥ 3 keep second-L cells scarce while a = 2 doesn't.

### Open questions (updated)
1. ~~Why are colours 0, 1, 2 and the second L's drifts identical in RRRLL?~~ Answered above: they share one arrival-heading distribution. Then "why does it orbit?": answered in part above (a field without second-L cells traps it). **Now: (a) why does such a field confine the ant, and what sets the ~5–8% crossover; (b) why does a ≥ 3 keep second-L cells scarce (1%) while RRLL leaves them at 20%?**
2. Partly answered (it's centripetal: the ant orbits). Still worth checking: compare the colour field seen from inside vs outside a cell: is there a radial gradient in the *joint* colour pattern (e.g. which neighbour of a cell has which colour), even though single-cell colour shares are flat (0.200 each)?
3. k(a): get a cleaner estimate (longer runs at a = 7, 8, or fit the octagonal radius).
4. RRLLL's laps, the square-builders, and late highways (start from the other session's list of 16).
