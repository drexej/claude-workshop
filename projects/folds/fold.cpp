// Folding polygons (OEIS A401327): exhaustive search with memo, C++ version of fold.py.
//
// Start with a regular n-gon. A fold reflects one vertex across the line through
// its two neighbours. It is legal if the result is a simple polygon (touching
// counts as not simple) of smaller area. a(n) = most folds in any legal sequence.
//
// Floating point (double) with tolerance EPS. States are memoised by a 64-bit
// hash of the coordinates rounded to 1/Q, minimised over the 2n symmetries of the
// regular n-gon. Two different states sharing the 64-bit hash would corrupt the
// result (chance about states^2 / 2^65, tiny here), so the table also keeps 32
// bits of a second, independent hash and counts mismatches as "collisions".
//
// usage: fold n [eps] [q] [log2 table size]
//   prints a(n), states, collisions, one optimal sequence, and the final polygon
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include <complex>
#include <vector>
#include <cstring>
#include <unordered_map>
#include <set>

typedef double R;
typedef std::complex<R> C;

static int n;
static R EPS = 1e-9;
static R Q = 1e8;
static std::vector<C> rot;  // rot[j] = exp(-2 pi i j / n)

#ifdef GAP
// histogram of |value| for every quantity compared with the tolerance, by binary
// exponent: a gap far from EPS on both sides means no decision depends on EPS.
static unsigned long long ghist[100], gzero;
static inline void note(R v) {
    if (v == 0) { gzero++; return; }
    int e; std::frexp(v, &e); e += 80; if (e < 0) e = 0; if (e > 99) e = 99; ghist[e]++;
}
#define NOTE(v) note(v)
#else
#define NOTE(v)
#endif

static inline R cross(C a, C b) { return a.real() * b.imag() - a.imag() * b.real(); }

static R area2(const C* P) {
    R s = 0;
    for (int k = 0; k < n; k++) s += cross(P[k], P[(k + 1) % n]);
    return s;
}

static bool on_segment(C p, C a, C b) {
    C d = b - a;
    R L = std::abs(d);
    R t = ((p - a) * std::conj(d)).real() / (L * L);
    NOTE(t * L); NOTE((t - 1) * L); NOTE(cross(d, p - a) / L);
    if (t < -EPS / L || t > 1 + EPS / L) return false;
    return std::fabs(cross(d, p - a)) / L <= EPS;
}

static bool seg_meet(C a, C b, C c, C d) {
    // bounding boxes, widened by EPS, must overlap
    if (std::fmax(a.real(), b.real()) < std::fmin(c.real(), d.real()) - EPS ||
        std::fmax(c.real(), d.real()) < std::fmin(a.real(), b.real()) - EPS ||
        std::fmax(a.imag(), b.imag()) < std::fmin(c.imag(), d.imag()) - EPS ||
        std::fmax(c.imag(), d.imag()) < std::fmin(a.imag(), b.imag()) - EPS)
        return false;
    R d1 = cross(b - a, c - a), d2 = cross(b - a, d - a);
    R d3 = cross(d - c, a - c), d4 = cross(d - c, b - c);
    NOTE(d1); NOTE(d2); NOTE(d3); NOTE(d4);
    if (((d1 > EPS && d2 < -EPS) || (d1 < -EPS && d2 > EPS)) &&
        ((d3 > EPS && d4 < -EPS) || (d3 < -EPS && d4 > EPS)))
        return true;
    return on_segment(c, a, b) || on_segment(d, a, b) || on_segment(a, c, d) || on_segment(b, c, d);
}

static bool simple_after(const C* P, int i) {
    int im = (i + n - 1) % n, ip = (i + 1) % n;
    C v = P[i];
    for (int e = 0; e < 2; e++) {
        C a = e == 0 ? P[im] : v, b = e == 0 ? v : P[ip];
        int j0 = e == 0 ? im : i;
        for (int k = 0; k < n; k++) {
            if (k == j0 || k == (j0 + n - 1) % n || k == (j0 + 1) % n) continue;
            if (seg_meet(a, b, P[k], P[(k + 1) % n])) return false;
        }
    }
    int js[2] = {im, ip}, jns[2] = {(im + n - 1) % n, (ip + 1) % n};
    for (int e = 0; e < 2; e++) {
        int j = js[e], jn = jns[e];
        if (on_segment(P[jn], P[j], v) || on_segment(v, P[jn], P[j])) return false;
    }
    return true;
}

