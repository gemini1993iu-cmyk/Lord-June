"""The furnishing pass. Positions are contact points, never the top of a sprite."""
field={f.stem:Image.open(f).convert('RGBA') for f in Path('pipeline/field').glob('*.png')}
fixtures=defaultdict(set)
placements=[]
crit=[]
def fragment(name,x,y,w=1,h=1):
 bounds=tuple(int(v*32) for v in (x,y,x+w,y+h))
 assert bounds[0]>=0 and bounds[1]>=0 and bounds[2]<=field[name].width and bounds[3]<=field[name].height,(name,bounds,field[name].size)
 a=field[name].crop(bounds)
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
 if k<10:a=fragment('windows-doors',.5+2*k,16,1,1.64)
 elif k<15:a=fragment('windows-doors',.4+2*(k-10),24,1.22,1.65)
 else:a=fragment('windows-doors',22.5+1.5*(k-15),30,1,2)
 a=a.crop(a.getbbox()).resize((48,70),0)
 cut(x-29,y-76,58,76,158);cut(x-25,y-72,50,72,164)
 object(a,x,y,0,0)
def animal(name,x,y,s,row,frames,width,feet):
 offset=128 if name=='dog_2' else 256 if name=='cat_0' else 0
 a=field[name].crop((offset,row*s,offset+s*frames,(row+1)*s))
 cells=[a.crop((i*s,0,i*s+s,s)) for i in range(frames)]
 if name.startswith('horse'):
  cells+=[field[name].crop((i*s,10*s,(i+1)*s,11*s)) for i in range(4)]
  frames=len(cells)
 xx,yy,r,b=map(list,zip(*(v.getbbox() for v in cells)))
 w=max(r)-min(xx);h=max(b)-min(yy)
 sheet=Image.new('RGBA',(w*frames,h))
 for i,cell in enumerate(cells):sheet.paste(cell.crop((min(xx),min(yy),max(r),max(b))),(w*i,0))
 sheet.save('assets/life%d.png'%len(crit))
 crit.append((Z,x,y,frames,width,round(width*h/w)))
 fixtures[Z].add(name);placements.append((Z,name,x,y))
 # The engine projects the moving feet. No baked blockers at the spawn.
