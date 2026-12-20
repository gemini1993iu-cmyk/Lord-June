"""Download the bindery inputs. Arguments are output folder and extracted LPC ref folder."""
from pathlib import Path
import sys,requests,concurrent.futures as cf
from PIL import Image
out,ref=map(Path,sys.argv[1:3]);out.mkdir(parents=True,exist_ok=True)
def get(pair):
 name,url=pair
 data=requests.get(url,timeout=45)
 data.raise_for_status()
 (out/name).write_bytes(data.content)
urls={}
for i,n in enumerate('staff/staff00 staff/staff02 staff/staff07 staff/staff09 weapon/greatsword3 weapon/rapier1 weapon/scimitar2 weapon/halberd1 weapon/trident1 weapon/morningstar1 weapon/short_sword2 armour/shields/kite_shield2 armour/shields/tower_shield1 armour/shields/buckler3 armour/shields/kite_shield3 weapon/long_sword3 weapon/war_axe2 misc/misc_lantern potion/emerald potion/brilliant_blue food/apple'.split(),12):
 urls['i%d.png'%i]='https://raw.githubusercontent.com/crawl/crawl/master/crawl-ref/source/rltiles/item/'+n+'.png'
for a in ['book-2','Parchment_0']:urls[a+'.png']='https://opengameart.org/sites/default/files/'+a+'.png'
urls['bell.png']='https://raw.githubusercontent.com/twitter/twemoji/master/assets/72x72/1f514.png'
for f,n in [('uncialantiqua','UncialAntiqua-Regular'),('fondamento','Fondamento-Regular')]:
 urls[f+'.ttf']='https://raw.githubusercontent.com/google/fonts/main/ofl/'+f+'/'+n+'.ttf'
with cf.ThreadPoolExecutor(5) as p:list(p.map(get,urls.items()))
for name,pattern,x,y,w,h in [('log','lpc-flo*/l*/plants.png',0,27,3,2),('hay','lpc-farm/l*/barn.png',7,36,2,3)]:
 a=Image.open(next(ref.glob(pattern))).convert('RGBA').crop((32*x,32*y,32*(x+w),32*(y+h)))
 a.crop(a.getbbox()).save(out/(name+'.png'))
