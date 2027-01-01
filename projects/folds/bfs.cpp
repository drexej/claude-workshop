// Folding polygons (OEIS A401327): level-by-level search (session 23).
//
// Session 22 found that F (left-turning pairs of directions minus right-turning
// pairs) drops by exactly 2 at every fold, so the fold graph is graded: every
// path from the regular n-gon to a state has the same length. A breadth-first
// search therefore needs no stored values and only two levels at a time: level
// d+1 is the set of legal successors of level d, deduplicated. a(n) is the last
// nonempty level.
//
// This file reuses perm.cpp's exact machinery unchanged (sign tables, exact
// area test, simplicity test, canonical rank) by including it, so the two
// programs make exactly the same decisions. What it adds:
// * decode(rank) -> canonical permutation, and the area coefficients a_d and
//   orientation recomputed from the permutation (a canonical form may be the
//   mirror image, i.e. clockwise; the fold rule is written for either sign);
// * a check, at every state, that |F| = F(regular) - 2 * depth (F changes sign
//   under mirror and under reversal, so only |F| is a function of the class);
// * levels as sorted arrays of 8-byte keys; successors are collected per thread
//   and merged by sort + unique, with periodic compaction to bound memory.
//
// usage: bfs n [threads] [compact]   (compact = max buffered successors before a
//        sort+unique pass, in millions; default 200)
#define main perm_main_unused
#include "perm.cpp"
#undef main
#include <omp.h>
#include <chrono>

static ull fact[20];

static void decode(ull r, int* p) {
    int c[64];
    for (int k = n - 1; k >= 1; --k) { c[k] = r % (n - k); r /= (n - k); }
    unsigned avail = FULL & ~1u;
    p[0] = 0;
    for (int k = 1; k < n; k++) {
        // c[k]-th set bit of avail
        unsigned m = avail;
        for (int t = 0; t < c[k]; t++) m &= m - 1;
        int b = __builtin_ctz(m);
        p[k] = b;
        avail &= ~(1u << b);
    }
}

static inline int sgd(int d) {
    d %= n; if (d < 0) d += n;
    if (d == 0 || 2 * d == n) return 0;
    return 2 * d < n ? 1 : -1;
}
static int Fof(const int* p) {
    int f = 0;
    for (int j = 0; j < n; j++) for (int k = j + 1; k < n; k++) f += sgd(p[k] - p[j]);
    return f;
}

struct Stats { ull rej_turn = 0, rej_area = 0, rej_back = 0, rej_meet = 0, legal = 0, flips = 0; };

// append canonical ranks of all legal successors of p
static void successors(int* p, std::vector<ull>& out, Stats& st) {
    int a[64];
    for (int d = 0; d < n; d++) a[d] = 0;
    for (int j = 0; j < n; j++) for (int k = j + 1; k < n; k++) a[((p[k] - p[j]) % n + n) % n]++;
    int sA = sign_sin_comb(a);
    if (sA == 0) { fprintf(stderr, "zero area state\n"); exit(4); }
    Geo g; g.p = p;
    for (int i = 0; i < n; i++) {
        int im = (i + n - 1) % n;
        int del = (p[i] - p[im] + n) % n;
        int sc = sgd(del);
        if (sc != sA) { st.rej_turn++; continue; }
        a[del] -= 1;
        int s1 = sign_sin_comb(a);
        a[del] -= 1;
        if (s1 != sA) { a[del] += 2; st.rej_area++; continue; }
        std::swap(p[im], p[i]);
        int ip = (i + 1) % n, imm = (im + n - 1) % n;
        bool ok = true;
        if (n % 2 == 0) {
            if ((p[imm] - p[im] + n) % n == n / 2) ok = false;
            if ((p[ip] - p[i] + n) % n == n / 2) ok = false;
            if (!ok) st.rej_back++;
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
            if (!ok) st.rej_meet++;
        }
        if (ok) {
            st.legal++;
            int s2 = sign_sin_comb(a);
            if (s2 == 0) { fprintf(stderr, "zero-area polygon passed the simplicity test\n"); exit(4); }
            if (s2 != sA) st.flips++;
            out.push_back(canon_rank(p));
        }
        std::swap(p[im], p[i]);
        a[del] += 2;
    }
}

