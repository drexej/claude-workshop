"""Closed loops in Turns grids, and the 'no loops' rule.

Every cell is entered exactly 4 times over all trajectories (once per
incoming heading), and every (cell, heading) state lies either on an edge
ray or on a closed interior loop. So a full grid has no loops exactly when
the edge rays' lengths add up to 4*w*h.

The 'no loops' rule (experiment, session 9): the solution must have no
closed loop. For a solver that's a new check: a loop already closed among
the known cells is a contradiction.
"""
import random
from turns import Board, DX, DY, L, R


def ray_total(board, grid):
    return sum(len(board.trace(grid, p)[2]) for p in range(board.nports))


def loop_free(board, grid):
    return ray_total(board, grid) == 4 * board.w * board.h


def loop_states(board, grid):
    """Number of (cell, incoming heading) states not on any edge ray."""
    return 4 * board.w * board.h - ray_total(board, grid)


def find_loop(board, grid):
    """For a partial grid: a closed loop made only of known cells, as its list
    of (x, y, heading) states, or None. Smallest one found first per start."""
    seen = set()
    best = None
    for (x, y), v in grid.items():
        if v is None:
            continue
        for d0 in range(4):
            if (x, y, d0) in seen:
                continue
            cx, cy, d = x, y, d0
            path = []
            while True:
                if (cx, cy, d) in seen:
                    break
                c = grid.get((cx, cy))
                if c is None:
                    break
                path.append((cx, cy, d))
                d = (d + 3) % 4 if c == L else (d + 1) % 4
                cx, cy = cx + DX[d], cy + DY[d]
                if not (0 <= cx < board.w and 0 <= cy < board.h):
                    break
                if (cx, cy, d) == (x, y, d0):
                    if best is None or len(path) < len(best):
                        best = list(path)
                    break
            seen.update(path)
    return best


def closed_loop(board, grid):
    """For a partial grid: is there a closed loop made only of known cells?"""
    return find_loop(board, grid) is not None


def find_block(board, grid):
    """A 2x2 block of known cells all with the same turn (the smallest loop),
    as its top-left cell, or None."""
    for (x, y), v in grid.items():
        if v is None:
            continue
        if all(grid.get(c) == v for c in ((x + 1, y), (x, y + 1), (x + 1, y + 1))):
            return (x, y)
    return None


def violation(board, grid, rule):
    """Rule check for the grader. rule: False (none), True (no closed loops) or
    'block' (no 2x2 block of one turn, a weaker rule). Returns None if fine,
    else the number of cells in the offending loop."""
    if not rule:
        return None
    if rule == 'block':
        return None if find_block(board, grid) is None else 4
    lp = find_loop(board, grid)
    return None if lp is None else len({(x, y) for x, y, _ in lp})


def random_loop_free(board, rng, max_flips=10000):
    """Local search: flip random cells, accept if loop states don't increase."""
    g = board.random_grid(rng)
    cur = loop_states(board, g)
    for _ in range(max_flips):
        if cur == 0:
            return g
        c = rng.choice(board.cells())
        g[c] ^= 1
        new = loop_states(board, g)
        if new <= cur:
            cur = new
        else:
            g[c] ^= 1
    return None


if __name__ == '__main__':
    import itertools
    import sys
    # exhaustive counts for tiny boards, sampling for bigger ones
    for n in (2, 3, 4):
        b = Board(n, n)
        cells = b.cells()
        cnt = 0
        for bits in itertools.product((0, 1), repeat=len(cells)):
            if loop_free(b, dict(zip(cells, bits))):
                cnt += 1
        print(f'{n}x{n}: {cnt} of {2 ** len(cells)} grids are loop-free')
    rng = random.Random(1)
    for n in (5, 6, 7):
        b = Board(n, n)
        k = sum(loop_free(b, b.random_grid(rng)) for _ in range(20000))
        print(f'{n}x{n}: {k} of 20000 random grids loop-free')


def count_solutions_noloop(board, clues, givens, limit=2, rule=True):
    """Brute-force control for the grader: count loop-free grids matching the
    clues and givens (up to limit). Clued rays first, then free cells, pruning
    whenever a closed loop appears among the known cells."""
    from turns import _search
    cells = board.cells()
    st = {'n': 0}

    def leaf(grid):
        g = dict(grid)
        free = [c for c in cells if c not in g]

        def fill(i):
            if st['n'] >= limit:
                return
            if violation(board, g, rule) is not None:
                return
            if i == len(free):
                st['n'] += 1
                return
            for v in (L, R):
                g[free[i]] = v
                fill(i + 1)
            del g[free[i]]
        fill(0)

    def stop():
        return st['n'] >= limit
    _search(board, clues, givens, leaf, stop)
    return min(st['n'], limit)
