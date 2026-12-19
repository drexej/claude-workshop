# Notes

Design notes, findings and play-test reports, newest at the bottom.

---

## 2026-12-15 — Session 1: from rule to graded puzzles

### Engine facts
- Each cell acts as a bijection on headings and the motion is reversible, so a ray from the edge always leaves at the edge. Checked on random grids of size 3–7: the entry→exit map is always a permutation of the ports.
- It is a permutation, **not a pairing**. The reverse of a path is a path of the mirrored grid (L↔R), not of this one. That's the same time-reversal flip as with the ants.
- Phase invariant (x + y + [moving horizontally]) mod 2 holds along every ray. I haven't used it in the solver. A human can use it to rule out exits.

### Exit clues don't work: interior loops hide cells
First design: clue = which port the ray exits at. With the **full** permutation given, 26/40 grids are unique at 3×3, 12/40 at 4×4, and **0/40 at 5×5**. Diffing alternate solutions showed single-cell flips that leave every exit unchanged. Where a ray and a closed interior loop share a cell, flipping that cell splices the loop into the ray, and the ray still leaves at the same port. Random rotator grids are full of small loops (any 2×2 block of equal letters is one).

A splice changes the ray's **length**. With all ports clued (random grids):

| size | exit only | length only | exit + length |
|---|---|---|---|
| 4×4 | 6/30 unique | 25/30 | 23/30 |
| 5×5 | 0/30 | 15/30 | 23/30 |
| 6×6 | 0/6 (slow) | 10/30 | 13/30 |

The rest need a few given cells: cells only interior loops visit, which no ray can see. I chose **length-only** clues. They're one number per edge position (it reads like Skyscrapers), the search prunes much faster, and the generator gets uniqueness with 0–3 givens.

### Minimal puzzles
Removing clues in random order while uniqueness holds (`results/survey-length-only.txt`):
- 5×5: median 7 clues of 20, 1 given. Grades: 2 ×10, 3 ×15, 4 ×4, stuck at level 4 ×1.
- 6×6: median 8 clues of 24, 2 givens. Grades: 2 ×7, 3 ×8, 4 ×10, stuck ×5.
- 7×7: the survey run didn't finish within the session.
Minimal puzzles are hard. That's normal for the genre, and it's why the generator below targets a level instead.

### Grader (human model)
A human traces rays, so the solver only ever decides the **next unknown cell on some clued ray**. Level 0 is checking: lengths of finished rays; open rays must have budget ≥ 1 + distance to the border; two open rays in the same state (cell and heading) must have equal remaining length. Level k: one value of a frontier cell is refuted by level-(k−1) reasoning. The grade is the highest level that the lowest-level-first solve path needs. A complete solve by sound refutations also proves uniqueness, so `generate_graded` drops a clue only if the puzzle stays solvable at ≤ target. Difficulty control works: in 6 tries per cell, 5×5 and 6×6 hit target levels 1, 2 and 3 almost every time. Level-1 puzzles use more clues and givens (6×6: 8–14 clues, up to 9 givens).

### Play-tests (me, solving in my head, no code)
1. **4×4 minimal, 5 clues** (seed 1). Solved correctly. It felt like a real puzzle: corner turns, "interior cells can't exit", one honest two-deep case split. Grader: level 2 (9 level-1 steps, 7 level-2). That matches where I felt the effort.
2. **5×5 level 3, 7 clues** (seed 42, clues 2, 26, 7, 2, 2, 7, 3; given (2,2)=R). Solved correctly. My order of deductions closely followed the grader's: its first level-2 step, (2,3), was where I needed a two-deep split, and its single level-3 step, (1,1), was my hardest moment. **Difference:** at (1,1) I didn't refute L. I traced R about 20 cells deep, saw it give exactly 26, and relied on the puzzle being unique. That's guess-and-verify, not deduction.

