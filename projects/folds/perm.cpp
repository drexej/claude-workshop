// Folding polygons (OEIS A401327): an exact search over permutations (session 22).
//
// A fold swaps two neighbouring edge vectors (NOTES, "Edge swaps"), so a state is
// a cyclic sequence pi_0..pi_{n-1} of the residues mod n, edge k having direction
// zeta^{pi_k}. We drop the common factor (zeta - 1), a similarity that keeps
// every incidence and orientation, so edges are unit roots and vertex j is
//     W_j = sum_{k<j} zeta^{pi_k},  W_n = W_0 = 0.
// Folding vertex i swaps pi_{i-1}, pi_i.
//
// Why everything is exact here:
// * A vertex difference W_x - W_p is the sum of zeta^{pi_k} over the cyclic range
//   of positions p..x-1, i.e. sum_{b in D} zeta^b for a set D of directions (a
//   bitmask). Every quantity the simplicity test needs is cross(u, W_x - W_p) or
//   dot(u, W_x - W_p) with u = zeta^a an edge direction, which equals
//   sum_{d in R} sin(2 pi d / n)  or  sum_{d in R} cos(2 pi d / n)
//   for the mask R = D rotated by -a. So its sign depends only on R, one of 2^n
//   masks, and is precomputed: zero is decided exactly (the integer polynomial
//   sum_{d in R} (x^d -+ x^{-d}) is divisible by Phi_n), nonzero signs in long
//   double, with the smallest nonzero magnitude reported (it is far above any
//   rounding). `permtab.py` recomputes the tables independently (mpmath).
// * Twice the signed area is sum_{j<k} cross(e_j, e_k) = sum_d a_d sin(2 pi d / n)
//   with integer a_d; a fold at i changes it by -2 sin(2 pi (pi_i - pi_{i-1}) / n).
//   Its sign tests use doubles with a rigorous error bound, and anything within
//   the bound goes to the exact divisibility test; a nonzero value that the
//   bound can't decide stops the program ("UNDECIDED").
// * States are identified up to relabelling (cyclic shift of positions), plane
//   rotation by 2 pi/n (add a constant to every pi), mirror (negate every pi) and
//   reversal; the canonical form is the least rotation of the difference sequence
//   over the 4 variants, and the key is the exact rank of the canonical
//   permutation (< (n-1)!), so there are no hash collisions to worry about.
//
// usage: perm n [log2 table size]
//        perm n 0 dump file      (write the two sign tables, for permtab.py)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include <cstring>
#include <vector>
#include <algorithm>

typedef long long ll;
typedef unsigned long long ull;

static int n;
static unsigned FULL;
static std::vector<int8_t> sgnS, sgnT;   // sign of sum sin / sum cos over a mask
static double sd[64];                     // sin(2 pi d / n)
static std::vector<ll> phi;               // Phi_n, coefficients low to high, monic

// ---------- cyclotomic polynomial and exact zero test ----------
static std::vector<ll> polydiv_exact(std::vector<ll> a, const std::vector<ll>& b) {
    // a / b, b monic, exact division assumed (checked)
    int da = a.size() - 1, db = b.size() - 1;
    std::vector<ll> q(da - db + 1, 0);
    for (int k = da; k >= db; --k) {
        ll c = a[k];
        q[k - db] = c;
        for (int m = 0; m <= db; m++) a[k - db + m] -= c * b[m];
    }
    for (int k = 0; k < db; k++) if (a[k]) { fprintf(stderr, "cyclotomic division not exact\n"); exit(1); }
    return q;
}
static std::vector<ll> cyclo(int m) {
    std::vector<ll> p(m + 1, 0); p[0] = -1; p[m] = 1;   // x^m - 1
    for (int d = 1; d < m; d++) if (m % d == 0) p = polydiv_exact(p, cyclo(d));
    return p;
}
// is sum_k c[k] zeta^k == 0 ?  (c has length n)
static bool zero_mod_phi(std::vector<ll> c) {
    int deg = phi.size() - 1;
    for (int k = n - 1; k >= deg; --k) {
        ll q = c[k];
        if (!q) continue;
        for (int m = 0; m <= deg; m++) c[k - deg + m] -= q * phi[m];
    }
    for (int k = 0; k < deg; k++) if (c[k]) return false;
    return true;
}
// exact zero test of sum_d a[d] sin(2 pi d/n): sum a[d] (zeta^d - zeta^-d) == 0
static bool sin_comb_zero(const int* a) {
    std::vector<ll> c(n, 0);
    for (int d = 0; d < n; d++) if (a[d]) { c[d] += a[d]; c[(n - d) % n] -= a[d]; }
    return zero_mod_phi(c);
}

