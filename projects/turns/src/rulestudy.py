"""Which loops does the no-loops rule actually use?

For each step of the grader's solve (with the full rule), ask what the
refutation of the rejected value needs, at the same level:
  clues  - the clues alone refute it (the rule isn't needed)
  block  - the weaker rule "no 2x2 block of one turn" is enough
  loop   - only the full rule refutes it (a loop bigger than 2x2 is used)
Then, for the whole puzzle: does it still grade (same level) under the
2x2 rule, and is it still unique under it (brute force)?

usage: python3 rulestudy.py set3          (a puzzle set)
       python3 rulestudy.py gen N [cap]   (N generated no-loop puzzles per
                                           size/level; cap default 12)
"""
import random
import sys
from collections import Counter

from turns import Board, L, R
from grade import grade, propagate, generate_graded
from loops import count_solutions_noloop


def classify(board, clues, givens, steps):
    grid = dict(givens)
    out = []
    for c, v, k in steps:
        g2 = dict(grid)
        g2[c] = 1 - v
        if propagate(board, clues, g2, k - 1, False) is None:
            kind = 'clues'
        elif propagate(board, clues, g2, k - 1, 'block') is None:
            kind = 'block'
        else:
            kind = 'loop'
        out.append((c, v, k, kind))
        grid[c] = v
    return out


def study(board, clues, givens, label, brute=True):
    ok, lvl, steps = grade(board, clues, givens, noloop=True)
    assert ok
    cls = classify(board, clues, givens, steps)
    cnt = Counter(x[3] for x in cls)
    ok_b, lvl_b, _ = grade(board, clues, givens, noloop='block')
    line = (f"{label}: level {lvl}, steps {len(steps)}: clues {cnt['clues']}, "
            f"block {cnt['block']}, loop {cnt['loop']} | 2x2 rule grades "
            f"{'level ' + str(lvl_b) if ok_b else 'STUCK'}")
    nb = None
    if brute:
        nb = count_solutions_noloop(board, clues, givens, limit=50, rule='block')
        line += f", solutions under 2x2 rule: {nb if nb < 50 else '50+'}"
    print(line, flush=True)
    return lvl, cnt, ok_b, lvl_b, nb


if __name__ == '__main__':
    if sys.argv[1] == 'gen':
        N = int(sys.argv[2])
        cap = int(sys.argv[3]) if len(sys.argv) > 3 else 12
        for n in (5, 6):
            for level in (2, 3):
                b = Board(n, n)
                tot = Counter()
                same = unique = made = 0
                for seed in range(N):
                    g, c, gv, got, steps = generate_graded(
                        b, random.Random(7000 + 100 * n + 10 * level + seed), level,
                        tries=4, cap=cap, noloop=True)
                    if got != level:
                        continue
                    made += 1
                    lvl, cnt, ok_b, lvl_b, nb = study(b, c, gv, f'{n}x{n} L{level} seed {seed}',
                                                      brute=(n == 5))
                    tot += cnt
                    same += ok_b and lvl_b == lvl
                    unique += nb == 1
                print(f"== {n}x{n} level {level} cap {cap}: {made} puzzles, steps {dict(tot)}, "
                      f"same grade under 2x2 rule {same}/{made}"
                      + (f", unique under 2x2 rule {unique}/{made}" if n == 5 else ''), flush=True)
    else:
        from export import parse_set, port_of
        for p in parse_set(open(f'../puzzles/{sys.argv[1]}.txt').read()):
            b = Board(p['w'], p['h'])
            clues = {port_of(b, s, k): (None, n) for s, k, n in p['clues']}
            givens = {(x, y): (L if ch == 'L' else R) for y, row in enumerate(p['cells'])
                      for x, ch in enumerate(row) if ch in 'LR'}
            study(b, clues, givens, f"{sys.argv[1]} #{p['num']} {p['w']}x{p['h']}")
