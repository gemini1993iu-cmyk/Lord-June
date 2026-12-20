"""The furnishing pass. Positions are contact points, never the top of a sprite."""
field={f.stem:Image.open(f).convert('RGBA') for f in Path('pipeline/field').glob('*.png')}
fixtures=defaultdict(set)
placements=[]
crit=[]
def fragment(name,x,y,w=1,h=1):
 a=field[name].crop(tuple(int(v*32) for v in (x,y,x+w,y+h)))
 a.info['asset']=f'{name}@{x},{y}:{w}x{h}'
 assert a.getbbox(),a.info
 return a
def place(a,x,y,size,base=0):
 key=a.info['asset']
 a=a.crop(a.getbbox());ratio=size/max(a.size)
 a=a.resize((max(1,round(a.width*ratio)),max(1,round(a.height*ratio))),0)
 a.info['asset']=key
 placements.append((Z,key,x,y))
 object(a,x,y,base,.55 if base else 0)
def newdoor(k,x,y):
 # Independent joinery for each property. The last two are arched doors.
 if k<10:a=fragment('windows-doors',.4+2*k,16,1.25,1.7)
 elif k<15:a=fragment('windows-doors',.4+2*(k-10),24,1.22,1.65)
 else:a=fragment('windows-doors',22.5+1.5*(k-15),30,1,2)
 a=a.crop(a.getbbox()).resize((48,70),0)
 cut(x-29,y-76,58,76,158);cut(x-25,y-72,50,72,164)
 object(a,x,y,0,0)
def animal(name,x,y,s,row,frames,width,feet):
 offset=128 if name=='dog_2' else 256 if name=='cat_0' else 0
 a=field[name].crop((offset,row*s,offset+s*frames,(row+1)*s))
 cells=[a.crop((i*s,0,i*s+s,s)) for i in range(frames)]
 xx,yy,r,b=map(list,zip(*(v.getbbox() for v in cells)))
 w=max(r)-min(xx);h=max(b)-min(yy)
 sheet=Image.new('RGBA',(w*frames,h))
 for i,cell in enumerate(cells):sheet.paste(cell.crop((min(xx),min(yy),max(r),max(b))),(w*i,0))
 sheet.save('assets/life%d.png'%len(crit))
 crit.append((Z,x,y,frames,width,round(width*h/w)))
 fixtures[Z].add(name);placements.append((Z,name,x,y))
 if feet:d.ellipse((x-feet,y-8,x+feet,y+2),255)
