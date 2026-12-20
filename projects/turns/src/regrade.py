"""Re-grade every published puzzle under different level-0 reach checks.
Prints only levels and step counts per level (no cells, no solve order).
usage: python3 regrade.py set1 set2 set3"""
import sys
import grade
from turns import Board, L, R
from export import parse_set, port_of

CHECKS = [('distance', None), ('alt<=3', ('alt', 3)), ('alt<=5', ('alt', 5)), ('alt', 'alt'), ('exact<=2', ('exact', 2)),
          ('min', 'min'), ('exact', 'exact')]


def load(name):
    out = []
    for p in parse_set(open(f'../puzzles/{name}.txt').read()):
        b = Board(p['w'], p['h'])
        clues = {port_of(b, s, k): (None, n) for s, k, n in p['clues']}
        givens = {(x, y): (L if c == 'L' else R) for y, row in enumerate(p['cells'])
                  for x, c in enumerate(row) if c in 'LR'}
        out.append((f"{name} #{p['num']}", b, clues, givens, p.get('noloop', False), p['level']))
    return out


def main(names):
    print('puzzle      label  ' + '  '.join(f'{n:>12}' for n, _ in CHECKS))
    for name in names:
        for tag, b, clues, givens, nl, lvl in load(name):
            cols = []
            for _, mode in CHECKS:
                grade.REACH = mode
                ok, lv, steps = grade.grade(b, clues, givens, noloop=nl)
                cnt = [sum(1 for s in steps if s[2] == k) for k in (1, 2, 3)]
                cols.append(f"{lv if ok else 'X'} ({cnt[0]}/{cnt[1]}/{cnt[2]})")
            grade.REACH = None
            print(f'{tag:<11} {lvl:>5}  ' + '  '.join(f'{c:>12}' for c in cols), flush=True)
    print('cells (N1/N2/N3) = steps at level 1/2/3')


if __name__ == '__main__':
    main(sys.argv[1:] or ['set1', 'set2', 'set3'])
