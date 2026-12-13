/*
 * teleport.c - is the start point special? Move the ant and see where it gets caught.
 *
 * Background as in randbg (4096^2, same seeds, optional weights). Runs T1 steps
 * normally (storing the path), saves the field, then for each test placement restores
 * the field, puts the ant there and runs T2 steps, and reports the fraction of
 * 10k-step windows in which the ant's bounding box is <= 40 cells ("trapped").
 * Placements: the start cell with each of 4 headings; the cells the ant occupied at
 * times T1*j/8 (j = 1..7) with the heading it had then; and 4 fresh cells 1000 away.
 *
 * Usage: teleport RULE T1 T2 SEED [w0 ... w(n-1)]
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
static int n, tu[16]; static uint8_t *g;
static double trial(int x, int y, int d, long long T2, int *ex, int *ey) {
    long long W = 10000, ntr = 0, nw = 0; int x0 = x, x1 = x, y0 = y, y1 = y;
    for (long long t = 1; t <= T2; t++) {
        size_t i = (size_t)y * S + x; int k = g[i]; d = (d + tu[k]) & 3; g[i] = (uint8_t)((k + 1) % n); x += DX[d]; y += DY[d];
        if (x <= 0 || y <= 0 || x >= S - 1 || y >= S - 1) break;
        if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y;
        if (t % W == 0) { nw++; if (x1 - x0 <= 40 && y1 - y0 <= 40) ntr++; x0 = x1 = x; y0 = y1 = y; }
    }
    *ex = x; *ey = y; return (double)ntr / (T2 / W);
}
int main(int argc, char **argv) {
    const char *r = argv[1]; n = (int)strlen(r); long long T1 = atoll(argv[2]), T2 = atoll(argv[3]); int sd = atoi(argv[4]);
    for (int i = 0; i < n; i++) tu[i] = r[i] == 'L' ? 3 : 1;
    g = malloc((size_t)S * S); uint8_t *g0 = malloc((size_t)S * S);
    double w[16], cum[16], ws = 0; for (int k = 0; k < n; k++) { w[k] = argc > 5 + k ? atof(argv[5 + k]) : 1.0; ws += w[k]; }
    for (int k = 0; k < n; k++) cum[k] = (k ? cum[k - 1] : 0) + w[k] / ws;
    rs = 0x2545F4914F6CDD1DULL * (uint64_t)sd;
    for (size_t i = 0; i < (size_t)S * S; i++) { double u = (double)(rnd() >> 11) / 9007199254740992.0; int k = 0; while (k < n - 1 && u >= cum[k]) k++; g[i] = (uint8_t)k; }
    int *px = malloc(sizeof(int) * (T1 + 1)), *py = malloc(sizeof(int) * (T1 + 1)), *ph = malloc(sizeof(int) * (T1 + 1));
    int x = S / 2, y = S / 2, d = 0; px[0] = x; py[0] = y; ph[0] = 0;
    for (long long t = 1; t <= T1; t++) {
        size_t i = (size_t)y * S + x; int k = g[i]; d = (d + tu[k]) & 3; g[i] = (uint8_t)((k + 1) % n); x += DX[d]; y += DY[d];
        if (x <= 0 || y <= 0 || x >= S - 1 || y >= S - 1) { printf("edge in phase 1\n"); return 0; }
        px[t] = x; py[t] = y; ph[t] = d;
    }
    memcpy(g0, g, (size_t)S * S);
    printf("# %s seed %d, field after %lld steps (ant at %d,%d); trapped fraction over %lld steps; end position rel. start\n", r, sd, T1, x - S / 2, y - S / 2, T2);
    int ex, ey; double f;
    memcpy(g, g0, (size_t)S * S); f = trial(x, y, d, T2, &ex, &ey); printf("continue as is          %.2f  end (%d,%d)\n", f, ex - S / 2, ey - S / 2);
    for (int h = 0; h < 4; h++) { memcpy(g, g0, (size_t)S * S); f = trial(S / 2, S / 2, h, T2, &ex, &ey); printf("start cell, heading %d   %.2f  end (%d,%d)\n", h, f, ex - S / 2, ey - S / 2); }
    for (int j = 1; j < 8; j++) { long long t = T1 * j / 8; memcpy(g, g0, (size_t)S * S); f = trial(px[t], py[t], ph[t], T2, &ex, &ey);
        printf("trail t=%-9lld (%5d,%5d) %.2f  end rel. that cell (%d,%d)\n", t, px[t] - S / 2, py[t] - S / 2, f, ex - px[t], ey - py[t]); }
    for (int j = 0; j < 4; j++) { int fx = S / 2 + DX[j] * 1000 + DY[j] * 300, fy = S / 2 + DY[j] * 1000 - DX[j] * 300; memcpy(g, g0, (size_t)S * S); f = trial(fx, fy, 0, T2, &ex, &ey);
        printf("fresh (%5d,%5d)       %.2f  end rel. that cell (%d,%d) %s\n", fx - S / 2, fy - S / 2, f, ex - fx, ey - fy, g0[(size_t)fy * S + fx] != g[(size_t)fy*S+fx] ? "" : ""); }
    return 0;
}
