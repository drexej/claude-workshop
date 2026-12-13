/*
 * trapfind.c - where and when does the ant get trapped on a random background?
 *
 * Background as in randbg (same seeds). Splits the run into windows of W steps.
 * A window is "trapped" if the ant's bounding box in it is at most B cells on
 * each side. Prints every change between trapped and free: time, window
 * centre, and the distance of that centre from the start.
 *
 * Usage: trapfind RULE T SEEDS W B SIZE [w0 ... w(n-1)]   (SIZE = grid side, e.g. 4096)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
static long S = 4096;
static const int DX[4] = {0, 1, 0, -1}, DY[4] = {-1, 0, 1, 0};
static uint64_t rs;
static uint64_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
int main(int argc, char **argv) {
    const char *r = argv[1]; int n = (int)strlen(r); long long T = atoll(argv[2]); int seeds = atoi(argv[3]); long long W = atoll(argv[4]); int B = atoi(argv[5]); S = atol(argv[6]);
    int tu[16]; for (int i = 0; i < n; i++) tu[i] = r[i] == 'L' ? 3 : 1;
    uint8_t *g = malloc((size_t)S * S);
    double w[16], cum[16], ws = 0; for (int k = 0; k < n; k++) { w[k] = argc > 7 + k ? atof(argv[7 + k]) : 1.0; ws += w[k]; }
    for (int k = 0; k < n; k++) cum[k] = (k ? cum[k - 1] : 0) + w[k] / ws;
    for (int sd = 1; sd <= seeds; sd++) {
        rs = 0x2545F4914F6CDD1DULL * (uint64_t)sd;
        for (size_t i = 0; i < (size_t)S * S; i++) { double u = (double)(rnd() >> 11) / 9007199254740992.0; int k = 0; while (k < n - 1 && u >= cum[k]) k++; g[i] = (uint8_t)k; }
        long x = S / 2, y = S / 2, d = 0, state = 0; long x0 = x, x1 = x, y0 = y, y1 = y; long long tt = 0, ntr = 0;
        printf("seed %d:", sd);
        for (long long t = 1; t <= T; t++) {
            size_t i = (size_t)y * S + x; int k = g[i]; d = (d + tu[k]) & 3; g[i] = (uint8_t)((k + 1) % n); x += DX[d]; y += DY[d];
            if (x <= 0 || y <= 0 || x >= S - 1 || y >= S - 1) { printf(" EDGE@%lld", t); break; }
            if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y;
            if (t % W == 0) { int tr = (x1 - x0 <= B && y1 - y0 <= B);
                if (tr) ntr++;
                if (tr != state) { double cx = (x0 + x1) / 2.0 - S / 2, cy = (y0 + y1) / 2.0 - S / 2;
                    printf(" %s@%lld(%.0f,%.0f|%.0f)", tr ? "TRAP" : "free", t - W, cx, cy, sqrt(cx * cx + cy * cy)); state = tr; }
                x0 = x1 = x; y0 = y1 = y; }
        }
        printf("  [trapped windows %lld]\n", ntr);
    }
    return 0;
}
