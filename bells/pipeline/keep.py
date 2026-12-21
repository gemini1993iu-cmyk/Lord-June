"""Build the three floors of Aster and the approach to the east gate.
Coordinates in the source sheets use LPC's 32 px grid. World coordinates are
pixels. Material 255 is solid. The other values select a recorded footstep.
Run from bells after tools/restore.py (see notes/HANDOFF.md).
"""
from pathlib import Path
from PIL import Image,ImageDraw,ImageFilter,ImageEnhance,ImageOps
import numpy as np,struct,io,json
sheets={int(p.name.split('-')[0]):Image.open(p).convert('RGBA') for p in Path('pipeline/sheets').glob('*.png')}
STONE,WOOD,CLOTH,GRIT,GRASS,IRON=range(1,7)
# A building owns all its rooms as well as the outside. Log the source
# before any scale, reflection, lighting, or tint is applied.
from itertools import combinations
from collections import defaultdict
ledger=defaultdict(set)
site=None
trades=['Moon Apothecary','Royal Forge','Silk House','Brass Hart','West Armoury','Hedge Remedies','Village Forge','Wool and Linen','Bell Inn','Oak and Iron']
def log(key):
 if site and key:ledger[site].add(key)
def tex(i,x,y,w=1,h=1,sz=None):
 bounds=tuple(round(n*32) for n in (x,y,x+w,y+h))
 assert bounds[0]>=0 and bounds[1]>=0 and bounds[2]<=sheets[i].width and bounds[3]<=sheets[i].height,(i,bounds,sheets[i].size)
 a=sheets[i].crop(bounds)
 a.info['asset']=f"{i}@{x:g},{y:g}:{w:g}x{h:g}"
 if sz:a=a.resize(sz,0)
 return a
def hue(a,r,g,b):
 c=np.array(a,dtype=float)
 c[:,:,:3]*=[r,g,b]
 result=Image.fromarray(c.clip(0,255).astype('uint8'))
 result.info.update(a.info)
 return result
def put(a,x,y):log(a.info.get('asset'));img.alpha_composite(a,(int(x),int(y)))
def fill(a,x,y,w,h):
 for v in range(y,y+h,a.height):
  for u in range(x,x+w,a.width):
   put(a.crop((0,0,min(x+w-u,a.width),min(y+h-v,a.height))),u,v)
def hit(x,y,w,h,v=255):d.rectangle((x,y,x+w-1,y+h-1),v)
def cut(x,y,w,h,opacity=80):
 img.alpha_composite(Image.new('RGBA',(w,h),(19,12,38,opacity)),(x,y))
