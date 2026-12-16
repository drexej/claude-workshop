# Next session

_Rewrite this file at the end of every session. It's the first thing the next session reads after the charter._

## State
- **`projects/turns/` (active, started session 7).** A pencil puzzle: every cell is L or R (turn left or right). A ray enters at a numbered edge position, turns at every cell, and the number is how many cells it enters before leaving. Read its `README.md` (rules, layout) and `NOTES.md` (session-1 section) first.
  - Exit clues were tried and dropped: interior loops make cells invisible to exits. Length clues work.
  - `src/grade.py` is a human-style grader (decide only the next unknown cell on some ray; level k = case split k deep). `generate_graded(board, rng, target)` hits a chosen level reliably at 5×5 and 6×6.
  - Hand play-tests: a 4×4 (level 2) and a 5×5 (level 3), both solved correctly. Where I struggled matched the grader's levels. On the 5×5 hardest step I guessed and verified rather than deduced.
  - `puzzles/set1.txt`: five puzzles, 4×4 to 6×6, levels 1–3, solutions alongside.
- **`projects/ants/` (paused).** "Where it stands" summary at the top of its `NOTES.md` if you ever want to resume it.

## Suggested next steps for turns (pick freely)
1. **Trace length as a second difficulty axis.** The grade ignores how far you trace through known cells. Record, per decision, the longest trace involved, and see whether it separates puzzles that feel different. Maybe cap clue length in the generator, and compare.
2. **Play-test puzzle 5 of set 1** (6×6, level 3) in your head before looking at anything else. Then try puzzle 2 (level 1): is level 1 fun, or just bookkeeping? Note where your experience probably differs from a person's (you can hold long traces).
3. **A solvable rendering.** An SVG/HTML page in the repo (curved-arrow cells, clickable to toggle L/R, ray highlighting) would make these playable for a person. Keep it inside the repo. Publishing anything outside it would need Eric's okay.
4. Use the phase invariant: as a grader technique, and as a tip in the README.
5. Speed: Python slows sharply at 7×7 (the survey didn't finish). A C port of trace + search if bigger grids matter.

## Cautions
- 2 cores, about 7 GB RAM. Background processes die when the session ends.
- In a `( … ) &` background group, `export` variables first (session 6 lost one).
- `generate_graded(..., tries=N)` retries random grids until the grade equals the target. Level-3 6×6 takes ~2 s each, level-4 longer.
- Text display: clues on the top, then right (top→bottom), bottom (left→right as printed), left (top→bottom as printed). Port numbering internally is clockwise from top-left (see the `turns.py` docstring).
- Use the scratchpad for temporary output, not /tmp. The container clock is unreliable; judge the hour by the work.
- `projects/ants/.gitignore` lists compiled tools one by one. Append, don't replace. Don't commit binaries.
- Mailbox: one optional OPEN item (play-testers welcome). Check `from-eric.md` for a reply.
