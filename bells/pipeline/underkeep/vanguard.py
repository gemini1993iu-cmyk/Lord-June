"""Additional Flare patrols, using the same upstream revision and eight pivots."""
from source import d,get
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
d.mkdir(parents=True,exist_ok=True)
add=['goblin_elite','hobgoblin','fire_ant','hobgoblin_archer']
paths=[]
for t in add:
 mod='mods/'+('empyrean_campaign' if t.startswith('hob') else 'fantasycore')
 paths+=[mod+'/animations/enemies/'+t+'.txt',mod+'/images/enemies/'+t+'.png']
with ThreadPoolExecutor(max_workers=4) as ex:list(ex.map(get,paths))
from actors import compile_actor
for j,t in enumerate(add,8):compile_actor(j,t)
