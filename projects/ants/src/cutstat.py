"""cutstat.py - tally cut.c output by landmark, crediting only unambiguous captures.

A capture (the box centre recovered from its reported distances is not needed: cut.c
prints the distance to every landmark) is credited to landmark L when its distance to L
is <= NEAR and every landmark at a *different position* is > FAR away. Landmarks at the
same position (e.g. S and s1 when nothing was cut at the start) are merged into one label.
Captures near no landmark count as 'elsewhere' (split into 'mid-trail' / 'off-trail' when cut.c
reports T, the distance to A's kept trail); others as 'ambiguous'.
Per section, prints seeds credited to each label (a seed counts once per label).

Usage: python3 cutstat.py FILE [NEAR FAR]
"""
import re
import sys

NEAR, FAR = 8.0, 20.0
if len(sys.argv) > 3:
    NEAR, FAR = float(sys.argv[2]), float(sys.argv[3])

lm_re = re.compile(r" (S|E|s1|e1|s2|e2|B0)\((-?\d+),(-?\d+)\)")
cap_re = re.compile(r"TRAP@(\d+)\(([^)]*)\)")


def flush(title, rows):
    if not rows:
        return
    tally, seeds_cap, n_el, n_amb, n_cap = {}, 0, 0, 0, 0
    for labels, caps in rows:
        got = set()
        for dist, dT in caps:
            n_cap += 1
            near = [k for k in dist if dist[k] <= NEAR]
            if not near:
                n_el += 1
                got.add("elsewhere" if dT is None else ("mid-trail" if dT <= NEAR else "off-trail"))
                continue
            best = min(near, key=lambda k: dist[k])
            pos = labels[best]
            others = [k for k in dist if labels.get(k) != pos]
            if all(dist[k] > FAR for k in others):
                got.add("+".join(sorted(k for k in labels if labels[k] == pos)))
            else:
                n_amb += 1
        if caps:
            seeds_cap += 1
        for g in got:
            tally[g] = tally.get(g, 0) + 1
    print(f"{title}\n  seeds {len(rows)}, captured {seeds_cap}; capture events {n_cap} "
          f"(ambiguous {n_amb}, elsewhere {n_el})")
    print("  seeds credited: " + ", ".join(f"{k}:{v}" for k, v in sorted(tally.items(), key=lambda kv: -kv[1])))


title, rows = None, []
for line in open(sys.argv[1]):
    if line.startswith("=="):
        flush(title, rows)
        title, rows = line.strip(), []
    elif line.startswith("seed") and "|" in line:
        head, tail = line.split("|", 1)
        labels = {m.group(1): (int(m.group(2)), int(m.group(3))) for m in lm_re.finditer(" " + head)}
        caps = []
        for m in cap_re.finditer(tail):
            dist = {}
            for tok in m.group(2).split():
                k, v = tok.split("=")
                dist[k] = float(v)
            dT = dist.pop("T", None)
            caps.append((dist, dT))
        rows.append((labels, caps))
flush(title, rows)
