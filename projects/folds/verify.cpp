// Folding polygons (OEIS A401327): the search of fold.cpp, run with a modular
// "shadow" that checks every decision the floating-point search makes.
//
// Every vertex of every polygon reached lies in Q(zeta_n). Pick a random prime
// p = 1 (mod n) and a random primitive n-th root of unity w mod p. Reducing
// modulo the prime ideal (p, zeta - w) is a ring map from the zeta-integral part
// of Q(zeta_n) to F_p, so a true zero always maps to 0, and a nonzero value maps
// to 0 only if that prime ideal divides it (for a random 62-bit prime, a chance
// of very roughly (bits in the value's norm) / 2^56). Complex conjugation is
// zeta -> zeta^-1, which this one reduction can't see, so each point z is
// carried as the pair (z mod (p, zeta - w), conj(z) mod (p, zeta - w)), i.e. z at
// w and at w^-1; conjugation swaps the pair.
//
// The float search is unchanged (same decisions, same states as fold.cpp). The
// shadow checks:
//  1. every value the search compares with EPS (four cross products of the
//     segment test, the three on-segment values, the area decrease) that the
//     float calls zero (|v| <= EPS) is zero in the shadow. A float "zero" whose
//     shadow is nonzero would be a value that is really nonzero: an error.
//     (Values above EPS have |v| >= 2^-10 by the gap histograms, far beyond
//     rounding error, so their float signs are trusted.)
//  2. every memo hit joins two polygons that are the same up to the 2n
//     symmetries in the shadow too (a 56-bit canonical fingerprint is stored
//     in the table entry next to the value).
// With "full" as 6th argument, it also checks the converse for every value
// (float nonzero => shadow nonzero), which tests the shadow arithmetic itself;
// otherwise a sample of 1 in 1024 is checked that way.
//
// usage: verify n eps q log2table [seed] [full]
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include <complex>
#include <vector>
#include <cstring>

typedef double R;
typedef std::complex<R> C;
typedef unsigned __int128 u128;

static int n;
static R EPS = 1e-9, Q = 1e8;
static const R GRAY = 1e-6;
static bool full = false;

// ---------- arithmetic mod p (Montgomery form) ----------
static uint64_t P_, PINV, R2;  // PINV = -p^-1 mod 2^64, R2 = 2^128 mod p
static inline uint64_t mmul(uint64_t a, uint64_t b) {
    u128 t = (u128)a * b;
    uint64_t m = (uint64_t)t * PINV;
    uint64_t u = (uint64_t)((t + (u128)m * P_) >> 64);
    return u >= P_ ? u - P_ : u;
}
static inline uint64_t madd(uint64_t a, uint64_t b) { uint64_t s = a + b; return s >= P_ ? s - P_ : s; }
static inline uint64_t msub(uint64_t a, uint64_t b) { return a >= b ? a - b : a + P_ - b; }
static inline uint64_t tomont(uint64_t a) { return mmul(a % P_, R2); }
static uint64_t mpow(uint64_t a, uint64_t e) {  // a in Montgomery form
    uint64_t r = tomont(1);
    while (e) { if (e & 1) r = mmul(r, a); a = mmul(a, a); e >>= 1; }
    return r;
}
static inline uint64_t minv(uint64_t a) { return mpow(a, P_ - 2); }

