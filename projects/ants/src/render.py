"""Render an ant's final grid to PNG.

Usage: python3 render.py RULE STEPS OUT.png [--scale K]
Color 0 is the background; colors 1..n-1 are spread along a palette.
"""
import colorsys, os, subprocess, sys, tempfile
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))

def palette(n):
    pal = [(250, 248, 242)]  # background
    for i in range(1, n):
        h = 0.62 - 0.62 * (i - 1) / max(1, n - 2)   # blue -> red
        r, g, b = colorsys.hls_to_rgb(h, 0.45, 0.75)
        pal.append((int(r * 255), int(g * 255), int(b * 255)))
    return pal

def main():
    rule, steps, out = sys.argv[1], sys.argv[2], sys.argv[3]
    scale = int(sys.argv[sys.argv.index("--scale") + 1]) if "--scale" in sys.argv else 0
    with tempfile.TemporaryDirectory() as td:
        pgm = os.path.join(td, "g.pgm")
        res = subprocess.run([os.path.join(HERE, "ant"), rule, steps, pgm],
                             capture_output=True, text=True, check=True)
        print(res.stdout.strip())
        img = Image.open(pgm)
        pal = palette(len(rule))
        flat = [c for rgb in pal for c in rgb]
        img = img.convert("P")
        img.putpalette(flat + [0] * (768 - len(flat)))
        img = img.convert("RGB")
        if not scale:
            scale = max(1, 600 // max(img.size))
        if scale > 1:
            img = img.resize((img.width * scale, img.height * scale), Image.NEAREST)
        img.save(out, optimize=True)

if __name__ == "__main__":
    main()
