"""Session 5: the alternation of a ray's steps, and what it says about clues.

Every cell turns, so a ray's steps alternate: horizontal, vertical,
horizontal, ... (x + y + [moving horizontally]) mod 2 being fixed along a ray
is one consequence. Two more:

1. Side parity. A clue is odd exactly when the ray leaves through a side
   perpendicular to the side it entered (top/bottom <-> left/right), and even
   when it leaves through the same side or the opposite one.

2. Reach arithmetic. A ray about to enter cell (x, y) with m cells still to
   go makes m - 1 more steps whose orientations are fixed in advance, so it
   has a known number of horizontal and vertical steps, and on the last cell
   it must turn out across a border of the opposite orientation to the one it
   arrived with. Where it can be after those steps is a parity-and-distance
   question, no search needed. `alt_reach` is that test; it ignores which
   cells are already known, so it is weaker than `grade.can_finish(exact)` and
   exactly equal to it on a grid with no known cells (checked by `--verify`).

usage:
  python3 parity.py --verify      side parity on random grids; alt_reach == can_finish on empty grids
"""
import random
import sys

from turns import Board, DX, DY


def horizontal(d):
    return d in (1, 3)


def side(board, port):
    """'v' for a port on the top/bottom edge, 'h' for left/right."""
    w, h = board.w, board.h
    return 'v' if port < w or w + h <= port < 2 * w + h else 'h'


def alt_reach(board, x, y, d, m):
    """Could a ray about to enter (x, y) with heading d leave the grid after
    entering exactly m more cells, if every cell could turn either way?"""
    if m < 1:
        return False
    w, hgt = board.w, board.h
    hz = horizontal(d)            # orientation of the move that entered cell 1
    # step j (cell j -> j+1, j = 1..m-1) is perpendicular to the move into cell j,
    # so its orientation is (not hz) for odd j and hz for even j
    n_odd = m // 2                # odd j in 1..m-1
    n_even = (m - 1) // 2
    nh = n_odd if not hz else n_even   # horizontal steps
    nv = (m - 1) - nh
    # the move into cell m has orientation hz if m-1 is even, else not hz;
    # the exit move is perpendicular to it
    last_in_h = hz if (m - 1) % 2 == 0 else (not hz)
    exit_h = not last_in_h

    def can_end(pos, n, size, need_border):
        # positions reachable after n +-1 steps inside [0, size-1]
        lo, hi = pos - n, pos + n
        targets = [0, size - 1] if need_border else range(size)
        for t in targets:
            if lo <= t <= hi and (t - pos - n) % 2 == 0:
                if n == 0 or size >= 2:
                    return True
        return False

    return can_end(x, nh, w, exit_h) and can_end(y, nv, hgt, not exit_h)


def verify(trials=300, seed=1):
    rng = random.Random(seed)
    bad = 0
    n = 0
    for _ in range(trials):
        w, h = rng.randint(2, 7), rng.randint(2, 7)
        b = Board(w, h)
        g = b.random_grid(rng)
        for p in range(b.nports):
            kind, ex, path = b.trace(g, p)
            same = side(b, p) == side(b, ex)
            n += 1
            if (len(path) % 2 == 0) != same:
                bad += 1
    print(f'side parity: {n} rays on random grids, {bad} exceptions')

    from grade import can_finish
    mism = 0
    tot = 0
    for w in range(2, 7):
        for h in range(2, 7):
            b = Board(w, h)
            for x in range(w):
                for y in range(h):
                    for d in range(4):
                        for m in range(1, 13):
                            tot += 1
                            if alt_reach(b, x, y, d, m) != can_finish(b, {}, x, y, d, m, True):
                                mism += 1
    print(f'alt_reach vs can_finish(exact) on empty grids: {tot} cases, {mism} mismatches')


if __name__ == '__main__':
    if '--verify' in sys.argv:
        verify()
