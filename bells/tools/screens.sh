#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
for pair in cover:301 battle:107 demon:101 omnia:105 seal:113 return:115 summons:200 audience:203 capital:207 forest:210 road:211 village:212 quarters:201 duel:205 stairs:225 archive:66 chapel:67 kitchen:68 smith:69 carter:227 gallery:202; do
 convert "img${pair#*:}.ppm" -quality 94 "tools/art/${pair%:*}.webp"
done
convert img201.ppm notes/Teal-Hood.png
convert img200.ppm notes/Summons.png