// ---------- mask tables ----------
static double min_nonzero_S = 1e9, min_nonzero_T = 1e9;
static void build_tables() {
    const long double TAU = 6.283185307179586476925286766559005768L;
    std::vector<long double> s(n), c(n);
    for (int d = 0; d < n; d++) { s[d] = sinl(TAU * d / n); c[d] = cosl(TAU * d / n); sd[d] = (double)s[d]; }
    sgnS.assign(1u << n, 0); sgnT.assign(1u << n, 0);
    std::vector<ll> pS(n), pT(n);
    for (unsigned R = 0; R < (1u << n); R++) {
        long double vs = 0, vt = 0;
        std::fill(pS.begin(), pS.end(), 0); std::fill(pT.begin(), pT.end(), 0);
        for (int d = 0; d < n; d++) if (R >> d & 1) {
            vs += s[d]; vt += c[d];
            pS[d] += 1; pS[(n - d) % n] -= 1;   // 2i * sum sin
            pT[d] += 1; pT[(n - d) % n] += 1;   // 2 * sum cos
        }
        if (!zero_mod_phi(pS)) {
            sgnS[R] = vs > 0 ? 1 : -1;
            if (fabsl(vs) < min_nonzero_S) min_nonzero_S = fabsl(vs);
        }
        if (!zero_mod_phi(pT)) {
            sgnT[R] = vt > 0 ? 1 : -1;
            if (fabsl(vt) < min_nonzero_T) min_nonzero_T = fabsl(vt);
        }
    }
}

// ---------- area sign with error bound ----------
static ull undecided = 0, near_zero_area = 0;
// sign of sum_d a[d] sin(2 pi d/n)
static int sign_sin_comb(const int* a) {
    double v = 0, mag = 0;
    for (int d = 1; d < n; d++) if (a[d]) { v += a[d] * sd[d]; mag += std::abs(a[d]); }
    // table error <= 2^-53 per entry; each product and partial sum adds at most
    // 2^-53 relative; |sum| <= mag. So |error| <= mag * (n + 2) * 2^-53. Doubled.
    double bound = mag * (n + 2) * std::ldexp(1.0, -52);
    if (std::fabs(v) > bound) return v > 0 ? 1 : -1;
    near_zero_area++;
    if (sin_comb_zero(a)) return 0;
    // nonzero but below the bound: try long double
    const long double TAU = 6.283185307179586476925286766559005768L;
    long double w = 0;
    for (int d = 1; d < n; d++) if (a[d]) w += a[d] * sinl(TAU * d / n);
    long double bl = mag * (n + 2) * ldexpl(1.0L, -60);
    if (fabsl(w) > bl) return w > 0 ? 1 : -1;
    undecided++;
    fprintf(stderr, "UNDECIDED area sign\n");
    exit(2);
}

// ---------- state helpers ----------
static inline unsigned rotm(unsigned m, int a) {   // element b -> b - a (mod n)
    a %= n; if (a < 0) a += n;
    if (!a) return m;
    return ((m >> a) | (m << (n - a))) & FULL;
}

struct Geo {
    const int* p;
    unsigned M[33];   // M[k] = mask of pi_0..pi_{k-1}
    inline unsigned D(int a, int b) const {  // directions at positions a..b-1 (cyclic), a,b in 0..n-1
        return a <= b ? (M[b] ^ M[a]) : (FULL ^ M[a] ^ M[b]);
    }
    inline int S(int a, int b, int dir) const { return sgnS[rotm(D(a, b), dir)]; }
    inline int T(int a, int b, int dir) const { return sgnT[rotm(D(a, b), dir)]; }
    // do the closed edges j and k (not neighbours) meet?
    bool meet(int j, int k) const {
        int j1 = (j + 1) % n, k1 = (k + 1) % n, a = p[j], b = p[k];
        int d1 = S(j, k, a), d2 = S(j, k1, a), d3 = S(k, j, b), d4 = S(k, j1, b);
        if (d1 * d2 < 0 && d3 * d4 < 0) return true;
        if (d1 == 0 && T(j, k, a) >= 0 && T(j1, k, a) <= 0) return true;    // W_k on edge j
        if (d2 == 0 && T(j, k1, a) >= 0 && T(j1, k1, a) <= 0) return true;  // W_k+1 on edge j
        if (d3 == 0 && T(k, j, b) >= 0 && T(k1, j, b) <= 0) return true;    // W_j on edge k
        if (d4 == 0 && T(k, j1, b) >= 0 && T(k1, j1, b) <= 0) return true;  // W_j+1 on edge k
        return false;
    }
};

