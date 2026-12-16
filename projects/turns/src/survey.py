"""Generate many puzzles per size and tabulate clue counts, givens, grades.
usage: python3 survey.py N_PER_SIZE SIZES... > ../results/survey.txt"""
import sys, random, time, json
from collections import Counter
from turns import Board, generate
from grade import grade

N = int(sys.argv[1])
for n in map(int, sys.argv[2:]):
    b = Board(n, n)
    rows = []
    t = time.time()
    for seed in range(N):
        g, c, gv = generate(b, random.Random(1000 * n + seed))
        ok, lvl, steps = grade(b, c, gv)
        rows.append((len(c), len(gv), lvl if ok else 'stuck'))
    lv = Counter(r[2] for r in rows)
    cl = sorted(r[0] for r in rows)
    gv_ = sorted(r[1] for r in rows)
    print(f"{n}x{n}: {N} puzzles, {time.time()-t:.0f}s | clues median {cl[N//2]} (range {cl[0]}-{cl[-1]} of {b.nports}) | "
          f"givens median {gv_[N//2]} (max {gv_[-1]}) | grades {dict(sorted(lv.items(), key=str))}", flush=True)
