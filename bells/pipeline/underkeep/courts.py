"""Render six continuous oblique environments, on the original 2:1 diamond grid."""
from pathlib import Path
from PIL import Image as I,ImageDraw as D,ImageFilter as F, ImageEnhance as E
import random,numpy as np
from functools import lru_cache
root=Path('out/ref52')
tiles={}
for name in ('dungeon','ruins','cave'):
 a=I.open(root/f'tileset_{name}.png').convert('RGBA')
 for row in (root/f'tileset_{name}.txt').read_text().splitlines():
  if not row.startswith('tile='):continue
  n,x,y,w,h,u,v=map(int,row[5:].split(','))
  tiles[name[0]+str(n)]=(a.crop((x,y,x+w,y+h)),u,v)
@lru_cache(None)
def asset(k,size=1):
 a,u,v=tiles[k]
 s=size*144/192
 obj=a.resize((round(a.width*s),round(a.height*s)),I.Resampling.LANCZOS)
 return obj,round(u*s),round(v*s)
def place(bg,key,x,y,size=1,shadow=False):
 obj,u,v=asset(key,size)
 if shadow:
  mask=I.new('L',(320,146))
  D.Draw(mask).ellipse((115,54,216,100),168)
  black=I.new('RGBA',mask.size,(16,6,14));black.putalpha(mask.filter(F.GaussianBlur(12)))
  bg.alpha_composite(black,(x-160,y-73))
 bg.alpha_composite(obj,(x-u,y-v))
def grade(a):
 arr=np.asarray(a).astype('f')
 rgb=arr[:,:,:3]
 # A soft ink line sits on the darker side of large value changes.
 L=np.asarray(a.convert('L'),dtype='f')
 dk=np.asarray(a.convert('L').filter(F.MaxFilter(3)),dtype='f')-L
 rgb[:]=np.clip((rgb**.86*3.27-10-dk[:,:,None]*.51),0,255)
 return arr
# Rear elevations, broken thresholds and offerings are on integer tile centres.
sets=[
 ('r',[24,25,26,27,28,29,30,31],['r136','r140','r136','r140'],['c130','c131','c110','c163','c152','r187','c110','c128','c162','c178','r186','r271','c146','c129']),
 ('d',[32,33,34,35],['d104','d96','d98','d96','d102'],['d120','d178','d182','d131','d125','d181','d183','d136','d151','d128','d150','d162','d180','d164']),
 ('c',[16,17,18,19,20,21,22,23],['c64','c68','c64','c68'],['c145','c149','c146','c135','c132','c110','c144','c178','c151','c135','c134','c131','c153','c147']),
 ('r',[153,154,155,156,157,158,159,160],['r140','r136','r140','r136'],['r244','r293','r313','r245','r281','r245','r243','r291','r316','r287','r294','r280','r315','r316']),
 ('r',[38,39,40,41,42,43],['r136','r140','r136','r140'],['r186','r231','r189','r244','r292','r187','r190','r230','r245','r267','r290','r316','r227','r284']),
 ('d',[32,33,34,35],['d108','d96','d104','d98','d106'],['d134','d131','d135','d128','d132','d151','d131','d135','d183','d127','d134','d129','d178','d151'])]
# Interleaved rows advance half a tile. The full paving continues under the edges.
h,w=720,1296
yy,xx=np.mgrid[:h,:w];xx=xx-72;yy=yy-36
if __name__=='__main__':
 for i,(key,nos,wall,props) in enumerate(sets):
  rand=random.Random(986+i)
  art=I.new('RGBA',(w,h),(34,23,21,255))
  def iso(k,l,m,s=1,sh=0):
   place(art,k,648+l*72,360+m*36,s,sh)
  for m in range(-11,12):
   for l in range(-12+(m&1),13,2):
    k=key+str(rand.choice(nos))
    if i==2 and l+m==10:k='c224'
    if i==4 and l-m in [2,4]:k='r'+str(rand.randint(24,31))
    # These ruin tiles have a raised pivot (235 rather than 56).
    # Bring their surface down to the walking plane before grading.
    if i==3:place(art,k,648+l*72,360+m*36+138,1.024)
    else:iso(k,l,m,1.024)
  for j in [*range(11,-1,-1),*range(12,23)]:
   l=j-11;m=-10+abs(l-1)
   k=wall[j%len(wall)] if l<1 else ('c65' if key=='c' else 'd97' if key=='d' else 'r137')
   iso(k,l,m)
  for j,(l,m) in enumerate([(-8,2),(-7,1),(-5,-3),(-4,-4),(-2,-6),(1,-8),(4,-7),(7,-4),(8,0),(7,3),(-8,4),(-6,6),(6,7),(8,6)]):
   iso(props[j],l,m,.91,1)
  for l,m in [(-6,-3),(6,-4)]:
   iso('d151',l,m,1,1)
   for j in [-1,1,0]:place(art,'d167',648+l*72+j*9,360+m*36-23+(5 if j else 0),1.15)
  if i in (0,1,5):
   for j in range(5):
    iso(['d176','d179','d182','d180','d178'][j],[-5,3,6,-7,4][j],[5,7,4,2,-5][j],.74)
  # Tie the outside edges of the broken arcades to a return course.
  if i in (0,3,4):
   iso('r152',-9,0,.97,1)
   iso('r228',7,-4,.9,1)
  # The low foreground provides parallax against the walls, with room for the action strip.
  for l in range(-10,11,2):
   if abs(l)<4:continue
   iso(rand.choice(['r191','r189','r194','r187'] if i!=2 else ['c151','c146','c152']),l,14-abs(l)//2,1.18,1)
  arr=grade(art)[:,:,:3]
  c=np.array([[1.11,.93,.74],[1.19,.82,.72],[.74,.95,1.08],[.97,1.04,.75],[.93,.77,1.12],[1.18,.82,.68]][i])
  q=np.hypot((xx-568)/730,(yy-324)/488)
  arr*=np.clip(1.04-q**1.8*.84,.28,1)[:,:,None]*c
  for x,y,r,col in [(144,191,243,(135,56,12)),(1008,155,228,(156,66,15)),(360,368,291,(52,21,0)),(922,472,290,(9,8,42)),(144,182,30,(235,123,28)),(1008,146,30,(240,123,26))]:
   z=np.exp(-((xx-x)**2+(yy-y)**2)/r**2)[:,:,None]
   arr+=z*(np.array(col)[None,None,:])*(.21+.79*arr/136)
  arr+=np.array([9,5,12])
  # Lower chroma at the rear of the sanctuary.
  if i==3:arr*=np.array([.88,.88,.91])
  img=I.fromarray(arr.clip(0,255).astype('uint8'))
  img.quantize(248,dither=I.Dither.NONE).save('assets/ring%d.png'%i)
 # Dynamically depth sorted cover and rewards
 atlas=I.new('RGBA',(6*156,218))
 for j,k in enumerate(['r186','d128','c145','r244','r185','d129']):
  obj,u,v=asset(k,.76)
  atlas.alpha_composite(obj,(156*j+78-u,182-v))
 ar=grade(atlas)
 for j,temperature in enumerate([[1.07,.85,.65],[1.12,.88,.75],[.75,.92,1.08],[.94,.92,.71],[1.01,.81,1.02],[1.19,.87,.75]]):
  ar[:,156*j:156*j+156,:3]*=np.array(temperature)*.89
 I.fromarray(ar.clip(0,255).astype('uint8')).save('assets/pillars.png')