static void compact(std::vector<ull>& v) {
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
}

// merge k sorted unique vectors into one sorted unique vector
static std::vector<ull> merge_all(std::vector<std::vector<ull>>& parts) {
    while (parts.size() > 1) {
        std::vector<std::vector<ull>> nxt;
        for (size_t i = 0; i + 1 < parts.size(); i += 2) {
            std::vector<ull> m;
            m.reserve(parts[i].size() + parts[i + 1].size());
            std::set_union(parts[i].begin(), parts[i].end(), parts[i + 1].begin(), parts[i + 1].end(),
                           std::back_inserter(m));
            std::vector<ull>().swap(parts[i]);
            std::vector<ull>().swap(parts[i + 1]);
            nxt.push_back(std::move(m));
        }
        if (parts.size() % 2) nxt.push_back(std::move(parts.back()));
        parts.swap(nxt);
    }
    return std::move(parts[0]);
}

int main(int argc, char** argv) {
    n = argc > 1 ? atoi(argv[1]) : 12;
    int threads = argc > 2 ? atoi(argv[2]) : 1;
    ull compact_at = (argc > 3 ? atoll(argv[3]) : 200) * 1000000ULL;
    if (n < 3 || n > 17) { fprintf(stderr, "3 <= n <= 17\n"); return 1; }
    omp_set_num_threads(threads);
    FULL = (1u << n) - 1;
    phi = cyclo(n);
    build_tables();
    int m = n / 2, F0 = n % 2 ? m * m : m * (m - 1);
    auto t0 = std::chrono::steady_clock::now();

    int p[64];
    for (int k = 0; k < n; k++) p[k] = k;
    std::vector<ull> level{canon_rank(p)};
    ull total = 0, maxw = 0;
    int depth = 0;
    Stats tot;
    printf("n=%d F(regular)=%d threads=%d\n", n, F0, threads);
    while (!level.empty()) {
        total += level.size();
        if (level.size() > maxw) maxw = level.size();
        double secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        printf("  depth %2d  |F| %4d  states %12zu   (%.0f s)\n", depth, std::abs(F0 - 2 * depth), level.size(), secs);
        fflush(stdout);
        std::vector<std::vector<ull>> parts(threads);
        std::vector<Stats> st(threads);
        bool bad = false;
        #pragma omp parallel
        {
            int t = omp_get_thread_num();
            std::vector<ull>& out = parts[t];
            ull lim = compact_at / threads;
            int q[64];
            #pragma omp for schedule(dynamic, 4096)
            for (size_t s = 0; s < level.size(); s++) {
                decode(level[s], q);
                if (std::abs(Fof(q)) != std::abs(F0 - 2 * depth)) bad = true;
                successors(q, out, st[t]);
                if (out.size() > lim) { compact(out); if (out.size() > lim / 2) lim = out.size() * 2; }
            }
            compact(out);
        }
        if (bad) { fprintf(stderr, "|F| does not match depth at depth %d\n", depth); return 5; }
        for (auto& s : st) {
            tot.rej_turn += s.rej_turn; tot.rej_area += s.rej_area; tot.rej_back += s.rej_back;
            tot.rej_meet += s.rej_meet; tot.legal += s.legal; tot.flips += s.flips;
        }
        std::vector<ull>().swap(level);
        std::vector<ull> next = merge_all(parts);
        level.swap(next);
        depth++;
    }
    double secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    printf("n=%d a=%d states=%llu widest=%llu time=%.1f s\n", n, depth - 1, total, maxw, secs);
    printf("  candidates: wrong turn %llu, area %llu, fold back %llu, edges meet %llu, legal %llu; orientation flips %llu; exact area tests %llu\n",
           tot.rej_turn, tot.rej_area, tot.rej_back, tot.rej_meet, tot.legal, tot.flips, near_zero_area);
    return 0;
}