static inline C reflect(C p, C u, C w) {
    C d = w - u;
    return u + d * std::conj((p - u) / d);
}

static inline uint64_t mix(uint64_t h, uint64_t x) {
    x *= 0x9E3779B97F4A7C15ULL; x ^= x >> 29; h ^= x; h *= 0xBF58476D1CE4E5B9ULL; h ^= h >> 31;
    return h;
}

// canonical pair of hashes. Write each vertex in its own frame, d_k = P_k * w^-k
// (w = exp(2 pi i / n)); then the symmetries of the n-gon act as cyclic shifts of
// (d_k) and as k -> -k with complex conjugation. Polynomial hashes over a doubled
// array give every shift in O(1); keep the shift with the smallest h1.
static std::vector<C> home;   // home[k] = w^-k
static void key(const C* P, uint64_t& out1, uint64_t& out2) {
    static uint64_t e1[128], e2[128], f1[128], f2[128];
    static uint64_t pw1[128], pw2[128], ipw1[128], ipw2[128];
    static bool init = false;
    const uint64_t B1 = 0x100000001B3ULL, B2 = 0x9E3779B97F4A7C15ULL | 1;
    if (!init) {
        init = true;
        // inverses of odd numbers mod 2^64 by Newton iteration
        auto inv = [](uint64_t b) { uint64_t x = b; for (int i = 0; i < 6; i++) x *= 2 - b * x; return x; };
        uint64_t i1 = inv(B1), i2 = inv(B2);
        pw1[0] = pw2[0] = ipw1[0] = ipw2[0] = 1;
        for (int k = 1; k < 128; k++) { pw1[k] = pw1[k-1]*B1; pw2[k] = pw2[k-1]*B2; ipw1[k] = ipw1[k-1]*i1; ipw2[k] = ipw2[k-1]*i2; }
    }
    int64_t qx[64], qy[64];
    for (int k = 0; k < n; k++) {
        C z = P[k] * home[k];
        qx[k] = llround(z.real() * Q);
        qy[k] = llround(z.imag() * Q);
    }
    for (int m = 0; m < 2 * n; m++) {
        int k = m % n, r = (n - k) % n;
        e1[m] = mix(mix(1, (uint64_t)qx[k]), (uint64_t)qy[k]);
        e2[m] = mix(mix(2, (uint64_t)qy[k] + 77), (uint64_t)qx[k] * 3 + 1);
        f1[m] = mix(mix(1, (uint64_t)qx[r]), (uint64_t)(-qy[r]));
        f2[m] = mix(mix(2, (uint64_t)(-qy[r]) + 77), (uint64_t)qx[r] * 3 + 1);
    }
    uint64_t best1 = ~0ULL, best2 = 0;
    for (int which = 0; which < 2; which++) {
        uint64_t* a1 = which ? f1 : e1; uint64_t* a2 = which ? f2 : e2;
        uint64_t s1 = 0, s2 = 0;
        for (int m = 0; m < n; m++) { s1 += a1[m] * pw1[m]; s2 += a2[m] * pw2[m]; }
        for (int j = 0; j < n; j++) {
            uint64_t h1 = s1 * ipw1[j], h2 = s2 * ipw2[j];
            h1 ^= h1 >> 33; h1 *= 0xFF51AFD7ED558CCDULL; h1 ^= h1 >> 33;
            if (h1 < best1) { best1 = h1; best2 = h2; }
            s1 += a1[j + n] * pw1[j + n] - a1[j] * pw1[j];
            s2 += a2[j + n] * pw2[j + n] - a2[j] * pw2[j];
        }
    }
    out1 = best1; out2 = best2;
}

// open-addressing table: key1 (0 = empty), key2, value
struct Entry { uint64_t k1; uint32_t k2; int8_t v; };
static Entry* table;
static uint64_t cap, used, collisions;

static Entry* lookup(uint64_t k1, uint64_t k2, bool& found) {
    if (k1 == 0) k1 = 1;
    uint64_t i = k1 & (cap - 1);
    while (true) {
        Entry& e = table[i];
        if (e.k1 == 0) { found = false; e.k1 = k1; e.k2 = (uint32_t)k2; e.v = -1; used++; return &e; }
        if (e.k1 == k1) {
            if (e.k2 != (uint32_t)k2) collisions++;
            found = true; return &e;
        }
        i = (i + 1) & (cap - 1);
    }
}