def dress(z):
 global Z
 Z=z
 def add(name,u,v,x,y,n=31,w=1,h=1,base=0):place(fragment(name,u,v,w,h),x,y,n,base)
 def boxfruit(u,v,x,y,n=40):add('fruits-veggies',u,v,x,y,n,1,1,9)
 def bloom(u,x,y,n=42):add('Flowers',u,2,x,y,n)
 def herb(u,v,x,y,n=31):add('plants',u,v,x,y,n)
 def chair(u,v,x,y,n=61):add('ChairsDining',u,v,x,y,n,1,1,16)
 def lounge(u,v,x,y,n=83):add('ChairsSofa',u,v,x,y,n,1,1,23)
 def settee(u,v,x,y,n=118):add('SofasCasual',u,v,x,y,n,2,1,24)
 def itemart(n,x,y,size):
  a=Image.open(f'assets/icon{n}.png').convert('RGBA');a.info['asset']='icon'+str(n);place(a,x,y,size)
 if z==10:
  # The bakery frontage and fruiterer's scales share a loading court.
  for i,u in enumerate((1,4,7,11)):boxfruit(u,4,384+38*i,194,34)
  for i,u in enumerate((0,2,4,9,12)):boxfruit(u,9,637+39*i,193,36)
  itemart(56,460,177,26)
  for j,u in enumerate((7,11,13,14)):add('bread-pastry',u,2,158+34*j,466,25)
  animal('horse-brown_0',1058,250,128,5,4,74,34)
  animal('dog_2',1539,251,32,3,2,43,13)
  animal('cat_0',330,459,32,0,2,41,12)
  animal('bird_1_white',124,174,32,4,3,25,0)
  animal('bird_1_bluejay',1118,455,32,7,3,22,0)
  add('Buckets',1,0,1004,254,31,1,2,8)
  # Herb stock by the apothecary. Fuel and ore at the forge. Fresh produce by the inn.
  for i,u in enumerate((4,6,10,13)):boxfruit(u,14,63+39*i,815,37)
  for i,u in enumerate((5,8,11)):boxfruit(u,19,1341+39*i,815,38)
  for j,(u,v) in enumerate(((0,8),(4,9),(6,9),(8,9),(10,8),(15,10))):herb(u,v,250+31*j,819,35)
  for i in range(3):add('Barrels',i,0,590+39*i,815,39,1,2,12)
  add('Planters',2,0,776,720,69,1,3,12);add('Planters',4,0,969,721,56,1,3,13)
  # Seat facing the mill race with planted margins.
  prop(1140,811,8,6,35,2,2,(96,46),17)
  for x in (1068,1211):add('Planters',4,1.5,x,811,46,1,1.5,12)
  for i in range(4):herb(i+8,7,1530+30*i,816,30)
  # Old stone coping, then the mill leat beyond the footpath.
  water=field['wateranimate2'].crop((384,288,544,384))
  fixtures[z].add('wateranimate2')
  fill(water,0,839,W,41);cut(0,839,W,4,135)
  for i in range(3):herb(i,16,418+i*31,871,28)
  for i in range(3):herb(i,17,1420+i*26,875,28)
 elif z==2:
  animal('sheep_eat',919,428,128,1,4,65,20)
  animal('pig_eat',119,416,128,3,4,59,18)
  animal('chicken_eat',228,404,32,1,4,30,8)
  for i in range(4):boxfruit(17+i,4,70+37*i,814,35)
  for i in range(3):boxfruit(21+i,9,857+38*i,812,35)
  itemart(58,895,794,27)
  for i in range(8):herb(5+i,12,25+36*i,838,35)
  for i in range(7):herb(6+i,13,809+35*i,831,34)
  for i in range(5):herb(i,6,473+i*36,832,32)
 elif z==1:
  animal('bird_1_red',308,242,32,7,3,23,0)
  for i,x in enumerate([266,283,312,509,533,576,843,873,899,1325,1340,1372]):herb(i,3,x,242+(i%3)*5,27)
 elif z==3:
  animal('bird_2_black',470,262,32,4,3,29,0)

 elif z==0:
  for x in (150,554):add('Planters',3,1.4,x,177,57,1,1.5,15)
  for x in (77,628):add('Lighting',2,0,x,341,86,1,3,13)
 elif z==4:
  bloom(0,585,242,37);add('Clutter',1,0,534,211,23)
  add('Lighting',1,1,65,203,67,1,2,12)
 elif z==5:
  for x in (251,646):add('Flowers',4,2,x,138,42)
  for x in (298,597):lounge(14,0,x,377,69)
 elif z==6:
  chair(5,0,593,393);add('Clutter',2,0,597,302,20)
  add('Chests',2,0,252,201,52,1,1,12)
 elif z==7:
  for x in (227,411):bloom(3,x,188,48)
  for x in (132,507):add('Lighting',0,0,x,201,70,1,2,14)
 elif z==8:
  for j,u in enumerate((5,10,15)):boxfruit(u,4,403+42*j,185)
  for j,u in enumerate((1,4,6)):add('animal-products',u,1,522+38*j,273,27)
  add('bread-pastry',6,1,204,205,34)

 elif z==9:
  itemart(53,476,107,38);add('Buckets',2,0,450,371,34,1,2,9)
 elif z==11:
  chair(0,4,98,320,56);add('Clutter',4,0,179,254,18)
  add('Chests',2,2,704,443,52,1,1,13)
 elif z==12:
  for x in (263,635):add('Planters',0,0,x,159,67,1,3,13)
 elif z==13:
  animal('horse-gray_0',204,357,128,7,4,78,32)
  for j in range(3):boxfruit(22+j,14,64+44*j,207,41)
 elif z==14:
  for j in range(4):herb(j+4,5,93+29*j,222,26)
  add('Clutter',2,1,419,205,26)
 elif z==15:
  for j,n in enumerate((59,35,46)):itemart(n,316+j*41,109,40)
  itemart(49,273,190,26)
 elif z==16:
  lounge(2,0,393,354);bloom(8,469,133,37)
 elif z==17:
  for j in range(3):add('animal-products',10+j,5,260+j*32,196,23)
  for j in range(3):add('bread-pastry',8+j,1,99+j*32,305,23)
  settee(2,4,482,272,102)
 elif z==18:
  for x,n in zip((87,153,480,546),(33,42,36,45)):itemart(n,x,172,51)
  itemart(37,501,299,58);itemart(40,325,195,35)
 elif z==19:
  for j in range(4):herb(j+11,4,223+j*40,194,27)
  add('Flowers',6,3,194,281,46,1,1,9)
 elif z==20:
  for i,n in enumerate((62,60,61)):itemart(n,226+i*52,113,45)
  itemart(52,325,197,28)
 elif z==21:
  lounge(10,6,390,354,76);add('Clutter',5,3,244,208,20)
 elif z==22:
  for j,u in enumerate((8,13,14)):add('animal-products',u,2,283+j*34,198,23)
  settee(6,8,165,378,102);chair(6,0,540,239,59)
 elif z==23:
  for i,n in enumerate((34,44,43,38)):itemart(n,196+i*58,158,43)
  itemart(41,126,203,44);itemart(55,326,199,36)
 elif z==24:
  lounge(4,12,376,190);add('Flowers',5,2,168,153,47,1,1,12)
 elif z==25:
  add('Planters',1,0,554,255,75,1,3,11);chair(12,0,387,190)
 elif z==26:
  chair(7,4,224,352)
  add('bread-pastry',0,1,155,320,24)
  boxfruit(26,14,185,189,43)
 elif z==27:
  settee(14,12,153,349);add('Lighting',0,3,384,164,49,1,1,11)
def exportField():
 Path('notes/placements.json').write_text(json.dumps(placements,indent=1)+'\n')
 Path('life.h').write_text('// Generated by pipeline/keep.py\nstatic const int life[][6]={\n'+''.join(' {%s},\n'%','.join(map(str,a)) for a in crit)+'};\n')
 Path('notes/furnishings.json').write_text(json.dumps({str(k):sorted(v) for k,v in sorted(fixtures.items())},indent=1)+'\n')
 for a,b in combinations(fixtures,2):
  common=fixtures[a]&fixtures[b]
  if len(common)>1:print('Rooms',a,b,sorted(common))
  assert len(common)<=1,(a,b,common)