def glow(x,y,r,c=(94,50,18)):lights.append((x,y,r,c))
def object(a,cx,y,deep=None,sh=1):
 key=a.info.get('asset')
 if key and (Z not in (10,2) or not site):fixtures[Z].add(key)
 # Anchor and shadow at the foot of the object, cropped of atlas padding.
 if not a.getbbox():raise ValueError(("empty atlas region",cx,y))
 a=a.crop(a.getbbox());w,h=a.size
 if h>y:raise ValueError(("above map",Z,cx,y,h))
 if cx-w//2<0 or cx-w//2+w>W or y>H:raise ValueError(("outside map",cx,w,W))
 x=max(0,min(W-w,cx-w//2))
 if sh:
  mask=Image.new('L',(w+40,40))
  ImageDraw.Draw(mask).ellipse((10,6,w+30,33),int(sh*161))
  img.paste('#1a1127',(x-20,y-23,x+w+20,y+17),mask.filter(ImageFilter.GaussianBlur(6)))
 if deep!=0:
  # Project each opaque column to the support plane. Padding, branches
  # and empty corners no longer reserve a rectangle of surrounding floor.
  span=min(h,deep or h)
  alpha=np.asarray(a.getchannel('A'))[-span:]>=105
  for col in np.flatnonzero(alpha.any(0)):
   solid=np.flatnonzero(alpha[:,col])
   d.line((x+int(col),y-span+int(solid[0]),x+int(col),y-span+int(solid[-1])),255)

 put(a,x,y-h)
 # Encode foot depth, preserving the silhouette of each source sprite.
 # Tableware and its support share a single draw order, including areas
 # above the back edge. A keeper cannot paint over a plate or a lamp.
 front=next((f for z,l,r,t,b,f in surfaces if Z==z and l<=cx<=r and t<=y<=b),0) if deep==0 else y
 if front:depth.paste((0,front>>8,front&255),(x,y-h,x+w,y),a.getchannel('A').point(lambda v:255 if v>=90 else 0))
def prop(x,y,i,u,v,w=1,h=1,sz=None,deep=None,sh=1):
 object(tex(i,u,v,w,h,sz),x,y,deep,sh)
def wall(x,y,i,u,v,w=1,h=1,sz=None):prop(x,y,i,u,v,w,h,sz,0,0)
surfaces=[(0,102,222,260,396,412),(0,482,602,260,396,412),(4,472,585,184,216,242),(6,453,577,266,311,356),
 (7,257,383,154,177,201),(8,81,243,204,233,263),(8,488,640,236,325,344),
 (10,130,288,395,469,484),(10,1286,1428,406,485,503)]
def depth_start(w,h):
 global depth
 depth=Image.new('RGB',(w,h))
def depth_save(z):depth.save(f'assets/depth{z}.png')
def start(z,w,h,ground,mat,top=128,base=32,side=40):
 global W,H,Z,img,d,mask,lights,edge,Y,X
 depth_start(w,h);Z=z;W=w;H=h;lights=[];edge=h-base
 Y,X=np.indices((h,w),np.float32)
 img=Image.new('RGBA',(w,h),'#211b29')
 mask=Image.new('L',(w,h),255);d=ImageDraw.Draw(mask)
 fill(ground,0,top,w,h-top)
 hit(side,top+4,w-2*side,h-top-base-5,mat)
def finish(balance=(1,1,1),strength=.89):
 if Z!=10:dress(Z)
 for z,l,r,t,b,f in surfaces:
  if Z==z:hit(l,t,r-l+1,f-t)
 shade=np.minimum(1,np.minimum(np.minimum(X,W-X)/74,np.minimum(Y,H-Y)/62))
 a=np.array(img.convert('RGB'),np.float32)*balance
 a*=((.55+.45*shade)*strength)[:,:,None]
 for x,y,r,c in lights:
  l=np.exp(-((X-x)**2+(Y-y)**2)/r**2)[:,:,None]
  a+=(c+a*.16)*l
 a+=np.array([4,6,12])
 Image.fromarray(a.clip(0,255).astype('uint8')).save(f'assets/zone{Z}.png')
 depth_save(Z)
 mask.save(f'assets/solid{Z}.png')
def mat(x,y,w,h,t=(1,1,1)):
 for j in range(h):
  for k in range(w):
   a=tex(3,0 if k==0 else 2 if k==w-1 else 1,4 if j==0 else 6 if j==h-1 else 5)
   put(hue(a,*t),x+32*k,y+32*j)
 hit(x,y,w*32,h*32,CLOTH)
def flag(x,y,n):
 wall(x,y,11,n,41,1,2,(44,86))
def candle(x,y,n=0):
 wall(x,y,11,8+n,13,1,2)
 glow(x,y-53,75)
def column(x,y,kind=7):
 prop(x,y,3,kind,3,1,3,(42,117),25)
def masonry(y0,height,i=0):
 fill(tex(i,0,4,2.875,1),0,y0,W,height)
 fill(tex(i,0,3,2.875,1),0,y0,W,32)
 fill(tex(i,0,4,2.875,1),0,y0+height-32,W,32)
def interior(z,w,h,floor,matl,style,top=128):
 start(z,w,h,floor,matl,top,42)
 if style=='oak':
  fill(tex(3,1,1,1,3,(40,top)),0,0,w,top)
 elif style=='vault':
  fill(tex(15,13.2,27,1.55,3,(96,top)),0,0,w,top)
 else:masonry(0,top,style)
 # Wall caps and a continuous dark return. Only the thresholds are open.
 for x in (0,w-40):
  fill(tex(21,8,7,2,2,(40,64)),x,0,40,h)
  cut(x,0,40,h,74)
  cut(x+38 if x==0 else x-2,0,5,h,112)
  for j in range(1,17):
   cut(40 if x==0 else w-40-j,top,j,h-top,6)
 for j in range(1,30):cut(40,top,w-80,j,4)
 for x in (0,w//2+57):
  fill(tex(21,4,0,3,2),x,h-40,w//2-57,40)
  cut(x,h-40,w//2-57,40,83)
 if z not in (5,12):stair(w//2,h-50,50,0)
def stair(cx,y,h,north):
 # The complete set of risers is walkable between the two newels.
 a=hue(tex(4,2.16,9.12,.72,.685,(28,22)),.78,.77,.86)
 fill(a,cx-56,y,112,h)
 hit(cx-54,y,108,h,STONE)
 if north:hit(cx-56,y,112,32)
 for s in (-1,1):
  x=cx+s*66
  fill(tex(21,8,7,1,2,(20,64)),x-10,y,20,h)
  hit(x-10,y,20,h)
  prop(x,(y+h if north else y+16),3,7,3,1,3,(28,55),18)
  fixtures[Z].discard('3@7,3:1x3') # integral stair post
 for j in range(h):
  cut(cx-56,y+j,112,1,int(169*(1-j/h if north else j/h)))
def door(x,royal=False):
 if royal:wall(x,132,3,3,13,2,2,(98,98))
 else:wall(x,132,0,11,14,2,2,(96,96))
def lightwindow(x,y=119):
 wall(x,y,3,4,15,1,2,(49,96))
 glow(x,y-45,121,(29,47,64))
# Five independent drawings from the LPC medieval atlas. Keep each with its
# owner and use the same cutout for an inspection as for the physical prop.
vehicles={
 'royal coach':(196,1280,318,1386),
 'dray':(224,704,288,764),
 'porter':(18,764,128,800),
 'wreck':(192,1408,319,1480),
 'hay':(135,739,217,796)
}
seen=set()
def transport(key,x,y,width):
 assert key not in seen
 seen.add(key)
 a=sheets[8].crop(vehicles[key]);a=a.crop(a.getbbox())
 if key=='royal coach':
  # The green hood above the canvas is the alternate covering in this kit.
  a.alpha_composite(sheets[8].crop((199,1248,313,1280)),(0,0))
  a=hue(a,.92,.97,1.05)
  # Royal standard fixed to the passenger door.
  a.alpha_composite(tex(11,13,41,1,2,(20,39)),(48,33))
  a.save('assets/relic9.png')
 if key=='porter':
  # The porter's low bed carries cut wood to the fires of the guild street.
  load=sheets[8].crop((454,645,508,701))
  loaded=Image.new('RGBA',(a.width,a.height+40))
  loaded.alpha_composite(load,(14,0));loaded.alpha_composite(a,(0,40))
  a=loaded
 if key=='wreck':
  a=hue(a,.85,.86,.99).rotate(-13,expand=True)
  a.save('assets/ex4.png')
 a=a.resize((width,round(width*a.height/a.width)),0)
 a.info['asset']='LPC '+key
 object(a,x,y,min(31,a.height),.65)
 wheelbase=min(62 if key=="porter" else 56,a.height-4)
 hit(x-width//4,y-wheelbase,width//2,wheelbase-3)
def topiary(x,y,h):
 # LPC castle_2 ends half way through a pot. The complete specimen,
 # including the porcelain foot, lives in column 2 of the LPC object kit.
 place(fragment('Planters',2,0,1,3),x,y,h,15)

exec(Path('pipeline/district.py').read_text())
site="Aster keep"
oak=tex(3,3,0)
stone=hue(tex(7,1.25,.25,2,2),1.04,.99,1.05)
flagstone=tex(15,14,25,1,1)
plank=tex(22,1,5,1,1)
ash=tex(15,14,28,1,1)
# Sleeping chamber, curtained alcove, a letter on the writing desk, travelling chest.
interior(4,640,448,oak,WOOD,'oak')
mat(208,176,6,6,(.62,1.39,1.32))
wall(132,79,18,3,2,3,1,(117,42))
for x in (256,368):
 wall(x,114,0,16,13,3,5,(55,95));wall(x,120,11,6,46,3,3,(102,108))
prop(125,240,3,3,7,2,3,(102,141))
place(fragment('Chests',1,0,1,1),123,284,68,24)
prop(492,167,3,1,14,1,3,(47,122),27)
place(fragment('windows-doors',6,0,1,2),555,109,43)
prop(529,242,20,3,3,3,2,(132,88))
wall(488,211,11,8,3,1,1,(32,32))
candle(566,204,2)

prop(135,374,11,10,36.25,3,2.75,(124,75),0,0)
place(fragment('Planters',4,1,1,2),560,371,52,14)
glow(122,163,175,(51,26,7))
finish((1.05,.94,.89))
# High gallery with a portrait cycle and a memorial to the ferryman.
interior(5,896,448,oak,WOOD,'oak')
mat(128,216,20,3,(.8,.92,1.4))
door(160,True);door(736,True)
for i,(x,u,v) in enumerate([(80,0,0),(276,1,0),(616,2,0),(816,0,2)]):
 a=tex(18,u,v,1,2)
 a.crop(a.getbbox()).save(f'assets/relic{i}.png')
 wall(x,121,18,u,v,1,2,(53,104));glow(x,86,73,(61,35,10))
for x in (345,551):wall(x,117,0,27,15,1,3,(37,80))
wall(448,99,18,3,3,3,1,(143,48))
prop(448,167,20,3,3,3,2,(114,64))
place(fragment('Clutter',1,2),448,138,41)
for x in (61,835):place(fragment('Planters',1,0,1,3),x,202,65,15)
for x in (196,700):prop(x,382,3,5,13,2,2,(114,94))
stair(448,337,111,False)
finish((.94,1,.99))
# Reading room with book stacks, maps, a scribe's copy desk and reading lamps.
interior(6,672,480,hue(plank,.84,.87,.85),WOOD,1)
for x0,count in [(71,4),(405,5)]:
 for j in range(count):prop(x0+20+j*40,149,14,2+j%3,3.18,1,2.82,(42,121))
wall(316,114,18,3,0,2,1,(85,53))
mat(230,177,6,7,(.5,1.55,1.04))
for y0 in [259,376]:
 for j in range(3):prop(81+40*j,y0,14,2+(j+(y0==376))%3,3.18,1,2.82,(42,103))
prop(515,356,20,3,3,3,2,(152,134))
for x,y,u,v in [(473,293,7,1),(530,290,6,0),(505,304,6,1),(551,307,8,2)]:wall(x,y,11,u,v,1,1,(24,24))
wall(560,285,11,8,13,1,2,(21,42));glow(560,249,58,(45,25,9))
prop(424,302,3,7,13,1,2)
prop(330,171,6,6,6,1,2,(58,82))
glow(299,280,164,(30,19,7))
finish((.94,.89,.82),.83)
# Oratory with rose window, altar, antiphonary, choir stalls and lute.
interior(7,640,512,stone,STONE,0,160)
for x in (114,526):wall(x,139,0,16,13,3,5,(65,110))
wall(320,147,0,12,25,4,4,(146,146))
for x in (201,439):flag(x,139,12)
mat(272,206,3,7,(.38,.96,1.98))
for x in (79,561):column(x,194)
prop(320,201,3,0,7,3,4,(126,89))
wall(320,169,11,6,1)
for x in (277,363):wall(x,167,11,11,13,1,2,(22,44));glow(x,135,60,(35,19,4))
for y0 in (286,354,422):
 for x in (165,475):place(fragment('SofasFormal',10,0,2,1.6),x,y0,108,20)
prop(495,214,11,14,0,1,1,(67,95),21)
glow(320,97,200,(14,27,39))
finish((.85,.94,1.15),.85)
# Banqueting kitchen with a hung pot on one hearth, a bread oven and pantry.
interior(8,704,448,hue(flagstone,1.09,.74,.63),STONE,1)
prop(147,154,9,0,0,4,5,(140,146))
wall(147,145,9,2,6,3,1);wall(129,139,9,2,7,1,2)
prop(340,153,9,7.25,2,2,3,(140,140))
wall(343,143,9,6,6)
for x in [143,340]:glow(x,138,126,(99,42,6))
for x in (462,504):prop(x,144,14,1,3,1,3,(42,117))
place(fragment('Barrels',3,0,2,2),596,169,81,35)
prop(162,263,20,3,3,3,2,(180,103))
for x,y,u,v in [(109,231,4,25),(155,228,7,0),(207,232,6,25)]:wall(x,y,11,u,v,1,1,(32,32))
prop(564,344,8,0,34,4,3,(155,113))
wall(518,307,11,7,0);wall(591,308,19,3,2);wall(615,301,19,5,2)

prop(95,373,9,0,11,2,2)
prop(201,362,6,1,8,2,2)
finish((1.1,.96,.86))
# Smithy. The hood and fired hearth are different parts of one forge.
interior(9,640,448,hue(ash,.86,.85,.97),STONE,'vault')
prop(335,171,12,12,4,4,4,(172,143))
wall(335,104,12,0,0,4,4,(138,96))
glow(335,123,151,(157,62,4))
prop(525,165,12,0,10,4,2)
wall(529,98,12,7,29,6,2,(135,54))
prop(129,154,12,2,25,2,2,(98,90))
prop(116,244,12,12,25,2,2,(115,91))
wall(112,212,6,7,0,1,1)
prop(503,283,12,13.31,32,1.64,1,(79,51))
prop(501,362,12,2,35,2,1,(112,54))
prop(131,363,12,12,37,1,1,(62,62))
finish((1,.95,1.04),.81)
# State floor. The stair well meets two colonnades and two public doors.
interior(12,896,512,stone,STONE,0)
mat(128,225,20,4)
door(176);door(720)
for x in (76,277,619,820):column(x,174)
for x in (333,563):flag(x,120,14)
for x in (80,276,620,816):column(x,431)
for x in (176,720):place(fragment('Planters',0,1,1,2),x,414,65,16)
stair(448,54,152,1)
stair(448,364,148,0)
for x in (176,720):glow(x,185,141,(38,29,20))
finish((.99,.97,1.04))
# Working level. Stores and spare parts flank the service way to town.
interior(13,896,480,flagstone,STONE,1)
door(176);door(720)
stair(448,48,155,1)
for x in (75,273,620,821):wall(x,109,7,18,3,1,1,(42,64))
prop(137,400,8,9,20.42,2.06,3.6)
prop(221,409,8,3,21.4,3,1.6)
place(fragment('Barrels',2,0,1,2),302,403,45,14)
transport('royal coach',668,407,146)
place(fragment('Chests',3,1),550,409,47,12)
flag(301,118,10);flag(594,118,11)
mat(400,299,3,4,(.86,.88,.92))
glow(448,407,172,(47,31,11))
finish((1,.94,.83))
# King's court. Two side aisles, a raised throne dais and a clear drill floor.
interior(0,704,608,stone,STONE,0)
# The cloth of estate, the household colours and two high traceried windows.
for x in (148,556):
 wall(x,120,0,26,22,2,2,(72,81))
 glow(x,133,111,(9,18,34))
for x in (228,476):
 flag(x,119,14)
 wall(x,62,11,14,40,1,1,(33,33))
for x in (317,352,387):wall(x,132,33,5,3,1,3,(36,119))
wall(352,125,33,0,0,3,2,(164,111))
mat(240,130,7,3,(1.05,.81,.88))
for x in range(208,496,32):put(hue(tex(4,2.16,9.12,.72,.685,(32,32)),.84,.84,.94),x,226)
hit(208,226,288,32,STONE)
mat(272,260,5,9,(1.01,.81,.9))
prop(352,145,17,0,0,1,2,(58,103),24)
for x in (209,495):
 prop(x,203,3,2,14,1,3,(41,111),19)
 glow(x,117,102,(54,27,8))
# The west board is laid for the poor. To the east, messengers await an audience.
# All sides of the full-height linen, including the front hem, belong to the board.
for x in (162,542):
 prop(x,412,20,0,5,3,4,(142,158))
 for y in (326,398):prop(x+(76 if x<352 else -76),y,20,2,1,1,2,(23,70),44)
 wall(x,319,11,10,13,1,2,(29,58))
 glow(x,271,88,(70,32,8))
for x,y,u,v in [(141,333,5,25),(181,335,1,25),(150,367,6,0),(180,366,3,23),
 (525,332,6,0),(562,336,6,2),(521,371,7,2),(565,372,10,2)]:
 wall(x,y,11,u,v,1,1,(31,31))
for x in (73,631):
 for y in (186,366,532):column(x,y)
# Carved household badges above the two lower benches.
for x in (165,539):
 prop(x,501,8,6,35,2,2,(112,61))
 glow(x,451,119,(28,15,3))
glow(352,168,188,(44,22,6))
finish((.98,.91,.97),.84)
# Aster. South row is a bakery and ironmonger's yard, north row is food,
# textiles, music and the stranded carter. All four edges of a stall are solid.
def facade(cx,w,base,k):
 u=cx-w//2
 roof=[(1,0),(19,8),(1,8),(19,0),(1,16),(19,16),(1,13),(19,13),(1,5),(19,5),(1,21),(19,21),(19,0),(1,8),(19,5),(1,16),(19,8)][k]
 x,y=[(13,24),(31,27),(19,24),(19,27),(13,30),(1,24),(13,27),(19,30),(31,24),(1,27),(1,30),(31,30),(13,27),(1,24),(13,24),(19,30),(31,24)][k]
 eaves=min(base-110,[55,76,53,68,58,53,67,48,60,58,62,48,58,50,60,54,58][k])
 fill(tex(15,12 if x==13 else 30 if x==31 else x,y,3,3,(87,112)),u+4,base-112,w-8,112)
 cut(u+4,base-112,w-8,112,42)
 fill(tex(15,*roof,3,3,(88,eaves)),u,base-108-eaves,w,eaves)
 cut(u,base-110,w,5,140);cut(u+4,base-105,w-8,12,64)
 for side in (-1,1):
  if side<0:cut(u+4,base-108,8,108,95)
  else:cut(u+w-12,base-108,8,108,120)
  offset=(w-67)//4+33
  if k in (1,6,10,12,15):wall(cx+side*offset,base-27,7,20,(k+1 if k==12 else k)%3,1,1,(26,35))
  elif k in (0,3,4,11,13,14,16):wall(cx+side*offset,base-28,15,36+(k+1 if k==4 else k)%3,22,1,2,(29,56))
  elif k in (5,8):wall(cx+side*offset,base-24,11,(13 if k==8 else 15),41,1,2,(27,59))
  elif k==7:wall(cx+side*offset,base-30,23,side+4,30,1,2,(16,45))
  elif k==2:wall(cx+side*offset,base-18,8,side+3,38,1,3,(34,74))
  else:wall(cx+side*offset,base-32,11,side+4,39,1,1,(26,33))
 newdoor(k,cx,base)
 if k<10:plate([0,1,3,4,2,29,22,3,4,23][k],cx,base-75,27)
 elif k==14:wall(cx,base-72,8,13,45,1,1,(31,31))
 elif k==15:wall(cx,base-72,8,14,2,1,1,(26,33))
 elif k==11:wall(cx,base-72,11,4,25,1,1,(34,22))

site=None
start(10,1792,576,hue(stone,1.24,1.18,1.11),STONE,160,34,4)
# Separate holdings along the north side, with a clear yard for the carter.
for i,(u,v) in enumerate(zip([0,193,432,696,954,1302,1574],[193,432,696,954,1302,1574,1792])):
 site=['Dovecote','Bakers hall','Gilt scales','Money changer','Cartwright','Lamp house','Granary'][i]
 x=[98,298,585,813,1112,1451,1686][i]
 facade((u+v)//2,v-u,160,10+i)
 site=None
for y in (175,382,526):fill(tex(7,2,3.16,1,.46),0,y,W,14)
hit(0,160,W,5);hit(0,516,W,60)
for j,x in enumerate([298,585,813,1451]):
 prop(x,249,8,6,35,2,2,(94,45))
for x in (230,365):topiary(x,236,76)
prop(521,221,8,2,14);prop(877,222,8,3,14)
prop(126,248,8,0,16,2,2,(86,84))
for x in [412,435]:prop(x,249,8,2,14)
prop(962,252,8,0,20.25,1.95,2.5,(65,84))
transport('dray',1192,254,124)
prop(1301,254,8,13,45)
place(fragment('Barrels',0,0,1,2),1630,219,43,12)
# One memorial table and the scrap scales retain their quest approaches.
prop(209,484,8,0,34,4,3,(158,105))
# The ferryman's votive is laid out between the chapel lamps.
place(fragment('Lighting',0,3),166,435,34)
place(fragment('Lighting',0,3),249,435,34)
votive=Image.open('assets/icon53.png').convert('RGBA')
object(votive.resize((35,35),0),205,447,0,0)
for q in (166,249):glow(q,403,47,(64,26,8))
tex(11,7,0).save('assets/ex1.png')
votive.save('assets/ex3.png')
prop(433,492,11,3,0,2,2,(74,72),43)
place(fragment('Barrels',1,0,1,2),386,493,41,17)
transport('porter',570,500,141)
for x in (730,922):prop(x,487,7,17,4,1,2,(47,93))
prop(827,488,8,0,18,2,2,(111,113))
for x in (664,1581):place(fragment('Planters',1,0,1,3),x,504,53,12)
prop(1117,479,8,6,35,2,2,(118,50))
prop(1356,503,8,0,34,4,3,(147,110))
wall(1356,453,11,7,1,1,1,(34,34))
wall(1310,450,12,3,28);wall(1403,454,12,7,28)
prop(1654,482,12,2,25,2,2,(109,95))
fill(tex(21,4,0,3,2),0,516,W,60)
for x in (195,523,844,1215,1536):glow(x,293,190,(23,15,3))
finish((1.01,.99,.97),.94)
# Gatehouse. Crenellated curtain masonry, a barred armoury, rolls and equipment.
site="East gate"
start(11,832,512,hue(tex(15,32,31),.69,.76,.91),STONE,224,54,3)
fill(tex(15,30,27,3,3),0,0,W,224)
for x in [80,242,550,732]:
 wall(x,210,15,37,22,1,2,(76,149))
 wall(x,212,22,4.1,1,2.65,1,(81,78))
for x in (157,633):flag(x,173,13)
wall(397,227,21,1,4,3,3,(186,186))
wall(397,72,11,8,40,1,1,(56,53))
for x in (40,303,488,788):prop(x,262,15,9,58,1,3,(43,122),27)
prop(143,295,10,10,8,2,2,(139,83))
wall(145,263,11,8,2)
candle(97,252,1)
place(fragment('Chests',3,0),239,293,53,21)
fill(tex(15,30,27,3,3),0,456,W,56)
for x in (170,650):prop(x,447,12,4,25,2,2,(93,78))
for x in (338,455):prop(x,438,8,3,15)
fill(tex(4,2.2,9.15,.55,.7,(24,22)),739,269,93,145)
cut(739,269,93,145,120);hit(739,269,93,145,IRON)
for x in (303,488):glow(x,182,136,(64,28,5))
finish((.9,.92,1.05))
# Re-read immutable outdoor maps & masks from Bells. No second-generation
# colour transforms if the map compiler is invoked more than once.
site=None
meta=json.loads(Path('manifest.json').read_text())
raw=b''.join(Path(a['file']).read_bytes() for a in meta['parts'])
p=meta['pack']['offset'];base={}
while True:
 fn,size=struct.unpack_from('<24sI',raw,p);p+=28
 if not size:break
 name=fn.rstrip(b'\0').decode()
 if name.startswith(('solid','zone')):base[name]=Image.open(io.BytesIO(raw[p:p+size]))
 p+=(size+3)&~3
for z in (1,2,3):
 Z=z
 if z!=3:base[f"zone{z}.png"]=Image.open("pipeline/wood.png" if z==1 else "pipeline/village.png")
 img=base[f'zone{z}.png'].convert('RGBA');W,H=img.size
 m=np.array(base[f'solid{z}.png'].convert('L'))[:H,:W] if z==3 else np.zeros((H,W),dtype=np.uint8)
 Y,X=np.indices(m.shape)
 path=(abs(Y-302)<46 if z==1 else abs(Y-339)<47 if z==2 else abs(X-400)<44)
 mask=Image.fromarray(np.where(m,255,np.where(path,GRIT,GRASS)).astype('uint8'));d=ImageDraw.Draw(mask)
 if z==1:
  hit(0,0,W,228);hit(0,365,W,H-365);hit(761,349,132,19);hit(415,221,113,13);hit(1228,220,26,36)
  hit(742,192,117,58);hit(715,230,22,23);hit(124,350,90,32)
  # A slipped load rests just beyond the thrown wheel.
  depth_start(W,H)
  transport('wreck',815,251,143)
  for x,y,t in [(725,253,tex(8,13,45)),(1241,254,tex(8,5,2,1,2)),(169,418,Image.open('assets/ex10.png'))]:
   t=t.crop(t.getbbox());u=x-t.width//2
   depth.paste((0,y>>8,y&255),(u,y-t.height,u+t.width,y),t.getchannel('A'))
  dress(z)
  depth_save(z)

 elif z==2:
  # Keep the west farmstead. The east house is a brewers' guildhall.
  ledger['West croft'].update(['farm thatch','cottage frame','3@4,15:1x2','0@11,14:2x2','window flowers'])
  ledger['Cattle shed'].update(['hay barn','haystacks','silo','trough'])
  depth_start(W,H);site='Brewhouse'
  log('farm slate')
  put(hue(tex(15,19,27,3,3,(184,87)),.8,.84,.91),478,153)
  newdoor(9,570,242)
  for j in (511,629):
   wall(j,213,7,18,2,1,2,(39,56))
   wall(j,237,11,3,0,1,1,(36,34))
  site=None
  hit(0,0,W,236);hit(450,294,60,41);hit(471,269,19,32);hit(510,311,25,22)
  for x,y,w in [(90,256,52),(256,262,32),(302,245,123),(413,253,35),(599,262,28),(658,266,34),(732,251,52),(793,252,63),(885,257,203),(1128,295,32),(41,295,30)]:hit(x,231,w,y-231)
  hit(0,410,W,H-410)
  hit(0,398,312,19);hit(402,392,276,22);hit(837,393,379,22)
  hit(390,410,294,24)
  transport('hay',356,247,102)
  assert seen==set(vehicles)
  depth_save(2)

 else:
  depth_start(W,H);dress(z)
  hit(0,0,W,216);hit(0,0,298,H);hit(502,0,W-502,H)
  hit(0,216,358,46);hit(443,216,357,46)
 img.convert('RGB').save(f'assets/zone{z}.png')
 mask.save(f'assets/solid{z}.png')

# Shop doors on the trade circuits. Separate room ids keep local travel reversible.
def plate(i,x,y,n=30,deep=0):
 log(f"icon{i}")
 a=Image.open(f'assets/icon{i}.png').convert('RGBA')
 a=a.resize((round(a.width*n/max(a.size)),round(a.height*n/max(a.size))),0)
 object(a,x,y,deep,0)
def shopfront(x,w,j,city):
 global site
 k=j+(0 if city else 5)
 site=trades[k]
 facade(x,w,702,k)
 hit(x-w//2+4,594,w-8,108)
 site=None
for z,lanes,shops in [(10,[335,1034,1225,1505],[(170,230),(529,279),(874,211),(1370,182),(1644,189)]),(2,[340,755],[(148,218),(481,148),(630,125),(902,156),(1072,164)])]:
 Z=z
 old=Image.open(f'assets/zone{z}.png').convert('RGBA')
 W,H=old.width,880
 img=Image.new('RGBA',(W,H),'#342939');put(old,0,0)
 depth_start(W,H)
 if z==10:depth.paste(Image.open('assets/depth10.png'),(0,0))
 else:
  depth.paste(Image.open("assets/depth2.png"),(0,0))
  for x,y,t in [(481,336,tex(8,0,13,2,2)),(481,269,tex(8,8.22,14,2.31,2,(93,42))),(759,251,Image.open('assets/ex7.png'))]:
   t=t.crop(t.getbbox());u=x-t.width//2
   depth.paste((0,y>>8,y&255),(u,y-t.height,u+t.width,y),t.getchannel('A'))
 mask=Image.new('L',(W,H),255);mask.paste(Image.open(f'assets/solid{z}.png'),(0,0));d=ImageDraw.Draw(mask)
 city=z==10
 floor=hue(stone,1.14,1.09,1.04) if city else old.crop((539,314,606,370))
 material=STONE if city else GRIT
 if city:
  fill(hue(stone,.69,.71,.78),0,568,W,312)
  hit(4,568,W-8,258,STONE)
 else:
  # Continue the canopy with foliage, never the lower half of a haystack.
  canopy=old.crop((10,444,201,513))
  # Keep the gardens intact. Crossfade from the hedge into a second
  # leafy row behind the roofs without painting through fence posts.
  fill(canopy,0,509,W,371)
  for y in range(509,528):
   img.paste(old.crop((0,y,W,y+1)),(0,y),Image.new('L',(W,1),round(255*(527-y)/18)))
  hit(0,528,W,352)
  hit(4,670,W-8,23,GRASS)
 fill(floor,0,693,W,132);hit(4,693,W-8,131,material)
 for x in lanes:
  y=516 if city else 390
  r=33 if city else 43
  if city:
   fill(floor,x-r,y,r*2,750-y)
   for edge in (x-r-4,x+r):cut(edge,y,4,693-y,96)
  else:
   # Dappled edges where the track meets the forest.
   track=Image.new('RGBA',(120,355));tmp=img;img=track;fill(floor,0,0,120,355);img=tmp
   v,u=np.indices((355,120))
   alpha=np.clip((54-abs(u-60+np.sin(v*.06)*3)-3*np.sin(v*.11)-2*np.cos(v*.64))*17,0,255)*np.clip(v/18,0,1)
   img.paste(track,(x-60,y),Image.fromarray(alpha.astype('uint8')))
  hit(x-r if city else x-51,y,r*2 if city else 102,760-y,material)
 for j,(x,w) in enumerate(shops):shopfront(x,w,j,city)
 if city:
  # Open square between the through lanes. The coping at the north
  # meets the wall, and the public fountain occupies only its own base.
  fill(floor,1067,516,125,209);hit(1067,516,125,209,STONE)
  for edge in (1063,1192):fill(floor,edge,516,4,177);hit(edge,516,4,177,STONE)
  prop(1130,655,8,0,16,2,2,(84,82))
  fill(tex(21,4,0,3,2),0,827,W,53)
  for x in (52,1750):topiary(x,716,78)
 else:fill(canopy,0,824,W,56)
 dress(z)
 depth_save(z)
 img.convert('RGB').save(f'assets/zone{z}.png');mask.save(f'assets/solid{z}.png')

# Distinct shop plans. Floors wrap into the darkened return around the exit.
def lodging(z,ground,back,material,light,level=128):
 global site
 site=trades[z-14 if z<24 else 3 if z<26 else 8]
 tile=tex(*ground)
 start(z,640,448,tile,material,level,40,36)
 fill(tex(*back),0,0,W,level)
 cut(0,0,W,level,52)
 for x in (0,604):
  fill(tile,x,0,36,H);cut(x,0,36,H,116)
  cut(x+33 if x==0 else x,0,4,H,189)
 for x in (0,376):
  fill(tile,x,408,264,40);cut(x,408,264,40,151)
 for j in range(28):
  cut(36,level,568,j,4)
  cut(36,level,j,H-level,3);cut(604-j,level,j,H-level,3)
 # The floor material runs over the sill.
 hit(264,396,112,52,material)
 for i in range(5):
  cut(264,398+i*10,112,4,128);cut(264,402+i*10,112,6,16+28*i)
 glow(*light)
def counter(z,src,w,h):
 x=320 if z<19 else 287
 a=tex(*src,(w,h))
 l,t,r,b=a.getbbox()
 span=(r-l)//2
 surfaces.append((z,x-span+3,x+span-3,222-(b-t),213,222))
 object(a,x,222)
 # The keeper stands behind the desk.
 d.ellipse((x-12,168,x+12,184),255)
def roomrug(x,y,w,h,src):
 wall(x,y,*src,(w,h));hit(x-w//2,y-h,w,h,CLOTH)
# Moon apothecary, distillery and herbaria
lodging(14,(5,9,1,1,1),(15,12,27,3,3),WOOD,(484,220,182,(12,68,64)))
roomrug(320,372,124,138,(23,14,2,2,2))
for x in (97,152,473,528):prop(x,153,14,1,3,1,3,(55,131),29)
wall(320,122,5,12,3,1,2,(78,94))
counter(14,(25,3,4,3,2),201,66)
for i in range(4):wall(255+i*39,185,32,i,2,1,1,(30,38))
prop(511,257,30,0,3,1,1,(88,90))
prop(128,255,10,6,12,3,2,(136,73))
for j in range(4):wall(84+31*j,228,11,1+j,29)
for x in (109,511):prop(x,356,26,0,1,1,2,(67,93),27)
glow(122,135,120,(62,53,19));finish((.89,1.06,1.01))
# Royal forge, coal bunker and double furnace
lodging(15,(15,14,31),(22,0,1,3,3),IRON,(125,157,155,(122,40,9)))
for x in (107,225):
 prop(x,157,12,8,4,4,4,(128,118),42)
 wall(x,84,12,4,0,4,4,(128,88))
wall(446,122,12,0,25,2,2,(112,95))
wall(536,119,12,10,16,1,1,(78,82))
counter(15,(24,5,0,3,2),171,72)

prop(511,260,12,13.32,32,1.64,1,(90,48))
prop(125,294,12,4,10,4,2,(148,92))
prop(167,365,12,2,35,2,1,(107,62))
prop(505,368,12,13,37,3,1,(155,62))
glow(473,266,148,(57,32,17));finish((1.02,.98,1.09))
# Silk House, upright loom, samples, fitting screen and a dress form
lodging(16,(3,3,0),(15,30,24,3,3),WOOD,(305,183,204,(65,28,41)))
roomrug(321,375,145,140,(5,1,0,3,3))
for x in (210,430):
 wall(x,112,15,38,22,1,2,(49,91))
 wall(x,126,33,8,0,3,2,(113,109))
wall(320,109,23,4,12,1,2,(41,66))
prop(110,199,23,14,0,2,2,(114,153),66)
prop(529,169,23,12,19,2,2,(115,118),40)
counter(16,(25,0,2,2,3),184,55)
wall(275,197,23,5,18,1,1,(65,38))
prop(506,242,23,12,6.5,2,1.5,(109,69))
for j in range(3):prop(92+37*j,348,23,8+j,29.25,1,2.75,(44,121),29)
prop(506,352,23,0,21,2,2,(73,107),38)
prop(207,340,23,1,14.5,1,1.5,(46,62))
glow(106,219,128,(40,16,56));finish((1,.92,1.07))
# Brass Hart, alehouse with dining alcove and paired chamber doors
lodging(17,(22,1,5),(15,6,24,3,3),WOOD,(321,132,203,(73,37,7)))
for x in (123,515):newdoor(16,x,132)
wall(320,109,11,2,34,1,1,(80,88))
for x in (221,419):wall(x,122,11,13,13,1,2,(41,82))
counter(17,(10,1,8,3,2),202,62)
for j in range(2):wall(344+41*j,197,11,1+j,17,1,1,(23,23))
prop(135,344,10,10,6,2,2,(115,89))
wall(135,305,11,6,27,1,1,(48,36))
prop(504,360,11,3,0,2,2,(94,91),55)
for x in (69,205):prop(x,335,20,0,2,1,1,(42,48))
finish((1.08,.93,.82))
# West Armoury, guard lockers and a wall of mounted shields
lodging(18,(7,1.25,.25,2,2),(15,1,27,3,3),STONE,(313,150,184,(34,43,59)))
for i in range(6):wall(89+i*92,118,11,8+i,39,1,1,(60,70))
for x in (122,518):prop(x,207,12,4,25,2,2,(128,114),43)
counter(18,(25,4,1,2,3),172,58)
plate(2,281,197,28);plate(25,361,198,26)
prop(118,365,6,6,8,1,2,(78,135),39)
prop(505,351,12,6,25,2,2,(137,107))

finish((.96,1,1.11))
# Hedge remedies, kiln and a winter garden
lodging(19,(15,32,28),(22,1,0,2,4),STONE,(486,207,175,(71,62,18)))
prop(119,151,9,7.5,2,2,3,(88,125),36)
wall(119,148,9,3,6)
wall(290,113,3,4,15,1,2,(52,94))
wall(290,122,33,8,9,3,2,(161,103))
for x in (410,566):prop(x,172,5,10,3,1,2,(49,85),24)
counter(19,(10,6,10,3,2),170,61)

prop(489,269,9,4,13,2,2,(107,99))
for x in (89,157,449,525):
 prop(x,364,26,1,0,1,3,(65,98),29)

# The retort neck abuts loose sparks and its bowl projects outside the grid.
still=sheets[9].crop((272,256,344,352))
still.info['asset']='retort'
object(still,118,282,36)
glow(117,131,113,(75,26,11));finish((.93,1.04,.85))
# Village forge, brick hearth, hand tools, quench tub and bellows
lodging(20,(7,14,9,3,2),(15,19,27,3,3),IRON,(493,154,186,(105,34,7)))
prop(491,164,12,0,17,4,2,(190,148),51)
wall(447,164,12,4,18,2,1,(76,35))
wall(138,118,24,0,7,4,1,(178,66))
counter(20,(24,8,0,3,2),181,65)
wall(233,187,24,2,10,2,1,(50,35))
prop(110,267,12,2,35,2,1,(111,87))
prop(511,260,12,12,33,1,1,(89,55))
prop(165,367,24,8,3,3,1,(129,62))
prop(506,365,12,12,23,1,1,(128,62))
glow(139,264,132,(23,30,49));finish((1.04,.93,.87))
# Wool & Linen, spinning wheels and baskets
lodging(21,(15,32,25),(15,1,24,3,3),STONE,(244,185,201,(64,43,14)))
for j in range(9):wall(245+37*j,126,23,5+j,12,1,2,(41,65))
prop(134,170,23,8,19,2,2,(122,150),56)
counter(21,(10,1,12,3,2),169,66)
wall(332,200,23,4,18,1,1,(66,39))
prop(506,242,23,14,4.5,2,1.5,(125,78))
for i in range(3):prop(82+i*49,344,23,i,16.5,1,1.5,(46,54))
# Frame, drive band and wheel are three separate animation layers.
for j,(x,y) in enumerate([(115,251),(494,369)]):
 wheel=Image.new('RGBA',(52,52))
 wheel.alpha_composite(sheets[23].crop((276,18,305,56)),(2,14))
 wheel.alpha_composite(sheets[23].crop((21+64*j,34,62+64*j,64)),(4,15))
 wheel.alpha_composite(sheets[23].crop((25+64*j,3,59+64*j,29)),(8,16))
 wheel.info['asset']=f'spinning-wheel-{j}'
 object(wheel.resize((108,108),0),x,y,27)
finish((1.07,.99,.92))
# Bell Inn, common room musicians' bench
lodging(22,(15,32,28),(15,24,27,3,3),WOOD,(151,231,202,(37,42,67)))
for x in (123,515):newdoor(15,x,132)
wall(290,117,11,0,39,1,1,(55,65))
for x in (213,371):wall(x,112,11,13,0,1,1,(47,60))
counter(22,(10,6,8,3,2),171,57)
wall(252,193,11,2,25,1,1,(42,32))

prop(91,268,11,10,0,1,1,(56,58))
prop(500,348,11,12,0,1,2,(81,93))
prop(430,370,11,13,1,1,1,(58,59),23)
glow(429,187,153,(79,39,8));finish((.95,1,1.08))
# Oak & Iron, fletcher and shield maker
lodging(23,(15,32,31),(15,6,30,3,3),STONE,(277,164,196,(79,34,15)))
for x in (108,474,548):wall(x,127,8,3,48,1,1,(69,88))

counter(23,(24,0,0,2,4),192,96)
wall(279,201,24,0,9,2,1,(49,26))
prop(118,365,12,2,25,2,2,(129,113))
prop(501,358,24,2,0,2,4,(117,157))
plate(24,501,293,53)
prop(119,214,24,8,13,2,1,(129,69))
finish((1.02,.95,.89))
def bed(x,i,u,w,h):
 # The LPC kit stores headboard and blanket as separate tile layers.
 fabric=tex(i,u,2,2,2,(w,h-42))
 pillows=tex(i,u,0,2,2)
 pillows=pillows.crop(pillows.getbbox()).resize((w,38),0)
 base=tex(25,0,2,2,3,(w,h)) if i==13 else tex(25,2,1,2,3,(w,h))
 for a in (fabric,pillows):log(a.info['asset'])
 base.alpha_composite(pillows,(0,9))
 base.alpha_composite(fabric,(0,42))
 object(base,x,222)
# Two suites at the Brass Hart, two much humbler rooms at the Bell.
lodging(24,(22,1,5),(15,6,24,3,3),WOOD,(497,171,160,(68,42,12)))
bed(500,13,0,113,158)
wall(305,117,11,4,34,1,1,(77,76))
prop(110,167,31,1,3,1,2,(57,119),30)
prop(136,311,28,2,4,2,1,(133,94),57)
wall(304,335,11,13,36.25,3,2.75,(165,112))
finish((1.04,.91,.79))
lodging(25,(22,1,5),(15,6,24,3,3),WOOD,(136,175,143,(67,21,33)))
bed(127,13,24,114,161)
wall(156,124,33,0,3,3,2,(160,112))
prop(503,176,14,0,0,2,2.6,(93,118),36)

prop(485,336,28,14,4,2,1,(161,82))
finish((1.01,.89,.97))
lodging(26,(15,32,28),(15,24,27,3,3),WOOD,(310,135,177,(47,52,66)))
bed(500,27,8,103,154)
prop(125,198,24,15,3,1,3,(55,167),23)
wall(323,116,5,12,3,1,2,(67,94))
prop(125,357,20,3,0,2,3,(105,108))
wall(123,321,11,4,17,1,1,(41,38))
finish((.94,1.01,1.09))
lodging(27,(15,32,28),(15,24,27,3,3),WOOD,(116,168,166,(64,43,23)))
bed(127,27,16,106,146)
prop(517,174,14,3,0,1,2.6,(54,121),37)
place(fragment("Flowers",4,3),556,278,61,14)
wall(300,111,11,9,41,1,2,(47,99))
prop(490,333,14,4,3,1,3,(81,133),35)
finish((1,.96,.9))
exportField()
assert set(trades)<=ledger.keys()
audit=[]
for a,b in combinations(sorted(ledger),2):
 common=sorted(ledger[a]&ledger[b])
 if len(common)>1:print('Overlap',a,b,common)
 audit.append((len(common),a,b,common))
Path('notes/buildings.json').write_text(json.dumps({a:sorted(b) for a,b in sorted(ledger.items())},indent=2)+'\n')
print(len(ledger),'buildings,',len(audit),'pairs, maximum',max(audit)[0])
assert max(audit)[0]<=1

# Inspection art is drawn from the very same sprites as the world objects.
for n,a in enumerate([fragment('Chests',2,0),tex(11,14,0),tex(11,6,0),
 tex(9,7.25,2,2,3),tex(8,13,45),Image.open('assets/relic9.png'),tex(11,10,2),
 fragment('Chests',1,0),tex(18,3,3,3,1)],4):
 a.crop(a.getbbox()).save(f'assets/relic{n}.png')
