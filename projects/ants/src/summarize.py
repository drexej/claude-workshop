"""Summarize a sweep results file into markdown.

Usage: python3 summarize.py RESULTS.jsonl > SUMMARY.md
"""
import collections, json, sys

def paired(rule):
    """Gale et al.: rules whose letters come in cyclic runs of even length
    produce bilaterally symmetric patterns infinitely often."""
    n = len(rule)
    if n % 2:
        return False
    for shift in range(n):
        r = rule[shift:] + rule[:shift]
        if all(r[i] == r[i + 1] for i in range(0, n, 2)):
            return True
    return False

def main():
    recs = {}
    for line in open(sys.argv[1]):
        r = json.loads(line)
        recs[r["rule"]] = r
    recs = sorted(recs.values(), key=lambda r: (len(r["rule"]), r["rule"]))
    budget = max(r["budget"] for r in recs)
    print(f"# Sweep summary\n\n{len(recs)} canonical rules (L/R, starting with R), "
          f"budget up to {budget:,} steps.\n")
    print("| length | rules | highway | none found | none found & paired | edge |")
    print("|---|---|---|---|---|---|")
    by_len = collections.defaultdict(list)
    for r in recs: by_len[len(r["rule"])].append(r)
    for n, rs in sorted(by_len.items()):
        c = collections.Counter(r["status"] for r in rs)
        pn = sum(1 for r in rs if r["status"] == "budget" and paired(r["rule"]))
        print(f"| {n} | {len(rs)} | {c['highway']} | {c['budget']} | {pn} | {c['edge']} |")
    hw = [r for r in recs if r["status"] == "highway"]
    print("\n## Period distribution of highways\n")
    pc = collections.Counter(r["period"] for r in hw)
    print("| period | count | example |\n|---|---|---|")
    for p, k in sorted(pc.items(), key=lambda x: -x[1])[:25]:
        ex = next(r["rule"] for r in hw if r["period"] == p)
        print(f"| {p} | {k} | {ex} |")
    print("\n## Latest-onset highways\n")
    print("| rule | onset | period | displacement/period |\n|---|---|---|---|")
    for r in sorted(hw, key=lambda r: -r["onset"])[:20]:
        print(f"| {r['rule']} | {r['onset']:,} | {r['period']} | ({r['dx']},{r['dy']}) |")
    print("\n## Longest-period highways\n")
    print("| rule | period | onset | displacement/period |\n|---|---|---|---|")
    for r in sorted(hw, key=lambda r: -r["period"])[:20]:
        print(f"| {r['rule']} | {r['period']} | {r['onset']:,} | ({r['dx']},{r['dy']}) |")
    nf = [r for r in recs if r["status"] == "budget" and not paired(r["rule"])]
    print(f"\n## No highway found, not paired ({len(nf)})\n")
    print("Bounding box at end of budget (a square-ish box ~ sqrt(steps) suggests chaotic growth).\n")
    print("| rule | width | height |\n|---|---|---|")
    for r in nf[:80]:
        print(f"| {r['rule']} | {r['width']} | {r['height']} |")
    if len(nf) > 80: print(f"\n…and {len(nf) - 80} more.")

if __name__ == "__main__":
    main()
