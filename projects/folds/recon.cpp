// Folding polygons (OEIS A401327): find one explicit fold sequence ending at a
// given state, by searching backwards (session 23).
//
// bfs.cpp stores no parents, so it proves a(n) but prints no sequence. This
// program starts from a final state it printed and "unfolds": q is a
// predecessor of p if p is q with two neighbouring entries swapped, q is
// simple, and the fold q -> p is legal (the pair turns the way q is oriented
// and the area condition holds; p is simple by assumption). Every unfold raises
// orient*F by 2 (orient = sign of the area), so after a(n) unfolds a path has reached orient*F = F(regular), and we
// accept it only if the state there is the regular polygon up to symmetry
// (same canonical rank). Depth-first, with a memo of states already known to
// lead nowhere. The path is then mapped by a symmetry onto the labelled regular
// polygon 0..n-1 and printed as vertex numbers, for exact.py to replay
// independently. The geometric tests are perm.cpp's (included).
//
// usage: recon n pi_0 ... pi_{n-1}
#define main perm_main_unused
#include "perm.cpp"
#undef main
#include <unordered_set>

static int sgd(int d) { d %= n; if (d < 0) d += n; if (!d || 2 * d == n) return 0; return 2 * d < n ? 1 : -1; }
static int Fof(const int* p) { int f = 0; for (int j = 0; j < n; j++) for (int k = j + 1; k < n; k++) f += sgd(p[k] - p[j]); return f; }
static void areacoef(const int* p, int* a) {
    for (int d = 0; d < n; d++) a[d] = 0;
    for (int j = 0; j < n; j++) for (int k = j + 1; k < n; k++) a[((p[k] - p[j]) % n + n) % n]++;
}
static bool simple(int* p) {
    if (n % 2 == 0) for (int k = 0; k < n; k++) if ((p[(k + 1) % n] - p[k] + n) % n == n / 2) return false;
    Geo g; g.p = p; prefix(p, g.M);
    for (int j = 0; j < n; j++) for (int k = j + 2; k < n; k++) {
        if (j == 0 && k == n - 1) continue;
        if (g.meet(j, k)) return false;
    }
    int a[64]; areacoef(p, a);
    return sign_sin_comb(a) != 0;
}
// is the fold of q at vertex i (swap q[i-1], q[i]) legal, given the result is simple?
static bool fold_ok(const int* q, int i) {
    int im = (i + n - 1) % n;
    int a[64]; areacoef(q, a);
    int sA = sign_sin_comb(a);
    int del = (q[i] - q[im] + n) % n;
    if (sgd(del) != sA) return false;
    a[del] -= 1;
    return sign_sin_comb(a) == sA;
}

static int A, F0, orient;   // orient = sign of the area (never changes along a path)
static ull target;
static std::unordered_set<ull> dead;
static std::vector<std::vector<int>> path;   // states from the final one backwards
static ull nodes = 0;

static bool back(std::vector<int>& p, int k) {
    nodes++;
    if (k == A) return canon_rank(p.data()) == target;
    ull key = canon_rank(p.data());
    if (dead.count(key)) return false;
    for (int i = 0; i < n; i++) {
        int im = (i + n - 1) % n;
        std::vector<int> q = p;
        std::swap(q[im], q[i]);
        if (Fof(q.data()) != Fof(p.data()) + 2 * orient) continue;   // a fold lowers orient*F by 2
        if (!simple(q.data()) || !fold_ok(q.data(), i)) continue;
        path.push_back(q);
        if (back(q, k + 1)) return true;
        path.pop_back();
    }
    dead.insert(key);
    return false;
}

int main(int argc, char** argv) {
    n = atoi(argv[1]);
    FULL = (1u << n) - 1;
    phi = cyclo(n);
    build_tables();
    std::vector<int> p(n);
    for (int k = 0; k < n; k++) p[k] = atoi(argv[2 + k]);
    int m = n / 2; F0 = n % 2 ? m * m : m * (m - 1);
    std::vector<int> reg(n); for (int k = 0; k < n; k++) reg[k] = k;
    target = canon_rank(reg.data());
    if (!simple(p.data())) { fprintf(stderr, "start state not simple\n"); return 1; }
    { int a[64]; areacoef(p.data(), a); orient = sign_sin_comb(a); }
    A = (F0 - orient * Fof(p.data())) / 2;   // orient*F = F0 - 2A (a mirrored canonical form is clockwise)
    path.push_back(p);
    bool ok = back(p, 0);
    printf("a = %d: %s (%llu nodes, %zu dead states)\n", A, ok ? "found" : "none", nodes, dead.size());
    if (!ok) return 2;
    // path[0] = final, path[A] = regular up to symmetry. Map the whole path by a symmetry g
    // (shift positions, v -> +-v + c, optional reversal) with g(path[A]) = 0..n-1.
    std::vector<std::vector<int>> fw(path.rbegin(), path.rend());
    for (int rev = 0; rev < 2; rev++) for (int sg = -1; sg <= 1; sg += 2) for (int c = 0; c < n; c++) for (int sh = 0; sh < n; sh++) {
        auto G = [&](const std::vector<int>& x) {
            std::vector<int> y(n);
            for (int k = 0; k < n; k++) {
                int src = rev ? (n - 1 - ((k + sh) % n)) : (k + sh) % n;
                y[k] = ((sg * x[src] + c) % n + n) % n;
            }
            return y;
        };
        if (G(fw[0]) != reg) continue;
        std::vector<int> seq;
        bool good = true;
        for (size_t t = 0; t + 1 < fw.size() && good; t++) {
            auto x = G(fw[t]), y = G(fw[t + 1]);
            int diff = -1, cnt = 0;
            for (int k = 0; k < n; k++) if (x[k] != y[k]) { cnt++; if (x[(k + 1) % n] != y[(k + 1) % n] && diff < 0) diff = (k + 1) % n; }
            if (cnt != 2 || diff < 0) { good = false; break; }
            int i = diff, im = (i + n - 1) % n;
            if (x[im] != y[i] || x[i] != y[im]) { good = false; break; }
            seq.push_back(i);
        }
        if (!good) continue;
        printf("sequence (%zu folds, vertex numbers from the labelled regular polygon):", seq.size());
        for (int v : seq) printf(" %d", v);
        printf("\n");
        return 0;
    }
    printf("no symmetry maps the path onto 0..n-1\n");
    return 3;
}
