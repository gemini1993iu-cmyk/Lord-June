"""Build 5.1.2 battle stages and lettering from the retained Lorkarada
source pack, Google Fonts and the campaign's LPC sheets. Run from bells/.
Each stage uses a projected cobble texture. World axes stay screen aligned.
"""
from pathlib import Path
from zipfile import ZipFile
import numpy as np
from PIL import Image as I, ImageDraw as D,ImageFont as Font,ImageFilter as F,ImageOps as O
from math import sin,cos,pi
import random
z=ZipFile('pipeline/deep/lorkarada.zip')
def source(n,box=None):
 a=I.open(z.open(n+'.png')).convert('RGBA')
 return a.crop(box) if box else a
def ink():
 f=Font.truetype('pipeline/vigil/Bangers.ttf',52)
 a=I.new('RGBA',(1024,384));d=D.Draw(a);width=[]
 for j in range(96):
  c=chr(32+j);x=j%16*64;y=j//16*64
  d.text((x+4,y+50),c,font=f,anchor='ls',fill='white')
  width.append(round(f.getlength(c))+2)
 a.save('assets/shout.png');Path('assets/shout.dat').write_bytes(bytes(width))
ink()
# Stone, basalt, lamps, trophies, suspended cages, webs and votive stones.
pave=np.asarray(source('a33',(0,48,144,96)).convert('L')).astype(float)
print('Stone',pave.min(),pave.mean(),pave.max())
cliff=source('a73',(0,0,320,96))
chains=source('misc',(43,6,76,86))
altar=source('misc',(115,75,160,114));sword=source('misc',(85,87,111,127))
candle=source('misc',(5,16,25,70))
stal=source('b136')
web=source('b2')
crystals=[source('b'+str(j)) for j in (101,103,107,112,115,121)]
def tone(a,c,w,alpha=1,br=1):
 a=a.crop(a.getbbox());a=a.resize((w,round(w*a.height/a.width)),I.Resampling.NEAREST)
 p=np.array(a);p[:,:,:3]=(np.array(c)[None,None,:]*np.asarray(a.convert('L'))[:,:,None]*br/130).clip(0,255);p[:,:,3]=(p[:,:,3]*alpha).clip(0,255)
 return I.fromarray(p)
def put(a,u,v,shadow=True):
 if shadow:
  m=I.new('L',(768,432));D.Draw(m).ellipse((u-a.width*.57,v-a.width*.13,u+a.width*.57,v+5),212)
  scene.paste((8,4,14,255),mask=m.filter(F.GaussianBlur(4)))
 scene.alpha_composite(a,(int(u-a.width//2),int(v-a.height)))
def light(x,y,r,c):
 global scene
 a=np.array(scene)
 a[:,:,:3]=(a[:,:,:3]+np.exp(-((xx-x)**2+(yy-y)**2)/r**2)[:,:,None]*np.array(c)).clip(0,255)
 scene=I.fromarray(a)
yy,xx=np.mgrid[:432,:768]
x=(xx-384)/1.46667;y=(yy-232)/.65333
r=np.hypot(x,y)
# The ellipse in play and this ledge share the same projected radius.
for i,(stone,col) in enumerate([((154,119,85),(61,172,162)),((148,86,70),(213,57,40)),((99,124,134),(42,159,196)),((128,108,69),(132,177,54)),((113,95,145),(152,74,225)),((163,95,67),(225,62,27))]):
 rng=np.random.default_rng(i+674);rr=random.Random(i+4)
 u=(x+y)*.62;v=(x-y)*.62
 if i%2:u,v=v,u
 lum=(pave[np.floor(v).astype(int)%48,np.floor(u).astype(int)%144]-pave.mean())/49
 N=rng.normal(0,1,(32,32))
 f=N[np.floor(v/27).astype(int)%32,np.floor(u/27).astype(int)%32]
 lum=(1+.72*lum+.11*f)
 joint=np.minimum(u%27,v%27)
 lum*=np.where(joint<.67,.31,np.where(joint<1.65,1.30,1))
 # Chipped edge and two masonry courses visible over the drop.
 lum*=1-.41*np.clip((r-173)/65,0,1)
 c=lum[:,:,None]*stone
 c=c*(.7+.14*np.cos(y/40+i)+.08*np.sin(x/23-i))[:,:,None]
 for dr,w,b in [(214,1.7,.30),(218,1.0,1.6),(221,1.1,.23),(207,.9,1.5)]:
  c[np.abs(r-dr)<w]*=b
 edge=r>223
 c[edge]=np.array([11,8,19])+np.array(col)*(.24*np.exp(-(r[edge]-223)/55))[:,None]
 for j in [2,1]:
  b=np.hypot(x,y-j*23)
  idx=edge&(b<223)&(y>0)
  c[idx]=np.array(stone)*(.18+.06*f[idx]+.07*lum[idx])[:,None]
 c+=(np.array(col)*(.38*np.exp(-((x-104)**2+(y+112)**2)/146**2))[:,:,None])
 scene=I.fromarray(c.clip(0,255).astype('uint8')).convert('RGBA')
 for j in range(3):
  a=tone(cliff,(87,64,83),342,.91,1.5)
  put(O.mirror(a) if j%2 else a,103+310*j,80+rr.randrange(15))
 for j in range(22):
  e=pi*(1.00+.99*j/21)
  u0=384+cos(e)*353;v0=214+sin(e)*137
  a=tone(stal,tuple(.25*np.array(col)+23),rr.randrange(38,89),1,.64)
  if j%2:a=O.mirror(a)
  put(a,u0,v0)
 for sign in (-1,1):
  left=sign==-1
  if i==0:
   for j in range(2):put(tone(sword,(139,121,115),39 if j else 49),384+sign*(287+j*34),144+j*21)
  if i==1:
   a=tone(web,(160,153,177),148,.79)
   put(a if left else O.mirror(a),384+sign*304,131,False)
   put(tone(chains,(131,98,84),46),384+sign*211,111)
  if i==2:
   for j in range(3):put(tone(crystals[1+j],col,46,.92,1.28),384+sign*(306+j*19),149+j*21)
  if i==3:
   put(tone(altar,(132,159,76),83),384+sign*295,144)
   for j in range(4):put(tone(crystals[4],col,29),384+sign*(314+12*j),160+14*j)
  if i==4:
   for j in range(4):put(tone(crystals[(j+sign)%6],col,56+j*4,1,1.35),384+sign*(240+34*j),111+19*j)
  if i==5:
   put(tone(source('b202',(22,18,59,60)),(136,113,99),72),384+sign*306,142)
   put(tone(chains,(149,97,77),53),384+sign*212,98,False)
  put(tone(candle,(209,106,59),28,1,1.25),384+sign*268,151)
  light(384+sign*268,85,84,(83,31,9))
  light(384+sign*268,85,16,(108,63,21))
  light(384+sign*310,256,90,tuple(.26*np.array(col)))
 for j in range(15):
  p=pi*(.1+j*.8/14)
  put(tone(stal,(42,30,50),rr.randint(68,125),1,.69),384+383*cos(p),309+sin(p)*166)
 # Ink at the corners while preserving all of the playable surface.
 q=np.asarray(scene.convert('RGB')).astype(float)
 q*=np.clip(1.24-((xx-384)/470)**2*.55-((yy-224)/290)**2*.5,.22,1)[:,:,None]
 q+=rng.normal(0,1.6,(432,768,1))
 I.fromarray(q.clip(0,255).astype('uint8')).quantize(200,dither=I.Dither.NONE).save('assets/ring%d.png'%i)
