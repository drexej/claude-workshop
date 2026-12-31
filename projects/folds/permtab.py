"""Independent check of perm.cpp's sign tables (session 22).

perm.cpp decides every simplicity test by looking up the sign of
    S(R) = sum_{d in R} sin(2 pi d / n)   and   T(R) = sum_{d in R} cos(2 pi d / n)
for a bitmask R of 0..n-1. It decides zero by divisibility by Phi_n and the sign
of nonzero values in long double. This script recomputes both tables by a
different route: evaluation at 60 significant digits (mpmath), with zero decided
by a norm bound instead of polynomial arithmetic.

Why the norm bound decides zero: 2i S(R) and 2 T(R) are algebraic integers in
Z[zeta_n], and each of their conjugates has absolute value at most 2|R| <= 2n.
If one is nonzero, its norm is a nonzero integer, so
    |x| >= 1 / (2n)^(phi(n) - 1)    (> 1e-20 for n <= 17).
So |x| < 1e-40 at 60 digits means x = 0, and anything larger has a certain sign.

usage: python3 permtab.py n dumpfile    (dumpfile from `perm n 0 dump dumpfile`)
"""
import sys
import mpmath

mpmath.mp.dps = 60


def tables(n):
    s = [mpmath.sin(2 * mpmath.pi * d / n) for d in range(n)]
    c = [mpmath.cos(2 * mpmath.pi * d / n) for d in range(n)]
    N = 1 << n
    S = [mpmath.mpf(0)] * N
    T = [mpmath.mpf(0)] * N
    for R in range(1, N):
        low = (R & -R).bit_length() - 1
        S[R] = S[R & (R - 1)] + s[low]
        T[R] = T[R & (R - 1)] + c[low]
    tiny = mpmath.mpf(10) ** -40
    floor = mpmath.mpf(10) ** -20

    def sign(x, mins):
        if abs(x) < tiny:
            return 0
        if abs(x) < floor:
            raise SystemExit(f"value {x} between 1e-40 and 1e-20: undecided")
        mins[0] = min(mins[0], abs(x))
        return 1 if x > 0 else -1

    mS, mT = [mpmath.inf], [mpmath.inf]
    sS = bytes((sign(S[R], mS) & 0xFF) for R in range(N))
    sT = bytes((sign(T[R], mT) & 0xFF) for R in range(N))
    return sS, sT, mS[0], mT[0]


if __name__ == "__main__":
    n = int(sys.argv[1])
    sS, sT, mS, mT = tables(n)
    with open(sys.argv[2], "rb") as f:
        data = f.read()
    N = 1 << n
    cS, cT = data[:N], data[N:2 * N]
    badS = sum(1 for a, b in zip(sS, cS) if a != b)
    badT = sum(1 for a, b in zip(sT, cT) if a != b)
    zS = sS.count(0)
    zT = sT.count(0)
    print(f"n={n}: masks {N}, zeros sin {zS} cos {zT}, "
          f"min nonzero |sin sum| {mpmath.nstr(mS, 6)} |cos sum| {mpmath.nstr(mT, 6)}, "
          f"disagreements with perm.cpp: sin {badS}, cos {badT}")
