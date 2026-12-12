/*
 * loops.c - open up the "composite LL move" of the slow-growing family.
 *
 * For a rule whose last two letters are L (RRRLL, RRRRLL, ...), a cell's
 * first L is color n-2 and its second L is color n-1. Session 2 found the
 * second L usually follows the first within a few dozen steps. This tool
 * logs every such pair: the sequence of colors the ant reads from the first-L
 * visit up to (not including) the second-L visit, the gap, and the heading
 * the ant arrives with at each of the two visits.
 *
 * Two passes over the same deterministic run: pass 1 finds the visit-weighted
 * centre; pass 2 records loops and also the ant's radial change around them.
 *
 * Usage: loops RULE STEPS [top=30]
 * Prints: gap histogram, heading change histogram (arrival heading at the
 * second L minus arrival heading at the first L), the most common loop words,
 * and the mean change in the ant's distance from the centre over the loop
 * and over the following W steps, split by where the cell sits.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#define SIZE 2048
#define MAXW 32          /* longest loop word kept */
#define RING 4096        /* ring buffer of colors read and positions */
static const int DX[4] = {0, 1, 0, -1};   /* N E S W */
static const int DY[4] = {-1, 0, 1, 0};

typedef struct { char w[MAXW + 1]; long long cnt; double dturn[4]; } Word;
#define HT (1 << 21)
static Word *tab; static long long nused = 0, overflow = 0;
static uint64_t hashs(const char *s) { uint64_t h = 1469598103934665603ULL; while (*s) { h ^= (uint8_t)*s++; h *= 1099511628211ULL; } return h; }
static Word *lookup(const char *s) {
    uint64_t h = hashs(s) & (HT - 1);
    while (tab[h].cnt && strcmp(tab[h].w, s)) h = (h + 1) & (HT - 1);
    if (!tab[h].cnt) { if (nused > HT / 2) { overflow++; return NULL; } strcpy(tab[h].w, s); nused++; }
    return &tab[h];
}
static int cmpw(const void *a, const void *b) {
    long long x = ((const Word *)a)->cnt, y = ((const Word *)b)->cnt;
    return x < y ? 1 : x > y ? -1 : 0;
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: loops RULE STEPS [top]\n"); return 2; }
    const char *rule = argv[1];
    int n = (int)strlen(rule);
    long long steps = atoll(argv[2]);
    int top = argc > 3 ? atoi(argv[3]) : 30;
    int turn[256]; uint8_t next[256];
    for (int i = 0; i < n; i++) { turn[i] = rule[i] == 'L' ? 3 : rule[i] == 'R' ? 1 : rule[i] == 'U' ? 2 : 0; next[i] = (uint8_t)((i + 1) % n); }
    int cA = n - 2, cB = n - 1;   /* first L, second L */

    uint8_t *grid = calloc((size_t)SIZE * SIZE, 1);
    double sx = 0, sy = 0;
    /* pass 1: centre */
    { int x = SIZE / 2, y = SIZE / 2, d = 0;
      for (long long t = 0; t < steps; t++) {
          size_t i = (size_t)y * SIZE + x; uint8_t c = grid[i];
          d = (d + turn[c]) & 3; grid[i] = next[c]; x += DX[d]; y += DY[d];
          sx += x; sy += y;
          if (x <= 0 || y <= 0 || x >= SIZE - 1 || y >= SIZE - 1) { printf("# edge\n"); return 1; }
      } }
    double cx = sx / steps, cy = sy / steps;
    printf("# rule %s steps %lld centre offset (%.2f, %.2f)\n", rule, steps, cx - SIZE / 2, cy - SIZE / 2);

    memset(grid, 0, (size_t)SIZE * SIZE);
    long long *tA = calloc((size_t)SIZE * SIZE, sizeof(long long));
    uint8_t *hA = calloc((size_t)SIZE * SIZE, 1);
    tab = calloc(HT, sizeof(Word));
    static uint8_t ringc[RING]; static int ringx[RING], ringy[RING];
    long long gaph[64] = {0}; long long dh[4] = {0}; long long pairs = 0, longw = 0;
    /* radial change over the loop, binned by the cell's radius relative to
       the current radius of gyration-ish scale: we bin by absolute radius */
    #define RB 64
    static double drsum[RB]; static long long drcnt[RB];
    static double drall[RB]; static long long drallc[RB];
    int x = SIZE / 2, y = SIZE / 2, d = 0;
    long long t0 = steps / 10;
    for (long long t = 0; t < steps; t++) {
        size_t i = (size_t)y * SIZE + x; uint8_t c = grid[i];
        ringc[t & (RING - 1)] = c; ringx[t & (RING - 1)] = x; ringy[t & (RING - 1)] = y;
        int din = d;   /* heading the ant arrived with */
        if (c == cA) { tA[i] = t; hA[i] = (uint8_t)din; }
        else if (c == cB && tA[i] && t > t0) {
            long long g = t - tA[i];
            int b = 0; while ((1LL << (b + 1)) <= g && b < 62) b++;
            gaph[b]++; pairs++;
            int dd = (din - hA[i] + 4) & 3; dh[dd]++;
            double rc = hypot(x - cx, y - cy);
            /* radial change of the ant: position just before first-L visit
               is the cell itself; compare ant radius one step after the
               second-L move with one step after the first-L move */
            if (g < RING - 2) {
                if (g <= MAXW) {
                    char w[MAXW + 1];
                    for (long long k = 0; k < g; k++) w[k] = (char)('0' + ringc[(tA[i] + k) & (RING - 1)]);
                    w[g] = 0;
                    Word *wd = lookup(w); if (wd) { wd->cnt++; wd->dturn[dd] += 1; }
                } else longw++;
                int rb = (int)rc; if (rb >= RB) rb = RB - 1;
                /* ant's radius right after leaving on its first L vs right after
                   leaving on its second L: both exits are from the same cell */
                double r1 = hypot(ringx[(tA[i] + 1) & (RING - 1)] - cx, ringy[(tA[i] + 1) & (RING - 1)] - cy);
                int nd = (din + turn[c]) & 3;
                double r2 = hypot(x + DX[nd] - cx, y + DY[nd] - cy);
                drsum[rb] += r2 - r1; drcnt[rb]++;
            }
        }
        d = (d + turn[c]) & 3; grid[i] = next[c];
        if (t > t0) {   /* baseline: mean radial change per exit, by colour-agnostic step */
            double rr = hypot(x - cx, y - cy); int rb = (int)rr; if (rb >= RB) rb = RB - 1;
            double r2 = hypot(x + DX[d] - cx, y + DY[d] - cy);
            drall[rb] += r2 - rr; drallc[rb]++;
        }
        x += DX[d]; y += DY[d];
    }
    printf("# LL pairs counted (t > steps/10): %lld; with gap > %d: %lld\n", pairs, MAXW, longw);
    printf("# gap histogram (gap in [2^b, 2^(b+1)))\n");
    for (int b = 0; b < 40; b++) if (gaph[b]) printf("gap %8lld-%-8lld %10lld  %.3f\n", 1LL << b, (1LL << (b + 1)) - 1, gaph[b], (double)gaph[b] / pairs);
    const char *nm[4] = {"same", "right", "reverse", "left"};
    printf("# arrival heading at 2nd L relative to arrival heading at 1st L\n");
    for (int k = 0; k < 4; k++) printf("%-8s %10lld  %.3f\n", nm[k], dh[k], (double)dh[k] / pairs);
    printf("# exit-radius change (2nd-L exit minus 1st-L exit) by cell radius, and baseline per-step radial change\n");
    for (int b = 0; b < RB; b++) if (drcnt[b] > 50 || drallc[b] > 50)
        printf("r=%2d  LLpairs %9lld  mean dr %+.3f   | all steps %11lld mean dr %+.4f\n", b, drcnt[b], drcnt[b] ? drsum[b] / drcnt[b] : 0, drallc[b], drallc[b] ? drall[b] / drallc[b] : 0);
    /* top words */
    int m = 0; for (int h = 0; h < HT; h++) if (tab[h].cnt) tab[m++] = tab[h];
    qsort(tab, m, sizeof(Word), cmpw);
    printf("# words not tabulated (table full): %lld\n", overflow);
    printf("# %d distinct loop words (gap <= %d); top %d: count frac len word  [heading change dist]\n", m, MAXW, top);
    for (int k = 0; k < m && k < top; k++)
        printf("%9lld %.3f %2zu %-*s  [s%.0f r%.0f u%.0f l%.0f]\n", tab[k].cnt, (double)tab[k].cnt / pairs, strlen(tab[k].w), MAXW, tab[k].w,
               tab[k].dturn[0], tab[k].dturn[1], tab[k].dturn[2], tab[k].dturn[3]);
    return 0;
}
