exec(open('art.py').read().split('def palace')[0])
from math import *
def noise(amount,spot=0):
 global a,d
 ar=np.array(a).astype(float)
 y,x=np.mgrid[:a.height,:a.width];x=(x/a.width-.5)*2;y=(y/a.height-.5)*2
 noise=np.random.default_rng(31).normal(0,amount,x.shape)
 ar[:,:,:3]=ar[:,:,:3]*np.expand_dims(1-spot*(x*x+y*y),2)+noise[:,:,None]
 a=Image.fromarray(np.clip(ar,0,255).astype('uint8'));d=ImageDraw.Draw(a)
def frame(t,w,col):
 d.rectangle([t,t,a.width-1-t,a.height-1-t],outline=rgb(col),width=w)
def text(x,y,m,f,s,c,shadow=None):
 ft=ImageFont.truetype('raw/'+f+'.ttf',s)
 if shadow:d.text((x+2,y+4),m,anchor='mm',font=ft,fill=rgb(shadow),stroke_width=3)
 d.text((x,y),m,anchor='mm',font=ft,fill=rgb(c))
def dmd(x,y,u,v,c):P([(x-u,y),(x,y-v),(x+u,y),(x,y+v)],c)
def border(w,h,t,z,c):
 for i in [-1,1]:
  for j in [-1,1]:
   x=int(w/2+(w/2-t)*i);y=int(h/2+(h/2-t)*j)
   L([(x,y-j*z),(x-i*z//3,y-j*z//3),(x-i*z,y)],c,3)
   for k in [7,20]:
    dmd(x-i*k,y-j*k,k//3+1,k//3+1,c)
   for k in [0,1]:
    for l in range(6):
     u=x-i*(z+l*14 if k==1 else 6);v=y-j*(z+l*14 if k==0 else 6)
     P([(u,v),(u-6*i,v-j*10),(u-i*7,v-j*7)],c)
w,h=688,840
new(w,h,'572132')
for i in range(22):
 frame(i*2,2,C(['652232','6c2637','602333','7b3134']))
for j,c,k in [(2,'37162b',4),(9,'d07b3a',3),(17,'ffd27a',4),(24,'a2562a',2),(37,'f9cb76',3),(42,'f3a451',2),(44,'1b283b',300),(55,'d6a658',2),(66,'91623a',3)]:frame(j,k,c)
for y in range(64,h-60,32):
 for x in range(65+(y%64)//2,w-60,32):
  dmd(x,y,3,5,'383b48')
for x in range(74,w-52,32):
 for y in (31,h-32):dmd(x,y,5,5,gold)
for x in (31,w-32):
 for y in range(76,h-54,32):dmd(x,y,5,5,gold)
border(w,h,64,98,'e6ad5d')
for u in [36,w-36]:
 for v in [36,h-36]:
  for r,c in [(20,'a5572c'),(17,gold),(13,'553726'),(10,'c63423')]:E(u,v,r,r,c)
  E(u-3,v-3,4,3,'ff9168')
x=344;y=321
for i in range(64):
 t=i*pi/32
 r=184 if i%4==0 else R(140,173)
 L([(x+137*cos(t),y+137*sin(t)),(x+r*cos(t),y+r*sin(t))],'bf8e45',3)
for r,c in [(139,'ce8440'),(135,'20253a'),(127,'efb763'),(122,'812537'),(113,'722039')]:E(x,y,r,r,c)
for j in range(8):
 t=j*pi/4;star(x+115*cos(t),y+115*sin(t),8,'ffdd79')
for i in [-1,1]:
 for k in range(6):
  p=x+i*(211-19*k);q=y-56+35*k
  P([(x+i*17,y+23),(p,q),(p-i*14,q+22),(p-i*42,q+34),(x+i*15,y+44)],'592e30')
  P([(x+i*17,y+23),(p,q-7),(p-i*14,q+14),(p-i*42,q+30),(x+i*15,y+38)],'d59540')
  P([(x+i*17,y+23),(p,q-7),(p-i*22,q+9)],'ffe596')
dmd(x,y-33,32,167,'7a432f')
P([(x-24,y+29),(x-24,y-128),(x,y-202),(x+24,y-128),(x+24,y+29)],'ffd073')
P([(x-15,y+23),(x-15,y-128),(x,y-188),(x+15,y-128),(x+15,y+23)],'bba882')
P([(x-15,y+23),(x-15,y-128),(x,y-188),(x,y+24)],'fff2b3')
rect(x-11,y+24,22,111,'f7c04f');rect(x-7,y+23,14,107,'88452a')
for j in range(7):
 L([(x-9,y+38+j*13),(x+9,y+50+j*13)],gold,3)
dmd(x,y+24,124,17,'ffcc59');dmd(x,y+24,110,6,'ffea98')
for j in [24,132]:
 dmd(x,y+j,26,30,'b6763c');dmd(x,y+j,23,25,gold);dmd(x,y+j,15,19,'872035');star(x,y+j,12,'ff7045')
for u,v in [(143,210),(530,226),(186,440),(525,433),(244,156),(432,124),(130,316)]:
 star(u,v,14,'ffd375')
text(344,545,'The Legend of','alm',64,'ffdd92','16152a')
text(344,648,'Lord June','j',139,'ffdc86','110e20')
for u in [172,516]:
 dmd(u,739,86,3,'efb95d')
star(344,739,28,gold);dmd(289,739,6,7,gold);dmd(399,739,6,7,gold)
noise(8,.2);save('cover')
new(w,h,'ffe7ad')
for i in range(90):
 v=int(82*exp(-i/17));frame(i,1,(245-v,221-v,164-v))
for i in range(3400):rect(R(0,w),R(0,h),R(1,3),2,'e3bd81')
frame(32,4,'bc8448');frame(44,2,'9c6339');border(w,h,43,84,'985833')
for j in range(16):
 t=j*pi/8;dmd(344+202*cos(t),420+202*sin(t),5,5,'cd9a57')
for r in [189,195,178]:d.ellipse((344-r,420-r,344+r,420+r),outline=rgb('dbad69'),width=2)
for i in range(8):
 t=i*pi/4;P([(344+173*cos(t),420+173*sin(t)),(344+39*cos(t+.52),420+39*sin(t+.52)),(344+39*cos(t-.52),420+39*sin(t-.52))],'e6b974')
for x in range(100):rect(x,0,1,h,(int(247-100*exp(-x/31)),int(221-111*exp(-x/31)),int(164-100*exp(-x/31))))
noise(5,.07);save('sheet')
new(960,540,'683329')
for j in range(-1,8):
 y=j*78+11
 tile(0,y,963,78,C(['643426','632c25','653328','6d3323']),'301622','935135')
 for i in range(350):
  u=R(-260,959);v=y+R(2,74)
  L([(u,v),(u+R(21,65),v+R(-1,1)),(u+R(66,153),v+R(-2,2))],C(['522127','8c452e','78382a','56242a','773324']))
for j in [0,1]:
 x=133 if j==0 else 864
 for v,c in [(63,'31172a'),(52,'713040'),(47,'af6535'),(44,'702639'),(37,'a55233'),(35,'621e38')]:
  P([(x-v-105,545),(x+v-105,545),(x+v,0),(x-v,0)],c)
 for y in range(0,550,72):
  u=x-y//5;dmd(u,y,29,36,'ae5831');dmd(u,y,27,34,'621d32');star(u,y,18,'b56336')
for x,y,s in [(88,142,40),(144,80,27),(890,337,44),(83,403,25),(911,253,21)]:
 sh(x+14,y+12,s+25,s+17,145)
 for k,c in [(20,'301828'),(16,'8c4922'),(14,'c88a32'),(12,'82462d'),(8,'38232b'),(3,'421f21')]:E(x,y,s+k,int((s+k)*.78),c)
 for k,c in [(0,'91613a'),(2,'ce9357'),(5,'f7c473')]:E(x,y-9,s-k,int((s-k)*.7),c)
 rect(x-s+2,y-39,s*2-3,34,'e4ac5a')
 for i in range(s):
  u=x+R(-s+3,s-2);rect(u,y-42,R(2,4),R(8,41),C(['c68646','d5994b','f3c27a']))
 E(x,y-40,s,int(s*.68),'ffe293');E(x,y-40,s*.6,s*.4,'efaa56');rect(x-2,y-51,4,12,'5f3027')
for i in range(13):
 x=C([R(1,182),R(783,957)]);y=C([R(388,540),R(8,113)])
 if x<155 and y<150:continue
 for n,c in [(15,'331e23'),(14,'8a5322'),(13,'df9942'),(11,'8d4c25'),(9,'d58229')]:E(x,y,n,n*.72,c)
 star(x,y,7,gold)
noise(6,.36);save('desk')
