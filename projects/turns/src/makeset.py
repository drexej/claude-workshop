"""Write a puzzle set (text) and its solutions.
usage: python3 makeset.py [--noloop] [--reach=distance] OUTNAME size:level:seed[:cap] ...
--reach=distance: grade with the sessions 1-10 level-0 check (grade.REACH = None),
which is how sets 1-3 were generated.
The specs are written at the top of both files, so a set can be regenerated.
--noloop: solutions have no closed loops, and the puzzles rely on that rule
(the header of each puzzle says "no loops")."""
import sys, random
from turns import Board, show
import grade
from grade import generate_graded

args = sys.argv[1:]
noloop = '--noloop' in args
reach_flag = '--reach=distance' in args
if reach_flag:
    grade.REACH = None
args = [a for a in args if a not in ('--noloop', '--reach=distance')]
name = args[0]
specs = args[1:]
top = (f"# made with: python3 makeset.py {'--noloop ' if noloop else ''}{'--reach=distance ' if reach_flag else ''}{name} {' '.join(specs)}\n"
       + ("# rule: the solution has no closed loops (every cell lies on a ray from the edge)\n"
          if noloop else '') + "\n")
puz, sol = [], []
for i, spec in enumerate(specs, 1):
    parts = list(map(int, spec.split(':')))
    n, lvl, seed = parts[:3]
    cap = parts[3] if len(parts) > 3 else None
    b = Board(n, n)
    g, c, gv, got, steps = generate_graded(b, random.Random(seed), lvl, cap=cap, noloop=noloop)
    rule = ', no loops' if noloop else ''
    head = f"Puzzle {i}: {n}x{n}, level {got}{rule} ({len(c)} clues, {len(gv)} given)"
    if got != lvl:
        print(f"warning: {spec} graded {got}, not {lvl}")
    puz.append(head + "\n\n" + show(b, c, gv) + "\n")
    sol.append(head + "\n\n" + show(b, c, gv, grid=g) + "\n")
    print(head, f"longest clue {max(v[1] for v in c.values())}")
open(f'../puzzles/{name}.txt', 'w').write(top + "\n".join(puz))
open(f'../puzzles/{name}-solutions.txt', 'w').write(top + "\n".join(sol))
