"""Rebuild the Guild stock. Run from bells/ with paths to the two source ZIPs.
Publication order is part of the save format. Keep goods.tsv stable.
"""
import sys,re,hashlib,zipfile,io
from collections import defaultdict
from pathlib import Path
from PIL import Image,ImageOps
def archive(arg,sha):
 b=Path(arg).read_bytes()
 assert hashlib.sha256(b).hexdigest()==sha
 return zipfile.ZipFile(io.BytesIO(b))
dc=archive(sys.argv[1],'41b4dc79632be19c47bf4555fd61e949189bb4496771b72e2dec5715b2d7bab4')
lpc=archive(sys.argv[2],'1fa8474326c0ed6c6051d91f33c65289676e6c73597fd56887a6e60225b7191a')
def load(z,f):
 i=Image.open(io.BytesIO(z.read(f))).convert('RGBA')
 return i
shops=[[] for _ in range(10)]
used=set()
# Reject existing icons even if their PNG encoding or transparent border differs.
for f in Path('assets').glob('icon[0-9]*.png'):
 im=Image.open(f).convert('RGBA')
 used.add(hashlib.sha256(im.crop(im.getbbox()).tobytes()).hexdigest())
def keep(i):
 i=i.crop(i.getbbox())
 sig=hashlib.sha256(i.tobytes()).hexdigest()
 if sig in used:return
 used.add(sig)
 return ImageOps.expand(i,2)
def add(shop,im,label,price,kind,src):
 assert im and len(shops[shop])<64,(shop,label)
 shops[shop].append((label,price,kind,im,src))
def food(shop,file,y,names,p,kind):
 a=load(lpc,'lpc-food-v2/'+file+'.png')
 for x,label in enumerate(names.split('|')):
  if label=='-':continue
  c=a.crop((32*x,32*y,32*x+32,32*y+32))
  for use in [y]+([0] if y<=2 else [5,6]):
   c=a.crop((32*x,32*use,32*x+32,32*use+32))
   if c.getbbox() and not set(c.getbbox())&{0,32}:break
  if not c.getbbox() or set(c.getbbox())&{0,32}:continue
  im=keep(c)
  if im:add(shop,im,label,p+(x%3==1),kind,f'{file} {x},{use}')
fruit='Earth apples|Amber roots|Violet roots|Red carrots|Crab apples|Red apples|Plum tomatoes|Peaches|Gooseberries|Aubergines|Forest greens|Cayenne|Green peppers|Red peppers|Orange peppers|Summer peppers|Green chillies|Fire peppers|Long chillies|Wax peppers|Thin peppers|Melon|Honey melon|Winter melon|Muskmelon|Maize|Acorn squash|Pumpkin|Pale squash|Pear gourd|Bottle gourd|Green squash'
herb='Hearts of lettuce|Butter lettuce|Radicchio|Artichokes|Chives|Lavender|Burdock|Feverfew|Kale|Romaine|Red cabbage|Green cabbage|Leeks|Green peas|Cauliflower|Broccoli|Cress|Parsley|Radish|White radish|Turnips|Swedes|Spinach|Sorrel|Dill|Basil|Sprout|Courgette|Yellow squash|Marrow|Blossoms|Bulbs'
bread='Milk rolls|White loaf|Brown loaf|Long loaf|Rye tin|Cross loaf|Oat round|Country boule|Barley twist|Salt bread|Malt braid|Sesame loaf|Seed cake|Wheat braid|Breadsticks|Honey cake'
dairy='Goat cheese|Red rind|Blue cheese|Smoked wedge|Curds|Aged cheese|Pepper cheese|Soft rind|Feta|Butter balls|Ash rind|Walnut cheese|Cave cheese|White eggs|Brown eggs|Poached eggs|Fried eggs|Egg mash|Churned butter'
meat='Wood pigeon|Drumstick|Roast bird|Smoked leg|-|Cured beef|Venison|Boar loin|Rolled veal|Sausage|Ox steak|Tenderloin|Pork chop|Ribs|Lamb chop|Mutton|Cured ham|Hock|Links|Bacon|Salt pork|Smoked links|Currants|-'
# The Hart bakes for the city. The Bell buys vegetables and meat from nearby farms.
food(3,'bread-pastry',1,bread,1,'Baking')
food(3,'animal-products',1,dairy,2,'Dairy')
food(3,'fruits-veggies',1,'|'.join(fruit.split('|')[:25]),2,'Orchard')
food(3,'bread-pastry',5,'Treacle cake|Cherry cake|Dark cake|Spice cake|Almond biscuit',3,'Baking')
food(8,'animal-products',6,meat,3,'Butchery')
food(8,'fruits-veggies',6,herb,1,'Garden')
food(8,'fruits-veggies',2,'|'.join(['-']*24+fruit.split('|')[24:]),2,'Harvest')
food(8,'animal-products',2,'Cheese wheel|Red wax wheel|Marbled wheel|Mild wheel|Sheep cheese|Malt brick',4,'Dairy')
for j in (3,8):
 print(j,len(shops[j]))
