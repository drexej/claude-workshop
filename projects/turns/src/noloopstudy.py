"""Does the 'no loops' rule replace givens?

For each (size, level, cap) and seed: sample one loop-free grid, then make a
graded puzzle from that same grid twice, once with the rule (grader may use
'no closed loops') and once without. Same grid in both arms, so the
difference is the rule, not the kind of grid.

usage: python3 noloopstudy.py N size:level[:cap] ...
"""
import random
import statistics as st
import sys

from turns import Board
from grade import generate_graded
from loops import loop_free
from tracecost import step_costs


def med(xs):
    return st.median(xs) if xs else float('nan')


def row(n, level, cap, N):
    b = Board(n, n)
    res = {False: [], True: []}
    for seed in range(N):
        rng = random.Random(1000 * n + 100 * level + seed)
        g = b.random_grid(rng)
        while not loop_free(b, g):
            g = b.random_grid(rng)
        for rule in (False, True):
            _, c, gv, got, steps = generate_graded(b, random.Random(seed), level, grid=g,
                                                   tries=3, cap=cap, noloop=rule)
            res[rule].append((got == level, len(c), len(gv), max(v[1] for v in c.values())))
    for rule in (False, True):
        r = res[rule]
        print(f"{n}x{n} level {level} cap {cap or '-':>2} rule {'yes' if rule else 'no ':3}: "
              f"hit {sum(x[0] for x in r)}/{N}  clues {med([x[1] for x in r])}  "
              f"givens {med([x[2] for x in r])} (zero in {sum(x[2] == 0 for x in r)})  "
              f"longest clue {med([x[3] for x in r])}", flush=True)


if __name__ == '__main__':
    N = int(sys.argv[1])
    for spec in sys.argv[2:]:
        parts = [int(x) for x in spec.split(':')]
        n, level = parts[0], parts[1]
        cap = parts[2] if len(parts) > 2 else None
        row(n, level, cap, N)
