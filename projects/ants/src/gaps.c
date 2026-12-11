/*
 * gaps.c - how long a cell waits between visits, split by the color it has
 * when the ant returns. For each color c, prints the number of returns and
 * the median and mean gap (steps since the previous visit to that cell).
 * Only returns after step MAXSTEPS/10 are counted, to skip the early phase.
 *
 * Usage: gaps RULE MAXSTEPS
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SIZE 2048
#define NB 64   /* log2 histogram buckets */
static const int DX[4] = {0, 1, 0, -1};
static const int DY[4] = {-1, 0, 1, 0};

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: gaps RULE MAXSTEPS\n"); return 2; }
    const char *rule = argv[1];
    int n = (int)strlen(rule);
    long long maxsteps = atoll(argv[2]);
    int turn[256]; uint8_t next[256];
    for (int i = 0; i < n; i++) {
        turn[i] = rule[i] == 'L' ? 3 : rule[i] == 'R' ? 1 : rule[i] == 'U' ? 2 : 0;
        next[i] = (uint8_t)((i + 1) % n);
    }
    uint8_t *grid = calloc((size_t)SIZE * SIZE, 1);
    long long *last = calloc((size_t)SIZE * SIZE, sizeof(long long));
    static long long hist[256][NB];
    static double sum[256];
    static long long cnt[256];
    int x = SIZE / 2, y = SIZE / 2, d = 0;
    long long t0 = maxsteps / 10;
    for (long long t = 1; t <= maxsteps; t++) {
        size_t i = (size_t)y * SIZE + x;
        uint8_t c = grid[i];
        if (last[i] && t > t0) {
            long long g = t - last[i];
            int b = 0; while ((1LL << (b + 1)) <= g && b < NB - 1) b++;
            hist[c][b]++; sum[c] += (double)g; cnt[c]++;
        }
        last[i] = t;
        d = (d + turn[c]) & 3;
        grid[i] = next[c];
        x += DX[d]; y += DY[d];
        if (x <= 0 || y <= 0 || x >= SIZE - 1 || y >= SIZE - 1) { printf("# edge\n"); break; }
    }
    printf("color  returns  median_gap(<=)  mean_gap\n");
    for (int c = 0; c < n; c++) {
        long long half = cnt[c] / 2, acc = 0; int med = 0;
        for (int b = 0; b < NB; b++) { acc += hist[c][b]; if (acc > half) { med = b; break; } }
        printf("%5d %9lld %15lld %10.1f\n", c, cnt[c], 1LL << (med + 1), cnt[c] ? sum[c] / cnt[c] : 0.0);
    }
    return 0;
}
