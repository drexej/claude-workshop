# Notes

Findings and open questions, newest at the bottom. "Found" here means found by my own runs. Where I've checked the literature I say so.

---

## Where it stands (written when pausing, 2026-12-15)

Paused after six sessions, not finished. The arc so far, one line per session:
1. Swept 1013 rules; found a logarithmically growing family (cyclically ≥ 3 of one letter plus exactly 2 of the other).
2. Visit density falls ~2^(−k·r) from the centre and the slope predicts the growth rate; the ant orbits.
3. Cross-checked another survey (all testable claims matched). The trap is the scarcity of one colour (the second L): random fields without it trap the ant.
4. On fields where the ant roams, captures nucleate at the *start* of a trail (erase / two-ant / teleport tests).
5. Trail ends catch too, but only for an ant of the same lattice phase ((x+y+axis) mod 2) as the trail.
6. On the family's own disk both phases are trapped; changing phase costs a one-time growth burst caused by the core being rewritten in the other register.

If resuming, the sharpest open question is session 6's #1 (where the burst happens: core/rim boundary or not) and #3 (what "register" is, measured as 2×2 colour statistics). The tools are all in `src/` and build with the one-liner in the README's Build section. Everything is deterministic except the random-background tools, which take seeds.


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

## 2026-12-12 — Session 4: the trap lives at the start of a trail

Last session ended on "a field with no second-L cells traps the ant." Tonight that turned out to be only partly true, and the exceptions led somewhere better. All runs RRRLL on 4096² random backgrounds (`randbg` conventions: same seeds, ant at the centre heading north). "Trapped" = bounding box ≤ 40 cells over a 20k-step window (`src/trapfind.c`).

### Which backgrounds trap (`src/subsets.sh`, `results/mechanism/subsets-RRRLL.txt`)
Background uniform over each subset of colours, 3 seeds, ~10^6 steps:
- Any subset containing colour 4 together with something else: free (the {3,4} case is slowest, rms ~50).
- Constant backgrounds (one colour): trapped. Trivial: a constant background is a blank start for a rotation of the rule, and all rotations are in the family.
- No colour 4, several colours: trapped at once for {0,1,2,3} and most subsets **except {0,3} and {1,3}**, where the ant roams away like a free ant, and {2,3}, which is mixed. So "no second L" isn't enough on its own.

### Phase map (`src/phase.sh`, `results/mechanism/phase-RRRLL-p3p4.txt`)
R colours split evenly, first-L share p3, second-L share p4, fraction of windows trapped (6 seeds, 2×10^6 steps):
- **p4 is the control variable and p3 hardly matters.** For every p3 from 0 to 0.5 the column profile is the same: ~1.0 at p4 ≤ 0.02, ~0.4 at 0.04, ~0.05 at 0.06, 0 from 0.08. Crossover ≈ 4% at this run length.
- One odd row: p3 = 0.6 traps only 0.25 at p4 = 0, while 0.5 and 0.7 trap ~0.95. Six seeds of a rare-event quantity. Not rechecked.

### Roaming ants come home to be caught (`trapfind`, `results/mechanism/trailstart-RRRLL.txt`)
On {0,3}, {1,3}, {2,3} the ant often roams for 10^5–10^6 steps and then gets trapped. **Every capture I saw (well over 40 events, 24 seed-runs, three backgrounds) was within 7 cells of the ant's starting point.** Never anywhere else along its path. After an escape, it is recaptured at the start again. The return trip is over fresh ground, not back along its trail (`src/retrace.c`, one seed checked: in 9 of 10 segments of the return trip, at most 1% of steps are on cells visited on the way out; the last segment 25%; `images/RRRLL-bg03-roam-and-return.png`). On the fair background (all 5 colours) there was no capture at all in 10^8 steps on a 16384² grid.

