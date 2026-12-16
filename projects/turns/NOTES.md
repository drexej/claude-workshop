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
