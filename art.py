from PIL import Image, ImageDraw, ImageFont,ImageFilter,ImageOps
import random as rnd, math, numpy as np, os
from math import sin,cos,sqrt,pi
from functools import lru_cache
rnd.seed(256)
R=rnd.randint
C=rnd.choice
@lru_cache(None)
def rgb(s):
 if type(s)==tuple:return s
 return tuple(bytes.fromhex(s))
def new(w,h,c=None):
 global a,d
 a=Image.new('RGBA',(w,h),rgb(c) if c else None);d=ImageDraw.Draw(a)
def rect(x,y,w,h,c):
 if w>0 and h>0:d.rectangle((x,y,x+w-1,y+h-1),rgb(c))
def L(p,c,w=1):d.line(p,rgb(c),w)
def P(p,c):d.polygon(p,rgb(c))
def E(x,y,w,h,c):d.ellipse((x-w,y-h,x+w,y+h),rgb(c))
def save(n):a.save('assets/'+n+'.png')
def sh(x,y,w,h,alpha=100):
 global d
 t=Image.new('RGBA',(2*w+1,2*h+1));ImageDraw.Draw(t).ellipse((0,0,w*2,h*2),(20,19,45,alpha));a.alpha_composite(t,(int(x-w),int(y-h)));d=ImageDraw.Draw(a)
def block(x,y,w,h,col=1):
 md.rectangle((x,y,x+w-1,y+h-1),col)
def start(w,h):
 global mask,md,W,H
 W=w;H=h
 new(w,h,'456741');mask=Image.new('L',(w,h),0);md=ImageDraw.Draw(mask)
def finish(n):
 save(n);mask.save('assets/'+n+'m.png')
def paste(t,x,y):
 a.alpha_composite(t,(int(x),int(y)))
def tile(x,y,w,h,c,k,l):
 rect(x,y,w,h,k);rect(x,y,w-1,h-2,c);rect(x+1,y,w-3,1,l);rect(x,y+2,1,h-5,l)
def star(x,y,r,c):
 P([(x,y-r),(x+int(r*.3),y-1),(x+r,y),(x+int(r*.3),y+1),(x,y+r),(x-int(r*.3),y+1),(x-r,y),(x-int(r*.3),y-1)],c)
ink='18192e';gold='ffcd63';light='ffefad'
def banner(x,y,w,h,c='932d44'):
 b=w//2
 for i,col in [(0,ink),(1,'a26337'),(2,gold),(3,c)]:
  P([(x-b+i,y),(x+b-i,y),(x+b-i,y+h-b),(x,y+h-i),(x-b+i,y+h-b)],col)
 rect(x-b-1,y-2,w+3,3,'754334');rect(x-b-2,y-3,w+5,2,gold)
 for i in [-1,1]:
  E(x+i*(b+2),y-2,2,2,'cf9046')
  for j in [0,1,2]:
   L([(x+3*i,y+22+j*3),(x+i*(b-5-j),y+13+j*4),(x+i*(b-4-j),y+11+j*4)],gold,2)
 star(x,y+21,8,light);rect(x-1,y+28,3,h-34,'e3964c')