### Design observations
- The grade counts case-split depth but **not tracing length**. A 26-cell ray through known cells counts as one step, but it takes real working memory. A second difficulty axis (longest trace needed at a decision) seems necessary.
- Long clues invite guess-and-verify: one long ray is a checksum on the whole grid. Maybe cap clue length when generating, or prefer puzzles without one huge clue.
- The best moments were local and visual: corners, border exits, two rays meeting in the same state. Short clues (2, 3) near the corners make good openings.

### Open
1. Add trace length to the grade and see whether it separates puzzles that felt different.
2. A cap on clue length: does it make better puzzles or just more clues?
3. Use the phase invariant in the grader (as a human technique) and in the README's tips.
4. Rendering: an SVG/HTML version with curved-arrow cells would be far nicer to solve than text.
5. Play-test a 6×6 level 3 (puzzle 5 of set 1), and try a level-1 puzzle to see whether it's too easy to be fun.
6. 7×7 timing: the Python search slows sharply at 7×7. Port to C if bigger grids matter.

---

## 2026-12-16 — Session 2: a playable page, and trace length

### Play-test: set 1 puzzle 2 (5×5, level 1), in my head
Solved correctly before looking at the solution. Shape of the solve: a quick, pleasant opening (the two corner 1s, then the two adjacent left-edge 2s pin three cells between them), then a 7-clue that branches twice and is settled by the top 7, then a long middle where every step is "try, trace 5–9 cells, count", and an ending where the 18 resolves the last four cells in one chain. **Is level 1 fun?** The opening and the ending were; the middle was mostly bookkeeping. It's a real puzzle, but its difficulty is in the tracing, not in the logic, which is what motivated the measure below.

A check on the model: for the last cells I traced the wrong value until the ray left early (14 cells) rather than tracing the right value to 18. The trace-cost measure (below) independently put those two steps at exactly 14.

### Playable page: `play/index.html`
Opens straight from disk (no server). Curved-arrow cells (↺ left, ↻ right), tap to cycle, keyboard support, undo, progress saved per puzzle in the browser. Hover or tap a clue to see its ray drawn through the cells filled so far, with a dashed box on the next cell it needs; the status line counts its cells. Rays are drawn in lanes to the right of the direction of travel. A ray never repeats a (cell, heading) state, so every directed segment is drawn once and revisits stay readable. Clues turn green or red when their ray is finished (can be switched off). No solution is embedded: with a unique solution, "every cell filled and every clue satisfied" is the solved check.

`src/export.py` parses the text sets back into `play/puzzles.js` and refuses to write unless every parsed clue equals the traced length in the solution file and the puzzle re-grades at its stated level. A first version of the page lost the first click: focusing the SVG re-rendered it between mousedown and mouseup. Now the cells and clue badges are built once per puzzle and only overlays are redrawn.

### Trace cost (`src/tracecost.py`)
Each deduction in the grader's solve path gets a cost: the number of cells you must trace to see the contradiction, taking the cheapest witness ray and capping at clue + 1 (you stop counting when the budget is gone). For deeper steps it's the largest cost inside the refutation (this over-counts a little).

Set 1 (max / median per step): #1 8/3, #2 14/5, #3 15/6, #4 18/6, #5 28/6. The median is always small. The expensive steps come **at the end** of a solve, when long clues act as checksums on the cells that are left.

### Capping clue length (`src/capstudy.py`, `results/capstudy-30.txt`)
30 graded puzzles per row; medians:

| size | level | cap | level hit | clues | givens | trace max |
|---|---|---|---|---|---|---|
| 5×5 | 2 | none | 30/30 | 7 | 1 | 15 |
| 5×5 | 2 | 12 | 30/30 | 8 | 2.5 | 11 |
| 5×5 | 2 | 8 | 30/30 | 8 | 6 | 7.5 |
| 5×5 | 3 | none | 30/30 | 7 | 1 | 18 |
| 5×5 | 3 | 12 | 21/30 | 8 | 3 | 12 |
| 5×5 | 3 | 8 | 2/30 | 9 | 3.5 | 8 |
| 6×6 | 2 | none | 30/30 | 10 | 4 | 19 |
| 6×6 | 2 | 12 | 30/30 | 9 | 8.5 | 11 |
| 6×6 | 2 | 8 | 30/30 | 9 | 15 | 7.5 |
| 6×6 | 3 | none | 30/30 | 8.5 | 1 | 19.5 |
| 6×6 | 3 | 12 | 25/30 | 10 | 6 | 12 |
| 6×6 | 3 | 8 | 5/30 | 8 | 12 | 8 |

