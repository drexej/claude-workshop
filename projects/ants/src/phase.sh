#!/bin/bash
# RRRLL phase map: background R colours (0,1,2 equal) total pR, colour 3 = p3, colour 4 = p4.
# cell = mean fraction of 20k-step windows trapped over 6 seeds, 2e6 steps
printf "%6s" "p3\\p4"; for p4 in 0 0.02 0.04 0.06 0.08 0.10 0.15 0.20; do printf "%7s" $p4; done; echo
for p3 in 0 0.1 0.2 0.3 0.4 0.5 0.6 0.7; do
  printf "%6s" $p3
  for p4 in 0 0.02 0.04 0.06 0.08 0.10 0.15 0.20; do
    pr=$(python3 -c "print(max(0,(1-$p3-$p4)/3))")
    f=$(./src/trapfind RRRLL 2000000 6 20000 40 4096 $pr $pr $pr $p3 $p4 | sed -n 's/.*trapped windows \([0-9]*\).*/\1/p' | awk '{s+=$1} END{printf "%.2f", s/NR/100}')
    printf "%7s" $f
  done; echo
done
