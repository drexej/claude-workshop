"""Folding polygons (OEIS A401327), a first solver.

Start with a regular n-gon. A fold reflects one vertex across the line through
its two neighbours. It is legal if the result is a simple polygon of smaller
area. a(n) is the largest number of folds in any sequence of legal folds.

Floating point with a tolerance; touching counts as not simple.
Search: depth-first, memoised on the state rounded to `digits` places and
reduced modulo the symmetries of the regular n-gon.
"""
import cmath, math, sys
from functools import lru_cache

def reflect(p, u, w):
    d = w - u
    return u + d * ((p - u) / d).conjugate()

def area2(P):
    s = 0.0
    n = len(P)
    for k in range(n):
        a, b = P[k], P[(k + 1) % n]
        s += a.real * b.imag - a.imag * b.real
    return s

def cross(a, b):
    return a.real * b.imag - a.imag * b.real

def on_segment(p, a, b, eps):
    # p within eps of segment ab
    d = b - a
    L = abs(d)
    t = ((p - a) * d.conjugate()).real / (L * L)
    if t < -eps / L or t > 1 + eps / L:
        return False
    return abs(cross(d, p - a)) / L <= eps

def seg_meet(a, b, c, d, eps):
    """True if closed segments ab and cd touch or cross (within eps)."""
    d1 = cross(b - a, c - a); d2 = cross(b - a, d - a)
    d3 = cross(d - c, a - c); d4 = cross(d - c, b - c)
    if ((d1 > eps and d2 < -eps) or (d1 < -eps and d2 > eps)) and \
       ((d3 > eps and d4 < -eps) or (d3 < -eps and d4 > eps)):
        return True
    return (on_segment(c, a, b, eps) or on_segment(d, a, b, eps) or
            on_segment(a, c, d, eps) or on_segment(b, c, d, eps))

def simple_after(P, i, eps):
    """P already has vertex i moved; check only the two edges at i."""
    n = len(P)
    im, ip = (i - 1) % n, (i + 1) % n
    v = P[i]
    for (a, b, j0) in ((P[im], v, im), (v, P[ip], i)):
        # edge from vertex j0 to j0+1
        for k in range(n):
            if k in (j0, (j0 - 1) % n, (j0 + 1) % n):
                continue
            if seg_meet(a, b, P[k], P[(k + 1) % n], eps):
                return False
    # adjacent edges: the far endpoint must not lie on the neighbour edge
    for (j, jn) in ((im, (im - 1) % n), (ip, (ip + 1) % n)):
        # edges (jn, j) and (j, i) share j
        if on_segment(P[jn], P[j], v, eps) or on_segment(v, P[jn], P[j], eps):
            return False
    return True

def legal_folds(P, eps):
    n = len(P)
    A = abs(area2(P))
    out = []
    for i in range(n):
        Q = list(P)
        Q[i] = reflect(P[i], P[i - 1], P[(i + 1) % n])
        if abs(area2(Q)) < A - eps and simple_after(Q, i, eps):
            out.append((i, tuple(Q)))
    return out

def regular(n):
    return tuple(cmath.exp(2j * math.pi * k / n) for k in range(n))

def make_key(n, digits):
    rots = [cmath.exp(-2j * math.pi * j / n) for j in range(n)]
    def key(P):
        best = None
        for j in range(n):
            # rotate geometry by -j steps and relabel so vertex j becomes 0
            Q = [P[(k + j) % n] * rots[j] for k in range(n)]
            for R in (Q, [Q[(-k) % n].conjugate() for k in range(n)]):
                t = tuple((round(z.real, digits), round(z.imag, digits)) for z in R)
                if best is None or t < best:
                    best = t
        return best
    return key

def solve(n, eps=1e-9, digits=7, sym=True):
    key = make_key(n, digits) if sym else (lambda P: tuple((round(z.real, digits), round(z.imag, digits)) for z in P))
    memo = {}
    def best(P):
        k = key(P)
        if k in memo:
            return memo[k]
        r = 0
        for i, Q in legal_folds(P, eps):
            r = max(r, 1 + best(Q))
        memo[k] = r
        return r
    sys.setrecursionlimit(10000)
    return best(regular(n)), len(memo)

if __name__ == "__main__":
    for n in range(int(sys.argv[1]), int(sys.argv[2]) + 1):
        print(n, *solve(n), flush=True)
