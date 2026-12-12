/*
 * drift.c - where does the inward pull come from?
 *
 * For each step after STEPS/10, record the ant's radial change (distance from
 * the visit-weighted centre after the step minus before), binned by the
 * radius of the cell it stood on and by the color it read there. Also counts
 * how often each color is read per radius bin.
 *
 * A pure unbiased walk in the plane has mean radial change about +1/(2r).
 * The slow family shows a negative mean at every radius; this splits that
 * bias by color (that is, by which turn the ant took).
 *
 * Usage: drift RULE STEPS [binwidth=2]
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#define SIZE 2048
#define RB 40
#define NC 16
static const int DX[4] = {0, 1, 0, -1};
static const int DY[4] = {-1, 0, 1, 0};

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: drift RULE STEPS [binwidth]\n"); return 2; }
    const char *rule = argv[1];
    int n = (int)strlen(rule);
    long long steps = atoll(argv[2]);
    double bw = argc > 3 ? atof(argv[3]) : 2.0;
    int turn[NC]; uint8_t next[NC];
    for (int i = 0; i < n; i++) { turn[i] = rule[i] == 'L' ? 3 : rule[i] == 'R' ? 1 : rule[i] == 'U' ? 2 : 0; next[i] = (uint8_t)((i + 1) % n); }
    uint8_t *grid = calloc((size_t)SIZE * SIZE, 1);
    double sx = 0, sy = 0;
    { int x = SIZE / 2, y = SIZE / 2, d = 0;
      for (long long t = 0; t < steps; t++) {
          size_t i = (size_t)y * SIZE + x; uint8_t c = grid[i];
          d = (d + turn[c]) & 3; grid[i] = next[c]; x += DX[d]; y += DY[d]; sx += x; sy += y;
          if (x <= 0 || y <= 0 || x >= SIZE - 1 || y >= SIZE - 1) { printf("# edge\n"); return 1; }
      } }
    double cx = sx / steps, cy = sy / steps;
    memset(grid, 0, (size_t)SIZE * SIZE);
    static double sum[RB][NC]; static long long cnt[RB][NC];
    int x = SIZE / 2, y = SIZE / 2, d = 0;
    long long t0 = steps / 10;
    for (long long t = 0; t < steps; t++) {
        size_t i = (size_t)y * SIZE + x; uint8_t c = grid[i];
        d = (d + turn[c]) & 3; grid[i] = next[c];
        int nx = x + DX[d], ny = y + DY[d];
        if (t > t0) {
            double r0 = hypot(x - cx, y - cy), r1 = hypot(nx - cx, ny - cy);
            int b = (int)(r0 / bw); if (b >= RB) b = RB - 1;
            sum[b][c] += r1 - r0; cnt[b][c]++;
        }
        x = nx; y = ny;
    }
    printf("# %s %lld steps, bin width %.1f. Per bin: visits, mean dr all colors, then per color: share of visits / mean dr\n", rule, steps, bw);
    printf("%-7s %11s %8s", "r", "visits", "dr");
    for (int c = 0; c < n; c++) printf("   c%d(%c) share   dr  ", c, rule[c]);
    printf("\n");
    for (int b = 0; b < RB; b++) {
        long long tot = 0; double s = 0;
        for (int c = 0; c < n; c++) { tot += cnt[b][c]; s += sum[b][c]; }
        if (tot < 200) continue;
        printf("%3.0f-%-3.0f %11lld %+8.4f", b * bw, (b + 1) * bw, tot, s / tot);
        for (int c = 0; c < n; c++) printf("   %5.3f %+8.5f   ", (double)cnt[b][c] / tot, cnt[b][c] ? sum[b][c] / cnt[b][c] : 0);
        printf("\n");
    }
    return 0;
}
