"""Find seeds for no-loop puzzles with zero givens at a target level and cap.
usage: python3 findseeds.py size level cap first_seed count"""
import random
import sys
from turns import Board
from grade import generate_graded

n, level, cap, s0, want = map(int, sys.argv[1:])
b = Board(n, n)
found = 0
seed = s0
while found < want and seed < s0 + 200:
    _, c, gv, got, _ = generate_graded(b, random.Random(seed), level, cap=cap, noloop=True)
    if got == level and not gv:
        print(f"{n}:{level}:{seed}:{cap}  clues {len(c)}  longest {max(v[1] for v in c.values())}", flush=True)
        found += 1
    seed += 1
