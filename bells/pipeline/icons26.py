import requests,concurrent.futures as cf
from PIL import Image
from io import BytesIO
links='item/potion/ruby item/weapon/long_sword1 item/armour/shields/buckler1 item/armour/cloak1_leather item/food/bread_ration misc/icons/heart item/gold/01 item/staff/staff03 item/weapon/mace1 item/weapon/war_axe1 item/armour/robe1 item/weapon/spear1'.split()
def fetch(t):
 i,s=t
 r=requests.get('https://raw.githubusercontent.com/crawl/crawl/master/crawl-ref/source/rltiles/'+s+'.png')
 if r.ok:
  im=Image.open(BytesIO(r.content)).convert('RGBA');im.crop(im.getbbox()).save('assets/icon%d.png'%i)
 else:print(s,r.status_code)
with cf.ThreadPoolExecutor(8) as pool:list(pool.map(fetch,enumerate(links)))
