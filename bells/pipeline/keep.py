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
def tex(i,x,y,w=1,h=1,sz=None):
 a=sheets[i].crop(tuple(round(n*32) for n in (x,y,x+w,y+h)))
 if sz:a=a.resize(sz,0)
 return a
def hue(a,r,g,b):
 c=np.array(a,dtype=float)
 c[:,:,:3]*=[r,g,b]
 return Image.fromarray(c.clip(0,255).astype('uint8'))
def put(a,x,y):img.alpha_composite(a,(int(x),int(y)))
def fill(a,x,y,w,h):
 for v in range(y,y+h,a.height):
  for u in range(x,x+w,a.width):
   put(a.crop((0,0,min(x+w-u,a.width),min(y+h-v,a.height))),u,v)
def hit(x,y,w,h,v=255):d.rectangle((x,y,x+w-1,y+h-1),v)
def cut(x,y,w,h,opacity=80):
 img.alpha_composite(Image.new('RGBA',(w,h),(19,12,38,opacity)),(x,y))
def glow(x,y,r,c=(94,50,18)):lights.append((x,y,r,c))
def object(a,cx,y,deep=None,sh=1):
 # Anchor and shadow at the foot of the object, cropped of atlas padding.
 if not a.getbbox():raise ValueError(("empty atlas region",cx,y))
 a=a.crop(a.getbbox());w,h=a.size
 if h>y:a.thumbnail((w,max(1,y-1)),0);w,h=a.size
 x=max(0,min(W-w,cx-w//2))
 if sh:
  mask=Image.new('L',(w+40,40))
  ImageDraw.Draw(mask).ellipse((10,6,w+30,33),int(sh*161))
  img.paste('#1a1127',(x-20,y-23,x+w+20,y+17),mask.filter(ImageFilter.GaussianBlur(6)))
 if deep!=0:hit(x+1,y-min(deep or h,h),max(1,w-2),min(deep or h,h)+1)
 put(a,x,y-h)
 # Encode foot depth, preserving the silhouette of each source sprite.
 if deep!=0:depth.paste((0,y>>8,y&255),(x,y-h,x+w,y),a.getchannel('A').point(lambda v:255 if v>=90 else 0))
def prop(x,y,i,u,v,w=1,h=1,sz=None,deep=None,sh=1):
 object(tex(i,u,v,w,h,sz),x,y,deep,sh)
def wall(x,y,i,u,v,w=1,h=1,sz=None):prop(x,y,i,u,v,w,h,sz,0,0)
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
 stair(w//2,h-50,50,0)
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
 for j in range(h):
  cut(cx-56,y+j,112,1,int(169*(1-j/h if north else j/h)))
def door(x,royal=False):
 if royal:wall(x,132,3,3,13,2,2,(98,98))
 else:wall(x,132,0,11,14,2,2,(96,96))
def lightwindow(x,y=119):
 wall(x,y,3,4,15,1,2,(49,96))
 glow(x,y-45,121,(29,47,64))
def park(x,y):prop(x,y,3,7,17,1,2,(43,85))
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
 lightwindow(x);wall(x,120,11,6,46,3,3,(102,108))
prop(125,240,3,3,7,2,3,(102,141))
prop(115,279,6,4,8,2,1,(73,41))
prop(492,167,3,1,14,1,3,(47,122),27)
wall(555,109,18,1,0,1,2,(40,82))
prop(529,242,20,3,3,3,2,(132,88))
wall(488,211,11,7,0,1,1,(32,32))
candle(566,204,2)
prop(524,289,3,1,17)
prop(135,374,11,10,37,3,2,(124,75),0,0)
park(560,371)
glow(122,163,175,(51,26,7))
finish((1.05,.94,.89))
# High gallery with a portrait cycle and a memorial to the ferryman.
interior(5,896,448,oak,WOOD,'oak')
mat(128,216,20,3,(.8,.92,1.4))
door(160,True);door(736,True)
for x,u,v in [(80,0,0),(276,1,0),(616,2,0),(816,0,2)]:
 wall(x,117,18,u,v,1,2,(48,96));glow(x,86,76,(46,31,12))
for x in (345,551):lightwindow(x)
wall(448,99,18,3,3,3,1,(143,48))
prop(448,160,3,2.65,17,1.7,1,(112,48))
wall(448,135,11,7,1)
for x in (98,798):park(x,186)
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
for x,y,u,v in [(471,278,7,1),(537,270,6,0),(508,329,6,1),(556,315,8,2)]:wall(x,y,11,u,v)
candle(554,259,0)
prop(424,302,3,7,13,1,2)
prop(330,171,6,6,6,1,2,(58,82))
glow(299,280,164,(30,19,7))
finish((.94,.89,.82),.83)
# Oratory with rose window, altar, antiphonary, choir stalls and organ.
interior(7,640,512,stone,STONE,0,160)
for x in (114,526):wall(x,139,0,16,13,3,5,(65,110))
wall(320,147,0,12,25,4,4,(146,146))
for x in (201,439):flag(x,139,12)
mat(272,206,3,7,(.38,.96,1.98))
for x in (79,561):column(x,194)
prop(320,201,20,0,5,3,4,(126,89))
wall(320,169,11,6,1)
for x in (277,363):candle(x,166,3)
for y0 in (286,354,422):
 for x in (165,475):prop(x,y0,8,6,35,2,2,(138,56))
prop(495,215,5,14.4,5,2.7,3,(98,93))
glow(320,97,200,(32,53,77))
finish((.85,.94,1.15),.85)
# Banqueting kitchen with a hung pot on one hearth, a bread oven and pantry.
interior(8,704,448,hue(flagstone,1.09,.74,.63),STONE,1)
prop(147,154,9,0,0,4,5,(149,157))
wall(147,145,9,2,6,3,1);wall(129,139,9,2,7,1,2)
prop(340,153,9,7,2,3,3,(140,140))
wall(343,143,9,6,6)
for x in [143,340]:glow(x,138,126,(99,42,6))
for x in (462,504):prop(x,144,14,1,3,1,3,(42,117))
prop(602,165,11,0,0,3,3)
prop(162,263,20,3,3,3,2,(180,103))
for x,y,u,v in [(109,231,4,25),(155,228,10,25),(207,232,6,25)]:wall(x,y,11,u,v,1,1,(40,40))
prop(564,344,8,0,34,4,3,(155,113))
wall(518,307,11,6,1);wall(591,308,19,3,2);wall(615,301,19,5,2)
wall(560,70,11,6,29,4,1)
prop(95,373,9,0,11,2,2)
prop(201,362,6,1,8,2,2)
finish((1.1,.96,.86))
# Smithy. The hood and fired hearth are different parts of one forge.
interior(9,640,448,hue(ash,.86,.85,.97),STONE,'vault')
prop(335,171,12,12,4,4,4,(172,143))
wall(335,99,12,0,0,4,4,(172,122))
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
for x in (176,720):prop(x,414,3,7,17,1,2,(43,85))
stair(448,54,152,1)
stair(448,364,148,0)
for x in (176,720):glow(x,185,141,(38,29,20))
finish((.99,.97,1.04))
# Working level. Stores and spare parts flank the service way to town.
interior(13,896,480,flagstone,STONE,1)
door(176);door(720)
stair(448,48,155,1)
for x in (75,273,620,821):wall(x,109,7,18,3,1,1,(42,64))
prop(140,400,8,9,20.48,2,3.45)
prop(220,409,8,3,22,3,1)
prop(302,403,8,2,14)
prop(742,413,8,6.12,44,3.75,2.4,(156,103))
prop(626,424,8,13,45,1,1)
flag(301,118,10);flag(594,118,11)
mat(400,299,3,4,(.86,.88,.92))
glow(448,407,172,(47,31,11))
finish((1,.94,.83))
# King's court. Two side aisles, a raised throne dais and a clear drill floor.
interior(0,704,608,stone,STONE,0)
for x in (123,581):wall(x,115,0,16,13,3,5,(72,111))
for x in (242,462):flag(x,116,14)
for x in (73,631):
 for y in (186,353,516):column(x,y)
for x in (159,545):
 for y in (329,472):prop(x,y,8,6,35,2,2,(109,60))
mat(243,130,7,3)
for x in range(213,490,32):put(hue(tex(4,2.16,9.12,.72,.685,(32,32)),.84,.84,.94),x,226)
hit(213,226,288,32,STONE)
mat(272,260,5,9)
prop(352,145,17,0,0,1,2,(63,115),26)
for x in (209,495):
 prop(x,203,3,2,14,1,3,(41,111))
 glow(x,109,105,(80,40,12))
glow(352,160,206,(33,22,9))
finish((1.02,.95,.99),.89)
# Aster. South row is a bakery and ironmonger's yard, north row is food,
# textiles, music and the stranded carter. All four edges of a stall are solid.
start(10,1792,576,hue(stone,1.24,1.18,1.11),STONE,160,34,4)
for u in [0,208,464,704,951,1207,1488]:
 j=[0,208,464,704,951,1207,1488,1696].index(u)
 width=[208,256,240,247,256,281,304,207][j]
 fill(tex(15,(1,20.1,13.2)[j%3],24,(2,1.65,1.55)[j%3],3),u,70,width,90)
 fill(tex(7,0 if j%2 else 3,4,3,3),u,0,width,73)
 for x in (u,u+width-10):fill(tex(8,1.005,27.6,.13,.33,(10,87)),x,73,10,87)
 for x in (u+48,u+width-48):
  if min(abs(x-n) for n in [298,585,813,1451])>65:wall(x,145,7,20,(0,1,2)[(x//48)%3])
for y in (175,382,526):
 fill(tex(7,2,3.16,1,.46),0,y,W,14)
hit(0,160,W,30)
hit(0,506,W,70)
# Main boulevard. A public spring, guild entrances and the carter's loading yard.
for j,x in enumerate([298,585,813,1451]):
 wall(x,161,0,11,14,2,2,(91,93))
 for side in (-1,1):
  if j==0 or j==3:prop(x+side*64,232,3,7,17,1,2,(41,82),24)
  else:prop(x+side*64,222,8,2 if j==1 else 3,14,1,1,(42,45))
 prop(x,249,8,6,35,2,2,(94,45))
prop(126,248,8,0,16,2,2,(86,84))
for x in [412,435]:prop(x,249,8,2,14)
prop(962,252,8,4.2,23.1,2.69,1.9)
prop(1188,254,8,6.12,44,3.75,2.4,(178,123))
wall(1188,204,11,3,0,2,2,(69,53))
prop(1301,254,8,13,45)
prop(1595,247,7,14,12,2,1)
# One public bread board and the scrap scales retain their quest approaches.
prop(209,484,8,0,34,4,3,(158,105))
for k in range(7):wall(157+(k%4)*32,417+(k//4)*30,11,4+k%5,25)
wall(254,449,11,8,26)
prop(420,500,11,0,0,3,3,(107,99))
prop(571,502,8,6.12,41,3.75,2.4,(145,105))
for x in (730,922):prop(x,487,7,17,4,1,2,(47,93))
prop(827,488,8,0,18,2,2,(111,113))
for x in (664,1581):prop(x,504,7,15,12)
prop(1117,479,8,6,35,2,2,(118,50))
prop(1356,503,8,0,34,4,3,(147,110))
wall(1356,440,11,7,1,1,1,(44,44))
wall(1310,450,12,3,28);wall(1403,454,12,7,28)
prop(1654,482,12,2,25,2,2,(109,95))
fill(tex(21,4,0,3,2),0,516,W,60)
for x in (195,523,844,1215,1536):glow(x,293,190,(23,15,3))
finish((1.01,.99,.97),.94)
# Gatehouse. Crenellated curtain masonry, a barred armoury, rolls and equipment.
start(11,832,512,hue(stone,.94,.94,1.01),STONE,224,54,3)
masonry(0,224)
for x in [80,242,550,732]:
 wall(x,210,0,16,13,3,5,(89,150))
 wall(x,212,22,4.1,1,2.65,1,(81,78))
for x in (157,633):flag(x,173,13)
wall(397,227,0,11,14,2,2,(168,181))
wall(397,72,11,9,39,1,1,(56,53))
for x in (40,303,488,788):column(x,262)
prop(143,295,20,3,3,3,2,(139,83))
wall(145,263,11,6,1)
candle(97,252,1)
prop(239,299,6,6,8,1,2,(41,98))
fill(tex(21,4,0,3,2),0,456,W,56)
for x in (170,650):prop(x,447,12,4,25,2,2,(93,78))
for x in (338,455):prop(x,438,8,2,14)
fill(tex(4,2.2,9.15,.55,.7,(24,22)),739,269,93,145)
cut(739,269,93,145,120);hit(739,269,93,145,IRON)
for x in (303,488):glow(x,182,136,(64,28,5))
finish((.9,.92,1.05))
# Re-read immutable outdoor maps & masks from Bells. No second-generation
# colour transforms if the map compiler is invoked more than once.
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
 if z!=3:base[f"zone{z}.png"]=Image.open(f"assets/field{z}.png")
 img=base[f'zone{z}.png'].convert('RGBA');W,H=img.size
 m=np.array(base[f'solid{z}.png'].convert('L'))
 Y,X=np.indices(m.shape)
 path=(abs(Y-302)<46 if z==1 else abs(Y-339)<47 if z==2 else abs(X-400)<44)
 mask=Image.fromarray(np.where(m,255,np.where(path,GRIT,GRASS)).astype('uint8'));d=ImageDraw.Draw(mask)
 if z==1:
  hit(0,0,W,247);hit(0,372,W,H-372)
  hit(742,192,117,67)
  # Cart and loose wheel are already part of the graded woodland scene.
  depth_start(W,H)
  for x,y,t in [(802,250,tex(8,6.12,44,3.75,2.4)),(725,253,tex(8,13,45)),(1241,254,tex(8,5,2,1,2)),(169,418,Image.open('assets/ex10.png'))]:
   t=t.crop(t.getbbox());u=x-t.width//2
   depth.paste((0,y>>8,y&255),(u,y-t.height,u+t.width,y),t.getchannel('A'))
  depth_save(z)

 elif z==2:
  hit(0,0,W,260);hit(421,240,96,109);hit(0,552,W,120)
  hit(91,224,216,56);hit(468,230,212,45);hit(847,229,262,44)
  hit(349,207,72,63)
  hit(399,419,297,40)
  hit(427,487,211,90)

 else:
  hit(0,0,W,216);hit(0,0,298,H);hit(502,0,W-502,H)
  hit(0,216,358,46);hit(443,216,357,46)
 img.convert('RGB').save(f'assets/zone{z}.png')
 mask.save(f'assets/solid{z}.png')

# Shop doors on the trade circuits. Separate room ids keep local travel reversible.
def plate(i,x,y,n=30,deep=0):
 a=Image.open(f'assets/icon{i}.png').convert('RGBA')
 a=a.resize((round(a.width*n/max(a.size)),round(a.height*n/max(a.size))),0)
 object(a,x,y,deep,0)
def shopfront(x,w,j,city):
 roof=tex(15,1,1+7*(j%3),3,2,(w,54))
 # Slate roofs with copper trim and a common stone sill.
 u=x-w//2
 fill(tex(15,1,24,2,3),u+5,578,w-10,125)
 cut(u+5,578,w-10,124,40 if city else 5)
 for i in (u+4,u+w-14):
  put(tex(3,6.3,3.01,.33,3,(10,114)),i,590)
 put(hue(roof,*[(.77,1.13,1.17),(1.42,.92,.69),(1.18,.9,1.35),(1.2,.96,.65),(.71,1.16,.96)][j]),u,538)
 cut(u,589,w,6,153)
 for i in (-1,1):
  if w>=162:wall(x+i*(w//2-35),671,3,4,15,1,2,(31,54))
  else:wall(x+i*44,668,8,13,2,1,1,(22,33))
 wall(x,702,0,11,14,2,2,(67,75))
 wall(x,632,8,6,0,1,1,(50,41))
 plate([0,1,3,4,2][j],x,627,25)
 hit(u,538,w,166)
for z,lanes,shops in [(10,[335,1034,1225,1505],[(170,230),(529,279),(874,211),(1370,182),(1644,189)]),(2,[340,755],[(148,218),(481,148),(630,125),(902,156),(1072,164)])]:
 old=Image.open(f'assets/zone{z}.png').convert('RGBA')
 W,H=old.width,880
 img=Image.new('RGBA',(W,H),'#342939');put(old,0,0)
 depth_start(W,H)
 if z==10:depth.paste(Image.open('assets/depth10.png'),(0,0))
 else:
  for x,y,t in [(363,246,ImageOps.mirror(tex(8,6.12,41,3.75,2.4))),(481,336,tex(8,0,13,2,2)),(481,269,tex(8,8.22,14,2.31,2,(93,42))),(759,251,Image.open('assets/ex7.png'))]:
   t=t.crop(t.getbbox());u=x-t.width//2
   depth.paste((0,y>>8,y&255),(u,y-t.height,u+t.width,y),t.getchannel('A'))
 mask=Image.new('L',(W,H),255);mask.paste(Image.open(f'assets/solid{z}.png'),(0,0));d=ImageDraw.Draw(mask)
 city=z==10
 floor=hue(stone,1.14,1.09,1.04) if city else old.crop((539,314,606,370))
 material=STONE if city else GRIT
 if city:fill(hue(stone,.69,.71,.78),0,568,W,312)
 else:
  fill(old.crop((0,601,W,664)),0,599,W,281)
  hit(0,521,W,359)
 fill(floor,0,693,W,132);hit(38,693,W-76,128,material)
 for x in lanes:
  y=390 if city else 381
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
  hit(x-r+2,y,r*2-4,760-y,material)
 for j,(x,w) in enumerate(shops):shopfront(x,w,j,city)
 if city:
  fill(tex(21,4,0,3,2),0,827,W,53)
  for x in (52,720,1130,1750):prop(x,716,3,7,17,1,2,(45,84),23)
 else:put(old.crop((0,604,W,660)),0,824)
 depth_save(z)
 img.convert('RGB').save(f'assets/zone{z}.png');mask.save(f'assets/solid{z}.png')

def table(x,y,w=132):prop(x,y,20,3,3,3,2,(w,74),48)
def jars(x,y):
 for u in range(4):wall(x+u*26,y,11,6+u,19)
def rack(x,y):
 prop(x,y,12,2,25,2,2,(98,88),31)
def foliage(x,y):
 prop(x,y,3,7,17,1,2,(51,97),21)
for z in range(14,24):
 j=(z-14)%5;country=z>=19
 wood=j in (0,2,3)
 interior(z,640,448,(plank if country else oak) if wood else ash,WOOD if wood else STONE,'oak' if wood else 'vault')
 center=320 if not country else 287
 mat(center-80,210,5,5,[(.39,1.6,1.46),(.94,.79,.74),(.72,.93,1.64),(.96,1.03,.73),(.57,1.1,1.58)][j])
 if j!=1:lightwindow(center)
 for x in [center-98,center+98]:
  candle(x,121,2)
 table(center,222,204)
 wall(center-68,190,11,6,1)
 plate([0,1,3,4,2][j],center+68,197,33)
 if j==0:
  for x in (86,128,170,480,522,564):prop(x,151,14,1,3.18,1,2.82,(42,114))
  table(116,259);jars(76,231)
  prop(512,257,9,0,11,2,2,(91,81))
  glow(508,219,109,(10,83,71))
  foliage(92,358);foliage(550,355)
  table(442 if country else 464,356,116)
  for u in (0,1,2):wall((405 if country else 427)+34*u,327,11,4+u,29)
 elif j==1:
  prop(center,150,12,12,4,4,4,(144,114))
  wall(center,80,12,0,0,4,4,(140,79))
  glow(center,103,161,(149,53,7))
  rack(118,163);prop(511,158,12,0,10,4,2)
  prop(113,258,12,12,25,2,2,(116,87))
  prop(511,260,12,13.31,32,1.64,1,(104,60))
  prop(503,364,12,2,35,2,1,(124,57))
  prop(115,361,12,12,37,1,1,(77,77))
 elif j==2:
  for u in range(5):
   wall(69+25*u,130,8,(4-u if country else u),38,1,3,(26,105))
  for x in (476,523,570):prop(x,150,14,0,3.18,1,2.82,(47,120))
  table(125,241);table(512,242)
  wall(121,212,11,6,0);wall(517,219,11,8,2)
  for x in [118,512]:prop(x,358,3,5,13,2,2,(120,97))
  wall(512,97,8,6,5,1,1)
 elif j==3:
  prop(118,169,9,0,0,4,5,(152,149))
  glow(118,124,142,(92,47,12))
  bed=tex(3,3,7,2,3,(112,155))
  object(hue(bed,1,.86,.85) if country else hue(bed,.64,1,1.6),524,222)
  table(122,301);wall(92,274,11,3,17);wall(142,272,11,5,27)
  prop(117,365,8,6,35,2,2,(111,44))
  prop(510,351,11,0,0,3,3,(124,114))
  wall(118,158,9,2,6,3,1);wall(95,148,9,2,7,1,2)
 else:
  for x in (96,533):prop(x,168,6,6,8,1,2,(58,109))
  for x in (159,463):flag(x,124,10 if country else 14)
  table(121,261);table(505,261)
  for n,x in enumerate((87,150,469,537)):plate(([2,23,24,26] if country else [25,26,23,24])[n],x,235,49)
  rack(118,365);rack(515,365)
 if country:
  wall(405,105,18,1,0,1,2,(33,68))
  if j==0:prop(141,382,8,2,14)
  if j==2:wall(125,216,11,6,1)
  if j==0:wall(135,228,11,4,29)
  if j==4:wall(175,209,11,7,1)
  if j==3:plate(32,116,271,22)
 else:
  if j==2:
   for x in (454,490,527,565):wall(x,117,8,2+(x%3),38,1,3,(32,74))
  if j==0:wall(118,105,11,4,29,2,1)
  if j==3:wall(441,118,18,2,0,1,2,(40,80))
 glow(center,213,157,[(18,53,45),(55,22,11),(42,16,43),(56,31,8),(23,33,55)][j])
 finish((1.05,.96,.86) if country else (.98,.98,1.02),.88)
