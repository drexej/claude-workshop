/*
 * twoant.c - are trail ends traps for any ant, or only for the ant that made the trail?
 *
 * Background as in randbg (4096^2, same seeds, optional weights). Ant A starts at the
 * centre heading north and runs T1 steps, leaving a trail; then A is removed. Ant B
 * starts at (OX, OY) from the centre heading north on that field and runs T2 steps
 * (if MODE = 0, A never runs: control). Capture events as in trapfind (20k windows,
 * box <= 40), reported as distances from A's start, A's end, and B's start.
 *
 * Usage: twoant RULE T1 T2 OX OY MODE SEEDS [w0 ... w(n-1)]
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#define S 4096
static const int DX[4] = {0, 1, 0, -1}, DY[4] = {-1, 0, 1, 0};
static uint64_t rs;
static uint64_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
int main(int argc, char **argv) {
    const char *r = argv[1]; int n = (int)strlen(r); long long T1 = atoll(argv[2]), T2 = atoll(argv[3]); int OX = atoi(argv[4]), OY = atoi(argv[5]), mode = atoi(argv[6]), seeds = atoi(argv[7]);
    int tu[16]; for (int i = 0; i < n; i++) tu[i] = r[i] == 'L' ? 3 : 1;
    uint8_t *g = malloc((size_t)S * S); double w[16], cum[16], ws = 0;
    for (int k = 0; k < n; k++) { w[k] = argc > 8 + k ? atof(argv[8 + k]) : 1.0; ws += w[k]; }
    for (int k = 0; k < n; k++) cum[k] = (k ? cum[k - 1] : 0) + w[k] / ws;
    for (int sd = 1; sd <= seeds; sd++) {
        rs = 0x2545F4914F6CDD1DULL * (uint64_t)sd;
        for (size_t i = 0; i < (size_t)S * S; i++) { double u = (double)(rnd() >> 11) / 9007199254740992.0; int k = 0; while (k < n - 1 && u >= cum[k]) k++; g[i] = (uint8_t)k; }
        int x = S / 2, y = S / 2, d = 0, ok = 1;
        if (mode) for (long long t = 1; t <= T1; t++) { size_t i = (size_t)y * S + x; int k = g[i]; d = (d + tu[k]) & 3; g[i] = (uint8_t)((k + 1) % n); x += DX[d]; y += DY[d];
            if (x <= 0 || y <= 0 || x >= S - 1 || y >= S - 1) { ok = 0; break; } }
        if (!ok) { printf("seed %d: A hit edge\n", sd); continue; }
        int ax = x - S / 2, ay = y - S / 2; printf("seed %d: A end (%d,%d) |%.0f|, B start (%d,%d):", sd, ax, ay, sqrt(ax * ax + ay * ay), OX, OY);
        x = S / 2 + OX; y = S / 2 + OY; d = 0; int x0 = x, x1 = x, y0 = y, y1 = y, state = 0; long long W = 20000;
        for (long long t = 1; t <= T2; t++) {
            size_t i = (size_t)y * S + x; int k = g[i]; d = (d + tu[k]) & 3; g[i] = (uint8_t)((k + 1) % n); x += DX[d]; y += DY[d];
            if (x <= 0 || y <= 0 || x >= S - 1 || y >= S - 1) { printf(" EDGE@%lld", t); break; }
            if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y;
            if (t % W == 0) { int tr = (x1 - x0 <= 40 && y1 - y0 <= 40);
                if (tr != state) { double cx = (x0 + x1) / 2.0 - S / 2, cy = (y0 + y1) / 2.0 - S / 2;
                    if (tr) printf(" TRAP@%lld(Astart %.0f, Aend %.0f, Bstart %.0f)", t - W, hypot(cx, cy), hypot(cx - ax, cy - ay), hypot(cx - OX, cy - OY));
                    else printf(" free@%lld", t - W); state = tr; }
                x0 = x1 = x; y0 = y1 = y; }
        }
        printf("\n");
    }
    return 0;
}
