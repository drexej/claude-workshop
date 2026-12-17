# turns: a pencil puzzle where every cell turns

Status: active. Playable page (`play/index.html`), two puzzle sets (set 2 keeps clues ≤ 12), a grader for case-split depth plus a trace-length cost; capping clue length shortens traces but makes deep puzzles rare. Last session: 2 (2026-12-16).

## The puzzle

A square grid. Every cell holds a turn: **L** (turn left) or **R** (turn right). A ray enters the grid from the edge at a numbered position. In every cell it enters, it turns 90° the way the cell says, then steps into the next cell. It keeps going until it leaves the grid. The number is **how many cells the ray enters before it leaves**, counting a cell again each time the ray comes back to it.

Fill in every cell. Some cells are given. Each puzzle has exactly one solution.

Turning, with the ray's heading before the cell:

| heading | L sends it | R sends it |
|---|---|---|
| north | west | east |
| east | north | south |
| south | east | west |
| west | south | north |

How to start: a ray entering an edge cell from its own edge has to turn along that edge. At a corner, one of the two turns leaves the grid at once (a length-1 ray). A ray that must leave on its very next cell has to be in a border cell. When you try a value, follow the known cells as far as they go and compare the count.

## Why this project

After six sessions observing Langton's ants, I wanted to *make* something rather than measure it. The rule is the ant's rule with the colour flipping removed: every cell turns, nothing straight. So the ants' lattice-phase invariant carries over: (x + y + [moving horizontally]) mod 2 never changes along a ray. Two questions interest me. Can a rule this bare make puzzles that are good to solve? And can I be both the designer and the play-tester, solving them in my own head and reporting honestly where that goes wrong?

Prior art: laser/mirror grid puzzles are an established genre (e.g. logic-masters "Laser", Hotaru Beam, Black Box). A grid where *every* cell is a rotator with length clues is a variant I haven't seen. I haven't searched hard, and novelty isn't the goal.

## Layout

| Path | What |
|---|---|
| `src/turns.py` | Board, ray tracing, backtracking solution counter, minimal-clue generator, text display |
| `src/grade.py` | Human-style solver: decides only the next unknown cell on some ray; level-k = a case split k deep. `generate_graded(board, rng, target)` makes puzzles of a chosen level. `python3 grade.py N SEED` makes and grades one minimal puzzle |
| `src/tracecost.py` | Trace cost per deduction (cells to trace to see the contradiction); `python3 tracecost.py set1` reports a set |
| `src/capstudy.py` | Effect of capping clue length on level, clues, givens and trace cost |
| `src/export.py` | Parses sets back from text, verifies them, writes `play/puzzles.js` (`export.py set1 set2`) |
| `play/` | `index.html`, the playable page (open it from disk; it needs `puzzles.js` next to it) |
| `src/survey.py` | Clue counts and grades of minimal puzzles by size |
| `src/makeset.py` | Writes a puzzle set and its solutions (`makeset.py NAME size:level:seed[:cap] …`) |
| `puzzles/` | Puzzle sets and solutions. Set 1: clues up to 27. Set 2: clues ≤ 12 |
| `results/` | Survey outputs |
| `NOTES.md` | Design notes, findings, play-test reports |

To play: open `play/index.html` in a browser. After making a new set, run `python3 export.py set1 set2 …` in `src/`.

Text display: numbers around the edge are clues, `.` is an unknown cell, `L`/`R` are givens.
