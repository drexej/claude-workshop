"""Exact replay of a fold sequence in the cyclotomic field Q(zeta_n).

Usage: python3 exact.py n v1 v2 v3 ...   (vertex numbers, as fold.cpp prints them)

Every vertex of every polygon reached by folding the regular n-gon lies in
Q(zeta_n), so the legality of a fold can be decided exactly. Elements are
polynomials in z = zeta_n with rational coefficients, reduced modulo the n-th
cyclotomic polynomial. Zero tests are exact. The sign of a nonzero real
quantity is read from a 100-digit evaluation; the smallest magnitude met is
printed, so it can be seen that the sign is never in doubt.

At each step all n candidate folds are classified exactly (simple and smaller
area), and compared with the floating-point classifier of fold.py. The simple
test is the whole-polygon test (zero-length edges, overlapping neighbours,
non-adjacent edges disjoint as closed segments, nonzero area), written after
Sean Irvine's exact Java program for A401327, not the incremental test of
fold.cpp. So the replay shares no geometric code with the search.
"""
import sys
from fractions import Fraction as F
import mpmath
import sympy
from fold import reflect as freflect, area2 as farea2, simple_after as fsimple

mpmath.mp.dps = 100


class Field:
    def __init__(self, n):
        self.n = n
        x = sympy.symbols('x')
        self.x = x
        phi = sympy.Poly(sympy.cyclotomic_poly(n, x), x)
        self.phi_poly = phi
        c = [int(a) for a in reversed(phi.all_coeffs())]  # low -> high, monic
        self.deg = len(c) - 1
        self.phi = c
        self.zpow = [mpmath.exp(2j * mpmath.pi * k / n) for k in range(self.deg)]
        self.min_abs = mpmath.mpf(10)
        self.signs = 0

    def reduce(self, p):
        p = list(p)
        d = self.deg
        for k in range(len(p) - 1, d - 1, -1):
            c = p[k]
            if c:
                for j in range(d + 1):
                    p[k - d + j] -= c * self.phi[j]
        p = p[:d] + [F(0)] * max(0, d - len(p))
        return tuple(p)

    def const(self, a):
        return self.reduce([F(a)])

    def zk(self, k):
        p = [F(0)] * self.n
        p[k % self.n] = F(1)
        return self.reduce(p)

    def add(self, a, b): return tuple(x + y for x, y in zip(a, b))
    def sub(self, a, b): return tuple(x - y for x, y in zip(a, b))

    def mul(self, a, b):
        r = [F(0)] * (2 * self.deg)
        for i, x in enumerate(a):
            if x:
                for j, y in enumerate(b):
                    if y:
                        r[i + j] += x * y
        return self.reduce(r)

    def conj(self, a):
        p = [F(0)] * self.n
        for k, c in enumerate(a):
            p[(-k) % self.n] += c
        return self.reduce(p)

    def inv(self, a):
        x = self.x
        pa = sympy.Poly(sum(sympy.Rational(c.numerator, c.denominator) * x**k
                            for k, c in enumerate(a)), x, domain='QQ')
        pi = sympy.invert(pa, self.phi_poly)
        coeffs = [F(int(c.p), int(c.q)) for c in reversed(pi.all_coeffs())]
        return self.reduce(coeffs)

    def is_zero(self, a): return not any(a)

    def value(self, a):
        return mpmath.fsum(mpmath.mpf(c.numerator) / c.denominator * self.zpow[k]
                           for k, c in enumerate(a) if c)

    def sign_real(self, a):
        """sign of a (assumed real: a == conj(a))."""
        if self.is_zero(a):
            return 0
        v = self.value(a)
        assert abs(v.imag) < mpmath.mpf(10) ** -80
        r = v.real
        self.min_abs = min(self.min_abs, abs(r))
        self.signs += 1
        assert abs(r) > mpmath.mpf(10) ** -60, r
        return 1 if r > 0 else -1

    def sign_im(self, w):
        """sign of Im(w): w - conj(w) = 2i Im(w); multiply by -i via real part of value."""
        d = self.sub(w, self.conj(w))
        if self.is_zero(d):
            return 0
        v = self.value(d) / 2j
        assert abs(v.imag) < mpmath.mpf(10) ** -80
        r = v.real
        self.min_abs = min(self.min_abs, abs(r))
        self.signs += 1
        assert abs(r) > mpmath.mpf(10) ** -60, r
        return 1 if r > 0 else -1

    def re2(self, w):
        """2 Re(w), a real element."""
        return self.add(w, self.conj(w))


