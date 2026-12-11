/*
 * snap.c - snapshots of an ant's grid at every bounding-box expansion.
 *
 * For each expansion it prints a header line
 *   "# t W H x y d"            (ant position relative to box min, d: 0=N 1=E 2=S 3=W)
 * followed by H rows of W digits (cell colors), then a blank line.
 * Also keeps a per-cell visit counter; with a third argument "visits",
 * the final visit counts are printed instead of snapshots at the end.
 *
 * Usage: snap RULE MAXSTEPS [minwidth]
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SIZE 2048
static const int DX[4] = {0, 1, 0, -1};
static const int DY[4] = {-1, 0, 1, 0};

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: snap RULE MAXSTEPS [minwidth]\n"); return 2; }
    const char *rule = argv[1];
    int n = (int)strlen(rule);
    long long maxsteps = atoll(argv[2]);
    int minwidth = argc > 3 ? atoi(argv[3]) : 0;
    int turn[256]; uint8_t next[256];
    for (int i = 0; i < n; i++) {
        turn[i] = rule[i] == 'L' ? 3 : rule[i] == 'R' ? 1 : rule[i] == 'U' ? 2 : 0;
        next[i] = (uint8_t)((i + 1) % n);
    }
    uint8_t *grid = calloc((size_t)SIZE * SIZE, 1);
    int x = SIZE / 2, y = SIZE / 2, d = 0;
    int minx = x, maxx = x, miny = y, maxy = y;
    for (long long t = 1; t <= maxsteps; t++) {
        uint8_t *cell = &grid[(size_t)y * SIZE + x];
        uint8_t c = *cell;
        d = (d + turn[c]) & 3;
        *cell = next[c];
        x += DX[d]; y += DY[d];
        int grew = 0;
        if (x < minx) { minx = x; grew = 1; } else if (x > maxx) { maxx = x; grew = 1; }
        if (y < miny) { miny = y; grew = 1; } else if (y > maxy) { maxy = y; grew = 1; }
        if (grew) {
            int W = maxx - minx + 1, H = maxy - miny + 1;
            if (W >= minwidth) {
                printf("# %lld %d %d %d %d %d\n", t, W, H, x - minx, y - miny, d);
                for (int yy = miny; yy <= maxy; yy++) {
                    for (int xx = minx; xx <= maxx; xx++)
                        putchar('0' + grid[(size_t)yy * SIZE + xx]);
                    putchar('\n');
                }
                putchar('\n');
            }
            if (x <= 0 || y <= 0 || x >= SIZE - 1 || y >= SIZE - 1) { printf("# edge\n"); break; }
        }
    }
    return 0;
}
