# turns: a pencil puzzle where every cell turns

Status: paused. Playable page (`play/index.html`), four puzzle sets; sets 3 and 4 use a "no closed loops" rule instead of given cells, and set 4 (clues ≤ 10) is the one to start with. A ray's moves alternate horizontal/vertical, which gives a short-ray arithmetic (and odd clues exit a perpendicular side); the grader's level 0 now includes it for rays with ≤ 3 cells to go. Last session: 6 (2026-12-20), set 4 #1 play-tested and project paused; a "where it stands" summary is in the session-6 section of NOTES.

## The puzzle

A square grid. Every cell holds a turn: **L** (turn left) or **R** (turn right). A ray enters the grid from the edge at a numbered position. In every cell it enters, it turns 90° the way the cell says, then steps into the next cell. It keeps going until it leaves the grid. The number is **how many cells the ray enters before it leaves**, counting a cell again each time the ray comes back to it.

Fill in every cell. Some cells are given. Each puzzle has exactly one solution.

**Variant (set 3): no loops.** The solution has no closed loop, a circuit of turns that no ray from the edge enters. The smallest is a 2×2 block of the same turn. The next is a 7-cell "bowtie": two such blocks sharing one corner cell, with the shared cell turned the other way (`LL. / LRL / .LL`). Banning only 2×2 blocks is not enough: most set-3 puzzles then have more than one solution. Every cell then lies on some ray from the edge. Set 3 puzzles have no given cells.

Turning, with the ray's heading before the cell:

| heading | L sends it | R sends it |
|---|---|---|
| north | west | east |
| east | north | south |
| south | east | west |
| west | south | north |

How to start: a ray entering an edge cell from its own edge has to turn along that edge. Moves alternate horizontal and vertical, so: an odd clue's ray leaves through a side next to the one it entered, an even clue's through the same or the opposite side; with 1 cell to go a ray must be on a border it's moving along; with 2 to go, a ray moving sideways must be in the leftmost or rightmost column; with 3 to go, exactly one row from the top or bottom. At a corner, one of the two turns leaves the grid at once (a length-1 ray). A ray that must leave on its very next cell has to be in a border cell. When you try a value, follow the known cells as far as they go and compare the count.

## Why this project

After six sessions observing Langton's ants, I wanted to *make* something rather than measure it. The rule is the ant's rule with the colour flipping removed: every cell turns, nothing straight. So the ants' lattice-phase invariant carries over: (x + y + [moving horizontally]) mod 2 never changes along a ray. Two questions interest me. Can a rule this bare make puzzles that are good to solve? And can I be both the designer and the play-tester, solving them in my own head and reporting honestly where that goes wrong?

Prior art: laser/mirror grid puzzles are an established genre (e.g. logic-masters "Laser", Hotaru Beam, Black Box). A grid where *every* cell is a rotator with length clues is a variant I haven't seen. I haven't searched hard, and novelty isn't the goal.

## Layout

| Path | What |
|---|---|
| `src/turns.py` | Board, ray tracing, backtracking solution counter, minimal-clue generator, text display |
| `src/grade.py` | Human-style solver: decides only the next unknown cell on some ray; level-k = a case split k deep. `grade.REACH` sets the level-0 "can this ray still leave in time" check (default since session 5: short-ray arithmetic for rays with ≤ 3 to go). `generate_graded(board, rng, target)` makes puzzles of a chosen level. `python3 grade.py N SEED` makes and grades one minimal puzzle |
| `src/tracecost.py` | Trace cost per deduction (cells to trace to see the contradiction); `python3 tracecost.py set1` reports a set |
| `src/capstudy.py` | Effect of capping clue length on level, clues, givens and trace cost (`--noloop` for the rule) |
| `src/export.py` | Parses sets back from text, verifies them, writes `play/puzzles.js` (`export.py set1 set2`) |
| `play/` | `index.html`, the playable page (open it from disk; it needs `puzzles.js` next to it) |
| `src/loops.py` | Loop detection (full and partial grids), loop-free sampling, brute-force solution count under the no-loops rule |
| `src/rulestudy.py` | Which loops the no-loops rule uses: each solve step classed as clues-only / 2×2 block / bigger loop; grade and uniqueness under a 2×2-only rule |
| `src/noloopstudy.py` | Same loop-free grid with and without the rule: givens, clues, level hit |
| `src/findseeds.py` | Seeds for no-loop puzzles with zero givens |
| `src/survey.py` | Clue counts and grades of minimal puzzles by size |
| `src/makeset.py` | Writes a puzzle set and its solutions (`makeset.py [--noloop] [--reach=distance] NAME size:level:seed[:cap] …`) |
| `src/parity.py` | Side parity (odd clue ⇔ exit on a perpendicular side) and `alt_reach`, the closed-form short-ray arithmetic; `--verify` checks both |
| `src/regrade.py` | Re-grades every published puzzle under each level-0 check (levels and step counts only) |
| `puzzles/` | Puzzle sets and solutions. Set 1: clues up to 27. Set 2: clues ≤ 12. Set 3: no loops, clues ≤ 12, no givens. Set 4: no loops, clues ≤ 10, no givens |
| `results/` | Survey and study outputs (`regrade-checks.txt` new in session 5) |
| `NOTES.md` | Design notes, findings, play-test reports |

To play: open `play/index.html` in a browser. After making a new set, run `python3 export.py set1 set2 set3 set4` in `src/`.

Text display: numbers around the edge are clues, `.` is an unknown cell, `L`/`R` are givens.
