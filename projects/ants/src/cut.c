/*
 * cut.c - which part of a trail seeds the trap?
 *
 * Background as in randbg/twoant (4096^2, same seeds, optional weights). Ant A starts at
 * the centre heading north and runs T1 steps. Then some of A's steps are *removed*: each
 * removed step's +1 on its cell is subtracted again, so the field is the background plus
 * only the kept steps' modifications. Then A is removed and ant B starts at (OX, OY)
 * heading north and runs T2 steps. Capture events as in trapfind (20k windows, box <= 40).
 *
 * MODE 0: no trail (control)          MODE 1: full trail
 * MODE 2: remove the first K steps    MODE 3: remove the last K steps
 * MODE 4: remove steps (T1/2, T1/2+K] (a cut in the middle: two trails)
 * MODE 5: keep only steps (T1/2, T1/2+K] (an isolated piece from the middle)
 * MODE + 10: the same surgery, but A itself continues (from its position and heading at
 *            T1) instead of a new ant B; OX, OY are then ignored and B0 = A(T1).
 *            Env HEAD=h (0..3) adds h quarter-turns (clockwise) to A's heading at T1.
 *
 * Landmarks reported per capture (distance from the capture box centre):
 *   S  = A's original start A(0)     E = A(T1), the end of the full trail
 *   s1,e1,s2,e2 = start/end positions of the kept pieces (A(t) before the first kept
 *   step / after the last kept step), and B0 = B's start.
 * T = distance to the nearest cell modified by a kept step of A's trail.
 * The final line counts, per landmark, seeds whose captures were ever within 8 cells of it.
 *
 * Usage: cut RULE T1 K T2 OX OY MODE SEEDS [w0 ... w(n-1)]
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
    if (argc < 9) { fprintf(stderr, "usage: cut RULE T1 K T2 OX OY MODE SEEDS [weights]\n"); return 1; }
    const char *r = argv[1]; int n = (int)strlen(r);
    long long T1 = atoll(argv[2]), K = atoll(argv[3]), T2 = atoll(argv[4]);
    int OX = atoi(argv[5]), OY = atoi(argv[6]), mode = atoi(argv[7]), seeds = atoi(argv[8]);
    int self = mode >= 10; if (self) mode -= 10;
    int tu[16]; for (int i = 0; i < n; i++) tu[i] = r[i] == 'L' ? 3 : 1;
    uint8_t *g = malloc((size_t)S * S); double w[16], cum[16], ws = 0;
    for (int k = 0; k < n; k++) { w[k] = argc > 9 + k ? atof(argv[9 + k]) : 1.0; ws += w[k]; }
    for (int k = 0; k < n; k++) cum[k] = (k ? cum[k - 1] : 0) + w[k] / ws;
    int *px = malloc(sizeof(int) * (T1 + 1)), *py = malloc(sizeof(int) * (T1 + 1));
    /* kept step range(s): step t (1..T1) modifies the cell at A(t-1) */
    long long a1 = 0, b1 = 0, a2 = 0, b2 = 0; /* keep (a1,b1] and (a2,b2] */
    long long h = T1 / 2;
    switch (mode) {
        case 0: a1 = b1 = 0; break;
        case 1: a1 = 0; b1 = T1; break;
        case 2: a1 = K; b1 = T1; break;
        case 3: a1 = 0; b1 = T1 - K; break;
        case 4: a1 = 0; b1 = h; a2 = h + K; b2 = T1; break;
        case 5: a1 = h; b1 = h + K; break;
    }
    const char *nm[6] = {"S", "E", "s1", "e1", "s2", "e2"};
    int near[7] = {0}, anycap = 0;
    for (int sd = 1; sd <= seeds; sd++) {
        rs = 0x2545F4914F6CDD1DULL * (uint64_t)sd;
        for (size_t i = 0; i < (size_t)S * S; i++) { double u = (double)(rnd() >> 11) / 9007199254740992.0; int k = 0; while (k < n - 1 && u >= cum[k]) k++; g[i] = (uint8_t)k; }
        int x = S / 2, y = S / 2, d = 0, ok = 1;
        px[0] = 0; py[0] = 0;
        if (mode) {
            for (long long t = 1; t <= T1; t++) { size_t i = (size_t)y * S + x; int k = g[i]; d = (d + tu[k]) & 3; g[i] = (uint8_t)((k + 1) % n); x += DX[d]; y += DY[d];
                px[t] = x - S / 2; py[t] = y - S / 2;
                if (x <= 0 || y <= 0 || x >= S - 1 || y >= S - 1) { ok = 0; break; } }
            if (!ok) { printf("seed %d: A hit edge\n", sd); continue; }
            /* remove the steps not kept */
            for (long long t = 1; t <= T1; t++) {
                int kept = (t > a1 && t <= b1) || (t > a2 && t <= b2);
                if (kept) continue;
                size_t i = (size_t)(py[t - 1] + S / 2) * S + (px[t - 1] + S / 2);
                g[i] = (uint8_t)((g[i] + n - 1) % n);
            }
        }
        double lx[6], ly[6]; int nl = 0;
        if (mode) {
            lx[0] = px[0]; ly[0] = py[0]; lx[1] = px[T1]; ly[1] = py[T1];
            lx[2] = px[a1]; ly[2] = py[a1]; lx[3] = px[b1]; ly[3] = py[b1]; nl = 4;
            if (mode == 4) { lx[4] = px[a2]; ly[4] = py[a2]; lx[5] = px[b2]; ly[5] = py[b2]; nl = 6; }
        }
        int ad = d; if (getenv("HEAD")) ad = (d + atoi(getenv("HEAD"))) & 3; if (self) { OX = px[T1]; OY = py[T1]; }
        printf("seed %d:", sd);
        for (int j = 0; j < nl; j++) printf(" %s(%.0f,%.0f)", nm[j], lx[j], ly[j]);
        printf(" B0(%d,%d) |", OX, OY);
        x = S / 2 + OX; y = S / 2 + OY; d = self ? ad : 0; int x0 = x, x1 = x, y0 = y, y1 = y, state = 0; long long W = 20000;
        int hit[7] = {0}, cap = 0;
        for (long long t = 1; t <= T2; t++) {
            size_t i = (size_t)y * S + x; int k = g[i]; d = (d + tu[k]) & 3; g[i] = (uint8_t)((k + 1) % n); x += DX[d]; y += DY[d];
            if (x <= 0 || y <= 0 || x >= S - 1 || y >= S - 1) { printf(" EDGE@%lld", t); break; }
            if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y;
            if (t % W == 0) { int tr = (x1 - x0 <= 40 && y1 - y0 <= 40);
                if (tr != state) { double cx = (x0 + x1) / 2.0 - S / 2, cy = (y0 + y1) / 2.0 - S / 2;
                    if (tr) { cap = 1; printf(" TRAP@%lld(", t - W);
                        for (int j = 0; j < nl; j++) { double dd = hypot(cx - lx[j], cy - ly[j]); printf("%s=%.0f ", nm[j], dd); if (dd <= 8) hit[j] = 1; }
                        if (mode) { double dt = 1e9; for (long long u = 0; u <= T1; u++) { int kept = (u > a1 && u <= b1) || (u > a2 && u <= b2); if (!kept) continue;
                                double e = hypot(cx - px[u - 1], cy - py[u - 1]); if (e < dt) dt = e; } printf("T=%.0f ", dt); }
                        double db = hypot(cx - OX, cy - OY); printf("B0=%.0f)", db); if (db <= 8) hit[6] = 1; }
                    else printf(" free@%lld", t - W); state = tr; }
                x0 = x1 = x; y0 = y1 = y; }
        }
        printf("\n");
        for (int j = 0; j < 7; j++) near[j] += hit[j];
        anycap += cap;
    }
    printf("SUMMARY %smode %d K %lld: seeds %d, captured %d; seeds caught near", self ? "self " : "", mode, K, seeds, anycap);
    for (int j = 0; j < 6; j++) printf(" %s:%d", nm[j], near[j]);
    printf(" B0:%d\n", near[6]);
    return 0;
}
