"""Picture of the orbit: RRRLL's colour field after T steps, with the ant's
next W steps drawn on top (colour = time). Writes images/RRRLL-orbit.png.

Usage: python3 src/orbit_plot.py [RULE] [T] [W]
"""
import sys
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

rule = sys.argv[1] if len(sys.argv) > 1 else "RRRLL"
T = int(float(sys.argv[2])) if len(sys.argv) > 2 else 2_000_000
W = int(sys.argv[3]) if len(sys.argv) > 3 else 400
n = len(rule)
turn = [1 if c == "R" else 3 for c in rule]
DX, DY = (0, 1, 0, -1), (-1, 0, 1, 0)
S = 256
g = np.zeros((S, S), dtype=np.int8).tolist()
x = y = S // 2
d = 0
for t in range(T):
    k = g[y][x]; d = (d + turn[k]) & 3; g[y][x] = (k + 1) % n; x += DX[d]; y += DY[d]
grid = np.array(g)
path = [(x, y)]
gg = [row[:] for row in g]
for t in range(W):
    k = gg[y][x]; d = (d + turn[k]) & 3; gg[y][x] = (k + 1) % n; x += DX[d]; y += DY[d]
    path.append((x, y))
ys, xs = np.nonzero(grid)
pad = 3
x0, x1, y0, y1 = xs.min() - pad, xs.max() + pad, ys.min() - pad, ys.max() + pad
fig, axes = plt.subplots(1, 2, figsize=(12, 6))
cmap = plt.get_cmap("Greys", n)
for ax, sub in zip(axes, [(0, W // 8), (0, W)]):
    ax.imshow(grid[y0:y1, x0:x1], cmap=cmap, vmin=0, vmax=n - 1, origin="upper")
    P = np.array(path[sub[0]:sub[1] + 1], dtype=float) - [x0, y0]
    for i in range(len(P) - 1):
        ax.plot(P[i:i + 2, 0], P[i:i + 2, 1], color=plt.cm.plasma(i / max(1, len(P) - 2)), lw=1.4)
    ax.plot(*P[0], "o", color="cyan", ms=6)
    ax.set_title(f"{rule}: steps {T:,}+{sub[0]}..{sub[1]} (cyan = start, purple→yellow = time)", fontsize=9)
    ax.set_xticks([]); ax.set_yticks([])
fig.tight_layout()
out = f"images/{rule}-orbit.png"
fig.savefig(out, dpi=110)
print(out)