static int best(const C* P) {
    uint64_t k1, k2; key(P, k1, k2);
    bool found; Entry* e = lookup(k1, k2, found);
    if (found) return e->v;
    if (used * 10 > cap * 7) { fprintf(stderr, "table full\n"); exit(1); }
    R A = std::fabs(area2(P));
    int r = 0;
    C Qp[64];
    for (int i = 0; i < n; i++) {
        memcpy(Qp, P, sizeof(C) * n);
        Qp[i] = reflect(P[i], P[(i + n - 1) % n], P[(i + 1) % n]);
        NOTE(A - std::fabs(area2(Qp)));
        if (std::fabs(area2(Qp)) < A - EPS && simple_after(Qp, i)) {
            int b = 1 + best(Qp);
            if (b > r) r = b;
        }
    }
    // re-lookup: table may not move (no resize), pointer stays valid
    e->v = (int8_t)r;
    return r;
}

// Optional analysis (5th argument "count"): over all optimal sequences, count
// them (as labelled sequences from the regular n-gon) and list how many distinct
// states, up to symmetry, occur at each depth.
static std::unordered_map<uint64_t, long double> cnt;
static std::vector<std::set<uint64_t>> layer;
static long double count_opt(const C* P, int left, int depth) {
    uint64_t k1, k2; key(P, k1, k2);
    layer[depth].insert(k1);
    if (left == 0) return 1;
    auto it = cnt.find(k1);
    if (it != cnt.end()) return it->second;
    R A = std::fabs(area2(P));
    long double total = 0;
    C Qp[64];
    for (int i = 0; i < n; i++) {
        memcpy(Qp, P, sizeof(C) * n);
        Qp[i] = reflect(P[i], P[(i + n - 1) % n], P[(i + 1) % n]);
        if (std::fabs(area2(Qp)) < A - EPS && simple_after(Qp, i)) {
            uint64_t c1, c2; key(Qp, c1, c2);
            bool f; Entry* e = lookup(c1, c2, f);
            if (f && e->v == left - 1) total += count_opt(Qp, left - 1, depth + 1);
        }
    }
    cnt[k1] = total;
    return total;
}

int main(int argc, char** argv) {
    n = atoi(argv[1]);
    if (argc > 2) EPS = strtod(argv[2], 0);
    if (argc > 3) Q = strtod(argv[3], 0);
    int logcap = argc > 4 ? atoi(argv[4]) : 26;
    cap = 1ULL << logcap;
    table = (Entry*)calloc(cap, sizeof(Entry));
    rot.resize(n); home.resize(n);
    const R PI = acos(-1.0);
    for (int j = 0; j < n; j++) { rot[j] = std::polar((R)1, -2 * PI * j / n); home[j] = rot[j]; }
    std::vector<C> P(n);
    for (int k = 0; k < n; k++) P[k] = std::polar((R)1, 2 * PI * k / n);
    int a = best(P.data());
    printf("n=%d a=%d states=%llu collisions=%llu\n", n, a, (unsigned long long)used, (unsigned long long)collisions);
    if (argc > 5 && !strcmp(argv[5], "count")) {
        layer.resize(a + 1);
        long double c = count_opt(P.data(), a, 0);
        printf("optimal sequences: %.0Lf\ndistinct states (up to symmetry) by depth:", c);
        for (int d = 0; d <= a; d++) printf(" %zu", layer[d].size());
        printf("\n");
    }
    // one optimal sequence
    printf("seq:");
    int left = a;
    while (left > 0) {
        R A = std::fabs(area2(P.data()));
        std::vector<C> Qp(n);
        bool moved = false;
        for (int i = 0; i < n && !moved; i++) {
            Qp = P;
            Qp[i] = reflect(P[i], P[(i + n - 1) % n], P[(i + 1) % n]);
            if (std::fabs(area2(Qp.data())) < A - EPS && simple_after(Qp.data(), i)) {
                uint64_t k1, k2; key(Qp.data(), k1, k2);
                bool f; Entry* e = lookup(k1, k2, f);
                if (f && e->v == left - 1) { printf(" %d", i); P = Qp; left--; moved = true; }
            }
        }
        if (!moved) { printf(" ?"); break; }
    }
#ifdef GAP
    printf("\ngap histogram (|v| in [2^(e-1), 2^e)), exact zeros: %llu\n", gzero);
    for (int e = 0; e < 100; e++) if (ghist[e]) printf("  2^%d: %llu\n", e - 80, ghist[e]);
#endif
    printf("\nfinal:");
    for (int k = 0; k < n; k++) printf(" (%.6f,%.6f)", P[k].real(), P[k].imag());
    printf("\n");
}
