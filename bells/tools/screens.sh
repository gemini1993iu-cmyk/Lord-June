#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
for pair in court:860 carriages:861 courtwain:862 croftwain:863 newroad:864 planter:865 orin:867 yseld:869 friends:874 lute:875 thistle:845 grain:844 mouser:846 pantry:840 ink:841 blades:842 bay:847 ford:849 cover:828 pause:821 errands:823 records:824 options:825 hallmenu:826 forgework:723 shop:724 commission:725 fullpack:730 mill:731 paddock:732 inventory:710 bells:711 duelfield:704 stag:712 loft:714 stalls:612 inn:640 reading:602 trade:637 royalforge:638 clock:604 letter:603 loom:644 armoury:646 storefront:613 wagon:615 music:606 battle:107 demon:101 omnia:105 seal:113 return:115 summons:200 audience:203 capital:207 forest:210 road:211 village:212 quarters:201 duel:205 stairs:225 carter:227 gallery:202; do
 if [ ! -f "img${pair#*:}.ppm" ] && [ -f "tools/art/${pair%:*}.webp" ]; then continue; fi
 quality=85; case "${pair%:*}" in pause|cover|errands|records|options|hallmenu) quality=91 ;; esac
 convert "img${pair#*:}.ppm" -quality "$quality" "tools/art/${pair%:*}.webp"
done
convert img201.ppm notes/Teal-Hood.png
convert img200.ppm notes/Summons.png
