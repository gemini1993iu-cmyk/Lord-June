#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p out
python3 tools/restore.py
python3 pack.py
gcc -O3 -ffast-math -c codec.c -o codec.o
for name in run verify audit; do
  gcc -O3 -ffast-math "$name.c" codec.o -lm -o "$name"
done
./run >out/run.txt 2>&1
grep -q PASS out/run.txt
tail -n 1 out/run.txt
./verify >out/reachability.txt 2>out/collision-grid.txt
cat out/reachability.txt
if grep -Eq 'FAIL|^issue ' out/reachability.txt; then exit 1; fi
./audit >out/dialogue-audit.txt
