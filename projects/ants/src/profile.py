"""Radial profile of per-cell visit counts.

Usage: python3 src/profile.py RULE STEPS [RULE STEPS ...]

Runs src/area for each rule, then bins the visit-count map by distance from
the visit-weighted centre. Prints per-bin mean visits and a fitted decay:
the slope of log2(mean visits) against radius over the middle of the disk.
A slope of -1 means visits halve for every cell further out.
"""
import os
import subprocess
import sys
import tempfile

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))


def visits(rule, steps):
    with tempfile.TemporaryDirectory() as tmp:
        path = os.path.join(tmp, "v.txt")
        subprocess.run([os.path.join(HERE, "area"), rule, str(steps), path],
                       check=True, stdout=subprocess.DEVNULL)
        with open(path) as f:
            f.readline()
            return np.loadtxt(f, ndmin=2)


def profile(V):
    yy, xx = np.indices(V.shape)
    cy = (yy * V).sum() / V.sum()
    cx = (xx * V).sum() / V.sum()
    r = np.hypot(yy - cy, xx - cx)
    rmax = r[V > 0].max()
    bins = []
    for lo in np.arange(0, rmax + 1, 1.0):
        m = (r >= lo) & (r < lo + 1) & (V > 0)
        if m.sum():
            bins.append((lo, int(m.sum()), V[m].mean()))
    return bins, rmax


def decay(bins, rmax):
    # middle of the disk: skip the core (r < 2) and the ragged rim (outer 25%)
    pts = [(lo, np.log2(v)) for lo, n, v in bins if 2 <= lo <= 0.75 * rmax]
    if len(pts) < 3:
        return float("nan")
    x, y = np.array(pts).T
    return np.polyfit(x, y, 1)[0]


def main(argv):
    if len(argv) < 2 or len(argv) % 2:
        print(__doc__)
        return 2
    for rule, steps in zip(argv[::2], argv[1::2]):
        V = visits(rule, int(float(steps)))
        bins, rmax = profile(V)
        k = decay(bins, rmax)
        print(f"{rule:12s} steps={float(steps):.0e} visited={int((V > 0).sum()):6d} "
              f"rmax={rmax:6.1f} slope(log2 visits per cell)={k:+.3f}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
