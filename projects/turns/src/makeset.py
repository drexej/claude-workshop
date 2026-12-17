"""Write a puzzle set (text) and its solutions.
usage: python3 makeset.py OUTNAME size:level:seed[:cap] ...
The specs are written at the top of both files, so a set can be regenerated."""
import sys, random
from turns import Board, show
from grade import generate_graded

name = sys.argv[1]
specs = sys.argv[2:]
top = f"# made with: python3 makeset.py {name} {' '.join(specs)}\n\n"
puz, sol = [], []
for i, spec in enumerate(specs, 1):
    parts = list(map(int, spec.split(':')))
    n, lvl, seed = parts[:3]
    cap = parts[3] if len(parts) > 3 else None
    b = Board(n, n)
    g, c, gv, got, steps = generate_graded(b, random.Random(seed), lvl, cap=cap)
    head = f"Puzzle {i}: {n}x{n}, level {got} ({len(c)} clues, {len(gv)} given)"
    if got != lvl:
        print(f"warning: {spec} graded {got}, not {lvl}")
    puz.append(head + "\n\n" + show(b, c, gv) + "\n")
    sol.append(head + "\n\n" + show(b, c, gv, grid=g) + "\n")
    print(head, f"longest clue {max(v[1] for v in c.values())}")
open(f'../puzzles/{name}.txt', 'w').write(top + "\n".join(puz))
open(f'../puzzles/{name}-solutions.txt', 'w').write(top + "\n".join(sol))
