/*
 * wind.c - does the ant really orbit the centre, or only loop locally?
 *
 * Tracks the unwrapped polar angle of the ant around the visit-weighted
 * centre and prints it (in turns) at log-spaced times, along with a running
 * average of radius. A true orbit makes the angle grow linearly in t. Small
 * local loops in a density gradient give a nonzero *mean tangential velocity*
 * (as in a magnetization current) but no steady winding.
 * Steps where the ant is within 1.5 cells of the centre are skipped for the
 * angle (the angle is ill-defined there); the jump across is unwrapped.
 *
 * Usage: wind RULE STEPS [R0=1.5]
 * Only positions farther than R0 from the centre update the angle, so a larger
 * R0 ignores spins around the middle and measures orbits at radius > R0.
 * Also prints the fraction of steps spent beyond R0.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#define S 2048
static const int DX[4] = {0, 1, 0, -1}, DY[4] = {-1, 0, 1, 0};
int main(int argc, char **argv) {
    const char *r = argv[1]; int n = (int)strlen(r); long long T = atoll(argv[2]);
    int tu[16]; for (int i = 0; i < n; i++) tu[i] = r[i] == 'L' ? 3 : 1;
    uint8_t *g = calloc((size_t)S * S, 1);
    double sx = 0, sy = 0;
    { int X = S / 2, Y = S / 2, D = 0;
      for (long long t = 0; t < T; t++) { size_t i = (size_t)Y * S + X; int k = g[i]; D = (D + tu[k]) & 3; g[i] = (uint8_t)((k + 1) % n); X += DX[D]; Y += DY[D]; sx += X; sy += Y;
          if (X <= 0 || Y <= 0 || X >= S - 1 || Y >= S - 1) { printf("# edge\n"); return 1; } } }
    double cx = sx / T, cy = sy / T; memset(g, 0, (size_t)S * S);
    int x = S / 2, y = S / 2, d = 0;
    double R0 = argc > 3 ? atof(argv[3]) : 1.5; long long out = 0;
    double prev = NAN, theta = 0; long long next = 1000;
    printf("# %s R0=%.1f: t, winding (turns; + = clockwise on screen), winding/t*1e3, fraction of steps beyond R0\n", r, R0);
    for (long long t = 1; t <= T; t++) {
        size_t i = (size_t)y * S + x; int k = g[i]; d = (d + tu[k]) & 3; g[i] = (uint8_t)((k + 1) % n); x += DX[d]; y += DY[d];
        double rx = x - cx, ry = y - cy;
        if (hypot(rx, ry) > R0) { out++;
            double a = atan2(ry, rx);   /* screen coords: y down, so increasing atan2 = clockwise on screen */
            if (!isnan(prev)) { double da = a - prev; while (da > M_PI) da -= 2 * M_PI; while (da < -M_PI) da += 2 * M_PI; theta += da; }
            prev = a;
        }
        if (t == next) { printf("%12lld %12.1f %9.3f %7.4f\n", t, theta / (2 * M_PI), theta / (2 * M_PI) / t * 1e3, (double)out / t); next *= 2; }
    }
    return 0;
}
