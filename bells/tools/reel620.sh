#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
gcc -O2 -DCHECK_ATLAS -ffast-math acting_reel.c out/codec.o -lm -o out/acting_reel
./out/acting_reel | ffmpeg -loglevel error -y -f rawvideo -pix_fmt bgra -s 1152x648 -r 20 -i - \
  -an -vcodec libx264 -threads 2 -preset veryfast -crf 16 -pix_fmt yuv420p -movflags +faststart out/reel620.mp4
mv out/reel620.mp4 release/June-6.2.0.mp4
