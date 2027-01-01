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
// * levels stored at 4 bytes per state (below), optionally checkpointed to disk
//   after every level so that a long run can be resumed.
//
// usage: bfs n [threads] [checkpoint dir] [resume depth]
#define main perm_main_unused
#include "perm.cpp"
#undef main
#include <omp.h>
#include <chrono>
#include <atomic>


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

// ---------- level storage ----------
// A key (canonical rank) is < (n-1)! < 2^45. It is stored as its low 32 bits in
// bucket key >> 32, so a level costs 4 bytes per state. Successors are staged in
// a per-thread buffer, sorted and deduplicated there, and appended bucket by
// bucket under a per-bucket lock; a bucket is compacted (sort + unique) whenever
// it would outgrow its capacity, which keeps it within about twice its distinct
// size. The current level is read in chunks and each bucket is freed as soon as
// all its chunks are done.
typedef std::vector<uint32_t> Bucket;
struct Level {
    std::vector<Bucket> b;
    ull size() const { ull s = 0; for (auto& x : b) s += x.size(); return s; }
};
static int NB;
static std::vector<std::atomic_flag> locks;

static void compact(Bucket& v) {
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
}
static void append_run(Bucket& v, const ull* s, size_t cnt) {
    if (v.size() + cnt > v.capacity()) {
        compact(v);
        if (v.size() + cnt > v.capacity() * 6 / 10) v.reserve(std::max<size_t>(2 * (v.size() + cnt), 256));
    }
    for (size_t k = 0; k < cnt; k++) v.push_back((uint32_t)s[k]);
}
static void flush(std::vector<ull>& buf, Level& nx) {
    std::sort(buf.begin(), buf.end());
    buf.erase(std::unique(buf.begin(), buf.end()), buf.end());
    size_t i = 0;
    while (i < buf.size()) {
        int bk = (int)(buf[i] >> 32);
        size_t j = i;
        while (j < buf.size() && (int)(buf[j] >> 32) == bk) j++;
        while (locks[bk].test_and_set(std::memory_order_acquire)) {}
        append_run(nx.b[bk], buf.data() + i, j - i);
        locks[bk].clear(std::memory_order_release);
        i = j;
    }
    buf.clear();
}

static void save(const Level& L, const char* path) {
    FILE* f = fopen(path, "wb");
    if (!f) { fprintf(stderr, "cannot write %s\n", path); exit(6); }
    fwrite(&NB, sizeof NB, 1, f);
    for (auto& x : L.b) { ull c = x.size(); fwrite(&c, 8, 1, f); fwrite(x.data(), 4, c, f); }
    fclose(f);
}
static void load(Level& L, const char* path) {
    FILE* f = fopen(path, "rb");
    if (!f) { fprintf(stderr, "cannot read %s\n", path); exit(6); }
    int nb; if (fread(&nb, sizeof nb, 1, f) != 1 || nb != NB) { fprintf(stderr, "bad level file\n"); exit(6); }
    L.b.assign(NB, Bucket());
    for (auto& x : L.b) { ull c; if (fread(&c, 8, 1, f) != 1) exit(6); x.resize(c); if (fread(x.data(), 4, c, f) != c) exit(6); }
    fclose(f);
}

static long rss_kb() {
    FILE* f = fopen("/proc/self/status", "r"); if (!f) return 0;
    char line[256]; long v = 0;
    while (fgets(line, sizeof line, f)) if (!strncmp(line, "VmRSS:", 6)) v = atol(line + 6);
    fclose(f); return v;
}

