/*
 * perturb.c - is the orbit stored in the colour field, or made fresh by the rule?
 *
 * Run RULE for T steps. Then transform the field and the ant:
 *   none    - control
 *   mirror  - reflect the field left-right about the centre; the ant's
 *             position and heading are reflected too. A field written by a
 *             clockwise orbit now looks like one written by an anticlockwise orbit.
 *   shuffle - within each integer-radius ring, randomly permute the colours of
 *             the visited cells. Keeps the colour shares per radius, destroys
 *             any spatial arrangement (handedness, spirals, 2x2 blocks).
 *   rotate  - rotate the field 90 degrees about the centre (ant too); should
 *             behave like the control if the analysis is right.
 * Then run D more steps and report, in log-spaced windows: winding rate
 * (turns per 1000 steps; + = clockwise on screen, R0 = 1.5) and the bounding box.
 *
 * Usage: perturb RULE T D MODE [seed]
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#define S 2048
static const int DX[4] = {0, 1, 0, -1}, DY[4] = {-1, 0, 1, 0};   /* N E S W */

static uint64_t rs = 88172645463325252ULL;
static uint64_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }

int main(int argc, char **argv) {
    if (argc < 5) { fprintf(stderr, "usage: perturb RULE T D MODE [seed]\n"); return 2; }
    const char *r = argv[1]; int n = (int)strlen(r);
    long long T = atoll(argv[2]), D = atoll(argv[3]); const char *mode = argv[4];
    if (argc > 5) rs ^= (uint64_t)atoll(argv[5]) * 0x9E3779B97F4A7C15ULL;
    int tu[16]; for (int i = 0; i < n; i++) tu[i] = r[i] == 'L' ? 3 : 1;
    uint8_t *g = calloc((size_t)S * S, 1), *seen = calloc((size_t)S * S, 1);
    int x = S / 2, y = S / 2, d = 0;
    for (long long t = 0; t < T; t++) {
        size_t i = (size_t)y * S + x; int k = g[i]; seen[i] = 1;
        d = (d + tu[k]) & 3; g[i] = (uint8_t)((k + 1) % n); x += DX[d]; y += DY[d];
    }
    /* centre of the transformations: the start corner (visit-weighted centre is
       within ~0.7 cells of it for the family). Reflection x -> S - x maps cell
       column S/2 to S/2 (centre on a column); fine for this purpose. */
    int minx = S, maxx = 0, miny = S, maxy = 0;
    for (int yy = 1; yy < S - 1; yy++) for (int xx = 1; xx < S - 1; xx++) if (seen[(size_t)yy * S + xx]) {
        if (xx < minx) minx = xx; if (xx > maxx) maxx = xx; if (yy < miny) miny = yy; if (yy > maxy) maxy = yy; }
    double cx = (minx + maxx) / 2.0, cy = (miny + maxy) / 2.0;
    { long long h[16] = {0}, tot = 0;
      for (int yy = miny; yy <= maxy; yy++) for (int xx = minx; xx <= maxx; xx++) { size_t i = (size_t)yy * S + xx;
          if (seen[i] && hypot(xx - cx, yy - cy) < 12) { h[g[i]]++; tot++; } }
      printf("# snapshot colour shares, visited cells within r < 12:");
      for (int k = 0; k < n; k++) printf(" c%d=%.3f", k, (double)h[k] / tot);
      printf("\n"); }
    if (!strcmp(mode, "mirror")) {
        int ax = minx + maxx;   /* xx -> ax - xx */
        uint8_t *h = calloc((size_t)S * S, 1);
        for (int yy = 0; yy < S; yy++) for (int xx = 0; xx < S; xx++) { int m = ax - xx; if (m >= 0 && m < S) h[(size_t)yy * S + m] = g[(size_t)yy * S + xx]; }
        memcpy(g, h, (size_t)S * S); free(h);
        x = ax - x; if (d == 1) d = 3; else if (d == 3) d = 1;
    } else if (!strcmp(mode, "rotate")) {
        /* 90 degrees clockwise on screen about (cx, cy): (u, v) -> (-v, u) with u = x - cx, v = y - cy */
        uint8_t *h = calloc((size_t)S * S, 1);
        for (int yy = miny; yy <= maxy; yy++) for (int xx = minx; xx <= maxx; xx++) {
            double u = xx - cx, v = yy - cy; int nx = (int)lround(cx - v), ny = (int)lround(cy + u);
            if (nx > 0 && ny > 0 && nx < S - 1 && ny < S - 1) h[(size_t)ny * S + nx] = g[(size_t)yy * S + xx]; }
        memcpy(g, h, (size_t)S * S); free(h);
        double u = x - cx, v = y - cy; x = (int)lround(cx - v); y = (int)lround(cy + u); d = (d + 1) & 3;
    } else if (!strcmp(mode, "shuffle")) {
        for (int ring = 0; ring < 200; ring++) {
            static size_t idx[1 << 20]; int m = 0;
            for (int yy = miny; yy <= maxy; yy++) for (int xx = minx; xx <= maxx; xx++) {
                size_t i = (size_t)yy * S + xx;
                if (seen[i] && (int)hypot(xx - cx, yy - cy) == ring) idx[m++] = i; }
            for (int a = m - 1; a > 0; a--) { int b = (int)(rnd() % (uint64_t)(a + 1)); uint8_t tmp = g[idx[a]]; g[idx[a]] = g[idx[b]]; g[idx[b]] = tmp; }
        }
    } else if (strcmp(mode, "none")) { fprintf(stderr, "bad mode\n"); return 2; }

    printf("# %s T=%lld mode=%s box before %dx%d; columns: window end (steps after T), winding per 1000 steps in window, box w h\n",
           r, T, mode, maxx - minx + 1, maxy - miny + 1);
    double prev = NAN, theta = 0, wstart = 0; long long tstart = 0, next = 1000;
    int bx0 = minx, bx1 = maxx, by0 = miny, by1 = maxy;
    for (long long t = 1; t <= D; t++) {
        size_t i = (size_t)y * S + x; int k = g[i];
        d = (d + tu[k]) & 3; g[i] = (uint8_t)((k + 1) % n); x += DX[d]; y += DY[d];
        if (x <= 0 || y <= 0 || x >= S - 1 || y >= S - 1) { printf("# edge at %lld\n", t); return 0; }
        if (x < bx0) bx0 = x; if (x > bx1) bx1 = x; if (y < by0) by0 = y; if (y > by1) by1 = y;
        double rx = x - cx, ry = y - cy;
        if (hypot(rx, ry) > 1.5) { double a = atan2(ry, rx);
            if (!isnan(prev)) { double da = a - prev; while (da > M_PI) da -= 2 * M_PI; while (da < -M_PI) da += 2 * M_PI; theta += da; }
            prev = a; }
        if (t == next) {
            printf("%10lld %+9.2f %5d %5d\n", t, (theta - wstart) / (2 * M_PI) / (double)(t - tstart) * 1000, bx1 - bx0 + 1, by1 - by0 + 1);
            wstart = theta; tstart = t; next *= 2;
        }
    }
    return 0;
}