for j in (0,5):
 row=5 if j==0 else 7
 picks=[3,5,7,10,14,17,20,21,22,23,26,27] if not j else [2,4,6,8,9,11,12,13,16,18,25,26]
 food(j,'fruits-veggies',row,'|'.join(n if x in picks else '-' for x,n in enumerate(herb.split('|'))),2,'Herbs')
if len(shops[5])<12:food(5,"fruits-veggies",10,"Bitter pods",3,"Herbs")
groups=defaultdict(list)
for f in sorted(dc.namelist()):
 if '/item/' not in f or not f.endswith('.png') or 'artefact' in f:continue
 src=f.split('/item/')[1]
 k,n=src.rsplit('/',1)
 if k in ('gold','food','misc','misc/runes','armor/bardings'):continue
 if re.search('label|plastic|unknown|g_old|g_new|mummy|_dd|louise|donald|sling_bullet|arrow|rock|needle|stone.png|jester|troll|giant|ankus|ancient|elven|orcish|dwarven|bone_gray|disc_',n):continue
 a=load(dc,f);a=a.crop(a.getbbox())
 if min(a.size)<10 or max(a.size)>32:continue
 a=keep(a)
 if a is None:continue
 name=re.sub(r'(_?(new|old|[0-9]+))+$','',n[:-4]).replace('ring_','').replace('potion_','').replace('gem_','')
 name=re.sub(r'_\d+_', ' ',name).replace('_',' ').replace(' ego','').replace(' art','')
 name=name.replace('septre','sceptre').replace('demon','thorn').replace('dragon','wyrm').replace('lshield','broad shield').replace('armor','armour')
 if name=='g':name='gilded'
 name=name.replace('face g','gilded face')
 if k=='book': name=name.replace('book of the dead','funeral').replace('book ','')+' folio'
 if k=='wand': name+=' wand'
 if k=='ring': name+=' ring'
 if k=='potion':name+=' tonic'
 if k=='amulet':name+=' pendant'
 if k=='scroll':name='herbal roll'
 if k=='rod':name='healing rod'
 if k=='staff':name='ritual staff'
 groups[k].append((name.capitalize(),a,src))
print({k:len(v) for k,v in groups.items()})
def take(shop,category,n,kind,p):
 pool=groups[category]
 for i in range(n):
  name,im,src=pool.pop(0)
  value=p+(i*7+shop*3)%max(p//2,2)
  if 'wyrm' in name or 'crystal plate' in name:value+=240
  add(shop,im,name,value,kind,src)
for j in (0,5):
 for k,n,label,p in [('potion',19,'Tinctures',4),('wand',10,'Wands',24),('rod',9,'Rods',18),('scroll',4,'Recipes',7),('book',10,'Herbals',14)]:
  take(j,k,n,label,p)
for j in (2,7):
 for k,n,label,p in [('armor/torso',30,'Outfits',24),('armor/hands',5,'Gloves',7),('armor/feet',3,'Boots',6),('armor/back',1,'Cloaks',12),('amulet',14,'Jewels',32),('ring',11,'Rings',19)]:
  take(j,k,n,label,p)
for j in (4,9):
 take(j,'weapon/ranged',13,'Ranged',29)
 take(j,'armor/shields',8,'Shields',22)
 take(j,'armor/headgear',11,'Helms',17)
 take(j,'weapon',32,'Arms',39)
for j in (1,6):
 take(j,'ring',8,'Metalwork',18)
 take(j,'staff',4,'Staves',16)
 take(j,'book',10,'Patterns',8)
 take(j,'weapon',42,'Forged',32)
rows=[]; ts=[];seen=defaultdict(int)
for shop,wares in enumerate(shops):
 assert len(wares)==64,(shop,len(wares))
 for name,price,kind,im,src in wares:
  n=len(rows)
  seen[name]+=1
  if seen[name]>1:
   mark="Hart Cairn Fen Reed Gale Crow Mire Tarn Ash Lea Wolf Gull Mill Wren Hill Grey Moor Stag Eel Fir Bow".split()[seen[name]-2]
   name=mark+' '+name.lower()
  assert len(name)<=32,name
  im.save(f'assets/good{n:03}.png')
  rows.append(f' {{"{name}","{kind}",{price}}},')
  ts.append(f'{n:03}\t{shop+14}\t{name}\t{src}')
Path('goods.h').write_text('// Generated by pipeline/guild.py. The array index is the save ID.\nstatic const struct {const char *name,*kind;int price;} goods[]={\n'+'\n'.join(rows)+'\n};\n')
Path('pipeline/goods.tsv').write_text('\n'.join(ts)+'\n')