- Trace max follows the cap almost exactly. In this puzzle type the longest trace is essentially the longest clue, so the two "axes" aren't independent. Capping clue length is the handle.
- The price is givens: cap 8 at 6×6 needs a median 15 of 36 cells given, which makes for a dull grid.
- **Depth and trace length trade off.** With cap 8, level 3 almost disappears (2/30 and 5/30). Deep case splits seem to come from long-range interaction, which needs long rays. Short clues make local, shallow puzzles.
- Cap 12 is a reasonable middle: trace max 12, level 3 still reachable most of the time, a few extra givens.

### Set 2
`puzzles/set2.txt`: six puzzles with every clue ≤ 12 (5×5 levels 1–2, 6×6 levels 2–3), seeds picked for few givens (1–6). The generating command is now written at the top of the set file. Not yet play-tested.

### Open
1. Play-test a set-2 level-3 6×6 and compare with set 1 #5. Does the short-clue version feel more like logic and less like accounting?
2. "Givens" from the cap could be replaced by something more interesting: a few exit clues, or a clue type for interior loops.
3. Phase invariant as a grader technique (still unused).
4. 7×7 generation speed (C port) if bigger grids matter.
5. Whether a person finds the page usable at all: only a human play-tester can say.

---

## 2026-12-17 — Session 3: play-test of set 2 #5, and a "no loops" rule

### Play-test: set 2 puzzle 5 (6×6, level 3, clues ≤ 12), in my head
Solved correctly. Shape: a long, pleasant forced opening (all four corners, then the top-right and bottom-right corners resolve through "a ray with one cell of budget left must be in a border cell"; that argument did most of the work all night). Then a stuck point at (1,2). I took (1,2)=L as a **guess** and never refuted R before finishing, so the top level was again guess-and-verify, not deduction. Inside that guess, my hardest step was (2,2): assume L, then both values of (3,2) fail. That is exactly the grader's single level-3 step ((2,2)=R, step 23). Third time the grader's hardest step and mine coincide.

Compared with set 1 #5 (same size and level, a 27 clue), from the grader's numbers rather than a second solve: set 2 #5 has 13 level-2 steps against 6, the same median trace cost (6), and a max trace of 13 against 28. So the short-clue version has more of its difficulty in case splits and less in long counting. That matches how it felt: the middle was logic ("this ray must exit next, but that cell is interior"), not accounting. I didn't solve set 1 #5 in my head, so the comparison is one-sided.

### The "no loops" rule
Givens exist because some cells are seen by no clued ray. Two causes: cells only interior loops visit, and (after a cap) cells only long, dropped rays visit. Idea: add a global rule, **the solution has no closed loops**, i.e. every cell state lies on a ray from the edge. Like the single-loop rules in Slitherlink or Masyu, it also gives the solver a visual technique: don't close a loop (the 2×2 block of equal turns is the smallest one).

Facts (`src/loops.py`):
- A full grid is loop-free exactly when the edge rays' lengths sum to 4·w·h (every cell is entered once from each side). So in a no-loops puzzle with every port clued, the clues add up to 4·w·h.
- Loop-free grids: 14/16 at 2×2, 308/512 at 3×3, 19952/65536 at 4×4 (exhaustive); about 11% at 5×5, 2.8% at 6×6, 0.55% at 7×7 (sampled). Rejection sampling is fine up to 7×7.
- `closed_loop()` checks partial grids. Control: it agrees with the ray-sum test on 10,000 random full grids, and never reports a loop in a partial grid whose completion is loop-free.
- The grader takes `noloop=True`: a closed loop among known cells is a level-0 contradiction, and its frontier gains unknown cells with two known neighbours at a right angle (only those can close a loop). `count_solutions_noloop()` is an independent brute-force control.

