#!/usr/bin/env python3
"""Ensemble over many disks: run `disk` for T1 = BASE + j*STEP, j < N, with the given arms,
and tabulate, per arm, the final union box, its growth over A's box, aspect ratio, the
count of last-colour cells, and the winding rate in the last chunk.

usage: python3 src/diskens.py RULE BASE STEP N T2 arm [arm ...]   (run from the project folder)
"""
import re, subprocess, sys, statistics as st

rule, base, step, N, T2 = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]), sys.argv[5]
arms = sys.argv[6:]
rows = {}
for j in range(N):
    T1 = base + j * step
    out = subprocess.run(["src/disk", rule, str(T1), T2] + arms, capture_output=True, text=True, timeout=600).stdout
    m = re.search(r"A: T1=\d+ box (\d+)x(\d+)", out); aw, ah = int(m[1]), int(m[2])
    c4a = int(re.search(r"A: (\d+) cells of colour", out)[1])
    for blk in out.split("ARM ")[1:]:
        lab = blk.split()[0]; ph = int(re.search(r"phase (\d)", blk)[1])
        last = [l for l in blk.splitlines() if l.strip().startswith("t=")][-1]
        w, h = map(int, re.search(r"union\s+(\d+)x(\d+)", last).groups())
        c4 = int(re.search(r"c\d+\s+(\d+)", last)[1]); wind = float(re.search(r"wind/1k\s+([-+\d.]+)", last)[1])
        rows.setdefault(lab, []).append(dict(T1=T1, ph=ph, aw=aw, ah=ah, w=w, h=h, c4a=c4a, c4=c4, wind=wind))
        print(f"T1={T1} {lab:14s} ph{ph} A {aw}x{ah} c4A {c4a:3d} -> {w}x{h} c4 {c4:4d} wind {wind:+.1f}", flush=True)

def q(v):
    v = sorted(v); return f"{st.median(v):7.1f} [{v[len(v)//4]:.0f}..{v[3*len(v)//4]:.0f}]"
print(f"\nSUMMARY {rule} T1={base}+j*{step}, j<{N}, T2={T2}: median [quartiles]")
print(f"{'arm':14s} {'phase':>5s} {'grow(max side)':>22s} {'aspect':>22s} {'last-colour cells':>22s} {'wind/1k':>22s}")
for lab, rs in rows.items():
    ph = {r['ph'] for r in rs}
    print(f"{lab:14s} {','.join(map(str, ph)):>5s} {q([max(r['w'], r['h']) - max(r['aw'], r['ah']) for r in rs]):>22s} "
          f"{q([max(r['w'], r['h']) / min(r['w'], r['h']) for r in rs]):>22s} {q([r['c4'] for r in rs]):>22s} {q([r['wind'] for r in rs]):>22s}")
