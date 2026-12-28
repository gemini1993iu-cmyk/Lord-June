#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p out soul
gcc -O1 -c codec.c -o out/codec.o
gcc -O1 -ffast-math attic.c out/codec.o -lm -o out/attic
./out/attic
for p in zone4 solid4 depth4; do
 convert -size 640x448 -depth 8 "bgra:$p.raw" -alpha off -strip "PNG24:soul/$p.png"
done
python3 pack.py