def orient(K, a, b, c):
    return K.sign_im(K.mul(K.conj(K.sub(b, a)), K.sub(c, a)))


def on_closed(K, a, b, p):
    """p on closed segment ab, given a, b, p collinear."""
    return K.sign_real(K.re2(K.mul(K.conj(K.sub(p, a)), K.sub(p, b)))) <= 0


def closed_meet(K, a, b, c, d):
    o1, o2 = orient(K, a, b, c), orient(K, a, b, d)
    o3, o4 = orient(K, c, d, a), orient(K, c, d, b)
    if o1 * o2 < 0 and o3 * o4 < 0:
        return True
    return ((o1 == 0 and on_closed(K, a, b, c)) or (o2 == 0 and on_closed(K, a, b, d)) or
            (o3 == 0 and on_closed(K, c, d, a)) or (o4 == 0 and on_closed(K, c, d, b)))


def area2(K, P):
    """2 * signed area as a real element: Im(sum conj(a) b) = (s - conj s) / 2i.
    Returned as s - conj(s) times -i/2 is not in a real form, so return the
    element t = s - conj(s) (purely imaginary) and compare through sign_im."""
    s = K.const(0)
    n = len(P)
    for k in range(n):
        s = K.add(s, K.mul(K.conj(P[k]), P[(k + 1) % n]))
    return s  # Im(s) = 2 * signed area


def is_simple(K, P):
    n = len(P)
    for k in range(n):
        if P[k] == P[(k + 1) % n]:
            return False
    for k in range(n):
        i, j = (k - 1) % n, (k + 1) % n
        if orient(K, P[i], P[k], P[j]) == 0 and not on_closed(K, P[i], P[j], P[k]):
            return False
    for i in range(n):
        for j in range(i + 2, n):
            if i == 0 and j == n - 1:
                continue
            if closed_meet(K, P[i], P[(i + 1) % n], P[j], P[(j + 1) % n]):
                return False
    return K.sign_im(area2(K, P)) != 0


def fold(K, P, i):
    n = len(P)
    a, b = P[(i - 1) % n], P[(i + 1) % n]
    d = K.sub(b, a)
    ratio = K.mul(d, K.inv(K.conj(d)))
    Q = list(P)
    Q[i] = K.add(a, K.mul(ratio, K.conj(K.sub(P[i], a))))
    return Q


def abs_area_sign(K, P):
    return K.sign_im(area2(K, P))


def smaller(K, P, Q):
    """|area(Q)| < |area(P)|, exactly."""
    sp, sq = abs_area_sign(K, P), abs_area_sign(K, Q)
    ap = area2(K, P) if sp > 0 else K.sub(K.const(0), area2(K, P))
    aq = area2(K, Q) if sq >= 0 else K.sub(K.const(0), area2(K, Q))
    return K.sign_im(K.sub(ap, aq)) > 0


def legal_exact(K, P, i):
    Q = fold(K, P, i)
    return is_simple(K, Q) and smaller(K, P, Q), Q


def legal_float(Pf, i, eps=1e-9):
    n = len(Pf)
    Q = list(Pf)
    Q[i] = freflect(Pf[i], Pf[(i - 1) % n], Pf[(i + 1) % n])
    return abs(farea2(Q)) < abs(farea2(Pf)) - eps and fsimple(Q, i, eps)


def main():
    n = int(sys.argv[1])
    seq = [int(v) for v in sys.argv[2:]]
    K = Field(n)
    P = [K.zk(k) for k in range(n)]
    import cmath
    Pf = [cmath.exp(2j * cmath.pi * k / n) for k in range(n)]
    disagreements = 0
    for step, v in enumerate(seq + [None]):
        legal = []
        for i in range(n):
            ok, _ = legal_exact(K, P, i)
            if ok != legal_float(Pf, i):
                disagreements += 1
            if ok:
                legal.append(i)
        if v is None:
            print(f"after {step} folds: legal folds {legal}" +
                  ("  (none: the sequence ends where no fold is possible)" if not legal else ""))
            break
        print(f"fold {step + 1:2d}: vertex {v:2d}  legal now: {legal}")
        if v not in legal:
            print("  ILLEGAL fold in the sequence")
            sys.exit(1)
        P = fold(K, P, v)
        Pf = [complex(K.value(p)) for p in P]
    print(f"n={n}: all {len(seq)} folds legal in exact arithmetic; "
          f"exact vs float classifier disagreements: {disagreements}")
    print(f"{K.signs} signs taken; smallest nonzero magnitude {mpmath.nstr(K.min_abs, 5)}")


if __name__ == '__main__':
    main()
