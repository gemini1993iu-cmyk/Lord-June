"""Bake the book, note, instrument, inspection props and gear on the game grid."""
from PIL import Image,ImageFont,ImageDraw,ImageOps,ImageEnhance
import glob,sys,math,numpy as np
from pathlib import Path
src=Path(sys.argv[1])
def trim(a):return a.crop(a.getbbox())
def atlas(n,x,y,w,h):return trim(Image.open(glob.glob('pipeline/sheets/%d-*'%n)[0]).convert('RGBA').crop((x,y,x+w,y+h)))
def save(a,n):a.save('assets/'+n+'.png')
for i in range(12,33):
 a=Image.open(src/f'i{i}.png').convert('RGBA')
 b=np.array(a)
 # Discard the ground shadows from pickup icons before mounting on hands.
 b[(b[:,:,:3].max(axis=2)<8)|(b[:,:,3]<70)]=0
 save(trim(Image.fromarray(b)),f'icon{i}')
for i,(name,size) in enumerate([('fondamento',26),('uncialantiqua',26)],9):
 f=ImageFont.truetype(src/(name+'.ttf'),size)
 cell=50;a=Image.new('RGBA',(cell*16,cell*6));d=ImageDraw.Draw(a);w=[]
 for j in range(96):
  c=chr(j+32);d.text((j%16*cell+3,j//16*cell+cell//2),c,font=f,fill='white',anchor='lm')
  w.append(round(f.getlength(c)))
 save(a,'font%d'%i);Path('assets/font%d.dat'%i).write_bytes(bytes(w))
book=trim(Image.open(src/'book-2.png').convert('RGBA')).resize((886,459),1)
d=ImageDraw.Draw(book)
for x in (54,476):
 d.rounded_rectangle((x,53,x+353,391),radius=7,outline='#91533a',width=2)
 d.rectangle((x+5,58,x+348,386),outline='#ac884f')
 for u in (x+10,x+343):
  for y in (63,381):
   for dx,dy in ((0,0),(-6,0),(6,0),(0,6),(0,-6)):
    d.ellipse((u+dx-3,y+dy-3,u+dx+3,y+dy+3),fill='#973523' if not dx+dy else '#836423')
 for y in (128,327):d.line((x+54,y,x+300,y),fill='#a66d43',width=2)
 for j in range(-2,3):
  u=x+176+j*12
  d.polygon([(u-5,351),(u,344),(u+5,351),(u,358)],'#833628' if j%2==0 else '#a78444')
save(book,'codex')
p=trim(Image.open(src/'Parchment_0.png').convert('RGBA')).transpose(Image.Transpose.ROTATE_90).resize((668,421),1)
c=np.array(p);c[:,:,:3]=np.clip(c[:,:,:3]*[1.15,1.3,1.58]+[19,27,27],0,255)
p=Image.fromarray(c)
alpha=Image.fromarray(((np.asarray(p)[:,:,0].astype(float)-43)*5).clip(0,255).astype("uint8"));d=ImageDraw.Draw(p,'RGBA')
for y in (144,288):
 d.line((25,y,638,y-3),fill=(182,125,60,255),width=2);d.line((25,y+2,638,y-1),fill=(240,201,133,255),width=3)
for r,col in [(29,'#632115'),(26,'#b03a20'),(22,'#db5e39'),(20,'#832018')]:
 d.ellipse((511-r,325-r,511+r,325+r),fill=col)
d.text((511,325),'M',font=ImageFont.truetype(src/'uncialantiqua.ttf',24),anchor='mm',fill='#e68643')
p.putalpha(alpha);save(p,'vellum')
# Meridian card: the entire case rotates below a fixed heading index.
a=Image.new('RGBA',(480,480));d=ImageDraw.Draw(a)
def pt(r,b):return round(240+r*math.sin(math.radians(b))),round(240-r*math.cos(math.radians(b)))
for r,col in [(237,'#170f17'),(229,'#ac7333'),(224,'#ffe7a4'),(217,'#64351e'),(205,'#cd9553'),(202,'#102531'),(169,'#d5a354'),(166,'#1b313b'),(120,'#0b202d'),(114,'#d69f52'),(111,'#152c34')]:
 d.ellipse((240-r,240-r,240+r,240+r),fill=col)
for b in range(0,360,5):
 d.line([pt(174 if b%15==0 else 185,b),pt(198,b)],fill='#ffdc8c',width=5 if b%15==0 else 3)
 if b%45==0:
  r=123 if b%90==0 else 90
  d.polygon([pt(0,b),pt(38,b-45),pt(r,b)],'#ff7660' if not b else '#ffe3a3')
  d.polygon([pt(0,b),pt(38,b+45),pt(r,b)],'#a9342c' if not b else '#a37135')
  if b%90: d.ellipse(tuple(k-7 for k in pt(145,b))+tuple(k+7 for k in pt(145,b)),fill='#ca9954')
for r,col in [(24,'#573625'),(18,'#f7cf71'),(11,'#56c8b5')]:d.ellipse((240-r,240-r,240+r,240+r),fill=col)
save(a.resize((160,160),1),'mariner')
props=[(3,32,448,32,96),(11,320,800,32,32),(11,224,32,32,32),(11,192,800,32,32),(8,194,1408,125,95),(8,0,512,64,64),(8,0,416,64,64),(8,137,738,79,58),(8,192,160,63,35),(6,352,32,32,32),(8,265,198,26,93),(11,288,704,62,32)]
for i,coords in enumerate(props):
 if i not in (1,3,4):save(atlas(*coords),'ex%d'%i) # keep.py exports the overturned wain
save(trim(Image.open(src/'bell.png').convert('RGBA')).resize((38,38),1),'ex12')
for i,c in enumerate([(9,0,352,64,64),(12,425,1024,54,32),(8,0,1216,156,96),(3,96,224,64,96),(12,64,800,64,64),(8,192,192,31,97),(8,192,160,33,32)],13):save(atlas(*c),'ex%d'%i)
# Align the grip of each diagonal inventory sprite with the hand.
for i in [1,7,*range(12,22),27,28]:
 a=Image.open(f'assets/icon{i}.png').convert('RGBA')
 a=trim(a.rotate(22 if i in (1,16,17,18,27) else 38 if i in (7,12,13,14,15,19,20) else 26,expand=True))
 save(a,f'grip{i}')
# Keep the native walk frame pivots. Weapons receive distinct guards and blade profiles.
for name,tone,edge in [('trainer',[1.32,1.05,.53],(127,73,32)),('raider',[.91,.97,1.12],(50,53,68)),('tempered',[.7,1.32,1.49],(45,110,129))]:
 a=Image.open('assets/steel.png').convert('RGBA')
 b=np.array(a);b[:,:,:3]=np.clip(b[:,:,:3]*tone,0,255)
 a=Image.fromarray(b)
 if name!='raider':
  base=Image.new('RGBA',a.size)
  for dx,dy in ((1,0),(0,1)) if name=='trainer' else ((-1,0),):
   base.paste(edge+(255,),(dx,dy,dx+a.width,dy+a.height),a.getchannel('A'))
  base.alpha_composite(a);a=base
 save(a,name)

# The same log and haystack as the King's Way and Mondu.
a=Image.open(src/'log.png').convert('RGBA')
d=ImageDraw.Draw(a)
for j in range(8):
 x=36+j*6;y=31-j*3
 d.line((x,y,x+4,y+9),fill='#c59561' if j<7 else '#866137',width=2)
save(a,'ex10')
save(Image.open(src/'hay.png'),'ex7')
# Hollow case for the swinging pendulum in close-up.
a=Image.open('assets/ex0.png').convert('RGBA')
d=ImageDraw.Draw(a);d.rectangle((5,30,12,56),fill='#180f12');save(a,'ex0')
a=Image.open('assets/ex19.png').convert('RGBA')
a=ImageEnhance.Brightness(a).enhance(.59)
save(a,'ex19')
