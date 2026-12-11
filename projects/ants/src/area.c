/*
 * area.c - count distinct visited cells over time, and per-cell visit counts.
 *
 * Prints "t N" each time the ant enters a cell for the first time (N = number
 * of distinct cells visited so far). At the end, if a map file is given, writes
 * the visit-count map as text: header "W H minx miny" then H rows of
 * space-separated counts, for the bounding box.
 *
 * Usage: area RULE MAXSTEPS [visits.txt]
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SIZE 2048
static const int DX[4] = {0, 1, 0, -1};
static const int DY[4] = {-1, 0, 1, 0};

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: area RULE MAXSTEPS [visits.txt]\n"); return 2; }
    const char *rule = argv[1];
    int n = (int)strlen(rule);
    long long maxsteps = atoll(argv[2]);
    int turn[256]; uint8_t next[256];
    for (int i = 0; i < n; i++) {
        turn[i] = rule[i] == 'L' ? 3 : rule[i] == 'R' ? 1 : rule[i] == 'U' ? 2 : 0;
        next[i] = (uint8_t)((i + 1) % n);
    }
    uint8_t *grid = calloc((size_t)SIZE * SIZE, 1);
    uint32_t *visits = calloc((size_t)SIZE * SIZE, sizeof(uint32_t));
    int x = SIZE / 2, y = SIZE / 2, d = 0;
    int minx = x, maxx = x, miny = y, maxy = y;
    long long N = 0;
    for (long long t = 1; t <= maxsteps; t++) {
        size_t i = (size_t)y * SIZE + x;
        uint8_t c = grid[i];
        if (visits[i]++ == 0) { N++; printf("%lld %lld\n", t, N); }
        d = (d + turn[c]) & 3;
        grid[i] = next[c];
        x += DX[d]; y += DY[d];
        if (x < minx) minx = x; else if (x > maxx) maxx = x;
        if (y < miny) miny = y; else if (y > maxy) maxy = y;
        if (x <= 0 || y <= 0 || x >= SIZE - 1 || y >= SIZE - 1) { printf("# edge\n"); break; }
    }
    if (argc > 3) {
        FILE *f = fopen(argv[3], "w");
        fprintf(f, "%d %d %d %d\n", maxx - minx + 1, maxy - miny + 1, minx, miny);
        for (int yy = miny; yy <= maxy; yy++) {
            for (int xx = minx; xx <= maxx; xx++)
                fprintf(f, "%u%c", visits[(size_t)yy * SIZE + xx], xx == maxx ? '\n' : ' ');
        }
        fclose(f);
    }
    return 0;
}