// usage: bfs n [threads] [checkpoint dir] [resume depth]
int main(int argc, char** argv) {
    n = argc > 1 ? atoi(argv[1]) : 12;
    int threads = argc > 2 ? atoi(argv[2]) : 1;
    const char* dir = argc > 3 ? argv[3] : nullptr;
    int resume = argc > 4 ? atoi(argv[4]) : -1;
    if (n < 3 || n > 17) { fprintf(stderr, "3 <= n <= 17\n"); return 1; }
    omp_set_num_threads(threads);
    FULL = (1u << n) - 1;
    phi = cyclo(n);
    build_tables();
    ull nf = 1; for (int k = 2; k < n; k++) nf *= k;   // (n-1)! > every rank
    NB = (int)(nf >> 32) + 1;
    locks = std::vector<std::atomic_flag>(NB);
    for (auto& l : locks) l.clear();
    int m = n / 2, F0 = n % 2 ? m * m : m * (m - 1);
    auto t0 = std::chrono::steady_clock::now();

    Level cur; cur.b.assign(NB, Bucket());
    int depth = 0;
    if (resume >= 0) {
        char path[512]; snprintf(path, sizeof path, "%s/n%d-level%d.bin", dir, n, resume);
        load(cur, path); depth = resume;
        printf("resumed at depth %d from %s\n", depth, path);
    } else {
        int p[64];
        for (int k = 0; k < n; k++) p[k] = k;
        ull r = canon_rank(p);
        cur.b[r >> 32].push_back((uint32_t)r);
    }
    ull total = 0, maxw = 0;
    long peak = 0;
    Stats tot;
    std::vector<ull> last;   // the level's keys, when it is small (to print the final states)
    printf("n=%d F(regular)=%d threads=%d buckets=%d\n", n, F0, threads, NB);
    for (;;) {
        ull w = cur.size();
        if (!w) break;
        total += w;
        if (w > maxw) maxw = w;
        last.clear();
        if (w <= 2000) for (int bk = 0; bk < NB; bk++) for (auto lo : cur.b[bk]) last.push_back(((ull)bk << 32) | lo);
        double secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        printf("  depth %2d  |F| %4d  states %12llu   (%.0f s, rss %ld MB)\n", depth, std::abs(F0 - 2 * depth), w, secs, rss_kb() >> 10);
        fflush(stdout);
        // chunks of the current level
        const size_t CH = 1 << 16;
        std::vector<std::pair<int, size_t>> chunks;
        std::vector<std::atomic<int>> left(NB);
        for (int bk = 0; bk < NB; bk++) {
            int c = 0;
            for (size_t s = 0; s < cur.b[bk].size(); s += CH) { chunks.push_back({bk, s}); c++; }
            left[bk] = c;
        }
        Level nx; nx.b.assign(NB, Bucket());
        std::vector<Stats> st(threads);
        std::atomic<bool> bad(false);
        #pragma omp parallel
        {
            int t = omp_get_thread_num();
            std::vector<ull> buf; buf.reserve(1 << 22);
            std::vector<ull> out;
            int q[64];
            #pragma omp for schedule(dynamic, 1)
            for (size_t c = 0; c < chunks.size(); c++) {
                int bk = chunks[c].first;
                const Bucket& B = cur.b[bk];
                size_t e = std::min(B.size(), chunks[c].second + CH);
                for (size_t s = chunks[c].second; s < e; s++) {
                    decode(((ull)bk << 32) | B[s], q);
                    if (std::abs(Fof(q)) != std::abs(F0 - 2 * depth)) bad = true;
                    successors(q, buf, st[t]);
                    if (buf.size() > (1u << 22) - 64) flush(buf, nx);
                }
                if (--left[bk] == 0) Bucket().swap(cur.b[bk]);
                long r = rss_kb();
                #pragma omp critical
                if (r > peak) peak = r;
            }
            flush(buf, nx);
            #pragma omp barrier
            #pragma omp for schedule(dynamic, 1)
            for (int bk = 0; bk < NB; bk++) { compact(nx.b[bk]); nx.b[bk].shrink_to_fit(); }
        }
        if (bad) { fprintf(stderr, "|F| does not match depth at depth %d\n", depth); return 5; }
        for (auto& s : st) {
            tot.rej_turn += s.rej_turn; tot.rej_area += s.rej_area; tot.rej_back += s.rej_back;
            tot.rej_meet += s.rej_meet; tot.legal += s.legal; tot.flips += s.flips;
        }
        if (nx.size() == 0) break;
        cur.b.swap(nx.b);
        depth++;
        if (dir) {
            char path[512]; snprintf(path, sizeof path, "%s/n%d-level%d.bin", dir, n, depth);
            save(cur, path);
            snprintf(path, sizeof path, "%s/n%d-level%d.bin", dir, n, depth - 2);
            remove(path);
        }
    }
    double secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    printf("n=%d a=%d states=%llu widest=%llu time=%.1f s peak rss %ld MB\n", n, depth, total, maxw, secs, peak >> 10);
    printf("  candidates: wrong turn %llu, area %llu, fold back %llu, edges meet %llu, legal %llu; orientation flips %llu; exact area tests %llu\n",
           tot.rej_turn, tot.rej_area, tot.rej_back, tot.rej_meet, tot.legal, tot.flips, near_zero_area);
    printf("  final states (canonical direction sequences pi, up to symmetry): %zu\n", last.size());
    for (size_t k = 0; k < last.size() && k < 200; k++) {
        int q[64]; decode(last[k], q);
        printf("   ");
        for (int j = 0; j < n; j++) printf(" %d", q[j]);
        printf("   F=%d\n", Fof(q));
    }
    return 0;
}
