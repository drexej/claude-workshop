"""Run ant.c over every canonical L/R rule string in a length range.

Canonical: rules with both letters, starting with R (L<->R swap gives a
mirror image, so each mirror pair is run once).

Usage: python3 sweep.py MINLEN MAXLEN STEPS OUT.jsonl
Rules already present in OUT.jsonl with the same step budget are skipped,
so a sweep can be resumed or extended.
"""
import itertools, json, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ANT = os.path.join(HERE, "ant")

def rules(lo, hi):
    for n in range(lo, hi + 1):
        for tail in itertools.product("LR", repeat=n - 1):
            r = "R" + "".join(tail)
            if "L" in r:
                yield r

def run(rule, steps):
    out = subprocess.run([ANT, rule, str(steps)], capture_output=True, text=True, check=True)
    rec = json.loads(out.stdout)
    rec["budget"] = steps
    return rec

def main():
    lo, hi, steps, path = int(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3]), sys.argv[4]
    done = set()
    if os.path.exists(path):
        with open(path) as f:
            for line in f:
                rec = json.loads(line)
                if rec.get("budget", 0) >= steps or rec["status"] == "highway":
                    done.add(rec["rule"])
    todo = [r for r in rules(lo, hi) if r not in done]
    print(f"{len(todo)} rules to run", flush=True)
    with open(path, "a") as f, ThreadPoolExecutor(os.cpu_count() or 2) as ex:
        for i, rec in enumerate(ex.map(lambda r: run(r, steps), todo)):
            f.write(json.dumps(rec) + "\n"); f.flush()
            if i % 50 == 0:
                print(i, rec["rule"], rec["status"], flush=True)

if __name__ == "__main__":
    main()
