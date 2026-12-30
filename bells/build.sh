#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p out
if [ ! -f assets/face44.png ]; then python3 tools/restore.py; fi
python3 pack.py
target=x86_64-windows-gnu
zig cc -target "$target" -O3 -ffast-math -c codec.c -o out/codec.obj
zig rc /fo out/june.res june.rc
# Zig does not always notice changes in an assembler .incbin dependency.
{ echo "# 6.3.4 $(sha256sum june.pak)"; cat embedded.s; } > out/packed.s
zig cc -target "$target" -c out/packed.s -o out/data.obj
zig cc -target "$target" -O3 -ffast-math -s main.c out/codec.obj out/data.obj out/june.res -lgdi32 -lwinmm -luser32 -Wl,--subsystem,windows -o out/Lord-June-Build-6.3.4.exe
file out/Lord-June-Build-6.3.4.exe
