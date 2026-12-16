"""Turns: a grid where every cell is a rotator.

A cell is L (turn left, counterclockwise) or R (turn right, clockwise).
A ray enters from an edge port, turns at every cell it enters, and
leaves through some edge port. Because each cell's action is a bijection
on headings and the whole motion is reversible, a ray from an edge
always exits at an edge; the ports form a permutation (not a pairing:
the reverse of a path is a path of the *mirrored* grid, not this one).

Coordinates: x to the right, y down. Headings 0=N 1=E 2=S 3=W.
Ports are numbered clockwise starting at the top-left:
  top edge, columns 0..W-1, ray enters heading S
  right edge, rows 0..H-1, ray enters heading W
  bottom edge, columns W-1..0, ray enters heading N
  left edge, rows H-1..0, ray enters heading E
"""
import random

DX = (0, 1, 0, -1)
DY = (-1, 0, 1, 0)
L, R = 0, 1


class Board:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.nports = 2 * (w + h)
        # port -> (x, y, heading) of the first cell entered
        self.entry = []
        for x in range(w):
            self.entry.append((x, 0, 2))
        for y in range(h):
            self.entry.append((w - 1, y, 3))
        for x in range(w - 1, -1, -1):
            self.entry.append((x, h - 1, 0))
        for y in range(h - 1, -1, -1):
            self.entry.append((0, y, 1))
        # (x, y, heading) of a step that leaves the grid -> port
        self.exitport = {}
        for p, (x, y, d) in enumerate(self.entry):
            # leaving the grid through this port means moving opposite to d
            # from the same boundary cell
            self.exitport[(x, y, (d + 2) % 4)] = p

    def cells(self):
        return [(x, y) for y in range(self.h) for x in range(self.w)]

    def trace(self, grid, port):
        """Follow a ray. grid maps (x,y) -> L/R/None.
        Returns ('exit', port, path) or ('open', (x, y, heading), path),
        where path lists the cells entered so far (with repeats)."""
        x, y, d = self.entry[port]
        path = []
        while True:
            c = grid.get((x, y))
            if c is None:
                return 'open', (x, y, d), path
            path.append((x, y))
            d = (d + 3) % 4 if c == L else (d + 1) % 4
            nx, ny = x + DX[d], y + DY[d]
            if not (0 <= nx < self.w and 0 <= ny < self.h):
                return 'exit', self.exitport[(x, y, d)], path
            x, y = nx, ny

    def perm(self, grid):
        return [self.trace(grid, p)[1] for p in range(self.nports)]

    def random_grid(self, rng):
        return {c: rng.randrange(2) for c in self.cells()}


def _search(board, clues, givens, on_leaf, stop):
    """Backtracking over clued rays. clues: port -> (exit or None, length or None).
    Length = number of cells the ray enters, repeats counted."""
    grid = dict(givens)
    ports = list(clues)

    def dfs():
        for p in ports:
            ex, ln = clues[p]
            kind, info, path = board.trace(grid, p)
            if ln is not None and len(path) > ln:
                return
            if kind == 'exit':
                if (ex is not None and info != ex) or (ln is not None and len(path) != ln):
                    return
                continue
            if ln is not None and len(path) == ln:
                return  # ray must still enter another cell
            x, y, _ = info
            for v in (L, R):
                grid[(x, y)] = v
                dfs()
                if stop():
                    break
            del grid[(x, y)]
            return
        on_leaf(grid)
    dfs()


def count_solutions(board, clues, givens, limit=2):
    """Count grids consistent with clues, up to limit. Cells no clued ray
    touches are free and double the count."""
    n_cells = board.w * board.h
    st = {'n': 0}

    def leaf(grid):
        free = n_cells - len(grid)
        st['n'] += 2 ** min(free, 30)
    _search(board, clues, givens, leaf, lambda: st['n'] >= limit)
    return min(st['n'], limit)


def solve_one(board, clues, givens):
    out = []
    _search(board, clues, givens, lambda g: out.append(dict(g)), lambda: bool(out))
    return out[0] if out else None


def full_clues(board, grid, use_exit=True, use_len=True):
    res = {}
    for p in range(board.nports):
        _, ex, path = board.trace(grid, p)
        res[p] = (ex if use_exit else None, len(path) if use_len else None)
    return res


def all_solutions(board, clues, givens, limit=10):
    out = []
    _search(board, clues, givens, lambda g: out.append(dict(g)), lambda: len(out) >= limit)
    return out


def generate(board, rng, use_exit=False, use_len=True, grid=None):
    """Random grid -> (grid, clues, givens) with a unique solution.
    Starts from every port clued; adds givens until unique; then drops
    clues (random order) and givens while uniqueness holds."""
    if grid is None:
        grid = board.random_grid(rng)
    clues = full_clues(board, grid, use_exit, use_len)
    givens = {}
    while True:
        sols = all_solutions(board, clues, givens, limit=2)
        if len(sols) == 1 and len(sols[0]) == board.w * board.h:
            break
        # give a cell that is unset or disagrees in some solution
        cand = [c for c in board.cells() if c not in givens and
                any(s.get(c) != grid[c] for s in sols)]
        c = rng.choice(cand)
        givens[c] = grid[c]
    for p in rng.sample(list(clues), len(clues)):
        trial = dict(clues)
        del trial[p]
        if count_solutions(board, trial, givens) == 1:
            clues = trial
    for c in rng.sample(list(givens), len(givens)):
        trial = dict(givens)
        del trial[c]
        if count_solutions(board, clues, trial) == 1:
            givens = trial
    return grid, clues, givens


def show(board, clues, givens, grid=None):
    """Text picture. Length clues around the edge; '.' unknown cell,
    'L'/'R' given (or solution if grid passed)."""
    w, h = board.w, board.h
    lab = {}
    for p, (ex, ln) in clues.items():
        s = '' if ln is None else str(ln)
        if ex is not None:
            s += '>' + str(ex)
        lab[p] = s
    cw = max([2] + [len(v) for v in lab.values()]) + 1
    fmt = lambda s: s.rjust(cw)
    top = [lab.get(x, '') for x in range(w)]
    right = [lab.get(w + y, '') for y in range(h)]
    bottom = [lab.get(w + h + (w - 1 - x), '') for x in range(w)]
    left = [lab.get(2 * w + h + (h - 1 - y), '') for y in range(h)]
    lines = [fmt('') + ''.join(fmt(t) for t in top)]
    for y in range(h):
        row = []
        for x in range(w):
            if grid is not None:
                row.append('LR'[grid[(x, y)]])
            elif (x, y) in givens:
                row.append('LR'[givens[(x, y)]])
            else:
                row.append('.')
        lines.append(fmt(left[y]) + ''.join(fmt(c) for c in row) + fmt(right[y]))
    lines.append(fmt('') + ''.join(fmt(t) for t in bottom))
    return '\n'.join(lines)