static inline void prefix(const int* p, unsigned* M) {
    M[0] = 0;
    for (int k = 0; k < n; k++) M[k + 1] = M[k] | (1u << p[k]);
}

// canonical rank: least rotation of the difference sequence over 4 variants
static ull canon_rank(const int* p) {
    int dl[4][64];
    for (int k = 0; k < n; k++) {
        int d = (p[(k + 1) % n] - p[k] + n) % n;
        dl[0][k] = d; dl[0][k + n] = d;
        int nd = (n - d) % n;
        dl[1][k] = nd; dl[1][k + n] = nd;
    }
    for (int k = 0; k < n; k++) {
        int r = n - 1 - k;
        dl[2][k] = dl[1][r]; dl[2][k + n] = dl[1][r];   // reversed, negated
        dl[3][k] = dl[0][r]; dl[3][k + n] = dl[0][r];   // reversed (= negated + reversed + negated)
    }
    const int* best = dl[0];
    for (int v = 0; v < 4; v++)
        for (int s = 0; s < n; s++) {
            const int* c = dl[v] + s;
            if (c == best) continue;
            for (int k = 0; k < n; k++) {
                if (c[k] != best[k]) { if (c[k] < best[k]) best = c; break; }
            }
        }
    // canonical permutation pi_0 = 0, pi_{k+1} = pi_k + best[k]; rank of pi_1..pi_{n-1}
    unsigned avail = FULL & ~1u;
    int cur = 0;
    ull r = 0;
    for (int k = 1; k < n; k++) {
        cur = (cur + best[k - 1]) % n;
        r = r * (n - k) + __builtin_popcount(avail & ((1u << cur) - 1));
        avail &= ~(1u << cur);
    }
    return r;
}

