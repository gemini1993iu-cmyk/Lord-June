from atlas import *
import numpy as np,random,functools,math
from PIL import ImageFilter,ImageOps,ImageEnhance
R=random.randint;pick=random.choice
sheet=functools.lru_cache(None)(im)
def T(n,x,y,w=1,h=1,s=1):
 a=sheet(n).crop(tuple(round(i*32) for i in (x,y,x+w,y+h)))
 if type(s)==tuple:a=a.resize(s,0)
 elif s!=1:a=a.resize((round(a.width*s),round(a.height*s)),0)
 return a
def start(w,h,seed):
 global W,H,X,Y,img,solid,hit,shadow,sh
 W,H=w,h;Y,X=np.indices((h,w),np.float32)
 img=Image.new('RGBA',(W,H),'#272335');solid=Image.new('L',(W,H));hit=ImageDraw.Draw(solid)
 random.seed(seed);np.random.seed(seed)
def shade(x,y,w,h,d=.65):
 v=Image.new('L',(w*3,h*3));ImageDraw.Draw(v).ellipse((w*.5,h*.5,w*2.5,h*2.5),int(d*255));v=v.filter(ImageFilter.GaussianBlur(max(1,h//2)))
 img.paste('#161729',(x-v.width//2,y-v.height//2,x-v.width//2+v.width,y-v.height//2+v.height),v)
def put(a,x,y):img.alpha_composite(a,(int(x),int(y)))
def item(a,x,y,sz=0,flip=False,sh=.32):
 a=a.crop(a.getbbox())
 if flip:a=ImageOps.mirror(a)
 if sh:shade(x,y-2,max(6,int(a.width*.39)),max(4,int(a.width*.103)),sh)
 put(a,x-a.width//2,y-a.height)
 if sz:hit.rectangle((x-sz,y-min(18,sz),x+sz,y),255)
def tile(a,x,y,w,h):
 layer=Image.new('RGBA',(w,h))
 for u in range(0,w,a.width):
  for v in range(0,h,a.height):layer.paste(a,(u,v))
 put(layer,x,y)
def noise(sz):
 return np.asarray(Image.fromarray(np.random.randn(H//sz+1,W//sz+1).astype('f')).resize((W,H),3))
def finish(i,b):
 a=Image.fromarray(b.clip(0,255).astype('uint8'))
 a.save(f'assets/zone{i}.png');solid.save(f'assets/solid{i}.png')
 a.resize((a.width*2//3,a.height*2//3)).save(f'map{i}.png')
def keep():
 start(704,608,21)
 tile(T('castle',1,3,1,2),0,0,W,H)
 tile(T('building',31,25,1,1,(46,46)),64,135,576,480)
 for x in [85,213,477,605]:
  tile(T('castle',5,3),x,140,16,468)
 for y in (177,360,517):
  tile(T('castle',5,3),68,y,564,12)
 for x in (132,516):
  for y in (263,408):
   put(T('castle',12,25,4,4,.63),x,y)
 tile(T('castle',1,3,1,2),0,0,704,140)
 tile(T('castle',1,15,1,.55),0,0,W,15)
 tile(T('castle',1,15,1,.55),0,131,W,18)
 tile(T('castle',1,15,1,.55),0,208,W,18)
 tile(T('castle',1,15,1,.55),0,224,W,18)
 tile(T('castle',1,15,1,.55),0,240,W,18)
 tile(T('castle',15,11,1,2,(32,44)),203,208,298,44)
 tile(T('ct',1,5),283,143,138,H)
 for x in (268,420):
  tile(T('ct',.1 if x==268 else 2.39,5,.5),x,140,16,H)
 for y in (205,216,227,238,249):
  ImageDraw.Draw(img,'RGBA').rectangle((268,y,435,y+3),(3,8,20,90))
  ImageDraw.Draw(img,'RGBA').line((268,y+4,435,y+4),(255,213,157,88))
 for x in (154,550,241,463):
  item(T('castle',24,6,2,4,(52,104)),x,120,sh=0)
 for x in (197,507):
  item(T('raw/lpc_castle_2.png',13,3,1,2,1.25),x,110,sh=0)
 item(T('castle',12,25,4,4,(116,116)),352,115,sh=0)
 # high chair, candles & ornate back
 item(T('ct',7,13,1,2,(59,89)),352,171,sh=.76)
 for j in (0,1):
  for y in (173,320,477,632):
   x=92 if j==0 else 612
   item(T('castle',14,3,2,4,1.35),x,y,42,sh=.91)
   item(T('castle',14,3,2,1,(94,38)),x,y-129,sh=.09)
  for y in (192,352,506):
   x=219 if j==0 else 485
   item(T('ct',2,14,1,3.25,(38,71)),x,y,10,sh=.75)
  for x in (156 if j==0 else 548,):
   item(T("dec",3,9,1,2),x,191,14)
 hit.rectangle((0,0,W,151),255)
 hit.rectangle((0,0,125,H),255);hit.rectangle((578,0,W,H),255)
 b=np.asarray(img)[:,:,:3].astype('f')
 red=np.maximum(b[:,:,0]-b[:,:,1]*1.22,0)
 b=b@np.array([[.57,.033,.10],[.12,.77,.20],[.16,.18,1.11]],'f')
 b+=red[:,:,None]*[.65,.008,.031]
 v=(.88+.19*noise(120)+.13*np.cos(Y/47)-.67*((X-352)/270)**2).clip(.28,1.16)
 v+=.49*np.exp(-((X-352)**2+(Y-179)**2)/8100)
 b=b*v[:,:,None]+[6,6,17]
 for x in [154,550,241,463]:
  l=np.exp(-((X-x)**2/1640+(Y-84)**2/5100))
  b+=l[:,:,None]*[104,4,14]
 finish(0,b)
if __name__=='__main__' and 'k'in sys.argv:keep()

def beach(n):
 global path
 if n==1: # gate to Mondu
  start(1408,512,366)
  path=np.abs(Y-(303+14*np.cos((X+100)*.011)))-41
  path=np.minimum(path,np.sqrt(((X-469)*.64)**2+(Y-270)**2)-71)
  path=np.minimum(path,np.sqrt(((X-983)*.65)**2+(Y-298)**2)-53)
  hit.rectangle((0,0,W,220),255);hit.rectangle((0,353,W,H),255)
 elif n==2:
  start(1216,672,48)
  path=abs(Y-345-12*np.cos(X/130))-48
  path=np.minimum(path,np.sqrt(((X-578)*.71)**2+(Y-343)**2)-96)
  for x,y in ((192,228),(565,232),(914,246),(343,568),(741,513)):
   path=np.minimum(path,np.sqrt((X-x+14*np.sin(Y*.025))**2+np.maximum(abs(Y-(y+345)*.5)-abs(345-y)*.5,0)**2)-39)
  hit.rectangle((0,0,W,215),255);hit.rectangle((0,533,W,H),255)
 elif n==3:
  start(800,736,66)
  path=abs(X-403-21*np.sin(Y/73))-44
  path=np.minimum(path,np.sqrt(((X-400)*.75)**2+(Y-275)**2)-72)
  hit.rectangle((0,0,W,218),255);hit.rectangle((0,0,226,H),255);hit.rectangle((574,0,W,H),255)
 path+=9*noise(32)+4*noise(8)+1.9*noise(3)+1.1*noise(1)
 tile(T('terr',0,12,3),0,0,W,H)
 g=np.asarray(img)[:,:,:3].astype('f')
 g=(g[:,:,1,None]-119)*[1.2,.86,1.15]+[105,149,77]+noise(9)[:,:,None]*[5,4,2]+noise(49)[:,:,None]*[12,7,4]
 tile(T('terr',1,5,2),0,0,W,H)
 d=np.asarray(img)[:,:,:3].astype('f')
 d=d*[.65,.79,.84]+[91,76,48]+noise(5)[:,:,None]*4
 b=(np.clip(.5-path/16,0,1))[:,:,None]
 img.paste(Image.fromarray((d*b+g*(1-b)).clip(0,255).astype('uint8')))
 for i in range(W*H//381):
  x,y=R(0,W-1),R(1,H-1)
  if path[y,x]>-4:
   a=pick([T('flower',R(0,4),11),T('flower',R(1,5),10),T('summer',R(0,2),10),T('flower',R(0,5),R(0,2)),T('flower',R(0,6),11)])
   item(a,x,y,R(0,0),bool(i%2),0)
  elif i%15==1:
   put(T("terr",0,0,s=pick([.3,.5,.43])).transpose(pick([0,1,2,3])),x,y)
def woods(x,y,k=0,style=0,solid=0):
 t=pick([(16,16,5,6),(21,16,5,6),(26,16,5,6),(9,16,6,6),(13,11,4,5)]) if not style else (8,22,9,10)
 a=T('tree',*t)
 if k:a=a.resize((int(a.width*k),int(a.height*k)),0)
 a=ImageEnhance.Color(a).enhance(.66)
 a=ImageEnhance.Brightness(a).enhance(pick([.82,.76,.98,1]))
 item(a,x,y,solid,bool(R(0,1)),.72)
def shrubs(x,y,t=0):
 if t==2:a=pick([(12,27,1,1),(6,22,2,2),(8,22,2,2)])
 elif t==1:a=pick([(R(1,5),R(4,5),1,1),(R(5,12),6,1,1),(R(7,10),10,1,1),(R(8,12),1,1,1)])
 else:a=pick([(9,11,1,1),(R(10,14),12,1,1),(R(12,15),27,1,1),(R(11,15),11,1,1),(R(1,4),10,1,1)])
 item(T('flower',*a),x,y,sh=.21)
def rock(x,y,z=1):
 a=pick([(21,12,2,2),(23,12,2,2),(19,12,2,3),(21,14,2,1),(21,15,2,1)])
 item(T('summer',*a,z),x,y,sh=.5)
def under(x,y):
 for i in range(5):shrubs(x+R(-30,30),y+R(-7,12),i%3 if i>1 else 0)
def upper(stop):
 for y,k in ((stop-116,.94),(stop-66,.99),(stop-7,1.11)):
  for x in range(0,W+58,63):woods(x+R(-15,22),y+R(-15,15),k)
 for x in range(8,W,31):under(x,stop+R(-12,11))
def leafgrade(n,focus):
 b=np.asarray(img)[:,:,:3].astype('f')
 # sunlight through leaves, with shadow colour in the blue-green end
 m=np.maximum(b[:,:,1]-b[:,:,0]*1.15,0)*.85
 b+=m[:,:,None]*[.35,-.15,.42]
 b=b*.92+b.mean(2)[:,:,None]*.08
 shade=(noise(70)*.58+noise(20)*.29+noise(8)*.27+noise(4)*.18+noise(2)*.1)
 patch=np.clip(shade+.3,0,.8)
 if n==1:light=1.105-.62*((Y-298)/151)**2+.06*np.sin(X*.015)
 if n==2:light=1.096-.73*((Y-329)/270)**2
 if n==3:light=1.05-.68*((X-406)/195)**2-.62*((Y-405)/288)**2
 light=np.clip(light,.27,1.12)+patch*.31-.178
 for x,y,z in focus:light+=np.exp(-((X-x)**2+(Y-y)**2)/z**2)*.21
 light=light.clip(.22,1.42)
 b=b*light[:,:,None]+np.maximum(1-light,0)[:,:,None]*[2,21,43]+[3,4,8]
 b+=np.maximum(light-1,0)[:,:,None]*[28,17,5]
 if n==3:b=b*[.79,.9,1.03]
 finish(n,b)
def forest():
 beach(1);upper(174)
 for x in [48,235,700,874,1175,1340]:
  woods(x,R(206,236),.92,1,28);under(x,223)
 for x in range(5,W,53):
  if not 380<x<550:
   if R(0,3)>1:rock(x,R(211,238),.67)
   under(x,R(188,224))
 # old fountain
 for x,h in [(354,63),(391,80),(548,78),(584,51)]:
  item(T('castle',14,3.56,2,3.44,(38,h)),x,211,14)
  rock(x+6,215,.45);shrubs(x-6,221)
 for x in (408,525):
  item(T('dec',3,9,1,2,1.17),x,231,12)
  under(x,233)
 item(T('dec',0,16,2,2,1.45),467,222,35)
 for x in [432,507]:
  rock(x,231,.46);shrubs(x,237)
 for x in range(0,W+50,56):
  y=R(397,419)
  if R(0,2)==0:rock(x,y,.8)
  under(x,y)
 for x in (162,803):
  item(T('flower',0,27,3,2),x,418,0,bool(R(0,1)))
 for x,y in [(34,543),(341,535),(662,539),(1133,565),(1365,542)]:woods(x,y,.97,0)
 item(T('dec',5,2,1,2),1241,254,11)
 item(T('dec',6.12,44,3.75,2.4),802,250,50)
 item(T('dec',13,45),725,253,13)
 under(872,245)
 leafgrade(1,[(463,236,114),(965,309,154)])
if __name__=='__main__' and 'f'in sys.argv:forest()

def home(x,y,k):
 shade(x,y-5,106,27,.82)
 w=96
 hit.rectangle((x-w,y-100,x+w,y),255)
 put(T('raw/cottage.png',0,8,3,3,(192,48)),x-w,y-47)
 put(T('raw/cottage.png',0,4,3,3,(32,80)),x-16,y-151)
 put(T('raw/cottage.png',0,4,3,2.03,(108,57)),x-54,y-150)
 for j in (-1,0):
  put(T('raw/cottage.png',0,4,3,4),x+j*96,y-145)
 put(T("raw/cottage.png",0,4,3,1.84,(41,72)),x-20,y-147)
 for j in [-62,62]:
  item(T('ct',4,15.14,1,1.86,(30,40)),x+j,y-46,sh=0)
  item(T('flower',R(0,4),4,1,1,1),x+j,y-39,sh=0)
 item(T('castle',11,14,2,2,(58,74)),x,y,sh=.3)
 a=T('farm',6 if k else 0,16,6,5,(222,141))
 put(a,x-111,y-222)
 for j in [-94,94]:
  shrubs(x+j,y+4,2);shrubs(x+j-6,y+5,1)
 for j in [-34,34]:
  if k==0:item(T('raw/lpc_castle_2.png',13,3,1,2,.76),x+j,y-29,sh=0)
def fence(x,y,n):
 for i in range(n):
  put(T('farm',.51,33,2,1),x+i*64,y-31)
 hit.rectangle((x,y-8,x+64*n-1,y),255)
def village():
 beach(2);upper(168)
 for x in [32,354,788,1120]:woods(x,218,.98,1,30)
 for x in range(15,W,41):under(x,R(187,217))
 for x,k in ((190,1),(570,0)):
  home(x,241,k)
 item(T('farm',0,24,2,5),1025,232,29)
 item(T('farm',16,25,4,7),944,256,59)
 item(T('farm',8,33,4,3),1037,259,41)
 item(T('farm',4,29,2,2),826,252,25)
 item(T('farm',7,36,2,3),759,251,24)
 item(T('dec',6.12,41,3.75,2.4),363,246,52,True)
 item(T('dec',2,14),432,244,12)
 for x in (109,129,274,610,678,707):
  item(T('dec',pick([2,3]),R(14,15)),x,R(253,266),11)
 for x in (57,1145):item(T('dec',5,2,1,2),x,296,13)
 item(T('dec',0,13,2,2),481,336,29)
 put(T('dec',6,13.66,2,2.3,(53,82)),455,239)
 item(T('dec',8.22,14,2.31,2,(93,42)),481,269,sh=0)
 shrubs(455,340);shrubs(505,340,1)
 item(T('dec',2,14),522,329,10)
 fence(63,443,3);fence(407,450,4);fence(821,449,6)
 for x in range(41,1175,45):
  if abs(x-345)>77 and abs(x-747)>70:under(x,R(453,474))
 for x in [82,206,662,875,1009,1153]:
  if x<400 or x>871:woods(x,R(570,630),1.03,0,21)
 for x in (447,528,602):
  item(T('farm',7,36,2,3),x,565,15)
 hit.rectangle((0,444,262,H),255);hit.rectangle((819,444,W,H),255);hit.rectangle((763,215,1100,252),255)
 for x in range(10,W,79):woods(x,728,.93)
 for x in (80,360,720,1040):under(x,275)
 leafgrade(2,[(570,323,138),(224,300,88)])
def crag():
 beach(3)
 # deeps of Lorkarada
 for y in (24,79,136,193):
  for x in range(0,810,64):
   put(T('mount',13.63,14,1,2,(64,64)),x,y-64)
 for x in range(0,810,64):
  put(T('mount',13.63,15,1,2,(64,64)),x,145)
 put(T('mount',19,21.44,2,1.56,(137,113)),332,103)
 for x in range(60,800,40):
  if x <295 or x>505:rock(x,R(137,205),1.21)
 for x in range(180,610,35):
  rock(x,R(45,113),1.21);shrubs(x,R(40,81),2)
 for x in (272,527,327,473):
  rock(x,226,1.4);under(x,229)
 for y in range(233,740,36):
  for s in (-1,1):
   x=404+s*R(158,195)
   rock(x,y,R(6,10)/10)
   under(x-s*28,y)
 for x in [40,153,247,569,683,760]:
  woods(x,R(125,228),.92,1)
 for x in (329,473):
  item(T('castle',14,3.13,2,3.87,(40,66)),x,240,19)
  shrubs(x,245,1)
 for y in (330,506,656,789):
  for s in [-1,1]:woods(401+s*R(245,280),y,1,1)
 hit.rectangle((0,0,270,H),255);hit.rectangle((532,0,W,H),255)
 for x,y in [(279,380),(543,590)]:item(T('flower',0,27,3,2),x,y,31)
 leafgrade(3,[(411,282,74),(415,510,108)])
if __name__=='__main__':
 if 'v'in sys.argv:village()
 if 'c'in sys.argv:crag()
