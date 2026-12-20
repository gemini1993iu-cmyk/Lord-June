exec(open('art.py').read().split('def palace')[0])
def char(i,side,step):
 new(40,44)
 x,y=20,40
 z=[6,8,10,7,6,6][i]
 A,B,D=[('0f5366','119592','69e2bf'),('791e38','c12f40','fee5bf'),('9b4826','ea9627','ffde78'),('26335b','364884','747ed4'),('8e2936','ca3633','ffdfaa'),('3c533b','6f9045','d9ce68')][i]
 k='190f20'
 for s in [-1,1]:
  u=x+s*3+(step*s if side==1 else 0);v=y-(step==s)*2
  rect(u-3,v-8,6,9,k);rect(u-2,v-7,4,6,'6e3730');rect(u-2,v-5,4,1,'ae6442')
 y-=abs(step)
 if i==0:
  P([(12,y-19),(26,y-19),(26,y-5),(14,y-4),(8,y-6)],k)
  P([(13,y-18),(25,y-18),(25,y-6),(14,y-5),(9,y-7)],A)
  rect(11,y-8,12,1,B)
 if i in [1,4,5]:
  P([(14,y-17),(26,y-17),(29,y-2),(11,y-2)],k)
  P([(15,y-16),(25,y-16),(28,y-3),(12,y-3)],A)
  rect(14,y-5,11,2,D)
 E(x,y-11,z+2,8,k);E(x,y-11,z+1,7,A);E(x,y-12,z,6,B)
 rect(x-z,y-8,z*2,3,'5a2a27');rect(x-2,y-8,4,3,gold);rect(x-1,y-7,2,1,'93462c')
 for s in [-1,1]:
  u=x+s*z;v=y-10-s*step
  if i in (0,3,1):
   E(u,v,3,4,k);E(u,v,2,3,'6e7191');rect(u-2,v,4,1,'bfc5d2')
   E(u,v-4,4,4,k);E(u,v-4,3,3,'8987a7' if i!=1 else 'f8d6b7');rect(u-2,v-6,4,2,'fcf6df');rect(u-3,v-3,7,1,gold)
  else:
   E(u,v-1,3,5,k);E(u,v-1,2,4,D)
  E(u,v+2,2,2,k);rect(u-1,v+1,3,3,'d88657')
 if side==2:
  P([(13,y-16),(27,y-16),(29,y-4),(10,y-4)],A);rect(14,y-14,10,9,B);star(x,y-10,4,light)
 if i==0 and side!=2:
  rect(14,y-15,12,3,A);rect(14,y-16,11,3,B);rect(15,y-14,6,1,D);rect(16,y-12,4,2,B)
 x+=1 if side==1 else 0
 y-=22
 F,G,H=[('482031','863139','cd5640'),('9f7e7f','ede0c8','fffce6'),('8a3220','cd5622','f69036'),('4d4a68','9997b5','fffbea'),('69242a','a34424','f49548'),('665866','aaa4a1','e8d3ab')][i]
 w=10 if i==2 else 8
 E(x,y,w+1,8,k);E(x,y,w,7,F)
 if side!=2:
  u=x+side*3
  E(u,y+1,w-2,6,'d87848');E(u+1,y+1,w-3,5,'ffba72');rect(u-3,y+5,7,1,'ec8d55')
  for s in [-1,1]:
   if side==1 and s==1:continue
   rect(u+3*s-1,y,3,3,'fff1ca');rect(u+3*s+side-1,y,2,3,k);rect(u+3*s-1,y-1,3,1,F)
  if side==1:rect(u+5,y+2,2,2,'ef9b5d')
  rect(u,y+4,2,1,F)
 if i in (0,4,5):
  for j in [0,1]:
   u=x-j
   P([(u-9,y+2),(u-8,y-4),(u-10,y-4),(u-4,y-7),(u-6,y-10),(u+2,y-8),(u+5,y-10),(u+6,y-7),(u+9,y-6),(u+8,y-4),(u+10,y-2),(u+3,y-4),(u+1,y-1),(u,y-4),(u-5,y-1),(u-5,y+2)],F if j else k)
  L([(x-7,y-3),(x-3,y-5),(x-4,y-7),(x+2,y-6),(x+4,y-8)],G,2);rect(x-4,y-6,4,1,H)
  if side==2:E(x,y,7,5,F);E(x-1,y-3,6,4,G)
 if i==1:
  E(x,y+6,7,5,k);E(x,y+6,6,4,G);E(x,y+8,3,3,H)
  rect(x-2,y+5,5,2,F);rect(x-6,y+3,12,2,H)
  rect(x-9,y-7,18,5,k);rect(x-8,y-7,16,4,gold);rect(x-7,y-4,14,1,'ac4b2a')
  for j in [-7,0,7]:
   P([(x+j-3,y-6),(x+j,y-12+(j!=0)*2),(x+j+3,y-6)],gold)
   rect(x+j-1,y-7,2,3,'d52435')
 if i==2:
  E(x,y-4,7,4,'e68851');E(x,y-4,6,3,'ffbc7c');rect(x-2,y-7,5,1,'ffdf9c')
  for s in [-1,1]:
   E(x+8*s,y-2,2,3,G);E(x+3*s,y+4,4,2,F);rect(x+3*s-2,y+3,5,1,G)
  rect(x-1,y+2,4,2,'f28146');rect(x+7,y,1,3,'adeefe')
 if i==3:
  rect(x-8,y-9,16,8,k);E(x,y-5,7,5,G);rect(x-6,y-7,4,3,H);rect(x-9,y-3,19,2,gold);rect(x-9,y-1,3,6,G);rect(x+7,y-1,3,6,G)
  rect(x-5,y+4,11,3,'442735');rect(x-3,y+6,7,2,F)
  L([(x,y-9),(x-2,y-12),(x-7,y-12),(x-11,y-6)],'293575',3);rect(x-7,y-13,6,2,'455ab7')
 if i==4:
  for s in [-1,1]:
   for j in range(3):E(x+s*(7+(j%2)),y+4+j*3,2,2,F);rect(x+s*7,y+4+j*3,2,1,G)
  P([(x-11,y),(x-8,y-8),(x-2,y-10),(x+6,y-8),(x+9,y-2),(x+3,y-6)],B);rect(x-6,y-8,9,2,'fa6d43');star(x-5,y-6,3,gold)
 if i==5:E(x-3,y-9,5,4,F);E(x-3,y-10,4,3,G);star(x-6,y-6,3,gold)
 if i==3:
  rect(7,14,2,28,'96552c');P([(4,14),(8,4),(11,14),(8,18)],'c5d7d6');rect(7,9,1,7,'fffcec')
 return a
