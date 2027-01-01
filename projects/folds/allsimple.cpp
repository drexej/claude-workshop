// Folding polygons (OEIS A401327): are the reachable states all the simple
// polygons with these edges? (session 23)
//
// Enumerates every cyclic order of the n-th roots of unity as edge directions
// (pi_0 = 0, the rest all (n-1)! orders), keeps the simple ones (perm.cpp's
// exact tests, included), identifies them up to the same symmetries as the
// searches (canonical rank), and reports how many there are, the range of
// orient*F over them, and how many classes have each orient*F. Compare with
// bfs.cpp's level counts: level d has orient*F = F(regular) - 2d.
//
// usage: allsimple n [F]   (with F: also print the first order found with orient*F = F)
#define main perm_main_unused
#include "perm.cpp"
#undef main
#include <map>

static int sgd(int d) { d %= n; if (d < 0) d += n; if (!d || 2 * d == n) return 0; return 2 * d < n ? 1 : -1; }

int main(int argc, char** argv) {
    n = atoi(argv[1]);
    FULL = (1u << n) - 1;
    phi = cyclo(n);
    build_tables();
    int m = n / 2, F0 = n % 2 ? m * m : m * (m - 1);
    int p[64];
    for (int k = 0; k < n; k++) p[k] = k;
    std::vector<std::pair<ull, int>> found;   // (canonical rank, orient*F)
    ull perms = 0, simple_count = 0;
    bool shown = false;
    do {
        perms++;
        if (n % 2 == 0) {
            bool bad = false;
            for (int k = 0; k < n; k++) if ((p[(k + 1) % n] - p[k] + n) % n == n / 2) { bad = true; break; }
            if (bad) continue;
        }
        Geo g; g.p = p; prefix(p, g.M);
        bool ok = true;
        for (int j = 0; j < n && ok; j++) for (int k = j + 2; k < n; k++) {
            if (j == 0 && k == n - 1) continue;
            if (g.meet(j, k)) { ok = false; break; }
        }
        if (!ok) continue;
        int a[64];
        for (int d = 0; d < n; d++) a[d] = 0;
        for (int j = 0; j < n; j++) for (int k = j + 1; k < n; k++) a[((p[k] - p[j]) % n + n) % n]++;
        int o = sign_sin_comb(a);
        if (!o) continue;
        simple_count++;
        int f = 0;
        for (int j = 0; j < n; j++) for (int k = j + 1; k < n; k++) f += sgd(p[k] - p[j]);
        found.push_back({canon_rank(p), o * f});
        if (argc > 2 && o * f == atoi(argv[2]) && !shown) {
            shown = true;
            printf("  first order with orient*F = %d:", o * f);
            for (int k = 0; k < n; k++) printf(" %d", p[k]);
            printf("  (orientation %+d)\n", o);
        }
    } while (std::next_permutation(p + 1, p + n));
    std::sort(found.begin(), found.end());
    found.erase(std::unique(found.begin(), found.end()), found.end());
    std::map<int, ull> byF;
    ull classes = 0;
    for (size_t i = 0; i < found.size(); i++) {
        if (i && found[i].first == found[i - 1].first) { fprintf(stderr, "class with two values of orient*F\n"); return 1; }
        byF[found[i].second]++; classes++;
    }
    printf("n=%d: %llu orders, %llu simple, %llu classes up to symmetry; F(regular)=%d\n", n, perms, simple_count, classes, F0);
    printf("  orient*F : classes (level d = (F(regular) - orient*F)/2)\n");
    for (auto it = byF.rbegin(); it != byF.rend(); ++it)
        printf("  %4d : %llu%s\n", it->first, it->second, (F0 - it->first) % 2 ? "  (odd gap: not a level)" : "");
    return 0;
}
