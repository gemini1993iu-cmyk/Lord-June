"""Download only the used upstream art, animation metadata and credits."""
from pathlib import Path
from urllib.request import urlopen
from concurrent.futures import ThreadPoolExecutor
ROOT='https://raw.githubusercontent.com/flareteam/flare-game/962c99a5bb213235b8abf00068e8f199ca1d6592/'
d=Path('out/ref52')
paths=['CREDITS.txt','LICENSE.txt']
for t in ['dungeon','cave','ruins']:
 for p in ['images/tilesets/tileset_'+t+'.png','tilesetdefs/tileset_'+t+'.txt']:
  paths.append('mods/'+('empyrean_campaign' if t=='ruins' else 'fantasycore')+'/'+p)
for t in ['antlion','zombie','skeleton','goblin','skeleton_mage','skeleton_archer','wyvern_air_boss','minotaur']:
 mod='mods/empyrean_campaign/' if t=='wyvern_air_boss' else 'mods/fantasycore/'
 paths.append(mod+'animations/enemies/'+t+'.txt')
 if t in ['minotaur','wyvern_air_boss']:
  for m in ['stance','run','swing','die']:
   paths.append(mod+'images/enemies/'+t+'/'+t+'_'+m+'.png')
 else:paths.append(mod+'images/enemies/'+t+'.png')
def get(p):
 out=d/p.split('/')[-1]
 if out.is_file():return
 for attempt in range(3):
  try:
   buf=urlopen(ROOT+p,timeout=40).read()
   out.write_bytes(buf); print(out,len(buf),flush=True);return
  except Exception as e: print(e,p,flush=True)
 raise RuntimeError(p)
if __name__=='__main__':
 d.mkdir(parents=True,exist_ok=True)
 with ThreadPoolExecutor(max_workers=5) as ex:list(ex.map(get,paths))
