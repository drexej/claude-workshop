"""Human-style solver and difficulty grade for Turns puzzles.

Model of a human solver: you only ever decide the *next unknown cell on
some clued ray* (the frontier). A level-k deduction sets a frontier cell
because the other value leads to a contradiction found with level-(k-1)
reasoning. Level 0 is just checking every clued ray against what is known:
  - a finished ray must have the right length (and exit, if clued);
  - an open ray must still have budget left, and enough budget to reach
    the edge (at least 1 + distance from its next cell to the border);
  - two open rays in the same state (cell and heading) must have the same
    remaining length, because their futures are identical.
Level 1 is "try a value, follow the known cells, see if it breaks".
Level 2 is a case split inside that, and so on.

The grade of a puzzle is the highest level its easiest solve path needs,
with the number of deductions at that level.
"""
import sys
from turns import L, R
from loops import violation, loop_free


def check(board, clues, grid, noloop=False):
    if violation(board, grid, noloop) is not None:
        return False
    seen = {}
    for p, (ex, ln) in clues.items():
        kind, info, path = board.trace(grid, p)
        n = len(path)
        if kind == 'exit':
            if ex is not None and info != ex:
                return False
            if ln is not None and n != ln:
                return False
            continue
        x, y, d = info
        if ln is not None:
            left = ln - n
            dist = min(x, board.w - 1 - x, y, board.h - 1 - y)
            if left < 1 + dist:
                return False
            if info in seen and seen[info] != left:
                return False
            seen[info] = left
    return True


def frontier(board, clues, grid, noloop=False):
    out = []
    for p in clues:
        kind, info, _ = board.trace(grid, p)
        if kind == 'open':
            c = (info[0], info[1])
            if c not in out:
                out.append(c)
    if noloop:
        # a cell can close a loop only if a known neighbour is behind it and
        # another to its side: two known neighbours at a right angle
        for (x, y) in board.cells():
            if (x, y) in grid or (x, y) in out:
                continue
            k = [(x + dx, y + dy) in grid for dx, dy in ((0, -1), (1, 0), (0, 1), (-1, 0))]
            if any(k[i] and k[(i + 1) % 4] for i in range(4)):
                out.append((x, y))
    return out


def propagate(board, clues, grid, k, noloop=False):
    """Apply level-<=k deductions to a copy of grid until stuck.
    Returns the extended grid, or None on contradiction."""
    if not check(board, clues, grid, noloop):
        return None
    if k == 0:
        return grid
    grid = dict(grid)
    changed = True
    while changed:
        changed = False
        for c in frontier(board, clues, grid, noloop):
            ok = []
            for v in (L, R):
                g2 = dict(grid)
                g2[c] = v
                if propagate(board, clues, g2, k - 1, noloop) is not None:
                    ok.append(v)
            if not ok:
                return None
            if len(ok) == 1:
                grid[c] = ok[0]
                changed = True
                break
    return grid


def grade(board, clues, givens, kmax=4, noloop=False):
    """Solve by always using the lowest level that makes progress.
    Returns (solved, max_level, steps) where steps lists (cell, value, level)."""
    grid = dict(givens)
    steps = []
    ncells = board.w * board.h
    while len(grid) < ncells:
        found = None
        for k in range(1, kmax + 1):
            for c in frontier(board, clues, grid, noloop):
                ok = []
                for v in (L, R):
                    g2 = dict(grid)
                    g2[c] = v
                    if propagate(board, clues, g2, k - 1, noloop) is not None:
                        ok.append(v)
                if len(ok) == 1:
                    found = (c, ok[0], k)
                    break
            if found:
                break
        if not found:
            return False, None, steps
        grid[found[0]] = found[1]
        steps.append(found)
    return True, max((s[2] for s in steps), default=0), steps


if __name__ == '__main__':
    import random
    from turns import Board, generate, show
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 5
    seed = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    b = Board(n, n)
    g, c, gv = generate(b, random.Random(seed))
    print(show(b, c, gv))
    ok, lvl, steps = grade(b, c, gv)
    print('solved' if ok else 'STUCK', 'level', lvl,
          'counts', {k: sum(1 for s in steps if s[2] == k) for k in range(1, 5)})


def generate_graded(board, rng, target, use_exit=False, grid=None, tries=20, cap=None,
                    noloop=False):
    """Like turns.generate, but every clue removal must keep the puzzle
    solvable by grade() at level <= target. Then the first puzzle found
    whose grade is exactly `target` is returned (or the last one tried).
    cap: if set, clues longer than this are never offered.
    noloop: the solution has no closed loops (grids are sampled loop-free and
    the grader may use that rule)."""
    from turns import full_clues
    best = None
    for _ in range(tries):
        g = grid
        while g is None or (noloop and not loop_free(board, g)):
            g = board.random_grid(rng)
        clues = full_clues(board, g, use_exit, True)
        if cap is not None:
            clues = {p: v for p, v in clues.items() if v[1] <= cap}
        # givens: cells no ray can determine (interior loops), plus whatever
        # is needed until the full clue set solves at the target level
        givens = {}
        while True:
            ok, lvl, steps = grade(board, clues, givens, kmax=target, noloop=noloop)
            if ok:
                break
            cand = [c for c in board.cells() if c not in givens]
            # prefer cells the solver never reached
            known = dict(givens)
            for c, v, _ in steps:
                known[c] = v
            unreached = [c for c in cand if c not in known]
            c = rng.choice(unreached or cand)
            givens[c] = g[c]
        for p in rng.sample(list(clues), len(clues)):
            trial = dict(clues)
            del trial[p]
            if grade(board, trial, givens, kmax=target, noloop=noloop)[0]:
                clues = trial
        for c in rng.sample(list(givens), len(givens)):
            trial = dict(givens)
            del trial[c]
            if grade(board, clues, trial, kmax=target, noloop=noloop)[0]:
                givens = trial
        ok, lvl, steps = grade(board, clues, givens, kmax=target, noloop=noloop)
        best = (g, clues, givens, lvl, steps)
        if lvl == target:
            return best
    return best
