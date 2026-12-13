/*
 * retrace.c - does the ant walk back along its own trail?
 *
 * Same background as randbg (4096^2, independent colours with optional weights,
 * same seeds). Stores the whole path for T steps. Finds the time tf of the
 * farthest point from the start, then, for lags s = 1..tf, checks whether the
 * position at tf+s equals the position at tf-s ("mirror match"). Prints the
 * longest run of consecutive mirror matches starting near tf, and a few
 * sampled positions so the trip out and back can be eyeballed.
 * Also prints the first time after tf that the ant is within 3 cells of the start.
 *
 * Env DUMP=file writes "t x y" every 5 steps.
 * Usage: retrace RULE T SEED [w0 ... w(n-1)]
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
    const char *r = argv[1]; int n = (int)strlen(r); long long T = atoll(argv[2]); int sd = atoi(argv[3]);
    int tu[16]; for (int i = 0; i < n; i++) tu[i] = r[i] == 'L' ? 3 : 1;
    uint8_t *g = malloc((size_t)S * S);
    double w[16], cum[16], ws = 0; for (int k = 0; k < n; k++) { w[k] = argc > 4 + k ? atof(argv[4 + k]) : 1.0; ws += w[k]; }
    for (int k = 0; k < n; k++) cum[k] = (k ? cum[k - 1] : 0) + w[k] / ws;
    rs = 0x2545F4914F6CDD1DULL * (uint64_t)sd;
    for (size_t i = 0; i < (size_t)S * S; i++) { double u = (double)(rnd() >> 11) / 9007199254740992.0; int k = 0; while (k < n - 1 && u >= cum[k]) k++; g[i] = (uint8_t)k; }
    int16_t *px = malloc(sizeof(int16_t) * (T + 1)), *py = malloc(sizeof(int16_t) * (T + 1)); int8_t *hd = malloc(T + 1);
    int x = S / 2, y = S / 2, d = 0; px[0] = 0; py[0] = 0; hd[0] = 0; long long tf = 0; long r2max = 0, Tend = T;
    for (long long t = 1; t <= T; t++) {
        size_t i = (size_t)y * S + x; int k = g[i]; d = (d + tu[k]) & 3; g[i] = (uint8_t)((k + 1) % n); x += DX[d]; y += DY[d];
        if (x <= 0 || y <= 0 || x >= S - 1 || y >= S - 1) { Tend = t - 1; printf("# edge at %lld\n", t); break; }
        px[t] = (int16_t)(x - S / 2); py[t] = (int16_t)(y - S / 2); hd[t] = (int8_t)d;
        long rr = (long)px[t] * px[t] + (long)py[t] * py[t]; if (rr > r2max) { r2max = rr; tf = t; }
    }
    { const char *dp = getenv("DUMP"); if (dp) { FILE *f = fopen(dp, "w"); for (long long t = 0; t <= Tend; t += 5) fprintf(f, "%lld %d %d\n", t, px[t], py[t]); fclose(f); } }
    printf("farthest point: t=%lld at (%d,%d), dist %.1f\n", tf, px[tf], py[tf], sqrt((double)r2max));
    long long ret = -1; for (long long t = tf; t <= Tend; t++) if (abs(px[t]) <= 3 && abs(py[t]) <= 3) { ret = t; break; }
    printf("first return within 3 of start after tf: %lld (tf + %lld; tf itself = %lld)\n", ret, ret < 0 ? -1 : ret - tf, tf);
    /* mirror matching around every centre c in a window near tf: find the c with the longest matching run */
    long long bestc = -1, bestlen = 0;
    for (long long c = tf > 20000 ? tf - 20000 : 1; c <= tf + 20000 && c < Tend; c++) {
        long long s = 1; while (c - s >= 0 && c + s <= Tend && px[c + s] == px[c - s] && py[c + s] == py[c - s]) s++;
        if (s - 1 > bestlen) { bestlen = s - 1; bestc = c; }
    }
    printf("best mirror centre near tf: c=%lld, run %lld steps (back to t=%lld, dist from start there %.1f)\n", bestc, bestlen, bestc - bestlen,
           bestc < 0 ? 0 : sqrt((double)px[bestc - bestlen] * px[bestc - bestlen] + (double)py[bestc - bestlen] * py[bestc - bestlen]));
    if (bestc > 0) { printf("at centre: heading before %d after %d; position (%d,%d)\n", hd[bestc - 1], hd[bestc], px[bestc], py[bestc]);
        long long s = bestlen + 1; long long a = bestc - s, b = bestc + s;
        if (a >= 0 && b <= Tend) printf("run breaks at t=%lld (pos %d,%d) vs t=%lld (pos %d,%d)\n", a, px[a], py[a], b, px[b], py[b]); }

    /* overlap: fraction of cells on the return trip (tf..ret) already visited before tf */
    if (ret > 0) {
        uint8_t *seen = calloc((size_t)S * S, 1);
        for (long long t = 0; t <= tf; t++) seen[(size_t)(py[t] + S / 2) * S + (px[t] + S / 2)] = 1;
        long long on = 0, tot = 0; long long q = 10; long long seg = (ret - tf) / q;
        printf("return trip, fraction of steps on cells visited before tf, in %lld segments:", q);
        for (long long t = tf; t <= ret; t++) { tot++; on += seen[(size_t)(py[t] + S / 2) * S + (px[t] + S / 2)];
            if (seg > 0 && (t - tf) % seg == seg - 1) { printf(" %.2f", (double)on / tot); on = tot = 0; } }
        printf("\n");
        /* and how far the ant gets from the outbound path: for sampled return points, min distance to outbound path is costly; instead report outbound time of the cell (last visit before tf) at sampled return times */
        long long *lastv = malloc(sizeof(long long) * (size_t)S * S / 1); 
        for (size_t i = 0; i < (size_t)S * S; i++) lastv[i] = -1;
        for (long long t = 0; t <= tf; t++) lastv[(size_t)(py[t] + S / 2) * S + (px[t] + S / 2)] = t;
        printf("sampled return times -> last outbound visit time of that cell:\n");
        for (int j = 0; j <= 20; j++) { long long t = tf + (ret - tf) * j / 20; printf("  t=%lld (dist %.0f) -> %lld\n", t, sqrt((double)px[t]*px[t]+(double)py[t]*py[t]), lastv[(size_t)(py[t] + S / 2) * S + (px[t] + S / 2)]); }
    }
    return 0;
}
