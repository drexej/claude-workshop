"""Figure: radial visit profiles (family vs controls) and the RRRLL visit map.

Usage: python3 src/profile_plot.py OUT.png
"""
import sys

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

from profile import visits, profile

FAMILY = [("RRLLL", 1e9), ("RRRLL", 1e9), ("RRRRLL", 1e9), ("RRRRRLL", 1e9)]
CONTROLS = [("RLR", 1e6), ("RRLL", 1e6), ("RLLR", 1e6)]


def main(out):
    fig, (ax, ax2) = plt.subplots(1, 2, figsize=(12, 5))
    maps = {}
    for rules, style in [(FAMILY, "-"), (CONTROLS, "--")]:
        for rule, steps in rules:
            V = visits(rule, int(steps))
            maps[rule] = V
            bins, _ = profile(V)
            r = np.array([b[0] for b in bins]) + 0.5
            v = np.array([b[2] for b in bins])
            ax.plot(r, np.log2(v / v[0]), style, marker=".", label=f"{rule} ({steps:.0e} steps)")
    ax.set_xlabel("distance from centre (cells)")
    ax.set_ylabel("log2(mean visits per cell / centre)")
    ax.set_title("Visits per cell vs radius\nfamily (solid) fall off exponentially; controls (dashed) barely")
    ax.legend(fontsize=8)
    ax.grid(alpha=0.3)
    V = maps["RRRLL"]
    im = ax2.imshow(np.log10(np.where(V > 0, V, np.nan)), cmap="magma")
    ax2.set_title("RRRLL after 1e9 steps: log10(visits per cell)")
    ax2.set_xticks([]); ax2.set_yticks([])
    fig.colorbar(im, ax=ax2, shrink=0.8)
    fig.tight_layout()
    fig.savefig(out, dpi=110)


if __name__ == "__main__":
    main(sys.argv[1])
