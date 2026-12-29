#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
if [ ! -f assets/face44.png ]; then python3 tools/restore.py; fi
python3 pack.py
mkdir -p out
gcc -O3 -ffast-math -c codec.c -o out/codec.o
for src in run check frames testintro levels filmtest market_test features kit_test pause_test tend_test lore_test night_test secrets_test deep_test guild_test court_test access_test score_test ward_test undertow_test reach_test acting_test; do
 gcc -O2 -DCHECK_ATLAS -ffast-math "$src.c" out/codec.o -lm -o "$src"
done
./run
./levels
./filmtest
./market_test
./features
./kit_test
./pause_test
./tend_test
./lore_test
./night_test
./secrets_test
./deep_test
./guild_test
./court_test
./access_test
./score_test
./ward_test
./undertow_test
./reach_test
./acting_test
if [ "${1:-}" = "frames" ]; then ./check; ./frames; fi