def column(x,y):
 sh(x+7,y,22,7)
 for i,w,h,c in [(0,34,7,'605c77'),(6,29,5,'938e9e'),(10,26,6,'524e69'),(15,22,52,'7f7a92'),(65,27,8,'a17856'),(72,32,6,'625570'),(77,36,6,'6e6b88')]:
  tile(x-w//2,y-i-h,w,h,c,'302c4e',gold if i in (10,65) else 'bab6bd')
 for j in range(3):
  rect(x-9+6*j,y-65,2,47,'bfb6b6');rect(x-6+6*j,y-65,2,47,'5d5b79')
 block(x-15,y-46,31,49)
def arch(x,y):
 for i,col in [(0,'24243e'),(3,'726587'),(6,'a59a9e'),(8,'302947'),(11,'52acb3')]:
  E(x,y+32,29-i,31-i,col);rect(x-29+i,y+34,59-i*2,47,col)
 for j in range(11,80):
  w=int(min(18,18*sqrt(max(0,1-(min(0,j-32)/21)**2))))
  rect(x-w,y+j,w*2+1,1,('325273','387497','51a9b9','82cccb','bfe3ce','ffe6a0')[min(5,(j-11)//12)])
 for i in [-9,0,9]:
  rect(x+i,y+16,2,64,'313654')
 for j in range(32,79,18):
  rect(x-19,y+j,40,2,'41425c')
 for i in [-1,1]:
  L([(x-18,y+32),(x,y+17),(x+18,y+32),(x,y+49),(x-18,y+32),(x,y+66),(x+18,y+49),(x,y+32)],'df9652',2)
 E(x,y+39,12,14,'58364a');E(x,y+39,10,12,'ac5545');star(x,y+39,10,'ffeb89')
 tile(x-31,y+80,63,8,'7d7690',ink,'d8b996')
def palace():
 start(540,460)
 for y in range(0,H,16):
  for x in range(-(y%32),W,32):
   col=C(['716982','6d687f','7f7589','756d86'])
   tile(x,y,32,16,col,'534e69','948799')
   for i in range(5):rect(x+R(2,26),y+R(2,13),R(1,4),1,C(['70687e','867d91']))
   if x%64==0 and y%64==0:star(x,y,4,'b18c73')
 for side in (0,1):
  x=42+side*456
  rect(x-23,0,46,H,'392e4a')
  for off in [-21,-17,17,21]:rect(x+off,0,1,H,'c18d56')
  for y in range(125,H,29):star(x,y,9,'775364');star(x,y,4,'dfa655')
 for y in range(0,111,15):
  for x in range(-20*(y%2),W,40):
   tile(x,y,40,15,C(['433f61','3f3c5d','373953','4b4465']),'282941','5d5674')
 for y in [6,89,102]:
  tile(0,y,W,9,'56516c','23233c','8d8294')
 block(0,0,W,116)
 for x in (94,201,270,339,446):arch(x,3 if x!=270 else -7)
 for x in (39,147,393,501):banner(x,11,36,76)
 for y in (112,175,286,392):
  for x in (19,521):column(x,y)
 for x in (0,514):block(x,0,26,H)
 for y in (430,440,450):tile(0,y,W,10,'403952',ink,'99859a')
 block(0,428,W,32);block(211,420,118,40,0)
 for x in (132,408):
  for y in [119,225,340,439]:column(x,y)
 for l in (3,2,1,0):
  x=190-10*l;tile(x,109,540-2*x,46+9*l,'918698','433958','d7b497')
  rect(x,150+9*l,540-2*x,2,'60526a')
  rect(x,148+9*l,540-2*x,1,'b99379')
 for x,col in [(202,'44233f'),(205,'b47441'),(207,'f0b953'),(208,'7a243b'),(213,'d27a46'),(215,'91233e'),(220,'aa3448')]:
  rect(x,117,540-2*x,343,col)
 for i in range(2800):
  x=R(221,316);y=R(119,459)
  rect(x,y,R(1,3),1,C(['b6394d','a32c43']))
 for y in range(124,460,16):
  for x in [211,328]:
   P([(x,y-5),(x+4,y),(x,y+5),(x-4,y)],'d79948');star(x,y,3,'ffdc72')
 for y in [151,288,403]:
  for r,c in [(37,'ce7345'),(34,'88233f'),(30,'d18146'),(29,'992d44')]:
   P([(270,y-r),(270+r,y),(270,y+r),(270-r,y)],c)
  star(270,y,20,'dd8746');star(270,y,12,'ffbd57')
 for y in [150,159,168,177]:
  rect(202,y,136,3,'70223c');rect(202,y-1,136,1,'c0494c')
 for w,h,col in [(27,67,ink),(25,65,'a56935'),(23,64,gold),(20,60,'853f37'),(18,58,'60213c'),(15,56,'b33444')]:
  E(270,136-h+w,w,w,col);rect(270-w,136-h+w,2*w+1,h-w,col)
 for x in [247,293]:
  tile(x-4,79,9,58,'b77a47','613337',gold);E(x,77,5,5,'9f6434');E(x-1,75,3,3,gold)
  tile(x-6,116,13,18,'8a4a30',ink,gold)
 star(270,83,8,light)
 block(238,98,64,37)
 for x,y in [(177,145),(363,145),(164,230),(376,230),(164,343),(376,343),(198,432),(342,432)]:
  sh(x+3,y,14,5)
  for h,w,c in [(0,11,'49344a'),(4,9,'c47c42'),(8,5,'745144'),(24,11,'764339'),(28,13,'b96837')]:
   tile(x-w,y-h-5,w*2,6,c,'36283b',gold)
  block(x-9,y-23,19,26)
 finish('keep')
palace()
def lawn(w,h,paths):
 start(w,h)
 yy,xx=np.mgrid[:h,:w]
 arr=np.zeros((h,w,4),dtype='uint8')
 rg=np.random.default_rng(38)
 val=np.zeros((h,w))
 for s,t in [(90,1),(37,.7),(19,.48),(9,.35),(4,.2),(1,.12)]:
  val+=t*np.array(Image.fromarray(rg.normal(size=(h//s,w//s)).astype('f')).resize((w,h),Image.Resampling.BILINEAR))
 colors=['337052','43824e','579547','68a145','77ad49','88b649','98c353','b1cb5c']
 arr[:,:,:3]=np.array([rgb(c) for c in colors])[np.clip((4+val*1.7).astype(int),0,7)]
 arr[:,:,3]=255
 a.paste(Image.fromarray(arr))
 for i in range(w*h//19):
  x=R(0,w-1);y=R(0,h-1)
  c=C(['417b45','6d9a38','a3c951','b1d058','5b9b45'])
  rect(x,y,R(1,5),1,c)
  if i%3==0:
   L([(x-2,y-2),(x,y),(x+1,y-3)],c)
   rect(x+3,y-1,1,1,c)
 for i in range(280):
  x=R(0,w);y=R(0,h)
  c=C(['ffe36b','ec8b5a','fff3c6','f9ee99','f8b3ae','d0b1f3'])
  for j in range(R(2,9)):
   u,v=x+R(-11,11),y+R(-5,5);rect(u,v,1,4,'428243');rect(u-1,v,3,1,c);rect(u,v-1,1,2,'fff8c8')
 for col,ex in [('8d9c46',10),('ba9e55',5),('d5a964',2),('e3ba74',-5)]:
  for pts,sw in paths:
   L(pts,col,sw+ex)
   for (x,y),(X,Y) in zip(pts,pts[1:]):
    n=int(math.hypot(Y-y,X-x))
    for i in range(0,n,4):
     E(x+(X-x)*i/n,y+(Y-y)*i/n,(sw+ex)//2+R(-2,2),(sw+ex)//2+R(-2,2),col)
 for pts,sw in paths:
  for (x,y),(X,Y) in zip(pts,pts[1:]):
   n=int(math.hypot(Y-y,X-x))
   for i in range(n*sw//13):
    f=rnd.random();u=int(x+(X-x)*f+(Y-y)/n*R(-sw//2,sw//2));v=int(y+(Y-y)*f+(x-X)/n*R(-sw//2,sw//2))
    if i%11==0:
     w=R(4,8);rect(u,v,w,3,'bd8b53');rect(u+1,v-1,w-1,3,C(['dfae6a','efcb82','efc579']));rect(u+2,v-1,w-3,1,'fad38a')
    else:rect(u,v,R(1,5),R(1,2),C(['c89858','f2ce85','d6a565']))
def tree(x,y,s=1,aut=0):
 # layered oak crowns
 pal=[['143c3e','1b5245','226443','338044','509744','74af43','9ac54d','c8d75a'],['1c3741','204846','225c46','28714c','438949','569e4c','7db653','a6c55c'],['432d42','67383b','a64938','c56034','db8237','eea044','f7be41','ffdc61']][aut]
 def l(p,c,w):
  L([(x+int(j*s),y+int(k*s)) for j,k in p],c,max(1,int(w*s)))
 sh(x+6,y-2,int(37*s),int(14*s),90);sh(x+1,y-1,int(17*s),int(6*s),90)
 for v in [-1,1]:
  for w,c in [(10,'372938'),(7,'673932'),(4,'995536'),(2,'c18245')]:
   l([(3*v,-42),(v*3,-6),(v*13,0)],c,w);l([(0,-9),(v*9,-23),(v*17,-27)],c,w-1)
 num=0
 for i,j,r in [(0,-32,23),(-19,-35,15),(20,-37,15),(8,-49,19),(-11,-51,18),(0,-61,13)]:
  u,v=x+int(i*s),y+int(j*s);z=int(r*s)
  for k in range(0,8):
   for t in range(9):
    angle=(t/9)*pi*2+num
    m=z*(.7-k*.054)
    X=u+int(m*cos(angle)-k*.65*s);Y=v+int(m*.7*sin(angle)-k*1.55*s)
    q=max(2,int(z*(.5-k*.036)*rnd.uniform(.65,1.3)))
    if k>4 and num<2:continue
    E(X,Y,q,int(q*.8),pal[k if k<5 else k-1])
    for b in range(3):
     X1=X+R(-q,q);Y1=Y+R(-q,q//2)
     rect(X1,Y1,R(2,4),2,pal[min(7,k+1)]);rect(X1+1,Y1-1,2,1,pal[min(7,k+1)])
  num+=1
 block(x-int(22*s),y-int(55*s),int(44*s),int(55*s))
def shrub(x,y,z=10):
 sh(x+3,y,z+4,5,70)
 for k,c in enumerate(['163e3a','275e3c','44873b','72a739','a3c944']):
  for j in range(10):
   u=x+R(-z,z);v=y-3-k*2+R(-2,1)
   E(u,v,5-k,5-k,c)
   rect(u+1,v-4,2,2,c)
 block(x-z,y-8,2*z+1,10)
def stone(x,y,z=9):
 sh(x+3,y,z+3,z//3+1)
 for k,c in enumerate(['343343','656075','8e8a8a','c3b395']):
  w=z-k*2;h=int(z*.72)
  if w>0:P([(x-w-k,y-1-k*2),(x-w+2-k,y-h),(x-k,y-h-2),(x+w-k,y-h+3),(x+w-k,y-k*2)],c)
 block(x-z,y-z,z*2,z+3)
def fence(x,y,n):
 sh(x+n*9,y,9*n,3,80)
 for j in [-5,-12]:
  rect(x,y+j,n*18,5,'512e2a');rect(x,y+j,n*18,3,'9d5e36');rect(x,y+j,n*18,1,'ebb563')
 for i in range(n+1):
  u=x+i*18
  tile(u-3,y-16,7,19,'87432d','482733','ffc578');rect(u-2,y-14,2,14,'c3753d');rect(u,y-11,2,2,'623528')
 block(x-3,y-10,n*18+6,13)
def river():
 for y in range(H):
  x=545+int(14*sin(y*.031)+7*cos(y*.064))
  for k,c in [(72,'61954e'),(67,'bfab64'),(65,'825b48'),(63,'4d5549'),(60,'c0e5aa'),(58,'51b3a2'),(52,'2f9d9c'),(42,'228799'),(36,'25788e')]:
   w=k+R(-2,2);rect(x-w,y,w*2,1,c)
  block(x-64,y,129,1)
  for j in range(4):
   u=x+R(-55,49);rect(u,y,R(2,10),1,C(['59b4ad','338795','339ba1']))
  if y%9==0:
   t=x+C([-1,1])*R(48,61)
   E(t,y,6,2,'367c60');rect(t-2,y-1,6,1,'93cc59')
   if R(0,1):rect(t,y-2,2,2,'ffc1b0')
 for i in range(82):sh(547,212+i//4,88,1,6)
 for i in range(18):
  x=454+10*i;y=183+R(-2,2);tile(x,y,11,74,C(['b1713b','bc7c44','c5864a']),'482d30','ffd680')
  rect(x+1,y+4,1,64,'dc9a50')
  for j in range(10):
   rect(x+R(2,8),y+R(1,55),1,R(3,14),'925635')
 fence(454,191,10);fence(454,258,10)
 block(450,193,191,57,0)
def sign(x,y):
 sh(x+2,y,11,4);tile(x-3,y-24,8,28,'9f603e','4f3031','e9ab61')
 P([(x-14,y-23),(x+9,y-23),(x+16,y-17),(x+9,y-10),(x-14,y-10)],'502b30')
 P([(x-13,y-22),(x+9,y-22),(x+14,y-17),(x+9,y-13),(x-13,y-13)],'ab5b33')
 L([(x-13,y-22),(x+9,y-22)],'f2c371')
 L([(x-8,y-17),(x+6,y-17)],light,2)
 L([(x+3,y-20),(x+7,y-17),(x+3,y-14)],light,2)
 block(x-6,y-12,13,15)
def road():
 lawn(1100,430,[([(0,209),(149,215),(254,241),(356,245),(466,220),(612,220),(717,222),(836,182),(968,213),(1100,213)],49), ([(249,229),(263,154),(330,108)],26), ([(702,226),(749,292),(824,327)],23)])
 river()
 for i in range(65):
  x=R(0,1099)
  if abs(x-545)>93:
   stone(x,C([R(64,148),R(294,400)]),R(6,13))
 for i in range(45):
  x=R(0,1099)
  if abs(x-545)>102 and abs(x-317)>49 and abs(x-823)>60:
   shrub(x,C([R(115,170),R(290,340)]))
 for y in [44,83,111,365,407,455]:
  for x in range(-10,1140,48):
   if abs(x-545)>91 and not (y==365 and 735<x<918) and not (y==111 and abs(x-330)<60) and not(y==365 and abs(x-818)<58):
    tree(x+R(-11,11),y+R(-14,14),rnd.uniform(.85,1.32),C([0,1,0,0,1,2]))
 for x,y in [(58,161),(101,134),(395,175),(691,155),(930,155),(1080,125),(372,354),(76,361),(1010,341),(959,349)]:
  tree(x,y,1.35)
 for x,y,n in [(9,176,5),(295,202,4),(115,285,6),(647,183,5),(938,261,8)]:fence(x,y,n)
 sign(122,186);sign(990,178)
 # roadside shrine
 for w,h,c in [(22,5,'5b5966'),(18,11,'797575'),(13,17,'bdb293'),(9,39,'878284'),(14,44,'b0a390')]:
  tile(326-w,116-h,2*w,6 if h!=39 else 23,c,'4c5059','e3d0a3')
 star(326,85,7,'ffce65');block(308,76,36,42)
 for x,y in [(308,119),(335,121),(348,111),(299,108),(812,337),(833,334)]:
  for i in range(6):
   u=x+R(-4,4);v=y+R(-3,3);rect(u,v,1,6,'3f783d');E(u,v,2,2,'fff6b0');rect(u,v,1,1,'f3873f')
 finish('way')
road()
def house(x,y,z,blue=False):
 sh(x+8,y-1,z+24,13,105)
 block(x-z-2,y-86,z*2+4,88)
 for j in range(4):
  for i in range(-z,z-8,14):
   tile(x+i,y-24+6*j,14,7,C(['968376','75646a','af9986']),'513d41','cbae89')
 rect(x-z,y-66,z*2,51,'713431')
 for i in range(-z+4,z-10,19):
  rect(x+i,y-60,16,43,'e1af74')
  rect(x+i+1,y-58,14,38,'f7ce8b')
  L([(x+i,y-18),(x+i+14,y-54)],'884233',3)
 for i in [-z,z-6]:
  tile(x+i,y-64,8,60,'8a4030','562a2b','eb9a52');rect(x+i+1,y-52,2,41,'bc6738')
 for i in [-z+18,z-18]:
  u=x+i
  for j,c in [(11,'59302b'),(9,'9c5132'),(7,'382a39')]:
   E(u,y-38,j,j,c);rect(u-j,y-38,2*j+1,15,c)
  for k in [-5,1]:
   for h in [-40,-32]:
    rect(u+k,y+h,5,6,'ed882f');rect(u+k,y+h,4,4,'ffe76e')
  tile(u-13,y-23,27,4,'8a4430','542932','e39045')
  for k in range(18):
   v=R(-10,10);E(u+v,y-24+R(-1,2),2,2,C(['37643e','689539','7d9d3d']))
   rect(u+v,y-26+R(-2,2),2,2,C(['f77556','ffacc0','e63445']))
 for j,c in [(17,'542934'),(14,'9d4731'),(12,'371e2b'),(10,'80402b')]:
  E(x,y-24,j,j,c);rect(x-j,y-24,2*j+1,25,c)
 for i in range(-8,10,4):rect(x+i,y-29,1,28,'b86133')
 for j in [-21,-7]:rect(x-10,y+j,8,2,'3d2430')
 E(x+5,y-14,2,2,'f8b646')
 tile(x-16,y-1,33,5,'b09377','62505a','f9d792')
 for i in range(7):tile(x+z-22,y-76-i*5,14,6,'a8533b','643332','e09959')
 tile(x+z-25,y-114,20,6,'b55a3d','642b31','f3a462')
 col=['1e344a','2e5162','386478','497c8c','6698a0','93bcb1'] if blue else ['682636','983429','b74425','d75e28','ed8236','ffb34c']
 for j in range(10):
  w=z+10-j*2;v=y-48-5*j
  for i in range(-w,w-2,8):
   u=x+i
   rect(u,v,9,7,col[0]);rect(u+1,v,7,8,col[0]);rect(u+1,v,7,6,col[R(2,4)]);rect(u+1,v+4,5,1,col[4]);rect(u+2,v+5,3,1,col[5])
  rect(x-w,v+1,2*w,1,col[1])
 tile(x-z+5,y-101,2*z-10,6,col[2],col[0],col[5])
 for i,c in [(0,'411f29'),(3,'993c22'),(6,'eba059'),(8,'702e29'),(11,'efba72')]:
  P([(x-32+i,y-44),(x,y-84+i),(x+32-i,y-44)],c)
 tile(x-26,y-45,53,5,'984534','582331','f2a152')
 rect(x-2,y-76,5,34,'723329')
 E(x,y-57,10,10,'77312b');E(x,y-57,8,8,'482634');star(x,y-57,7,gold)
 for i in [-1,1]:
  if i==1:shrub(x+i*(z+6),y+1)
  else:stone(x+i*(z+6),y-2,10)
def field(x,y,w,h):
 rect(x,y,w,h,'c08433')
 for i in range(h):
  for j in range(w//3):
   u=x+R(0,w);v=y+i;L([(u,v),(u+1,v-6),(u+2,v-8)],C(['b16d29','e8992f','efbf44']))
   rect(u+1,v-9,2,4,C(['fecf47','ffe484','ffbd2a']))
 fence(x,y+h,w//18)
 block(x,y,w,h)
def well(x,y):
 sh(x+4,y,24,7)
 for j in range(3):
  E(x,y-5*j,19,7,'464154');E(x,y-5*j-2,18,6,'aa9990')
  for i in range(4):rect(x-15+i*9+(j%2)*3,y-j*5+1,1,4,'695e67')
 E(x,y-13,14,4,'30334b');E(x,y-12,10,2,'3e8f99')
 for i in [-15,15]:tile(x+i-2,y-34,6,29,'af6036','632e2d','f5b050')
 rect(x-16,y-24,32,3,'8a4126');rect(x,y-27,2,16,'d6984c')
 for i in range(4):
  tile(x-23+i*3,y-32-i*4,46-i*6,6,'ab4032','602539','f38436')
 block(x-20,y-36,42,43)
def village():
 lawn(870,540,[([(0,300),(191,281),(333,294),(435,279),(562,291),(651,274),(868,307)],45), ([(437,415),(414,354),(432,278),(440,199)],46), ([(213,282),(199,199)],26), ([(662,276),(667,202)],26), ([(302,292),(300,337),(255,388)],21), ([(491,286),(561,368),(644,414)],23)])
 for y in [44,89,467,525,570]:
  for x in range(-20,920,45):
   tree(x+R(-9,9),y+R(-15,15)+(80 if y==467 and 155<x<308 else 0),rnd.uniform(.8,1.37),C([0,0,2,1]))
 for x,y in [(59,202),(301,174),(353,181),(534,187),(749,202),(811,205),(74,462),(360,471),(488,461),(815,473)]:
  tree(x,y,1.34,C([0,2,0]))
 for x,y in [(123,201),(278,203),(368,204),(518,203),(603,211),(729,200),(535,407),(152,362),(337,413),(711,374)]:
  shrub(x,y,16)
 for x,y,n in [(16,235,8),(242,224,6),(524,227,5),(700,239,9),(28,359,10),(277,355,4),(474,396,6),(697,366,8)]:fence(x,y,n)
 field(16,157,84,63);field(766,153,90,70);field(20,390,119,50)
 house(438,196,57,True);house(198,203,47);house(669,201,46);house(643,434,49,True)
 for x,y in [(455,418),(733,427),(170,414),(559,446)]:
  sh(x+4,y,20,9);tile(x-18,y-17,35,20,'d7882a','8d4525','ffcc3b')
  for j in range(80):rect(x+R(-16,12),y+R(-15,-1),4,1,C(['fee060','edaa31']))
  for k in [-10,9]:rect(x+k,y-17,2,19,'884632')
 well(348,271)
 sign(112,262)
 for x in [370,504]:
  rect(x-2,155,4,72,'753335');banner(x,158,24,51,'21435d');block(x-5,176,11,50)
 # pen
 for i in range(95):
  x=R(182,299);y=R(378,430);rect(x,y,R(1,7),2,C(['de9e56','ebbb57','f0cb53']))
 fence(179,443,7)
 finish('town')
village()
def cave():
 lawn(480,270,[([(223,90),(243,145),(277,187),(251,233),(270,280)],57)])
 for y in range(0,115,19):
  for x in range(-30,540,35):
   z=R(26,56)
   u=x+R(-12,12);v=y+R(-8,8)
   for k,c in enumerate(['22233b','37324a','544560','66536a','84718a']):
    P([(u-z,v-k*3),(u-z+3*k,v-34),(u+z-12,v-40),(u+z-k*4,v-9-k*4),(u-7,v+16-k*5)],c)
   rect(u-10,v-36,26,3,'738053')
 for i in range(4):
  E(237,104,78-5*i,82-5*i,['292642','595570','423953','252438'][i])
 E(237,110,54,60,'121329')
 rect(183,99,108,31,'121329')
 for j in range(14):
  t=pi*j/13;u=int(237+67*cos(t));v=int(114-75*sin(t))
  stone(u,v+12,R(16,22))
 for i in range(7):
  x=R(198,270);P([(x-5,55),(x+8,54),(x,55+R(6,24))],'302845')
 for i in range(26):
  stone(C([R(120,179),R(292,367)]),R(110,169),R(7,17))
 for x,y in [(30,133),(83,156),(440,192),(414,132),(16,215),(98,230),(365,146),(456,263),(21,275),(98,310),(403,300)]:tree(x,y,1.65,1)
 for x in [158,312]:
  tile(x-9,114,19,43,'766681','3e3753','aa93a0');tile(x-13,110,27,9,'68647c','3e3753','948698');star(x,132,7,'f2a852')
 L([(196,118),(279,118)],'121329',15)
 for i in range(8):
  x=R(202,270);rect(x,127,R(2,8),1,'332844')
 # blue dusk
 ar=np.array(a); ar[:,:,:3]=(ar[:,:,:3]*[.42,.52,.7]+[3,3,17]).astype('uint8');a.paste(Image.fromarray(ar))
 save('cave')
cave()
