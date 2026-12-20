exec(open('maps.py').read().split("if __name__=='__main__' and 'k'")[0]+open("maps.py").read()[open("maps.py").read().index('def beach'):])
def lamp(x,y):
 item(T('ct',2,14,1,3.25,(35,72)),x,y,11,sh=.72)
def floorgrade(n,suns):
 b=np.asarray(img)[:,:,:3].astype(float)
 l=.83-.30*(Y/H-.53)**2+.07*noise(90)+.03*noise(28)
 if n==5 or n==7:l-=.11
 l-=.39*(np.minimum(X,W-X)<50)+.22*(Y<40)
 if n==7:b=b*[.75,.91,1.14]
 b=b*l[:,:,None]*[.91,.97,1.019]+[9,7,18]
 for x,y,col in suns:
  b+=np.exp(-((X-x)**2/4800+(Y-y)**2/9600))[:,:,None]*col
 finish(n,b)
def rug(x,y,w,h):
 put(T("inside",1,0,3,3,(w,h)),x-w//2,y)
def potted(x,y):item(T('inside',pick([10,11]),3,1,2,1.3),x,y,15)
def book(x,y):
 for i in (0,1):item(T('house',1,6,1,2,(45,89)),x-22+i*44,y,22)
def desk(x,y,k=0):
 item(T('house',2,3,3,1,(129,47)),x,y,62)
 if k==2:item(T('house',7,3,3,1,1),x,y-32)
 else:
  item(T('house',8,2,2,1),x,y-28)
  item(T('house',10,2),x+44,y-30)
def fireplace(x,y):
 item(T('inside',12,5,2,3,(98,147)),x,y,37)
def room(n):
 start(1344 if n==5 else 640,512 if n==5 else 416,75+n)
 tile(T('castle',1,3),0,0,W,H)
 tile(T('inside',8,0,3,3) if n in [4,6,8] else T('building',31,25,1,1,(40,40)),54,136,W-108,H-136)
 hit.rectangle((0,0,W,156),255);hit.rectangle((0,0,58,H),255);hit.rectangle((W-58,0,W,H),255)
 for u in (56,W-73):tile(T('castle',5,3),u,136,17,H)
 for u in (15,129):tile(T('castle',1,15,1,.55),0,u,W,18)
 for u in (32,W-32):
  for y in (161,324,487):
   item(T('castle',14,3,2,4,1.27),u,y,28,sh=.79)
   item(T('castle',14,3,2,1,(80,36)),u,y-126,sh=0)
 suns=[]
 if n==5:
  tile(T("ct",1,5),60,271,W-120,109)
  for y in [261,380]:tile(T("ct",.1,5,.5).rotate(90,expand=True),60,y,W-120,14)
  for i,x in enumerate([122,342,562,782,1002,1222]):
   tile(T('ct',1,5),x-47,128,94,151)
   if i==2:tile(T('ct',1,5),x-47,265,94,247)
   item(T("castle",11,14,2,2,(89,117)),x,149,sh=.74)
   if i<5:
    item(T("castle",24,6,2,4,(58,102)),x+110,115,sh=0)
    item(T("castle",14,3,2,4,(59,116)),x+110,212,25)
    item(T("dec",3,9,1,2),x+110,243,12)
    suns.append((x+110,112,[90,27,10]))
   for u in [x-59,x+59]:
    item(T('raw/lpc_castle_2.png',13,3,1,2,.96),u,128,sh=0)
   if i==2:continue
   item(T('castle',12,25,4,4,(87,87)),x,467,sh=0)
   for step in [-73,73]:potted(x+step,459)
  for x in [452,672]:lamp(x,455)
 else:
  for x in (231,409) if n!=7 else (175,245,320,395,465):
   item(T('castle',24,6,2,4,(55,103)),x,123,sh=0)
   suns.append((x,87,[57,18,14] if n!=7 else [70,24,42]))
  if n not in [8,9]:rug(320,172,213,208)
  if n==4:
   item(T("tiles/Objects/Furniture/Beds, Double.png",8,0,4,4,(135,151)),144,258,60)
   hit.rectangle((91,155,198,257),255)
   fireplace(320,149);suns.append((320,128,[98,52,9]))
   book(518,160);desk(503,242);potted(558,352)
   item(T('house',2,8,2,2),126,348,28);potted(189,363)
   item(T('inside',4,4,1,2,1.22),125,92,sh=0)
   lamp(410,200)
  if n==6:
   for x in range(95,566,90):book(x,158)
   for x in [127,510]:
    book(x,262);
    if x>300:desk(x,350)
    else:book(x,363)
    lamp(x+(-1 if x>300 else 1)*70,210)
   item(T('inside',7,2,1,2,1.64),321,100,sh=0)
  if n==7:
   for x in [107,533]:
    item(T('inside',14,1,2,2,(74,86)),x,164,26)
   for x in [162,478]:
    for y in [265,338]:
     item(T('house',5,3,2,1,(134,46)),x,y,64)
    lamp(x+(-81 if x>320 else 81),206)
   item(T('castle',12,25,4,4,(86,86)),320,155,29)
   item(T("house",8,2,2,1,1.2),320,175,25)
  if n==8:
   fireplace(316,162);suns.append((315,134,[98,55,10]))
   for x in (112,523):
    item(T('house',0,6,2,2,(93,99)),x,165,42)
    desk(x+18,237,2 if x>300 else 0)
    if x>300:desk(x,348)
    else:item(T('house',1,8,2,2,(93,86)),x-4,343,22)
    item(T('house',1,8,2,2),x,397,29)
   item(T('house',9,0,1,1),158,209,sh=0)
   for x in (176,467):item(T('house',10,2,2,1),x,169,23)
  if n==9:
   item(T('smith',8,0,4,8,(157,301)),326,189,53)
   suns.append((326,123,[112,55,4]))
   for x in [111,510]:
    for j in [-1,1]:
     item(T("inside",16,3,1,2,(49,96)),x+25*j,153,22)
    item(T('house',5,8,2,2),x,222,31)
    item(T('smith',0,10,4,2),x,358,38)
    item(T('house',3,8,2,2),x,360,26)
   lamp(207,218);lamp(448,218)
 floorgrade(n,suns)
def street(n):
 start(1792 if n==10 else 832,608,200+n)
 tile(T('terr',0,12,3),0,0,W,H)
 tile(T('building',31,25,1,1,(38,38)),0,245,W,211)
 for y in [237,259,425,448]:tile(T("castle",1,15,1,.55),0,y,W,14)
 tile(T('outside',1,1,2,2,(72,72)),0,276,W,149)
 hit.rectangle((0,0,W,225),255);hit.rectangle((0,470,W,H),255)
 upper(221)
 if n==10:
  for i,x in enumerate([148,388,895,1410,1650]):
   home(x,248,i%2)
   for j in [-67,67]:
    if i%2:item(T('outside',5,2,1,1),x+j,248)
  for j,x in enumerate([640,1150]):
   item(T('outside',0,12,4,6,(182,174)),x,262,81)
   item(T('outside',4,12 if not j else 15,4,3,(167,101)),x,256)
   if not j:
    for k in [-1,1]:item(T('dec',2,14),x+k*101,274,12)
   else:
    item(T('dec',6,16,3,2),1258,264,37,True)
    item(T('dec',2,14),1050,266,12)
  for j,x in enumerate([204,467,991,1362,1696]):
   item(im("tiles/PNG/32x32/bazaar_table-ew-"+("red" if j%2 else "blue")+".png"),x,463,58)
   item(T("outside",4,13,3,1),x,455)
  for x in (33,533,759,1028,1280,1770):
   item(T("dec",5,2,1,2),x,285,12)
 else:
  tile(T('castle',1,3),0,0,W,237)
  for y in [48,194,220]:tile(T('castle',1,15,1,.55),0,y,W,18)
  for x in [42,220,410,598,784]:
   item(T('castle',14,3,2,4,(99,213)),x,261,41)
   item(T('castle',14,3,2,1,(106,54)),x,75,sh=0)
   item(T('inside',4,4,1,2,(58,120)),x,182,sh=0)
   lamp(x,288)
  for x in [130,310,510,690]:
   item(T('castle',24,6,2,4,(64,123)),x,177,sh=0)
   if x in (130,510):item(T('outside',17,4,1,2,(49,96)),x,254,24)
  for x in [93,257]:item(T('dec',6,16,3,2),x,472,36)
  for x in [610,710]:item(T('house',4,8,2,2),x,466,26)
 for x in range(15,W,34):under(x,R(486,510))
 for x in range(0,W,99):woods(x,R(619,678),.95)
 b=np.asarray(img)[:,:,:3].astype(float)
 l=np.clip(1.21-((Y-300)/303)**2+.083*noise(41)+.06*noise(9),.23,1.24)
 b=b*l[:,:,None]*[1,.96,.92]+[7,6,15]
 finish(n,b)
for i in range(4,10):room(i)
for i in [10,11]:street(i)