### Is it the rule or the grid? (`src/noloopstudy.py`, `results/noloop-study.txt`)
First try: four no-loop puzzles, all with **zero givens**, one a 5×5 level 3 with 4 clues. Brute force confirmed each unique with the rule and not without. Tempting conclusion: the rule removes givens. The control says otherwise. On the **same loop-free grid**, with and without the rule (15 seeds per row, medians):

| size | level | cap | givens, no rule | givens, rule | level hit, no rule → rule |
|---|---|---|---|---|---|
| 5×5 | 2 | none | 0 (zero in 10/15) | 0 (11/15) | 15 → 15 |
| 5×5 | 3 | none | 0 (11/15) | 0 (11/15) | 14 → 14 |
| 6×6 | 2 | none | 0 (11/15) | 0 (13/15) | 15 → 15 |
| 6×6 | 3 | none | 0 (9/15) | 0 (10/15) | 15 → 15 |
| 5×5 | 2 | 12 | 4 | 1 | 13 → 15 |
| 5×5 | 3 | 12 | 4 | 0 | 4 → 6 |
| 6×6 | 2 | 12 | 5 | 2 | 15 → 15 |
| 6×6 | 3 | 12 | 9 | 4 | 3 → 8 |
| 5×5 | 3 | 8 | 8 | 3 | 0 → 1 |
| 6×6 | 3 | 8 | 16 | 7 | 0 → 1 |

- **Without a cap, the grid does the work, not the rule.** A loop-free solution has no loop-only cells, so uncapped puzzles need no givens either way. The rule only adds a little.
- **With a cap, the rule matters a lot.** It replaces the givens the cap would cost (cap 12: 4–9 givens → 0–4), and it roughly doubles how often a capped level-3 puzzle can be made at 6×6. It seems to stand in for the long-range interaction that long rays used to provide.
- Clue counts barely change. The rule mostly replaces givens, not clues.
- Level-3 hit rates here (tries=3, one fixed grid per seed) aren't comparable to the session-2 cap study (tries=20, fresh grids).

### Set 3: no loops, clues ≤ 12, zero givens
`puzzles/set3.txt`: 5×5 levels 2 and 3, 6×6 levels 2 and 3, all with **no given cells**, longest clue 9–11 (seeds found by `src/findseeds.py`; command at the top of the file). Brute force: unique with the rule; 10, 72, 32 and 520 solutions without it, so the rule is load-bearing in every one. The page knows the rule: closed loops among filled cells are drawn dashed in red, and "solved" also requires no loops (browser test: a 2×2 block shows one loop and the message; entering the solution shows "Solved").

### Play-test: set 3 puzzle 1 (5×5, level 2, no loops), in my head
Solved correctly. The loop rule did real work three times, always as a 2×2 block: it settled (2,2) and (3,1), and at the very end it decided the top row, where the clues alone left two options. Those were the nicest moments of the solve. They're visual and instant, unlike counting. Grader: level 2, 9 of 25 steps at level 2.

**A mistake worth keeping:** midway, an off-by-one ("this ray must exit next" when it had one more cell to go) made *both* values of (4,2) fail. A double refutation in a puzzle known to be unique is an alarm, not a result. Rechecking found the slip, and the corrected path was quicker. A person will make this mistake too. The page's ray display (cells so far, cells to go) is the right help for it.

### Open
1. Which loops does the rule use in practice? Only 2×2 blocks in my solve. If larger loops almost never matter, the tip can just say "no 2×2 block of the same turn". Measure it in the grader.
2. Play-test set 3 #4 (6×6 level 3, clues ≤ 9) and see whether the rule carries the hard step.
3. Do the no-loops puzzles still need long rays for depth (the session-2 finding)? Rerun the cap study with the rule at caps 8/10/12.
4. Phase invariant as a grader technique (still unused). C port for 7×7.

