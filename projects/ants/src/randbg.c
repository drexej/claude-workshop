/*
 * randbg.c - the ant on a random background.
 *
 * Fills a 4096x4096 grid with independent uniform random colours 0..n-1, puts
 * the ant in the middle heading north, and runs STEPS steps. Prints, at
 * log-spaced times: rms distance from the start over the last window, max
 * distance so far, and winding rate around the start (turns per 1000 steps,
 * + = clockwise on screen, positions within 1.5 of the start skipped).
 * Repeats for SEEDS seeds and prints each.
 *
 * Usage: randbg RULE STEPS [seeds=3] [w0 w1 ... w(n-1)]
 * Optional weights give a non-uniform colour distribution for the background.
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
    const char *r = argv[1]; int n = (int)strlen(r); long long T = atoll(argv[2]); int seeds = argc > 3 ? atoi(argv[3]) : 3;
    int tu[16]; for (int i = 0; i < n; i++) tu[i] = r[i] == 'L' ? 3 : 1;
    uint8_t *g = malloc((size_t)S * S);
    double w[16], cum[16], ws = 0; for (int k = 0; k < n; k++) { w[k] = argc > 4 + k ? atof(argv[4 + k]) : 1.0; ws += w[k]; }
    for (int k = 0; k < n; k++) cum[k] = (k ? cum[k - 1] : 0) + w[k] / ws;
    for (int sd = 1; sd <= seeds; sd++) {
        rs = 0x2545F4914F6CDD1DULL * (uint64_t)sd;
        for (size_t i = 0; i < (size_t)S * S; i++) { double u = (double)(rnd() >> 11) / 9007199254740992.0; int k = 0; while (k < n - 1 && u >= cum[k]) k++; g[i] = (uint8_t)k; }
        int x = S / 2, y = S / 2, d = 0; double cx = S / 2 + 0.5, cy = S / 2 + 0.5;
        double prev = NAN, theta = 0, w0 = 0, r2 = 0, rmax = 0; long long t0 = 0, next = 1000; int edge = 0;
        printf("# %s seed %d: t, rms dist in window, max dist so far, winding per 1000 steps in window\n", r, sd);
        for (long long t = 1; t <= T; t++) {
            size_t i = (size_t)y * S + x; int k = g[i]; d = (d + tu[k]) & 3; g[i] = (uint8_t)((k + 1) % n); x += DX[d]; y += DY[d];
            if (x <= 0 || y <= 0 || x >= S - 1 || y >= S - 1) { printf("# edge at %lld\n", t); edge = 1; break; }
            double rx = x - cx, ry = y - cy, rr = rx * rx + ry * ry; r2 += rr; if (rr > rmax) rmax = rr;
            if (rr > 2.25) { double a = atan2(ry, rx);
                if (!isnan(prev)) { double da = a - prev; while (da > M_PI) da -= 2 * M_PI; while (da < -M_PI) da += 2 * M_PI; theta += da; }
                prev = a; }
            if (t == next) { printf("%11lld %8.1f %8.1f %+8.2f\n", t, sqrt(r2 / (t - t0)), sqrt(rmax), (theta - w0) / (2 * M_PI) / (t - t0) * 1000);
                r2 = 0; w0 = theta; t0 = t; next *= 4; }
        }
        (void)edge;
    }
    return 0;
}