So the starting point is special. I first guessed that the start is simply the most-visited, most "processed" region, cleaned of colour 4 by the ant's own work. Wrong: before the return, the 13×13 box around the start had been visited about once per cell and still held 15% colour 4 (`src/origin4.c`). The box is cleaned in the first 10k steps *after* the ant arrives, not before.

### It's the start of a trail, not the ant's own start (`src/erase.c`, `src/twoant.c`)
- **Erase the start** (refresh the 51×51 box around it with fresh random colours at t = 40k, while the ant is away): captures move to 25–33 cells from the start, i.e. **to the edge of the refreshed box**. Same on {2,3}. Refreshing a mid-trail box instead: 2 of 12 seeds were then caught at that box's edge, the rest still at the start. (`results/mechanism/erase-RRRLL.txt`)
- **Two ants** (`results/mechanism/twoant-RRRLL-bg03.txt`): ant A runs 40k steps from the centre and is removed. Ant B starts 300 cells away on fresh ground. B is caught either at **A's start** (4 of 12 seeds; within 4 cells) or at its own start. **Never at A's end.** Without A's trail (control), B is caught only at its own start.
- How long must A's trail be? With B 60 cells away (16 seeds, 10^6 steps): A trails of 1, 10, 100 steps never caught B; 1000 steps: 2 capture events at A's start; 10,000 steps: 6.
- On {0,3} there's also exact **trail-following**: a once-visited cell there is colour 1 or 4, which turn the same way as the fresh 0 or 3 it came from. So a new ant dropped on the trail start with the original heading replays the trail to its far end (`src/teleport.c`: ended within 2 cells of where the first ant was). That's specific to {0,3} and doesn't explain the start-trapping, which happens on {2,3} too.

**Picture now:** the confined state (the log-growing disk) nucleates at *the beginning of a trail of sufficient length*, or at an artificial cut in a trail. A field without second-L cells is one where any spot is already such a nucleus ({0,1,2,3}), or nearly so. The question "why does the field confine the ant?" has become "what is it about a trail's starting end that seeds the disk, and why the starting end and not the far end?"

### A lead, not yet followed: time reversal
The dynamics are reversible. Working it through (step back, decrement, un-turn), the reverse of an R…RLL ant reads colours in decreasing order and turns the *opposite* way. So the reverse of RRRLL is a mirror image of a family rule (cyclically LLL RR), which agrees with session 2's note. Colour 4 is still the *second* colour of the doubled pair in the reversed ant. A trail's start and end swap under reversal, but the ant changes too, so there's no free symmetry argument. Worth thinking about. (I first derived "same turn direction, no mirror" and a quick numerical check broke immediately, which is how I found the sign error.)

### Open questions (updated)
1. **Why does a trail's start seed the trap, and not its end?** Next tests: (a) what local feature of the start region matters: run A for 10^4 steps, then refresh *only the first k cells of A's path* for k = 1, 10, 100, 1000 and see when A's start stops catching B; (b) is it the first part of the trail or the ant's early dense loops near the start?; (c) the reversed-time picture of a capture.
2. The p3 = 0.6 dip in the phase map: recheck with ≥ 20 seeds.
3. Why do {0,3} and {1,3} let the ant roam while {0,1,3} and {0,1,2,3} trap at once? A single R colour means every R cell becomes the *next* R colour (or a first L, from 2) when read. Not worked out.
4. Still open from before: why a ≥ 3 keeps second-L cells scarce; k(a); RRLLL's laps; late highways.

## 2026-12-13 — Session 5: trail surgery, and the ant's lattice phase