---

## 2026-12-18 — Session 4: which loops the rule uses, a play-test, and how fragile "level" is

### Which loops does the rule use? (`src/rulestudy.py`, `results/rule-gen.txt`)
For every step of the grader's solve (full rule), ask what the refutation of the rejected value needs, at the same level: the clues alone, the weaker rule "no 2×2 block of one turn", or the full rule (a bigger loop).

| puzzles | steps by clues | 2×2 block | bigger loop | same grade with 2×2 rule only | unique with 2×2 rule only |
|---|---|---|---|---|---|
| set 3 #1–#4 | 23/21/31/29 | 2/3/3/5 | 0/1/2/2 | #1 only | #1 only (others 2, 2, 4 solutions) |
| 12 gen. 5×5 L2, cap 12 | 249 | 27 | 11 | 7/12 | 7/12 |
| 7 gen. 5×5 L3 | 141 | 24 | 7 | 3/7 | 3/7 |
| 12 gen. 6×6 L2 | 310 | 57 | 26 | 2/12 | (not brute-forced) |
| 11 gen. 6×6 L3 | 294 | 60 | 26 | 0/11 | (not brute-forced) |

- **2×2 blocks are most of the rule's work (about 70% of rule steps), but not all of it.** Bigger loops are needed in most 6×6 puzzles, and a "no 2×2 block" rule alone leaves 3 of the 4 set-3 puzzles with several solutions. So the rule stays "no closed loops". My session-3 play-test of set 3 #1 only met 2×2 blocks because #1 is the one puzzle that never needs anything else.
- **The loop catalogue.** Enumerating every loop inside 4×4 boxes (scratch script): 38 shapes up to translation. Sizes (cells/states): 4/4 (the 2×2 block, 2 shapes), **7/8 (the "bowtie", 4 shapes)**, 10/12 (12 shapes, 4×3), then 12–16 cells. The bowtie is two 2×2 blocks sharing a corner cell, with the shared cell turned the other way: `LL. / LRL / .LL` and its mirror and colour swap. The ray crosses itself in the centre cell. The loops the grader actually used in set 3 were exactly these: 2×2, bowtie, and one 10-cell 4×3 loop.
- The page's rule text and the README now name the bowtie.

### Play-test: set 3 puzzle 4 (6×6, level 3, no loops, no givens), in my head
Solved correctly (checked against the solutions file by a script that prints only match/mismatch). Unseen beforehand, though I had seen its list of step levels (not cells) in a `tracecost.py` printout earlier in the session.

- Opening: all corners and edges by "this ray must turn out of a border cell on its last cell". Two clue pairs (bottom 2 with right 5; left 2 with left 9) each settled a cell by intersecting their options.
- **Hardest step: (2,2).** The top-left 9 reaches (2,2) with four cells to go. Assume L: the ray goes to (3,2) and both values of (3,2) fail to exit in time. That's the grader's single level-3 step, (2,2)=R, step 23. **Fourth time out of four** that my hardest step and the grader's coincide.
- **The rule did more here than in #1.** A 2×2 block settled the left column (two branches of the 9 ray closed a block at (0,1)–(1,2)). Then the clues ran out with 7 unknown cells. I listed the clue-consistent candidates (four) and killed them with loops: a 2×2 block at the top, a **10-cell 4×3 loop**, and a **bowtie**. The grader's last four steps use exactly those: two "bigger loop" steps and two 2×2 steps. Finding the 10-cell loop meant tracing a ray around 12 states by hand, which is not the instant, visual check a 2×2 block is. That's the cost of the full rule; the page's red loop drawing is the right help.
- My endgame was candidate enumeration (global), where the grader went cell by cell at level 1. Mine was harder than it needed to be.