// ---------- memo table ----------
static ull* tab;
static ull tmask;
static ull states = 0;
static inline ull mix(ull x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
static const int VSH = 56;
static int lookup(ull key) {
    ull h = mix(key) & tmask;
    for (;;) {
        ull e = tab[h];
        if (!e) return -1;
        if ((e & ((1ULL << VSH) - 1)) == key + 1) return (int)(e >> VSH);
        h = (h + 1) & tmask;
    }
}
static void store(ull key, int v) {
    ull h = mix(key) & tmask;
    while (tab[h]) h = (h + 1) & tmask;
    tab[h] = (key + 1) | ((ull)v << VSH);
    if (++states * 10 > (tmask + 1) * 8) { fprintf(stderr, "table too full\n"); exit(3); }
}

static ull orientation_flips = 0;

// stats: fold candidates rejected for each reason
static ull rej_turn = 0, rej_area = 0, rej_back = 0, rej_meet = 0, legal = 0;

static int best(int* p, int* a, int sA) {
    ull key = canon_rank(p);
    int got = lookup(key);
    if (got >= 0) return got;
    int res = 0;
    Geo g; g.p = p;
    for (int i = 0; i < n; i++) {
        int im = (i + n - 1) % n;
        int del = (p[i] - p[im] + n) % n;
        int sc = (2 * del == n) ? 0 : (2 * del < n ? 1 : -1);
        if (sc != sA) { rej_turn++; continue; }
        // need sign(A - c) == sA, c = sin(2 pi del / n)
        a[del] -= 1;
        int s1 = sign_sin_comb(a);
        a[del] -= 1;          // now a = A' = A - 2c
        if (s1 != sA) { a[del] += 2; rej_area++; continue; }
        std::swap(p[im], p[i]);
        // neighbours folding back: antiparallel neighbouring edges
        int ip = (i + 1) % n, imm = (im + n - 1) % n;
        bool ok = true;
        if (n % 2 == 0) {
            if ((p[imm] - p[im] + n) % n == n / 2) ok = false;
            if ((p[ip] - p[i] + n) % n == n / 2) ok = false;
            if (!ok) rej_back++;
        }
        if (ok) {
            prefix(p, g.M);
            for (int e = 0; e < 2 && ok; e++) {
                int j = e ? i : im;
                for (int k = 0; k < n; k++) {
                    if (k == j || k == (j + 1) % n || k == (j + n - 1) % n) continue;
                    if (g.meet(j, k)) { ok = false; break; }
                }
            }
            if (!ok) rej_meet++;
        }
        if (ok) {
            legal++;
            int s2 = sign_sin_comb(a);
            if (s2 == 0) { fprintf(stderr, "zero-area polygon passed the simplicity test\n"); exit(4); }
            if (s2 != sA) orientation_flips++;
            int r = 1 + best(p, a, s2);
            if (r > res) res = r;
        }
        std::swap(p[im], p[i]);
        a[del] += 2;
    }
    store(key, res);
    return res;
}

// reconstruct one optimal sequence (vertex numbers as positions), for display
static void reconstruct(int* p, int* a, int sA, int want) {
    while (want > 0) {
        bool found = false;
        for (int i = 0; i < n && !found; i++) {
            int im = (i + n - 1) % n;
            int del = (p[i] - p[im] + n) % n;
            int sc = (2 * del == n) ? 0 : (2 * del < n ? 1 : -1);
            if (sc != sA) continue;
            a[del] -= 1;
            int s1 = sign_sin_comb(a);
            a[del] -= 1;
            if (s1 != sA) { a[del] += 2; continue; }
            std::swap(p[im], p[i]);
            Geo g; g.p = p; prefix(p, g.M);
            bool ok = true;
            int ip = (i + 1) % n, imm = (im + n - 1) % n;
            if (n % 2 == 0 && ((p[imm] - p[im] + n) % n == n / 2 || (p[ip] - p[i] + n) % n == n / 2)) ok = false;
            for (int e = 0; e < 2 && ok; e++) {
                int j = e ? i : im;
                for (int k = 0; k < n; k++) {
                    if (k == j || k == (j + 1) % n || k == (j + n - 1) % n) continue;
                    if (g.meet(j, k)) { ok = false; break; }
                }
            }
            if (ok) {
                int s2 = sign_sin_comb(a);
                if (lookup(canon_rank(p)) == want - 1) {
                    printf(" %d", i); sA = s2; want--; found = true; continue;
                }
            }
            std::swap(p[im], p[i]);
            a[del] += 2;
        }
        if (!found) { printf(" (reconstruction failed)"); break; }
    }
    printf("\n");
}

int main(int argc, char** argv) {
    n = argc > 1 ? atoi(argv[1]) : 12;
    int bits = argc > 2 ? atoi(argv[2]) : 24;
    if (n < 3 || n > 17) { fprintf(stderr, "3 <= n <= 17\n"); return 1; }
    FULL = (1u << n) - 1;
    phi = cyclo(n);
    build_tables();
    if (argc > 4 && !strcmp(argv[3], "dump")) {   // perm n 0 dump file: write the sign tables
        FILE* f = fopen(argv[4], "wb");
        fwrite(sgnS.data(), 1, sgnS.size(), f);
        fwrite(sgnT.data(), 1, sgnT.size(), f);
        fclose(f);
        printf("n=%d tables written; min nonzero |sum sin| %.6g |sum cos| %.6g\n", n, min_nonzero_S, min_nonzero_T);
        return 0;
    }
    tmask = (1ULL << bits) - 1;
    tab = (ull*)calloc(tmask + 1, sizeof(ull));
    if (!tab) { fprintf(stderr, "no memory\n"); return 1; }
    int p[64], a[64];
    for (int k = 0; k < n; k++) p[k] = k;
    // twice the signed area of the unit-edge regular polygon: sum_{j<k} sin(2 pi (k-j)/n)
    for (int d = 0; d < n; d++) a[d] = 0;
    for (int d = 1; d < n; d++) a[d] = n - d;
    int sA = sign_sin_comb(a);
    int r = best(p, a, sA);
    printf("n=%d a=%d states=%llu\n", n, r, states);
    printf("  min nonzero |sum sin| over masks %.3g, |sum cos| %.3g\n", min_nonzero_S, min_nonzero_T);
    printf("  area sums near zero (exact test used) %llu, undecided %llu, orientation flips %llu\n",
           near_zero_area, undecided, orientation_flips);
    printf("  candidates: wrong turn %llu, area %llu, fold back %llu, edges meet %llu, legal %llu\n",
           rej_turn, rej_area, rej_back, rej_meet, legal);
    printf("  one optimal sequence:");
    reconstruct(p, a, sA, r);
    return 0;
}
