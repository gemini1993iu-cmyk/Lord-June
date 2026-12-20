"""Fetch the 2-frame idle sheets for the expanded cast on the Bells sprite grid."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from urllib.request import urlopen
import os
os.chdir(Path(__file__).resolve().parents[1])
base="https://raw.githubusercontent.com/LiberatedPixelCup/Universal-LPC-Spritesheet-Character-Generator/5062450da9533a28e24c80fb5da959af3c225b82/spritesheets/"
parts=[row.split()[0] for row in Path("notes/MEDIA.txt").read_text().splitlines() if '/idle.png' in row and not row.startswith('weapon/')]
parts[24]="torso/clothes/vest/male/idle/brown.png"
parts+=["dress/bodice/female/idle/"+i+".png" for i in ["white","brown","purple"]]
def load(pair):
    i,path=pair
    data=urlopen(base+path,timeout=40).read()
    assert data[:4]==b'\x89PNG'
    Path(f'assets/lpc{i}.png').write_bytes(data)
with ThreadPoolExecutor(7) as pool:list(pool.map(load,enumerate(parts)))
