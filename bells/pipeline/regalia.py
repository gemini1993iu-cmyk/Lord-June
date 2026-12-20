"""Additional LPC parts for the Aster cast. Version pinned alongside pipeline/lpc.py."""
import urllib.request as req,concurrent.futures as futures
from pathlib import Path
url="https://raw.githubusercontent.com/LiberatedPixelCup/Universal-LPC-Spritesheet-Character-Generator/5062450da9533a28e24c80fb5da959af3c225b82/spritesheets/"
parts="""hat/helmet/mail/adult/idle.png
hat/cloth/bandana/adult/idle.png
hat/pirate/bonnie/adult/idle/blue.png
hat/pirate/bonnie/feather/adult/idle/red.png
hat/cloth/leather_cap/adult/idle/brown.png
hat/cloth/leather_cap/feather/adult/idle/red.png
hat/helmet/legion/adult/idle.png
hat/helmet/armet/adult/idle.png
hat/formal/tophat/adult/idle.png
hat/cloth/hijab/thin/idle.png
arms/armour/plate/male/idle.png
beards/beard/basic/idle.png""".splitlines()
def fetch(a):
 i,name=a
 target=Path(f'assets/lpc{i}.png')
 if target.exists():return
 try:
  data=req.urlopen(url+name,timeout=18).read()
  assert data[:4]==b'\x89PNG'
  target.write_bytes(data)
 except Exception as e:print(i,name,e)
with futures.ThreadPoolExecutor(5) as ex:list(ex.map(fetch,enumerate(parts,39)))