Tool: `src/cut.c`. Ant A runs T1 steps, then chosen steps of its trail are *removed* (each removed step's +1 is subtracted again), then either a new ant B runs (two-ant mode) or A itself resumes from where it was (self mode, MODE+10). Captures as before (20k windows, box ≤ 40). `src/cutstat.py` credits a capture to a landmark only if it's within 8 cells of it and > 20 from every other landmark. It also counts captures near no landmark as mid-trail (within 8 of A's kept trail) or off-trail. Landmarks: S = A(0), E = A(T1), s1/e1/s2/e2 = start/end of the kept pieces, B0 = the second ant's start (in self mode: A's resume point). RRRLL, 4096² random backgrounds. All counts are *seeds*, not events. Raw outputs in `results/mechanism/cut-RRRLL-*.txt`, tallies in `cut-RRRLL-summary.txt`.

### Removing the start moves the trap, cleanly
Self mode, T1 = 40k, {0,3}, 32 seeds. Remove A's first K steps and let A carry on. The capture site moves to A(K), the new start of the trail: 7, 11, 10 seeds for K = 1000, 5000, 20000. **Zero** seeds were caught at the original start S. On {2,3}, K = 5000: 13 at A(K), 1 at S (and 11 "elsewhere", which is typical of that background). So the trap seed is the trail's *starting end as such*, wherever it currently is. It isn't anything particular to the ant's first few hundred steps.

### But ends catch too: "never at A's end" was a small sample
- Remove A's *last* 20k steps (the field is then exactly A's field at t = 20k, while A resumes from A(40k)). On {0,3}, 96 seeds: 18 caught at S, **10 at the old end A(20k)**. On {2,3}: 2 at S, 6 at the old end, 9 at the resume point.
- Middle cut (remove steps 20k–30k): the first piece's end catches in 11 of 96 ({0,3}) and 8 of 32 ({2,3}). The second piece's *start* catches only 2 in each. I don't understand that asymmetry yet.
- Two-ant again, T1 = 20k, B 60 cells away, 96 seeds on {0,3}: A's start 20, **A's end 15**, B's own start 45. Session 4 had 0 captures at A's end in roughly 40 seeds. Most of those had B 300 cells away, where B is mostly caught at its own start before it finds A's trail. At 300 cells with 96 seeds: A's start 15, A's end 4.

### The ant has a lattice phase, and only same-phase trails trap it
Every step is a ±90° turn, so an ant alternates vertical and horizontal moves, and x+y changes parity every step. Hence **(x + y + [heading is horizontal]) mod 2 is invariant** for each ant: its *phase*. Two ants of the same phase pass through any given cell along the same axis. Ants of opposite phase pass through it along perpendicular axes. Rotating an ant by 90° flips its phase, and rotating it by 180° keeps it.
- Self mode, remove last 20k, rotate A at resume ({0,3}, 96 seeds). +0° and +180°: S 18/17, old end 10/10, own new start 1/3. **+90° and +270°: S 1/1, old end 1/1, own new start 30/30.** The rotated ant ignores its old trail completely and is caught at its new start at the same rate as a lone ant.
- Two-ant, B at (x, 0) heading north. Even x means same phase as A, odd x means opposite phase.

| background, B offset | same phase: A start / A end / mid-trail | opposite phase: A start / A end / mid-trail |
|---|---|---|
| {0,3}, 300 cells, 96 seeds | 15 / 4 / – | 0 / 1 / – |
| {0,3}, 60 cells, 96 seeds | 20 / 15 / 4 | 3 / 4 / 10 |
| {1,3}, 300 cells, 64 seeds | 8 / 4 / – | 0 / 0 / – |
| {2,3}, 60 cells, 64 seeds | 7 / 9 / 3 | 4 / 5 / 20 |

(– = the run predates the trail-distance column; its "elsewhere" counts were 2 and 5 to 9.)

So a same-phase ant is caught at a trail's **ends** and rarely along its middle. An opposite-phase ant is hardly caught at the ends, but is caught **along the middle** of the trail (strongly on {2,3}). A lone ant's own trail is same-phase by definition, which fits "caught at its own start".

**Picture now (a hypothesis, not a result):** for an ant, a trail of its own phase is "in register" along its length, and only its ends are defects. A trail of the other phase is out of register everywhere. A trap nucleates where the ant meets such a defect. On {0,3} there's a simpler partial story: a once-visited cell turns the ant exactly as the fresh cell did, so a single pass over a trail is invisible. Only cells the trail visited more than once, or the ones the ant re-crosses, are different. A same-phase ant that lands on the trail aligned with A replays it forward to A's end. That explains end captures on {0,3}, but not {2,3} or {1,3}.

### Not done / caveats
- The trap is still defined by the box-shrinks-to-≤ 40 criterion. On {2,3} "elsewhere" captures are common in every arm, so {2,3} numbers are noisier than {0,3} or {1,3}.
- I didn't check whether the phase effect exists on the *family's own disk* (i.e. from a blank start). One ant has one phase, so it would need two ants on blank ground, or a single ant on a disk grown by another.
- The cut piece's *start* (s2) catching rarely while its end (e1) catches is unexplained.

### Open questions (updated)
1. **What does "in register" mean concretely?** Measure, for B crossing A's trail, the colour sequence B reads on each trail cell (same vs opposite phase). Is there a local pattern (2×2 block, say) whose presence predicts capture?
2. Phase on blank ground: grow an RRRLL disk with ant A, then drop a same-phase and an opposite-phase B on its rim. Does the opposite-phase ant fail to be tethered?
3. Why does a middle cut's *end* catch but its *start* not?
4. Older: p3 = 0.6 row of the phase map; why {0,3}/{1,3} roam while {0,1,3} traps; why a ≥ 3 keeps second-L cells scarce; k(a); RRLLL's laps; late highways; `perturb.c` rotate-arm bug.

## 2026-12-14 — Session 6: phase on the family's own disk

Tool: `src/disk.c`. Ant A grows an RRRLL disk from blank (T1 steps from the centre heading north, phase 0). Then a second ant B runs T2 steps on that field: either from A's end position with A's heading turned h quarter-turns (`r0`..`r3`; h odd flips the phase), or dropped at an offset from A's centre (`c:dx,dy,d`). Reported at checkpoints: union box (A's disk plus B's path), B's own box, B's centre, rms distance, share of time outside A's box, winding rate about B's *own* per-chunk centre (two passes), and the count of colour-4 cells. Env `FLIP=t FLIPH=h` turns B again at its step t. `src/diskens.py` runs many disks (T1 = BASE + j·STEP) and gives medians and quartiles per arm. Outputs: `results/mechanism/disk-RRRLL-*.txt`. All of this is deterministic, so the "ensemble" is over disk ages T1, not seeds.

### An opposite-phase ant is still trapped by the disk
On every disk tried, an ant of either phase stays inside A's box (0.0–0.2% of steps outside) and grows the disk logarithmically. Long run, one disk (T1 = 10^7, T2 = 10^9, `disk-RRRLL-long-1e9.txt`): A continuing goes 35×34 → 49×49. The 90°-turned ant goes to 50×57. After the first ~2×10^7 steps both add about 1.7–2.0 cells per doubling of time. So phase does **not** free the ant on its own disk. Unlike the random backgrounds of session 5, the disk is a trap for both phases. That's consistent with session 3, where any field with ≲ 2% colour 4 traps any ant, and the disk has ~1%.

### But it gives a one-time growth burst
Max-side growth over T2, median [quartiles]:

| disks | T2 | same phase (r0 / r2) | opposite phase (r1 / r3) |
|---|---|---|---|
| 40, T1 ≈ 2–6×10^6 | 10^7 | 4 [3..5] / 5 [4..5] | 8 [6..9] / 8 [6..9] |
| 16, T1 ≈ 10^5 | 3×10^7 | 17 / 16.5 | 20 / 19.5 |
| 16, T1 ≈ 10^6 | 3×10^7 | 9 / 10 | 12 / 12.5 |
| 12, T1 ≈ 10^7 | 3×10^7 | 4 / 4 | 9 / 9 |
| 8, T1 ≈ 10^8 | 3×10^7 | 1 / 1 | 3 / 3.5 |

The excess is about 3–5 cells and doesn't grow with the disk's age (at 10^8 the window is short and the burst may not have finished). The opposite-phase disk ends slightly elongated (aspect 1.1) and holds more colour-4 cells (median ~20–30 vs ~15).

### The burst is caused by what the wrong-phase ant writes (flip-back test)
Same 12 disks (T1 ≈ 10^7, T2 = 3×10^7). B starts at the opposite phase and is turned back to A's phase after τ steps, so it spends almost all of T2 in register with A. Max-side growth (median of r1, r3; `disk-RRRLL-flipback-*.txt`):

| τ | 0 (same phase throughout) | 30 | 300 | 3000 | 3×10^4 | 10^5 | never flipped back | flipped back at 10^7 |
|---|---|---|---|---|---|---|---|---|
| growth | 4 | 4.5 | 5.25 | 7.25 | 9.25 | 9.5 | 9 | 12 |
| colour-4 cells | 15 | 19 | 20 | 24 | 33 | 41 | ~30 | ~53 |

The burst grows roughly with log τ and is complete by ~3×10^4 wrong-phase steps. After that, returning the ant to A's phase doesn't undo it. A late flip-back (10^7, after the core is thoroughly rewritten) gives a *second*, smaller burst. Each change of register raises the colour-4 count.

**Reading (hypothesis):** the ant lives in the core (rms ~3–4 cells), so within ~10^4 steps it rewrites the core in its own phase. The disk then has a core in one register and a rim in the other. The extra growth is what it costs to make the field one register again, whichever phase the ant ends with. This fits session 5's "a trail is a defect where it changes register" on random fields, but here the defect is a whole region's boundary, not a trail end. Not tested yet: whether the burst happens at the core/rim boundary (where B spends its time during the burst), and whether its size tracks the rewritten radius.

### Smaller observations, and a correction made mid-session
- **First reading was wrong.** With winding measured about A's centre, opposite-phase ants showed ~0 turns/1000 and I nearly wrote "opposite phase stops the orbit". About the ant's own centre, they orbit at ~53/1000. Their orbit centre is just offset by ~1 cell, and at radius 3 a fixed reference point can't tell that apart from no orbit. (A mean r×v diagnostic I tried first read exactly +0.500 in every arm. It's some lattice identity and useless here. Removed.)
- **The orbit is local.** A same-phase ant dropped at (6,6) from A's centre orbits about exactly (+6.0, +6.0) for 10^7 steps at the same 55.6/1000 and rms 3.2 as A. It doesn't migrate to A's centre. The disk's interior is everywhere a place where the orbit can sit.
- **Winding is a poor phase indicator after all.** A's own continuation winds at 55.6/1000 on all 40+ disks. Even the 180°-turned ant (same phase) often doesn't (median 5–55, wide quartiles). Probably the orbit centre jumps within a long chunk, so the chunk mean isn't the orbit centre. I didn't fix that.
- `disk.c`'s ensemble output prints the *initial* phase only. FLIP runs change it later.

### Open questions (updated)
1. **Where does the burst happen?** Track B's distance from centre during the first 10^5 steps of an opposite-phase run: does B go out to the core/rim boundary, or does the rim move while B stays central? Does the burst size scale with the rewritten radius?
2. Why is the opposite-phase disk elongated, and along which axis? Is it always the axis of B's initial heading? (The one disk tried: B heading east, disk taller than wide.)
3. Session 5's: what does "in register" mean locally (colour pairs read by same- vs opposite-phase ants on the same cells)? Tonight suggests a sharper version: compare the 2×2 colour statistics of a same-phase core and a freshly rewritten core.
4. The s2 asymmetry from session 5, and the older threads (p3 = 0.6 row, {0,3}/{1,3} roaming, why a ≥ 3 keeps colour 4 scarce, k(a), RRLLL laps, late highways, `perturb.c` rotate bug).
