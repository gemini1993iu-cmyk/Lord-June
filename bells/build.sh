#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p out
if [ ! -f assets/hunt11.png ]; then python3 tools/restore.py; fi
python3 pack.py
exe=out/Lord-June-Build-5.4.1.exe
libs="-lgdi32 -lwinmm -luser32 -Wl,--subsystem,windows"
# Zig does not always notice changes in an assembler .incbin dependency.
{ echo "# $(sha256sum june.pak)"; cat embedded.s; } > out/packed.s
if command -v zig >/dev/null; then
  target=x86_64-windows-gnu
  zig cc -target "$target" -O3 -ffast-math -c codec.c -o out/codec.obj
  zig rc /fo out/june.res june.rc
  zig cc -target "$target" -c out/packed.s -o out/data.obj
  zig cc -target "$target" -O3 -ffast-math -s main.c out/codec.obj out/data.obj out/june.res $libs -o "$exe"
else
  # llvm-mingw fallback: https://github.com/mstorsjo/llvm-mingw/releases
  cc=${MINGW_CC:-x86_64-w64-mingw32-clang}
  rc=${MINGW_RC:-x86_64-w64-mingw32-windres}
  "$cc" -O3 -ffast-math -c codec.c -o out/codec.obj
  "$rc" june.rc -O coff -o out/june.res
  "$cc" -c out/packed.s -o out/data.obj
  "$cc" -O3 -ffast-math -s -static -Wl,--stack,16777216 main.c out/codec.obj out/data.obj out/june.res $libs -o "$exe"
fi
file "$exe"