sheet=Image.new('RGBA',(40*12,44*6))
for i in range(6):
 for side in range(3):
  for j in range(4):
   sheet.paste(char(i,side,[0,-1,0,1][j]),((4*side+j)*40,i*44))
sheet.save('assets/people.png')
new(40,40)
for i in range(3):
 E(20,22,18-i,17-i,[ink,'b7602d',gold][i])
E(20,22,14,13,'74283c');star(20,22,13,gold);star(20,22,6,light)
for j in [-1,0,1]:
 P([(11+6*j,12),(20+8*j,1+(j!=0)*3),(29+6*j,12)],ink)
 P([(13+6*j,11),(20+8*j,4+(j!=0)*3),(27+6*j,11)],gold)
E(20,10,2,2,'de3d35')
a.resize((256,256),Image.Resampling.NEAREST).save('june.ico',sizes=[(16,16),(32,32),(48,48),(64,64),(256,256)])
save('seal')
def icons(i):
 new(36,36)
 if i==0:
  P([(18,32),(3,17),(3,9),(7,5),(14,5),(18,9),(22,5),(29,5),(33,9),(33,17)],ink)
  P([(18,29),(5,16),(5,10),(8,7),(13,7),(18,12),(23,7),(28,7),(31,10),(31,16)],'bd2040')
  P([(15,23),(5,14),(8,7),(13,7),(18,12),(23,7),(28,7),(30,11)],'ed4042')
  rect(9,9,5,3,'ffaaaa');rect(8,11,3,4,light)
 if i==1:
  E(18,28,3,4,'85472a');E(18,9,4,5,'ffe46c')
  for j,c in [(0,ink),(2,'b85e27'),(4,'edac38')]:
   P([(6+j,26-j//2),(10+j,20),(11+j,10+j//2),(25-j,10+j//2),(26-j,20),(30-j,26-j//2)],c)
  rect(9,24,18,2,light);rect(14,13,3,8,'ffe698')
 if i==2:
  for j in range(8):
   x=18+int(8*sin(pi*j/4));y=17+int(8*cos(pi*j/4))
   E(x,y,5,6,'873c34');E(x,y,4,5,'ffef9c')
  E(18,17,6,6,'ea7c25');star(18,17,5,'fff7b8')
 if i==3:
  tile(10,12,16,19,'702341',ink,gold);E(18,22,8,8,'8e2631');E(18,22,6,6,'f34d49');rect(14,19,3,5,'ffceac')
  tile(12,5,12,8,'a96832',ink,gold)
 if i==4:
  for d1,d2 in [(2,14),(18,4),(31,10)]:
   L([(d1,d2),(18,26),(32-d1,8)],'2a1b35',5)
   L([(d1,d2),(18,26),(32-d1,8)],'832e48',2)
  for j in range(18):
   x=R(7,27);y=R(14,29)
   P([(x-3,y),(x-5,y-10),(x+4,y-1)],C(['483051','742541','44243e','642243']))
   rect(x-5,y-10,2,3,'dd605a')
 if i==5:
  for j,c in [(12,'312048'),(10,'543268'),(7,'8b4186')]:E(18,18,j,j,c)
  P([(7,19),(3,4),(14,11),(20,15),(31,2),(28,20)],'38203e')
  for x in [12,21]:
   rect(x,16,4,4,'fb4363');rect(x+1,16,2,3,'ffcf88')
  rect(15,24,6,1,'d59acc')
 if i==6:
  for j in [-1,1]:
   L([(18,28),(18+j*8,20),(18+j*10,10)],'7d5a2f',3);L([(18,28),(18+j*8,20),(18+j*10,10)],gold,2)
  star(18,15,12,light)
 return a
ic=Image.new('RGBA',(36*7,36))
for i in range(7):ic.paste(icons(i),(i*36,0))
ic.save('assets/icons.png')
