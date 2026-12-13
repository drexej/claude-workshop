/*
 * origin4.c - is the start region being cleaned of second-L cells before capture?
 *
 * Background as in randbg (4096^2, same seeds, optional weights). Every DT steps prints:
 * t, ant distance from start, share of colour C (default n-1, the second L of R..RLL)
 * in the (2R+1)^2 box around the start, mean visits per cell in that box, and the
 * share of colour C over all cells visited so far.
 *
 * Usage: origin4 RULE T SEED DT R [w0 ... w(n-1)]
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
    const char *r = argv[1]; int n = (int)strlen(r); long long T = atoll(argv[2]); int sd = atoi(argv[3]); long long DT = atoll(argv[4]); int R = atoi(argv[5]);
    int tu[16]; for (int i = 0; i < n; i++) tu[i] = r[i] == 'L' ? 3 : 1; int C = n - 1;
    uint8_t *g = malloc((size_t)S * S); uint32_t *v = calloc((size_t)S * S, 4);
    double w[16], cum[16], ws = 0; for (int k = 0; k < n; k++) { w[k] = argc > 6 + k ? atof(argv[6 + k]) : 1.0; ws += w[k]; }
    for (int k = 0; k < n; k++) cum[k] = (k ? cum[k - 1] : 0) + w[k] / ws;
    rs = 0x2545F4914F6CDD1DULL * (uint64_t)sd;
    for (size_t i = 0; i < (size_t)S * S; i++) { double u = (double)(rnd() >> 11) / 9007199254740992.0; int k = 0; while (k < n - 1 && u >= cum[k]) k++; g[i] = (uint8_t)k; }
    int x = S / 2, y = S / 2, d = 0; long long nvis = 0, nC = 0; /* nC: visited cells currently colour C */
    printf("# %s seed %d: t, dist, box share c%d, box mean visits, trail share c%d, trail cells\n", r, sd, C, C);
    for (long long t = 1; t <= T; t++) {
        size_t i = (size_t)y * S + x; int k = g[i];
        if (v[i] == 0) { nvis++; } else if (k == C) nC--;
        v[i]++; d = (d + tu[k]) & 3; k = (k + 1) % n; g[i] = (uint8_t)k; if (k == C) nC++;
        x += DX[d]; y += DY[d];
        if (x <= 0 || y <= 0 || x >= S - 1 || y >= S - 1) { printf("# edge at %lld\n", t); break; }
        if (t % DT == 0) { long b4 = 0, bv = 0, nb = 0;
            for (int yy = S / 2 - R; yy <= S / 2 + R; yy++) for (int xx = S / 2 - R; xx <= S / 2 + R; xx++) { size_t j = (size_t)yy * S + xx; nb++; bv += v[j]; b4 += g[j] == C; }
            printf("%9lld %7.1f %6.3f %9.1f %6.3f %8lld\n", t, sqrt((double)(x - S / 2) * (x - S / 2) + (double)(y - S / 2) * (y - S / 2)), (double)b4 / nb, (double)bv / nb, (double)nC / nvis, nvis); }
    }
    return 0;
}
