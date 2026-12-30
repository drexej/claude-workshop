"""Folding polygons as permutations of edge directions (session 21).

Every edge of the regular n-gon has the same length, and a fold keeps edge
lengths. If the two edges at vertex i are the vectors e and f (|e| = |f|), the
line through the neighbours has direction e + f, and reflecting the vertex
across it gives the new edges f, e: a fold just swaps two neighbouring edge
vectors. (Proof: P' = A + u conj(e) with u = (e + f) / conj(e + f) = e f when
|e| = |f| = 1, so P' - A = f.)

So every polygon reached is the n-gon's edge vectors (zeta^k (zeta - 1), k = 0..n-1)
in some cyclic order, a fold swaps two cyclically neighbouring entries, and the
polygon is determined up to translation by the order. The fold at vertex i swaps
edges i-1 and i, and changes twice the signed area by -2 cross(e_{i-1}, e_i).

This file searches that formulation directly, with unit edges and states up to
the symmetries of the order: cyclic shifts of positions (relabelling), adding a
constant to every direction (rotating the plane), negating every direction
(mirror image), and reversing the order (walking the other way, then turning by
half a circle). That is up to 4 n^2 symmetries, against 2 n in fold.cpp, which
also keeps translations apart. Floating point with a tolerance, like fold.py:
this is a check of the reformulation, not a proof.

usage: python3 perm.py n_max
"""
import sys
import math
from functools import lru_cache

EPS = 1e-9


def run(n):
    W = [complex(math.cos(2 * math.pi * k / n), math.sin(2 * math.pi * k / n)) for k in range(n)]

    def cross(a, b):
        return a.real * b.imag - a.imag * b.real

    def verts(p):
        P = [0j]
        for k in range(n - 1):
            P.append(P[-1] + W[p[k]])
        return P

    def area2(P):
        return sum(cross(P[k], P[(k + 1) % n]) for k in range(n))

    def on_seg(p, a, b):
        d = b - a
        L = abs(d)
        t = ((p - a) * d.conjugate()).real / (L * L)
        return -EPS / L <= t <= 1 + EPS / L and abs(cross(d, p - a)) / L <= EPS

    def meet(a, b, c, d):
        d1, d2 = cross(b - a, c - a), cross(b - a, d - a)
        d3, d4 = cross(d - c, a - c), cross(d - c, b - c)
        if ((d1 > EPS and d2 < -EPS) or (d1 < -EPS and d2 > EPS)) and \
           ((d3 > EPS and d4 < -EPS) or (d3 < -EPS and d4 > EPS)):
            return True
        return on_seg(c, a, b) or on_seg(d, a, b) or on_seg(a, c, d) or on_seg(b, c, d)

    def simple(p):
        # whole-polygon test: neighbouring edges not folding back (antiparallel),
        # non-neighbouring edges disjoint as closed segments
        for k in range(n):
            if (p[k] - p[(k + 1) % n]) % n * 2 == n:
                return False
        P = verts(p)
        for j in range(n):
            for k in range(j + 2, n):
                if j == 0 and k == n - 1:
                    continue
                if meet(P[j], P[(j + 1) % n], P[k], P[(k + 1) % n]):
                    return False
        return True

    def canon(p):
        best = None
        for q in (p, tuple(reversed(p))):
            for neg in (1, -1):
                for s in range(n):
                    r = q[s:] + q[:s]
                    t = r[0]
                    c = tuple((neg * (x - t)) % n for x in r)
                    if best is None or c < best:
                        best = c
        return best

    @lru_cache(maxsize=None)
    def best(p):
        A = abs(area2(verts(p)))
        r = 0
        for i in range(n):
            q = list(p)
            q[i - 1], q[i] = q[i], q[i - 1]
            q = tuple(q)
            if abs(area2(verts(q))) < A - EPS and simple(q):
                r = max(r, 1 + best(canon(q)))
        return r

    a = best(canon(tuple(range(n))))
    return a, best.cache_info().currsize


if __name__ == "__main__":
    for n in range(3, int(sys.argv[1]) + 1):
        a, states = run(n)
        print(f"n={n} a={a} states={states}", flush=True)
