"""Draw a fold sequence as small multiples (SVG).

usage: python3 draw.py n "0 1 0 2 ..." out.svg [columns]

Each panel shows the polygon after one more fold: the original n-gon as a faint
outline, the current polygon filled, and the vertex just folded marked in red.
"""
import cmath, math, sys

def reflect(p, u, w):
    d = w - u
    return u + d * ((p - u) / d).conjugate()

def main():
    n = int(sys.argv[1])
    seq = [int(x) for x in sys.argv[2].split()]
    out = sys.argv[3]
    cols = int(sys.argv[4]) if len(sys.argv) > 4 else 6
    P = [cmath.exp(2j * math.pi * k / n) for k in range(n)]
    home = list(P)
    frames = [(list(P), None)]
    for i in seq:
        P[i] = reflect(P[i], P[i - 1], P[(i + 1) % n])
        frames.append((list(P), i))
    size, pad, r = 150, 12, 62
    rows = (len(frames) + cols - 1) // cols
    W, H = cols * size, rows * (size + 14)
    s = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" '
         f'viewBox="0 0 {W} {H}" font-family="sans-serif" font-size="11">',
         f'<rect width="{W}" height="{H}" fill="white"/>']
    for f, (Q, i) in enumerate(frames):
        cx = (f % cols) * size + size / 2
        cy = (f // cols) * (size + 14) + size / 2 + 4
        pt = lambda z: f"{cx + r * z.real:.2f},{cy - r * z.imag:.2f}"
        s.append(f'<polygon points="{" ".join(pt(z) for z in home)}" fill="none" stroke="#ccc" stroke-width="1"/>')
        s.append(f'<polygon points="{" ".join(pt(z) for z in Q)}" fill="#dbe8f5" stroke="#2a5a8a" stroke-width="1.2" stroke-linejoin="round"/>')
        if i is not None:
            x, y = pt(Q[i]).split(",")
            s.append(f'<circle cx="{x}" cy="{y}" r="2.8" fill="#c0392b"/>')
        label = "start" if i is None else f"{f}: fold {i}"
        s.append(f'<text x="{cx}" y="{cy + size / 2 + 4}" text-anchor="middle" fill="#444">{label}</text>')
    s.append('</svg>')
    open(out, "w").write("\n".join(s))

main()
