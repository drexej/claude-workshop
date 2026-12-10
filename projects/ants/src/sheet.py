"""Contact sheet: render many rules side by side, each scaled into a tile.

Usage: python3 sheet.py STEPS OUT.png RULE [RULE ...]
   or: python3 sheet.py STEPS OUT.png @rules.txt
"""
import os, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from PIL import Image, ImageDraw
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from render import palette, HERE

TILE, LABEL, COLS = 200, 16, 6

def tile(rule, steps):
    with tempfile.TemporaryDirectory() as td:
        pgm = os.path.join(td, "g.pgm")
        subprocess.run([os.path.join(HERE, "ant"), rule, str(steps), pgm],
                       capture_output=True, check=True)
        img = Image.open(pgm).convert("P")
    flat = [c for rgb in palette(len(rule)) for c in rgb]
    img.putpalette(flat + [0] * (768 - len(flat)))
    img = img.convert("RGB")
    k = TILE / max(img.size)
    img = img.resize((max(1, int(img.width * k)), max(1, int(img.height * k))),
                     Image.NEAREST if k >= 1 else Image.BOX)
    out = Image.new("RGB", (TILE, TILE + LABEL), (250, 248, 242))
    out.paste(img, ((TILE - img.width) // 2, LABEL + (TILE - img.height) // 2))
    ImageDraw.Draw(out).text((4, 2), rule, fill=(40, 40, 40))
    return out

def main():
    steps, out, rules = int(sys.argv[1]), sys.argv[2], sys.argv[3:]
    if rules and rules[0].startswith("@"):
        rules = open(rules[0][1:]).read().split()
    with ThreadPoolExecutor(os.cpu_count() or 2) as ex:
        tiles = list(ex.map(lambda r: tile(r, steps), rules))
    rows = (len(tiles) + COLS - 1) // COLS
    sheet = Image.new("RGB", (COLS * (TILE + 4), rows * (TILE + LABEL + 4)), (220, 218, 212))
    for i, t in enumerate(tiles):
        sheet.paste(t, ((i % COLS) * (TILE + 4), (i // COLS) * (TILE + LABEL + 4)))
    sheet.save(out, optimize=True)

if __name__ == "__main__":
    main()