def mount(n,x,y,h):
 # Use the same upright art as the held weapon, without the icon shadow.
 path=Path(f'assets/grip{n}.png')
 a=Image.open(path if path.exists() else f'assets/icon{n}.png').convert('RGBA')
 if n in (33,34):a=a.rotate(45,expand=True)
 a.info['asset']='mount'+str(n)
 place(a,x,y,h)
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
  for i,u in enumerate((1,4,7,11)):boxfruit(u,4,398+34*i,194,31)
  for i,u in enumerate((0,2,4,9,12)):boxfruit(u,9,637+39*i,193,36)
  itemart(56,466,179,15)
  for j,u in enumerate((7,11,13,14)):add('bread-pastry',u,2,158+34*j,466,25)
  animal('horse-brown_0',1058,272,128,5,4,90,34)
  animal('dog_2',1539,260,32,3,4,39,13)
  animal('cat_0',330,461,32,0,4,32,12)
  animal('bird_1_white',185,274,32,4,3,25,0)
  animal('bird_1_bluejay',1118,415,32,7,3,22,0)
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
  animal('sheep_eat',919,379,128,1,4,53,20)
  animal('pig_eat',119,377,128,3,4,46,18)
  animal('chicken_eat',228,378,32,1,4,23,8)
  field['cow']=Image.open('assets/cow.png').convert('RGBA')
  field['hen']=Image.open('assets/bird.png').convert('RGBA')
  animal('cow',617,375,128,1,4,79,28)
  animal('hen',995,364,32,3,4,24,9)
  animal('hen',1060,343,32,1,4,22,9)
  for i in range(4):boxfruit(17+i,4,70+37*i,814,35)
  for i in range(3):boxfruit(21+i,9,857+38*i,812,35)
  itemart(58,895,794,16)
  for i in range(8):herb(5+i,12,25+36*i,838,35)
  for i in range(7):herb(6+i,13,809+35*i,831,34)
  for i in range(5):herb(i,6,473+i*36,832,32)
 elif z==1:
  animal('bird_1_red',308,242,32,7,3,23,0)
  for i,x in enumerate([266,283,312,509,533,576,843,873,899,1325,1340,1372]):herb(i,3,x,242+(i%3)*5,27)
 elif z==3:
  animal('bird_2_black',468,287,32,4,3,29,0)

 elif z==0:
  for x in (150,554):add('Planters',3,1.4,x,177,57,1,1.5,15)
  for x in (77,628):add('Lighting',2,0,x,341,86,1,3,13)
 elif z==4:
  chair(1,0,520,291,55);add('Clutter',1,0,534,211,23)
  add('Lighting',1,1,65,252,63,1,2,12)
 elif z==5:
  for x in (251,646):add('Flowers',4,2,x,138,42)
  for x in (310,588):lounge(14,0,x,377,69)
 elif z==6:
  chair(5,0,598,351,53)
  add('Chests',2,0,252,201,52,1,1,12)
 elif z==7:
  for x in (227,411):bloom(3,x,188,48)
  for x in (136,415):add('Lighting',0,0,x,201,70,1,2,14)
 elif z==8:
  for j,u in enumerate((5,10,15)):boxfruit(u,4,403+42*j,185)
  for j,u in enumerate((1,4,6)):add('animal-products',u,1,522+38*j,276,19)


 elif z==9:
  add('Buckets',2,0,450,371,34,1,2,9)
 elif z==11:
  chair(0,4,98,320,56);add('Clutter',4,0,179,254,18)
  add('Chests',2,2,704,443,52,1,1,13)
 elif z==12:
  for x in (227,672):add('Planters',0,0,x,204,67,1,3,13)
 elif z==13:
  animal('horse-gray_0',221,311,128,5,4,84,32)
  for j in range(3):boxfruit(22+j,14,64+44*j,207,41)
  for j in range(3):itemart(72+j,64+44*j,188,17)
 elif z==14:
  for j in range(4):herb(j+4,5,93+29*j,222,26)
  add('Clutter',2,1,397,192,23)
 elif z==15:
  for j,n in enumerate((59,35,46)):mount(n,415+j*31,105,51)
  itemart(49,273,190,26)
 elif z==16:
  lounge(2,0,431,345,65)
 elif z==17:
  for j in range(3):add('animal-products',10+j,5,252+j*22,194,16)
  for j in range(3):add('bread-pastry',8+j,1,99+j*32,305,23)
  settee(2,4,507,241,99)
 elif z==18:
  for x,n in zip((92,151,488,548),(33,42,36,45)):mount(n,x,187,67)
  itemart(37,506,312,39);itemart(40,323,196,26)
 elif z==19:
  for j in range(4):herb(j+11,4,223+j*40,194,27)

 elif z==20:
  object(hue(tex(3,1,3,1,1,(135,66)),1.2,1.1,1),293,117,0,0)
  for i,n in enumerate((62,60,61)):mount(n,254+i*39,109,49)
  itemart(52,325,197,28)
 elif z==21:
  lounge(10,6,390,354,76);add('Clutter',5,3,244,208,20)
 elif z==22:
  for j,u in enumerate((8,13,14)):add('animal-products',u,2,283+j*34,198,23)
  settee(6,8,165,378,102);chair(6,0,540,239,59)
 elif z==23:
  for i,n in enumerate((34,44,43,38)):
   object(hue(tex(3,0,3,1,1,(45,66)),1.32,1.2,1),190+i*45,116,0,0)
   mount(n,192+i*44,106,45)
  itemart(41,120,195,29);itemart(55,329,199,21)
 elif z==24:
  lounge(4,12,376,190);add('Planters',3,0,182,187,56,1,3,12)
 elif z==25:
  add('Planters',1,0,554,255,75,1,3,11);chair(12,0,387,190)
 elif z==26:
  chair(7,4,224,352)
  add('bread-pastry',0,1,155,320,24)
  boxfruit(26,14,185,189,43)
 elif z==27:
  settee(14,12,153,349);add('Lighting',2,0,409,201,76,1,3,13)
def exportField():
 Path('notes/placements.json').write_text(json.dumps(placements,indent=1)+'\n')
 Path('life.h').write_text('// Generated by pipeline/keep.py\nstatic const int life[][6]={\n'+''.join(' {%s},\n'%','.join(map(str,a)) for a in crit)+'};\n')
 Path('notes/furnishings.json').write_text(json.dumps({str(k):sorted(v) for k,v in sorted(fixtures.items())},indent=1)+'\n')
 for a,b in combinations(fixtures,2):
  common=fixtures[a]&fixtures[b]
  if len(common)>1:print('Rooms',a,b,sorted(common))
  assert len(common)<=1,(a,b,common)
