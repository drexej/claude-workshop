/*
 * grow.c - track how an ant's bounding box grows, with no history kept,
 * so it can run for billions of steps. Prints "t width height" every time
 * the bounding box expands.
 *
 * Usage: grow RULE MAXSTEPS
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SIZE 4096
static const int DX[4] = {0, 1, 0, -1};
static const int DY[4] = {-1, 0, 1, 0};

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: grow RULE MAXSTEPS\n"); return 2; }
    const char *rule = argv[1];
    int n = (int)strlen(rule);
    long long maxsteps = atoll(argv[2]);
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
            printf("%lld %d %d\n", t, maxx - minx + 1, maxy - miny + 1);
            if (x <= 0 || y <= 0 || x >= SIZE - 1 || y >= SIZE - 1) { printf("# edge\n"); break; }
        }
    }
    return 0;
}
