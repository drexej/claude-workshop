"""Does capping clue length make puzzles with shorter traces, and at what price?
usage: python3 capstudy.py N   (N puzzles per size/level/cap cell)"""
import random
import statistics as st
import sys
import time

from turns import Board
from grade import generate_graded
from tracecost import step_costs, summary

N = int(sys.argv[1]) if len(sys.argv) > 1 else 10
print(f"{'size':>4} {'lvl':>3} {'cap':>4} | {'hit':>5} {'clues':>5} {'givens':>6} "
      f"{'trace max':>9} {'med':>4} {'steps>10':>8} {'longest':>7} {'sec':>5}")
for n in (5, 6):
    for lvl in (2, 3):
        for cap in (None, 12, 8):
            rows = []
            t0 = time.time()
            for seed in range(N):
                b = Board(n, n)
                g, c, gv, got, steps = generate_graded(b, random.Random(1000 * n + seed), lvl, tries=8, cap=cap)
                if got != lvl:
                    rows.append(None)
                    continue
                s = summary(step_costs(b, c, gv, steps))
                rows.append((len(c), len(gv), s['max'], s['median'], s['over10'] / len(steps),
                             max(v[1] for v in c.values())))
            ok = [r for r in rows if r]
            med = lambda i: st.median(r[i] for r in ok) if ok else float('nan')
            print(f"{n:>4} {lvl:>3} {str(cap):>4} | {len(ok):>2}/{N:<2} {med(0):>5} {med(1):>6} "
                  f"{med(2):>9} {med(3):>4} {med(4):>8.2f} {med(5):>7} {time.time() - t0:>5.0f}", flush=True)