static uint64_t plain_powmod(uint64_t a, uint64_t e, uint64_t m) {
    uint64_t r = 1; a %= m;
    while (e) { if (e & 1) r = (u128)r * a % m; a = (u128)a * a % m; e >>= 1; }
    return r;
}
static bool is_prime(uint64_t x) {
    if (x < 2) return false;
    for (uint64_t q : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) if (x % q == 0) return x == q;
    uint64_t d = x - 1; int s = 0;
    while (!(d & 1)) { d >>= 1; s++; }
    for (uint64_t a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
        uint64_t y = plain_powmod(a, d, x);
        if (y == 0 || y == 1 || y == x - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) { y = (u128)y * y % x; if (y == x - 1) { comp = false; break; } }
        if (comp) return false;
    }
    return true;
}
static uint64_t rng_state;
static uint64_t rnd() {  // splitmix64
    uint64_t z = (rng_state += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL; z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}

// a shadow point: z at w and at w^-1 (so conj swaps)
struct S { uint64_t a, b; };
static inline S ssub(S x, S y) { return {msub(x.a, y.a), msub(x.b, y.b)}; }
// 2i * cross(x, y) = conj(x) y - x conj(y), first component
static inline uint64_t scross(S x, S y) { return msub(mmul(x.b, y.a), mmul(x.a, y.b)); }
// 2 * dot(x, y) = conj(x) y + x conj(y), first component
static inline uint64_t sdot(S x, S y) { return madd(mmul(x.b, y.a), mmul(x.a, y.b)); }

// ---------- checks ----------
static unsigned long long zchecked, zerr, gray, nzchecked, nzbad, sample_ctr;
static unsigned long long merges, mergebad, badprime;
static int printed;
// v: the float value; f: computes its shadow (only when needed)
template <class F> static inline void chk(R v, F f) {
    R a = std::fabs(v);
    if (a <= EPS) {
        zchecked++;
        if (f() != 0) { zerr++; if (printed++ < 10) fprintf(stderr, "ERROR: float zero %.3g has nonzero shadow\n", v); }
    } else {
        if (a < GRAY) gray++;
        if (full || (++sample_ctr & 1023) == 0) {
            nzchecked++;
            if (f() == 0) nzbad++;
        }
    }
}

// ---------- geometry (float decisions identical to fold.cpp) ----------
static inline R cross(C a, C b) { return a.real() * b.imag() - a.imag() * b.real(); }
static R area2(const C* P) {
    R s = 0;
    for (int k = 0; k < n; k++) s += cross(P[k], P[(k + 1) % n]);
    return s;
}

static bool on_segment(C p, C a, C b, S ps, S as, S bs) {
    C d = b - a;
    R L = std::abs(d);
    R t = ((p - a) * std::conj(d)).real() / (L * L);
    S ds = ssub(bs, as), pa = ssub(ps, as);
    chk(t * L, [&] { return sdot(pa, ds); });
    chk((t - 1) * L, [&] { return sdot(ssub(ps, bs), ds); });
    chk(cross(d, p - a) / L, [&] { return scross(ds, pa); });
    if (t < -EPS / L || t > 1 + EPS / L) return false;
    return std::fabs(cross(d, p - a)) / L <= EPS;
}

static bool seg_meet(C a, C b, C c, C d, S as, S bs, S cs, S ds) {
    if (std::fmax(a.real(), b.real()) < std::fmin(c.real(), d.real()) - EPS ||
        std::fmax(c.real(), d.real()) < std::fmin(a.real(), b.real()) - EPS ||
        std::fmax(a.imag(), b.imag()) < std::fmin(c.imag(), d.imag()) - EPS ||
        std::fmax(c.imag(), d.imag()) < std::fmin(a.imag(), b.imag()) - EPS)
        return false;
    R d1 = cross(b - a, c - a), d2 = cross(b - a, d - a);
    R d3 = cross(d - c, a - c), d4 = cross(d - c, b - c);
    chk(d1, [&] { return scross(ssub(bs, as), ssub(cs, as)); });
    chk(d2, [&] { return scross(ssub(bs, as), ssub(ds, as)); });
    chk(d3, [&] { return scross(ssub(ds, cs), ssub(as, cs)); });
    chk(d4, [&] { return scross(ssub(ds, cs), ssub(bs, cs)); });
    if (((d1 > EPS && d2 < -EPS) || (d1 < -EPS && d2 > EPS)) &&
        ((d3 > EPS && d4 < -EPS) || (d3 < -EPS && d4 > EPS)))
        return true;
    return on_segment(c, a, b, cs, as, bs) || on_segment(d, a, b, ds, as, bs) ||
           on_segment(a, c, d, as, cs, ds) || on_segment(b, c, d, bs, cs, ds);
}

static bool simple_after(const C* P, const S* Ss, int i) {
    int im = (i + n - 1) % n, ip = (i + 1) % n;
    C v = P[i]; S vs = Ss[i];
    for (int e = 0; e < 2; e++) {
        C a = e == 0 ? P[im] : v, b = e == 0 ? v : P[ip];
        S as = e == 0 ? Ss[im] : vs, bs = e == 0 ? vs : Ss[ip];
        int j0 = e == 0 ? im : i;
        for (int k = 0; k < n; k++) {
            if (k == j0 || k == (j0 + n - 1) % n || k == (j0 + 1) % n) continue;
            if (seg_meet(a, b, P[k], P[(k + 1) % n], as, bs, Ss[k], Ss[(k + 1) % n])) return false;
        }
    }
    int js[2] = {im, ip}, jns[2] = {(im + n - 1) % n, (ip + 1) % n};
    for (int e = 0; e < 2; e++) {
        int j = js[e], jn = jns[e];
        if (on_segment(P[jn], P[j], v, Ss[jn], Ss[j], vs) || on_segment(v, P[jn], P[j], vs, Ss[jn], Ss[j])) return false;
    }
    return true;
}

static inline C reflect(C p, C u, C w) {
    C d = w - u;
    return u + d * std::conj((p - u) / d);
}
// shadow reflection, given the inverses of the two components of d = w - u:
// q = (p - u) / d, result = u + d * conj(q)
static inline S sreflect(S p, S u, S w, S dinv) {
    S d = ssub(w, u), pu = ssub(p, u);
    uint64_t q1 = mmul(pu.a, dinv.a), q2 = mmul(pu.b, dinv.b);
    return {madd(u.a, mmul(d.a, q2)), madd(u.b, mmul(d.b, q1))};
}

// ---------- float key (as fold.cpp) ----------
static inline uint64_t mix(uint64_t h, uint64_t x) {
    x *= 0x9E3779B97F4A7C15ULL; x ^= x >> 29; h ^= x; h *= 0xBF58476D1CE4E5B9ULL; h ^= h >> 31;
    return h;
}
static std::vector<C> home;
static uint64_t key(const C* P) {
    static uint64_t e1[128], f1[128], pw1[128], ipw1[128];
    static bool init = false;
    const uint64_t B1 = 0x100000001B3ULL;
    if (!init) {
        init = true;
        auto inv = [](uint64_t b) { uint64_t x = b; for (int i = 0; i < 6; i++) x *= 2 - b * x; return x; };
        uint64_t i1 = inv(B1);
        pw1[0] = ipw1[0] = 1;
        for (int k = 1; k < 128; k++) { pw1[k] = pw1[k-1]*B1; ipw1[k] = ipw1[k-1]*i1; }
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
        f1[m] = mix(mix(1, (uint64_t)qx[r]), (uint64_t)(-qy[r]));
    }
    uint64_t best1 = ~0ULL;
    for (int which = 0; which < 2; which++) {
        uint64_t* a1 = which ? f1 : e1;
        uint64_t s1 = 0;
        for (int m = 0; m < n; m++) s1 += a1[m] * pw1[m];
        for (int j = 0; j < n; j++) {
            uint64_t h1 = s1 * ipw1[j];
            h1 ^= h1 >> 33; h1 *= 0xFF51AFD7ED558CCDULL; h1 ^= h1 >> 33;
            if (h1 < best1) best1 = h1;
            s1 += a1[j + n] * pw1[j + n] - a1[j] * pw1[j];
        }
    }
    return best1;
}

// ---------- shadow fingerprint, invariant under the 2n symmetries ----------
// d_k = z_k * zeta^-k; symmetries: cyclic shifts of (d_k), and k -> -k with conj.
// c_k = d_k(w) + LAMBDA * d_k(w^-1); G(s) = sum_m c_{m-s} r^m, all shifts by
// G(s+1) = r G(s) + c_{n-1-s} (1 - r^n). Minimum over all 2n, top 56 bits kept.
static std::vector<S> shome;  // zeta^-k at (w, w^-1)
static uint64_t LAMBDA, RB, RB_N1;  // RB_N1 = 1 - r^n
static uint64_t fingerprint(const S* Ss) {
    uint64_t c[64], cr[64];
    for (int k = 0; k < n; k++) {
        uint64_t x = mmul(Ss[k].a, shome[k].a), y = mmul(Ss[k].b, shome[k].b);
        c[k] = madd(x, mmul(LAMBDA, y));
    }
    for (int k = 0; k < n; k++) {  // reflected: d'_k = conj(d_{-k})
        int r = (n - k) % n;
        uint64_t x = mmul(Ss[r].a, shome[r].a), y = mmul(Ss[r].b, shome[r].b);
        cr[k] = madd(y, mmul(LAMBDA, x));
    }
    uint64_t best = ~0ULL;
    for (int which = 0; which < 2; which++) {
        uint64_t* cc = which ? cr : c;
        uint64_t G = 0, rp = tomont(1);
        for (int m = 0; m < n; m++) { G = madd(G, mmul(cc[m], rp)); rp = mmul(rp, RB); }
        for (int s = 0; s < n; s++) {
            if (G < best) best = G;
            G = madd(mmul(RB, G), mmul(cc[n - 1 - s], RB_N1));
        }
    }
    return best >> 6;  // p < 2^62
}

// ---------- table: float key, then fingerprint (56 bits) and value (8 bits) ----------
struct Entry { uint64_t k1; uint64_t fv; };
static Entry* table;
static uint64_t cap, used;

static Entry* lookup(uint64_t k1, uint64_t fp, bool& found) {
    if (k1 == 0) k1 = 1;
    uint64_t i = k1 & (cap - 1);
    while (true) {
        Entry& e = table[i];
        if (e.k1 == 0) { found = false; e.k1 = k1; e.fv = (fp << 8) | 0xFF; used++; return &e; }
        if (e.k1 == k1) {
            merges++;
            if ((e.fv >> 8) != fp) { mergebad++; if (printed++ < 10) fprintf(stderr, "ERROR: memo joins polygons that differ in the shadow\n"); }
            found = true; return &e;
        }
        i = (i + 1) & (cap - 1);
    }
}

static int best(const C* P, const S* Ss) {
    uint64_t k1 = key(P), fp = fingerprint(Ss);
    bool found; Entry* e = lookup(k1, fp, found);
    if (found) return (int)(e->fv & 0xFF);
    if (used * 10 > cap * 7) { fprintf(stderr, "table full\n"); exit(1); }
    // inverses of both components of d_i = P[i+1] - P[i-1] for all i, batched
    uint64_t dv[128], pre[129], inv[128];
    for (int i = 0; i < n; i++) {
        S d = ssub(Ss[(i + 1) % n], Ss[(i + n - 1) % n]);
        dv[2 * i] = d.a; dv[2 * i + 1] = d.b;
    }
    pre[0] = tomont(1);
    for (int j = 0; j < 2 * n; j++) {
        if (dv[j] == 0) { badprime++; fprintf(stderr, "bad prime: neighbour difference is 0 mod p\n"); exit(2); }
        pre[j + 1] = mmul(pre[j], dv[j]);
    }
    uint64_t t = minv(pre[2 * n]);
    for (int j = 2 * n - 1; j >= 0; j--) { inv[j] = mmul(t, pre[j]); t = mmul(t, dv[j]); }
    // shadow of 2i * area2
    uint64_t X = 0;
    for (int k = 0; k < n; k++) X = madd(X, scross(Ss[k], Ss[(k + 1) % n]));
    R A2 = area2(P), A = std::fabs(A2);
    int r = 0;
    C Qp[64]; S Qs[64];
    for (int i = 0; i < n; i++) {
        int im = (i + n - 1) % n, ip = (i + 1) % n;
        memcpy(Qp, P, sizeof(C) * n); memcpy(Qs, Ss, sizeof(S) * n);
        Qp[i] = reflect(P[i], P[im], P[ip]);
        Qs[i] = sreflect(Ss[i], Ss[im], Ss[ip], S{inv[2 * i], inv[2 * i + 1]});
        R B2 = area2(Qp), B = std::fabs(B2);
        chk(A - B, [&] {  // A - B = sgn(A2) A2 - sgn(B2) B2, times 2i in the shadow
            uint64_t Y = X;
            Y = msub(Y, scross(Ss[im], Ss[i])); Y = msub(Y, scross(Ss[i], Ss[ip]));
            Y = madd(Y, scross(Qs[im], Qs[i])); Y = madd(Y, scross(Qs[i], Qs[ip]));
            uint64_t a = A2 > 0 ? X : msub(0, X), b = B2 > 0 ? Y : msub(0, Y);
            return msub(a, b);
        });
        if (B < A - EPS && simple_after(Qp, Qs, i)) {
            int b = 1 + best(Qp, Qs);
            if (b > r) r = b;
        }
    }
    e->fv = (e->fv & ~0xFFULL) | (uint64_t)r;
    return r;
}

int main(int argc, char** argv) {
    if (argc < 5) { fprintf(stderr, "usage: verify n eps q log2table [seed] [full]\n"); return 1; }
    n = atoi(argv[1]); EPS = strtod(argv[2], 0); Q = strtod(argv[3], 0);
    cap = 1ULL << atoi(argv[4]);
    uint64_t seed = 0;
    if (argc > 5) seed = strtoull(argv[5], 0, 0);
    if (seed == 0) { FILE* f = fopen("/dev/urandom", "rb"); if (!f || fread(&seed, 8, 1, f) != 1) return 1; fclose(f); }
    full = argc > 6 && !strcmp(argv[6], "full");
    rng_state = seed;
    // random prime p = 1 mod n in [2^60, 2^61]
    do { uint64_t m = (rnd() >> 3) | (1ULL << 60); P_ = m - m % n + 1; if (P_ < m) P_ += n; } while (P_ >= (1ULL << 62) || !is_prime(P_));
    uint64_t inv = P_; for (int i = 0; i < 6; i++) inv *= 2 - P_ * inv;
    PINV = 0 - inv;
    R2 = (uint64_t)(((u128)1 << 64) % P_); R2 = (u128)R2 * R2 % P_;
    // random primitive n-th root of unity
    uint64_t wplain;
    while (true) {
        uint64_t g = rnd() % (P_ - 2) + 2;
        wplain = plain_powmod(g, (P_ - 1) / n, P_);
        bool prim = wplain != 1;
        for (int q = 2; q <= n && prim; q++) {
            bool qp = n % q == 0; for (int d = 2; d * d <= q; d++) if (q % d == 0) qp = false;
            if (qp && plain_powmod(wplain, n / q, P_) == 1) prim = false;
        }
        if (prim) break;
    }
    uint64_t w = tomont(wplain), wi = minv(w);
    LAMBDA = tomont(rnd() % P_); RB = tomont(rnd() % P_);
    RB_N1 = msub(tomont(1), mpow(RB, n));
    printf("seed=%llu p=%llu w=%llu\n", (unsigned long long)seed, (unsigned long long)P_, (unsigned long long)wplain);

    table = (Entry*)calloc(cap, sizeof(Entry));
    home.resize(n); shome.resize(n);
    const R PI = acos(-1.0);
    for (int j = 0; j < n; j++) home[j] = std::polar((R)1, -2 * PI * j / n);
    std::vector<C> P(n); std::vector<S> Ss(n);
    for (int k = 0; k < n; k++) {
        P[k] = std::polar((R)1, 2 * PI * k / n);
        Ss[k] = {mpow(w, k), mpow(wi, k)};      // zeta^k at w and at w^-1
        shome[k] = {mpow(wi, k), mpow(w, k)};   // zeta^-k
    }
    int a = best(P.data(), Ss.data());
    printf("n=%d a=%d states=%llu\n", n, a, (unsigned long long)used);
    printf("zero checks: %llu, float zero but shadow nonzero: %llu\n", zchecked, zerr);
    printf("values in (EPS, %g): %llu\n", GRAY, gray);
    printf("nonzero checks%s: %llu, float nonzero but shadow zero: %llu\n", full ? " (all)" : " (sample)", nzchecked, nzbad);
    printf("memo hits checked: %llu, joined polygons that differ: %llu\n", merges, mergebad);
    printf("%s\n", (zerr || mergebad || gray) ? "FAILED" : "ok");
}
