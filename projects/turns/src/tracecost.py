"""Trace length as a second difficulty axis.

grade.py measures how deep a case split each deduction needs, but treats
following a ray through known cells as free. For a person it isn't: a
20-cell trace has to be held in your head (or drawn) without losing your
place. This module re-runs the grader's solve path and gives every
deduction a *trace cost*:

  - A level-0 contradiction is witnessed by one clued ray (wrong length, out
    of budget, can't reach the border in time) or by two open rays in the
    same state with different remaining budgets. Its cost is the number of
    cells traced to see it: the ray's path length, or the longer of the two
    paths. If several rays witness it, the cheapest counts (a person would
    spot that one).
  - A level-k refutation runs level-(k-1) deductions and then hits a
    contradiction. Its cost is the largest cost among the deductions it made
    and the final contradiction. This over-counts a little: it charges
    deductions the contradiction may not have needed.
  - A step's cost is the cost of refuting the value that was ruled out.

usage: python3 tracecost.py            (set 1 report)
"""
from turns import L, R
from grade import frontier
from loops import violation

INF = 10 ** 9


def witness(board, clues, grid, noloop=False):
    """None if every clued ray is consistent, else the cheapest witness cost.
    With the no-loops rule, a closed loop costs the number of cells in it."""
    best = INF
    lp = violation(board, grid, noloop)
    if lp is not None:
        best = lp
    seen = {}
    for p, (ex, ln) in clues.items():
        kind, info, path = board.trace(grid, p)
        n = len(path)
        # a person stops counting once the ray has used up its budget
        cost = n if ln is None else min(n, ln + 1)
        if kind == 'exit':
            if (ex is not None and info != ex) or (ln is not None and n != ln):
                best = min(best, cost)
            continue
        x, y, d = info
        if ln is not None:
            left = ln - n
            dist = min(x, board.w - 1 - x, y, board.h - 1 - y)
            if left < 1 + dist:
                best = min(best, cost)
            if info in seen:
                lft2, n2 = seen[info]
                if lft2 != left:
                    best = min(best, max(n, n2))
            else:
                seen[info] = (left, n)
    return None if best == INF else best


def refute(board, clues, grid, k, noloop=False):
    """Like grade.propagate(grid, k) but only reports contradictions.
    Returns the trace cost of the cheapest contradiction found at level <= k,
    or None if level-k reasoning finds none."""
    w = witness(board, clues, grid, noloop)
    if w is not None:
        return w
    if k == 0:
        return None
    grid = dict(grid)
    used = 0          # largest cost among deductions made so far
    changed = True
    while changed:
        changed = False
        for c in frontier(board, clues, grid, noloop):
            costs = {}
            for v in (L, R):
                g2 = dict(grid)
                g2[c] = v
                costs[v] = refute(board, clues, g2, k - 1, noloop)
            if costs[L] is not None and costs[R] is not None:
                return max(used, costs[L], costs[R])
            for v, other in ((L, R), (R, L)):
                if costs[other] is not None:
                    grid[c] = v
                    used = max(used, costs[other])
                    changed = True
                    break
            if changed:
                break
        w = witness(board, clues, grid, noloop)
        if w is not None:
            return max(used, w)
    return None


def step_costs(board, clues, givens, steps, noloop=False):
    """steps from grade.grade(). Returns [(cell, value, level, cost)]."""
    grid = dict(givens)
    out = []
    for c, v, k in steps:
        g2 = dict(grid)
        g2[c] = 1 - v
        cost = refute(board, clues, g2, k - 1, noloop)
        assert cost is not None, (c, v, k)
        out.append((c, v, k, cost))
        grid[c] = v
    return out


def summary(costs):
    cs = sorted(x[3] for x in costs)
    n = len(cs)
    return {'max': cs[-1], 'median': cs[n // 2], 'over10': sum(1 for c in cs if c > 10)}


if __name__ == '__main__':
    import sys
    sys.path.insert(0, '.')
    from export import parse_set, port_of
    from turns import Board
    from grade import grade
    for name in sys.argv[1:] or ['set1']:
        for p in parse_set(open(f'../puzzles/{name}.txt').read()):
            b = Board(p['w'], p['h'])
            clues = {port_of(b, s, k): (None, n) for s, k, n in p['clues']}
            givens = {(x, y): (L if c == 'L' else R) for y, row in enumerate(p['cells'])
                      for x, c in enumerate(row) if c in 'LR'}
            nl = p.get('noloop', False)
            ok, lvl, steps = grade(b, clues, givens, noloop=nl)
            costs = step_costs(b, clues, givens, steps, nl)
            s = summary(costs)
            print(f"{name} #{p['num']} {p['w']}x{p['h']} level {lvl}: trace max {s['max']}, "
                  f"median {s['median']}, steps over 10: {s['over10']}/{len(costs)}, "
                  f"longest clue {max(n for _, _, n in p['clues'])}")
            print('   ', ' '.join(f"{k}:{c}" for _, _, k, c in costs))
