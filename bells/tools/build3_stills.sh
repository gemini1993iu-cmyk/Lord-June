#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
for pair in cover:828 staff:880 hide:881 ringmail:882 sunplate:883 equipped:884 controls:885 mare:886 purr:887 dray:888 timber:889 votive:890 token:891 wreck:892 hay:893 decree:894 yseld:895 warning:896 roll:897 battle:107 demon:102 omnia:106 seal:113; do
 cp "out/still${pair#*:}.webp" "tools/art/${pair%:*}.webp"
done
