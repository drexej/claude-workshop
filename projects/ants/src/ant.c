/*
 * ant.c - simulate a multi-color Langton's ant and detect highways.
 *
 * Rule string: one letter per color, L or R (also N = no turn, U = u-turn).
 * The ant reads the color c of its cell, turns per rule[c], sets the cell
 * to (c+1) mod n, then steps forward. Grid starts all color 0.
 *
 * Highway detection: the sequence of turns taken is recorded (so rules
 * with identical motion, like RL and RLRL, get identical results). Periodically
 * we look for the smallest period P such that the recent history is
 * P-periodic for at least max(4P, MINRUN) steps and the ant's net
 * displacement over one period is nonzero, and the bounding box grew within
 * the last two periods, and the periodic stretch has carried the ant at least
 * twice the size the pattern had when the stretch began. (The last two rules
 * reject long walks along the straight sides of square-building patterns.) We then scan back to find the
 * step at which the periodic regime began (the onset).
 *
 * Usage: ant RULE MAXSTEPS [dump.pgm]
 * Output: one JSON line on stdout.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SIZE 8192
#define MINRUN 4096
#define CHECK_EVERY 8192
#define PMAX 200000

static const int DX[4] = {0, 1, 0, -1};   /* N E S W */
static const int DY[4] = {-1, 0, 1, 0};

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: ant RULE MAXSTEPS [dump.pgm]\n"); return 2; }
    const char *rule = argv[1];
    int n = (int)strlen(rule);
    long long maxsteps = atoll(argv[2]);
    int turn[256];
    for (int i = 0; i < n; i++) {
        switch (rule[i]) {
            case 'L': turn[i] = 3; break;
            case 'R': turn[i] = 1; break;
            case 'N': turn[i] = 0; break;
            case 'U': turn[i] = 2; break;
            default: fprintf(stderr, "bad rule char %c\n", rule[i]); return 2;
        }
    }
    uint8_t next[256];
    for (int i = 0; i < n; i++) next[i] = (uint8_t)((i + 1) % n);

    uint8_t *grid = calloc((size_t)SIZE * SIZE, 1);
    uint8_t *hist = malloc((size_t)maxsteps + 1);   /* turn taken at step t */
    uint8_t *dirs = malloc((size_t)maxsteps + 1);   /* direction moved at step t */
    /* bounding-box extent at each checkpoint, to judge how big the pattern
       was when a periodic stretch began */
    int *snap = malloc(sizeof(int) * (size_t)(maxsteps / CHECK_EVERY + 2));
    snap[0] = 1;
    if (!grid || !hist || !dirs || !snap) { fprintf(stderr, "oom\n"); return 1; }

    int x = SIZE / 2, y = SIZE / 2, d = 0;
    int minx = x, maxx = x, miny = y, maxy = y;
    long long t = 0, ext_t = 0;   /* ext_t: last step the bounding box grew */
    const char *status = "budget";
    long long period = 0, onset = -1;
    int pdx = 0, pdy = 0;

    while (t < maxsteps) {
        uint8_t *cell = &grid[(size_t)y * SIZE + x];
        uint8_t c = *cell;
        hist[t] = (uint8_t)turn[c];
        d = (d + turn[c]) & 3;
        *cell = next[c];
        x += DX[d]; y += DY[d];
        dirs[t] = (uint8_t)d;
        t++;
        if (x < minx) { minx = x; ext_t = t; } else if (x > maxx) { maxx = x; ext_t = t; }
        if (y < miny) { miny = y; ext_t = t; } else if (y > maxy) { maxy = y; ext_t = t; }
        if (x <= 0 || y <= 0 || x >= SIZE - 1 || y >= SIZE - 1) { status = "edge"; break; }

        if ((t % CHECK_EVERY) == 0) {
            int ww = maxx - minx + 1, hh = maxy - miny + 1;
            snap[t / CHECK_EVERY] = ww > hh ? ww : hh;
            long long pmax = t / 4;
            if (pmax > PMAX) pmax = PMAX;
            for (long long P = 1; P <= pmax; P++) {
                long long need = 4 * P > MINRUN ? 4 * P : MINRUN;
                if (need + P > t) break;
                long long k;
                for (k = 1; k <= need; k++)
                    if (hist[t - k] != hist[t - k - P]) break;
                if (k <= need) continue;
                /* a real highway pushes into new ground every period; an ant
                   walking along a long straight edge it built earlier doesn't */
                if (t - ext_t > 2 * P) continue;
                /* displacement over the last period */
                int sx = 0, sy = 0;
                for (long long s = t - P; s < t; s++) { sx += DX[dirs[s]]; sy += DY[dirs[s]]; }
                if (sx == 0 && sy == 0) continue; /* not a highway (yet) */
                /* find onset: earliest j with hist[j..t) P-periodic */
                long long j = t - P - 1;
                while (j >= 0 && hist[j] == hist[j + P]) j--;
                /* the periodic stretch must carry the ant at least twice the
                   size the whole pattern had when it began; otherwise it may
                   just be a long walk along a side of a growing square */
                long long periods = (t - (j + 1)) / P;
                long long travel = periods * (llabs(sx) > llabs(sy) ? llabs(sx) : llabs(sy));
                int size0 = snap[(j + 1) / CHECK_EVERY];
                if (travel < 2LL * size0) break;   /* not yet; try again at a later checkpoint */
                onset = j + 1;
                period = P; pdx = sx; pdy = sy;
                status = "highway";
                break;
            }
            if (period) break;
        }
    }

    printf("{\"rule\":\"%s\",\"status\":\"%s\",\"steps\":%lld,\"period\":%lld,"
           "\"onset\":%lld,\"dx\":%d,\"dy\":%d,\"width\":%d,\"height\":%d}\n",
           rule, status, t, period, onset, pdx, pdy,
           maxx - minx + 1, maxy - miny + 1);

    if (argc >= 4) {
        FILE *f = fopen(argv[3], "wb");
        int w = maxx - minx + 1, h = maxy - miny + 1;
        fprintf(f, "P5\n%d %d\n255\n", w, h);
        for (int yy = miny; yy <= maxy; yy++)
            fwrite(&grid[(size_t)yy * SIZE + minx], 1, (size_t)w, f);
        fclose(f);
    }
    return 0;
}
