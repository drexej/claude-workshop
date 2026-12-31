"""A combinatorial potential that drops by exactly 2 at every fold (session 22).

For a cyclic sequence pi of the residues mod n (edge k has direction zeta^pi_k),
    F(pi) = sum over j < k of sgn sin(2 pi (pi_k - pi_j) / n)
          = #{pairs turning left} - #{pairs turning right}, in the linear order
            read from position 0.
1. F doesn't depend on where the cycle is cut: moving the first entry x to the
   end flips the sign of its n - 1 pairs, and y - x runs over all nonzero
   residues, which have as many signs + as -. So F is a function of the polygon.
2. A fold swaps a neighbouring pair whose difference is in (0, n/2) (that's the
   area drop, with the polygon counter-clockwise; perm.cpp confirms it never
   turns clockwise). Cut the cycle so the pair is adjacent: only that pair's
   term changes, from +1 to -1. So every fold lowers F by exactly 2.
Hence every fold sequence from the regular n-gon to a polygon P has length
(F(regular) - F(P)) / 2, and a(n) = (F(regular) - min F over reachable) / 2.
F(regular) = m^2 for n = 2m + 1 and m(m - 1) for n = 2m.

This script checks 1 on random permutations and 2 along the optimal sequences
printed by fold.cpp / perm.cpp, and prints F at the end of each.
"""
import math
import random


def sg(d, n):
    d %= n
    if d == 0 or 2 * d == n:
        return 0
    return 1 if 2 * d < n else -1


def F(p):
    n = len(p)
    return sum(sg(p[k] - p[j], n) for j in range(n) for k in range(j + 1, n))


SEQ = {
    13: "0 1 0 2 1 0 3 2 1 0 5 4 3 7 9 11 12 0",
    14: "0 1 0 2 1 0 3 2 1 0 5 4 3 7 8 7 10 12 11 10 9",
    15: "0 1 0 2 1 0 3 2 1 0 5 4 6 5 4 3 2 8 9 10 9 12 13 12 14",
    16: "0 1 0 2 1 0 3 2 1 0 5 4 6 5 4 3 8 10 11 10 13 14 13 12 11 10 9 15 0",
}
A = {3: 0, 4: 0, 5: 1, 6: 1, 7: 3, 8: 5, 9: 6, 10: 8, 11: 12, 12: 14, 13: 18, 14: 21, 15: 25, 16: 29}

if __name__ == "__main__":
    rnd = random.Random(1)
    for n in range(3, 18):
        for _ in range(200):
            p = list(range(n))
            rnd.shuffle(p)
            f = F(p)
            for s in range(n):
                assert F(p[s:] + p[:s]) == f
    print("1. F is the same for every cut (200 random permutations each, n = 3..17)")
    for n, s in SEQ.items():
        p = list(range(n))
        f0 = F(p)
        for v in map(int, s.split()):
            d = p[v] - p[v - 1]
            assert sg(d, n) == 1, "fold is not a left turn"
            before = F(p)
            p[v - 1], p[v] = p[v], p[v - 1]
            assert F(p) == before - 2
        print(f"2. n={n}: {len(s.split())} folds, F {f0} -> {F(p)}, each fold -2")
    print("F(regular) and the minimum reachable F = F(regular) - 2 a(n):")
    for n, a in A.items():
        m = n // 2
        f0 = m * m if n % 2 else m * (m - 1)
        assert f0 == F(list(range(n)))
        print(f"  n={n:2d} a={a:2d} F(regular)={f0:3d} min F={f0 - 2 * a:3d}")
