#!/bin/bash
# subsets of background colours for RULE, uniform over subset
RULE=$1; n=${#RULE}; T=${2:-1024000}
for ((m=1; m<(1<<n); m++)); do
  w=(); s=""; for ((k=0;k<n;k++)); do if (( (m>>k)&1 )); then w+=(1); s+="$k"; else w+=(0); fi; done
  out=$(./src/randbg $RULE $T 3 ${w[@]} | grep -v '^#' | awk -v T=$T '$1==T{printf "%s/%s/%s  ", $2,$3,$4}')
  edge=$(./src/randbg $RULE $T 3 ${w[@]} | grep -c edge)
  echo "$RULE bg={$s}  rms/max/wind per seed: $out edge:$edge"
done
