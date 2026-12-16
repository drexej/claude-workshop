"""Write a puzzle set (text) and its solutions.
usage: python3 makeset.py OUTNAME size:level:seed ..."""
import sys, random
from turns import Board, show
from grade import generate_graded

name = sys.argv[1]
puz, sol = [], []
for i, spec in enumerate(sys.argv[2:], 1):
    n, lvl, seed = map(int, spec.split(':'))
    b = Board(n, n)
    g, c, gv, got, steps = generate_graded(b, random.Random(seed), lvl)
    head = f"Puzzle {i}: {n}x{n}, level {got} ({len(c)} clues, {len(gv)} given)"
    puz.append(head + "\n\n" + show(b, c, gv) + "\n")
    sol.append(head + "\n\n" + show(b, c, gv, grid=g) + "\n")
open(f'../puzzles/{name}.txt', 'w').write("\n".join(puz))
open(f'../puzzles/{name}-solutions.txt', 'w').write("\n".join(sol))
