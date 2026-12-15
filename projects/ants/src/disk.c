/*
 * disk.c - does lattice phase matter on the family's own disk?
 *
 * Ant A starts on a blank grid (all colour 0) at the centre heading north and runs T1
 * steps, growing a disk. Then A is removed and a second ant B runs T2 steps on that
 * field from a chosen position and heading. B's phase is (x + y + [heading horizontal])
 * mod 2; A's phase is 0.
 *
 * Arms (one line each):
 *   resume+h : B at A(T1), heading A's heading + h quarter-turns (h = 0..3).
 *              h = 0 is just A continuing. h odd flips the phase.
 *   at(dx,dy,d) : B at A's disk centre + (dx,dy), heading d (0=N,1=E,2=S,3=W).
 *
 * Per arm, at log-spaced checkpoints of B's time t:
 *   w,h of the union box (A's disk plus B's path), B's own path box,
 *   rms distance of B from A's centre over the last chunk, fraction of steps in the
 *   chunk spent outside A's box at T1, and winding rate (turns per 1000 steps) about
 *   A's centre over the chunk.
 *
 * Env: FAC=f checkpoint spacing factor (default 10); FLIP=t, FLIPH=h: at B's step t, turn B by
 *      h more quarter-turns (h odd flips its phase again); DUMP=prefix writes each arm's final field as PGM.
 *
 * Usage: disk RULE T1 T2 [list of arms: r0 r1 r2 r3 c:dx,dy,d ...]
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#define S 4096
static const int DX[4] = {0, 1, 0, -1}, DY[4] = {-1, 0, 1, 0};
int main(int argc, char **argv) {
    if (argc < 5) { fprintf(stderr, "usage: disk RULE T1 T2 arms...\n"); return 1; }
    const char *r = argv[1]; int n = (int)strlen(r);
    long long T1 = atoll(argv[2]), T2 = atoll(argv[3]);
    int tu[16]; for (int i = 0; i < n; i++) tu[i] = r[i] == 'L' ? 3 : 1;
    uint8_t *g0 = calloc((size_t)S * S, 1), *g = malloc((size_t)S * S);
    int x = S / 2, y = S / 2, d = 0, ax0 = x, ax1 = x, ay0 = y, ay1 = y;
    double sx = 0, sy = 0;
    for (long long t = 1; t <= T1; t++) {
        size_t i = (size_t)y * S + x; int k = g0[i]; d = (d + tu[k]) & 3; g0[i] = (uint8_t)((k + 1) % n);
        x += DX[d]; y += DY[d];
        if (x < ax0) ax0 = x; if (x > ax1) ax1 = x; if (y < ay0) ay0 = y; if (y > ay1) ay1 = y;
        sx += x; sy += y;
    }
    double cx = sx / T1, cy = sy / T1; /* visit-weighted centre of A */
    long long c4A = 0; for (size_t i = 0; i < (size_t)S * S; i++) c4A += g0[i] == n - 1;
    long long flip = getenv("FLIP") ? atoll(getenv("FLIP")) : -1; int fliph = getenv("FLIPH") ? atoi(getenv("FLIPH")) : 1;
    double fac = getenv("FAC") ? atof(getenv("FAC")) : 10;
    int Ax = x, Ay = y, Ad = d;
    printf("A: T1=%lld box %dx%d [%d..%d]x[%d..%d] centre (%.2f,%.2f) end (%d,%d) heading %d phase %d\n",
           T1, ax1 - ax0 + 1, ay1 - ay0 + 1, ax0 - S / 2, ax1 - S / 2, ay0 - S / 2, ay1 - S / 2,
           cx - S / 2, cy - S / 2, Ax - S / 2, Ay - S / 2, Ad, ((Ax + Ay) + (Ad & 1)) & 1);
    /* colour histogram of A's box */
    { long long hc[16] = {0}, tot = 0; for (int yy = ay0; yy <= ay1; yy++) for (int xx = ax0; xx <= ax1; xx++) { hc[g0[(size_t)yy * S + xx]]++; tot++; }
      printf("A: %lld cells of colour %d. A box colours:", c4A, n - 1); for (int k = 0; k < n; k++) printf(" %.3f", (double)hc[k] / tot); printf("\n"); }
    for (int a = 4; a < argc; a++) {
        memcpy(g, g0, (size_t)S * S);
        int bx, by, bd; char lab[64];
        if (argv[a][0] == 'r') { int h = atoi(argv[a] + 1); bx = Ax; by = Ay; bd = (Ad + h) & 3; snprintf(lab, sizeof lab, "resume+%d", h); }
        else { int dx, dy, dd; if (sscanf(argv[a], "c:%d,%d,%d", &dx, &dy, &dd) != 3) { fprintf(stderr, "bad arm %s\n", argv[a]); continue; }
            bx = (int)lround(cx) + dx; by = (int)lround(cy) + dy; bd = dd & 3; snprintf(lab, sizeof lab, "at(%d,%d,%d)", dx, dy, dd); }
        int ph = ((bx + by) + (bd & 1)) & 1;
        printf("ARM %s start (%d,%d) heading %d phase %d\n", lab, bx - S / 2, by - S / 2, bd, ph);
        double mxc[24] = {0}, myc[24] = {0}; int ux0 = 0, ux1 = 0, uy0 = 0, uy1 = 0;
        for (int pass = 0; pass < 2; pass++) {
        if (pass) memcpy(g, g0, (size_t)S * S);
        x = bx; y = by; d = bd; int c = 0;
        ux0 = ax0; ux1 = ax1; uy0 = ay0; uy1 = ay1; int bx0 = x, bx1 = x, by0 = y, by1 = y;
        double ox = pass ? mxc[0] : cx, oy = pass ? myc[0] : cy;
        double ang = atan2(y - oy, x - ox), wsum = 0, r2 = 0, r2a = 0, sxx = 0, syy = 0; long long out = 0, cnt = 0;
        long long next = 1000, c4 = c4A;
        for (long long t = 1; t <= T2; t++) {
            if (t == flip) d = (d + fliph) & 3;
            size_t i = (size_t)y * S + x; int k = g[i]; d = (d + tu[k]) & 3; g[i] = (uint8_t)((k + 1) % n);
            if (k == n - 2) c4++; else if (k == n - 1) c4--;
            x += DX[d]; y += DY[d];
            if (x <= 0 || y <= 0 || x >= S - 1 || y >= S - 1) { printf("  EDGE at %lld\n", t); break; }
            sxx += x; syy += y; cnt++;
            if (pass) {
                if (x < ux0) ux0 = x; if (x > ux1) ux1 = x; if (y < uy0) uy0 = y; if (y > uy1) uy1 = y;
                if (x < bx0) bx0 = x; if (x > bx1) bx1 = x; if (y < by0) by0 = y; if (y > by1) by1 = y;
                double dxx = x - ox, dyy = y - oy, na = atan2(dyy, dxx), da = na - ang;
                if (da > M_PI) da -= 2 * M_PI; if (da < -M_PI) da += 2 * M_PI; wsum += da; ang = na;
                r2 += dxx * dxx + dyy * dyy; r2a += (x - cx) * (x - cx) + (y - cy) * (y - cy);
                if (x < ax0 || x > ax1 || y < ay0 || y > ay1) out++;
            }
            if (t == next || t == T2) {
                if (!pass) { mxc[c] = sxx / cnt; myc[c] = syy / cnt; }
                else printf("  t=%-10lld union %4dx%-4d own %4dx%-4d ctr (%+6.1f,%+6.1f) rms/own %5.1f rms/A %5.1f out %.3f wind/1k %+6.2f c%d %lld\n", t,
                       ux1 - ux0 + 1, uy1 - uy0 + 1, bx1 - bx0 + 1, by1 - by0 + 1, mxc[c] - cx, myc[c] - cy, sqrt(r2 / cnt), sqrt(r2a / cnt),
                       (double)out / cnt, wsum / (2 * M_PI) / cnt * 1000, n - 1, c4);
                c++; wsum = 0; r2 = 0; r2a = 0; sxx = 0; syy = 0; out = 0; cnt = 0; next = (long long)(next * fac); if (next > T2) next = T2;
                if (pass) { ox = mxc[c]; oy = myc[c]; ang = atan2(y - oy, x - ox); }
            }
        }
        }
        if (getenv("DUMP")) { char fn[256]; snprintf(fn, sizeof fn, "%s-%s.pgm", getenv("DUMP"), lab); FILE *f = fopen(fn, "wb");
            int x0 = ux0 - 2, y0 = uy0 - 2, W = ux1 - ux0 + 5, H = uy1 - uy0 + 5; fprintf(f, "P5 %d %d 255\n", W, H);
            for (int yy = y0; yy < y0 + H; yy++) for (int xx = x0; xx < x0 + W; xx++) fputc(g[(size_t)yy * S + xx], f); fclose(f); }
        fflush(stdout);
    }
    return 0;
}
