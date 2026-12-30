#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
gcc -Og -ffast-math -DCHECK_ATLAS tools/lineup.c out/codec.o -lm -o out/lineup
out/lineup | convert -size 1920x4840 -depth 8 bgra:- -alpha off -quality 95 tools/art/company630.webp