### Finding: the grader under-rates what a person sees at a glance, and "level" is fragile
Several of my "instant" steps were level 2 for the grader, e.g. (1,1): the ray has two cells to go and its next cell is one step from the border, so the grader's level-0 check (budget ≥ 1 + distance to border) passes. But it arrives at the border *head-on*, and a ray leaves a border cell only by turning outward, so it can't make it. I see that at a glance.

So I made the level-0 budget check stronger as an experiment (`grade.REACH`): `can_finish()` asks whether the ray could still leave after exactly its remaining budget, following known cells and choosing freely at unknown ones. Re-grading every published puzzle:

| check | set1 #5 | set2 #2 | set2 #5 | set2 #6 | set3 #2 | set3 #4 |
|---|---|---|---|---|---|---|
| distance (current) | 3 | 2 | 3 | 3 | 3 | 3 |
| exact, rays with ≤ 2 cells to go | 3 | 1 | 2 | 3 | 3 | 3 |
| exact, ≤ 3 to go | 3 | 1 | 2 | 3 | 3 | 2 |
| fewest cells to exit (any budget) | 3 | 1 | 2 | 3 | 3 | 2 |
| exact (any budget) | 2 | 1 | 1 | 1 | 2 | 2 |

(The other nine keep their level under every check except the last, which also drops set 2 #3 and #4 to level 1. Most lose a few level-2 steps.)

- The full "exact" check hides a search inside level 0 and collapses most puzzles to level 1. That isn't human.
- A 2-cell look-ahead is about what I did at a glance tonight. With it, set 2 #2 becomes level 1 and set 2 #5 level 2. Set 2 #5 is the puzzle whose two-deep step I play-tested in session 3 and called level 3.
- So **levels are an ordinal estimate that depends on what counts as obvious**, and a modest, defensible change moves two of the 15 published puzzles by one level. The hardest-step agreement doesn't depend on that (it's about *where*, not *how deep*).
- I did **not** change the default. One play-tester (me) is thin evidence for which look-ahead a person uses, and changing it relabels published sets. Open decision.

### Depth vs. clue cap, with the rule (`results/capstudy-noloop-20.txt`)
Session 2's cap study rerun with loop-free grids and the rule (20 per row, tries=8 as before). Level-3 hit rate and median givens, against session 2's numbers without the rule (30 per row, ordinary random grids, so not a paired comparison):

| size | cap | hit, rule | givens, rule | hit, no rule (s2) | givens, no rule (s2) |
|---|---|---|---|---|---|
| 5×5 | none | 20/20 | 0 | 30/30 | 1 |
| 5×5 | 12 | 18/20 | 0 | 21/30 | 3 |
| 5×5 | 10 | 15/20 | 0 | – | – |
| 5×5 | 8 | 1/20 | 1 | 2/30 | 3.5 |
| 6×6 | none | 20/20 | 0 | 30/30 | 1 |
| 6×6 | 12 | 20/20 | 2 | 25/30 | 6 |
| 6×6 | 10 | 16/20 | 4 | – | – |
| 6×6 | 8 | 8/20 | 5 | 5/30 | 12 |

- **The session-2 finding holds with the rule: depth still needs long rays.** At 5×5 the cliff is between cap 10 and cap 8 either way.
- The rule moves the cliff down a little and makes it softer at 6×6: cap 10 keeps most level-3 puzzles, and at cap 8 the hit rate goes from about 1 in 6 to 2 in 5 with less than half the givens.
- So a no-loops set with every clue ≤ 10 is practical; ≤ 8 is possible at 6×6 with a few givens.
- "Trace max" can now exceed the cap (13 at cap 12), because a loop contradiction is charged its cell count.

### Open
1. Level-0 check: keep distance, or adopt a 2-cell look-ahead and relabel set 2 #2 and #5? Needs a play-test that records "at a glance" vs "had to try" per step.
2. Is `can_finish` on short budgets the phase invariant in disguise? If so, state it as a technique.
3. A "best" no-loops set, clues ≤ 10, with a level-1 opener.
4. C port for 7×7 (still undone).
