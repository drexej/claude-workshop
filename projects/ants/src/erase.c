/*
 * erase.c - does the ant come back to its start because of what it wrote there?
 *
 * Background as in randbg (4096^2, same seeds, optional weights). Runs T1 steps,
 * then (mode 1) refills the (2R+1)^2 box around the START with fresh random colours
 * from the same distribution, or (mode 2) the box around where the ant was at T1/2,
 * or (mode 0) does nothing. Continues to T and reports capture events like trapfind
 * (20k-step windows, box <= 40): time, centre relative to the start, and also
 * distance from the mode-2 point.
 *
 * Usage: erase RULE T T1 R MODE SEEDS [w0 ... w(n-1)]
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
static double cum[16]; static int n;
static int draw(void) { double u = (double)(rnd() >> 11) / 9007199254740992.0; int k = 0; while (k < n - 1 && u >= cum[k]) k++; return k; }
int main(int argc, char **argv) {
    const char *r = argv[1]; n = (int)strlen(r); long long T = atoll(argv[2]), T1 = atoll(argv[3]); int R = atoi(argv[4]), mode = atoi(argv[5]), seeds = atoi(argv[6]);
    int tu[16]; for (int i = 0; i < n; i++) tu[i] = r[i] == 'L' ? 3 : 1;
    uint8_t *g = malloc((size_t)S * S); double w[16], ws = 0;
    for (int k = 0; k < n; k++) { w[k] = argc > 7 + k ? atof(argv[7 + k]) : 1.0; ws += w[k]; }
    for (int k = 0; k < n; k++) cum[k] = (k ? cum[k - 1] : 0) + w[k] / ws;
    for (int sd = 1; sd <= seeds; sd++) {
        rs = 0x2545F4914F6CDD1DULL * (uint64_t)sd;
        for (size_t i = 0; i < (size_t)S * S; i++) g[i] = (uint8_t)draw();
        int x = S / 2, y = S / 2, d = 0, x0 = x, x1 = x, y0 = y, y1 = y, state = 0, mx = 0, my = 0; long long W = 20000;
        printf("seed %d:", sd);
        for (long long t = 1; t <= T; t++) {
            size_t i = (size_t)y * S + x; int k = g[i]; d = (d + tu[k]) & 3; g[i] = (uint8_t)((k + 1) % n); x += DX[d]; y += DY[d];
            if (x <= 0 || y <= 0 || x >= S - 1 || y >= S - 1) { printf(" EDGE@%lld", t); break; }
            if (t == T1 / 2) { mx = x; my = y; }
            if (t == T1 && mode) { int cx = mode == 1 ? S / 2 : mx, cy = mode == 1 ? S / 2 : my; rs ^= 0x9E3779B97F4A7C15ULL;
                for (int yy = cy - R; yy <= cy + R; yy++) for (int xx = cx - R; xx <= cx + R; xx++) if (xx > 0 && yy > 0 && xx < S - 1 && yy < S - 1) g[(size_t)yy * S + xx] = (uint8_t)draw();
                printf(" [erased around (%d,%d), ant at dist %.0f]", cx - S / 2, cy - S / 2, sqrt((double)(x - cx) * (x - cx) + (double)(y - cy) * (y - cy))); }
            if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y;
            if (t % W == 0) { int tr = (x1 - x0 <= 40 && y1 - y0 <= 40);
                if (tr != state) { double cx = (x0 + x1) / 2.0 - S / 2, cy = (y0 + y1) / 2.0 - S / 2;
                    if (tr) printf(" TRAP@%lld(start %.0f, mid %.0f)", t - W, sqrt(cx * cx + cy * cy), sqrt((cx + S / 2 - mx) * (cx + S / 2 - mx) + (cy + S / 2 - my) * (cy + S / 2 - my)));
                    else printf(" free@%lld", t - W); state = tr; }
                x0 = x1 = x; y0 = y1 = y; }
        }
        printf("\n");
    }
    return 0;
}
