"""Build the six hidden maps and a sheet of keepsakes. Uses the original LPC art.
Run in bells/ after tools/restore.py. See notes/BUILD410.md for provenance."""
from pathlib import Path
from zipfile import ZipFile
from io import BytesIO
from PIL import Image, ImageDraw, ImageFilter
import numpy as np
from itertools import combinations
import hashlib

base=Path('pipeline/shadows')
def sheet(pack,file=None):
    src=BytesIO(ZipFile(base/(pack+'.zip')).read(file+'.png')) if file else base/(pack+'.png')
    return Image.open(src).convert('RGBA')
R=sheet('LPC_cavern_ruins','LPC_cavern_ruins/cavern_ruins')
F=sheet('LPC_forest_0','LPC_forest/forest_tiles')
D=sheet('dungeon_0','dungeon10')
E=sheet('dungeon_0','dungeonex')
A=sheet('alchemy','alchemy/dark-wood')
C=sheet('container-v4_2','container-v4_2/container')
I=sheet('ItemsAndEffects_0','ItemsAndEffects/items1')
K=sheet('caves')
S=sheet('cavesteps_0')
def cut(sheet,x,y,w=1,h=1):
    return sheet.crop((32*x,32*y,32*(x+w),32*(y+h)))
def px(sheet,x,y,w,h):
    return sheet.crop((x,y,x+w,y+h))
def trim(a):
    assert a.getbbox()
    return a.crop(a.getbbox())
def size(a,w):
    a=trim(a)
    return a.resize((w,round(w*a.height/a.width)),0)
def tile(a,x,y,w,h):
    used.add(stamp(a))
    for i in range(x,x+w,a.width):
        for j in range(y,y+h,a.height):
            scene.alpha_composite(a.crop((0,0,min(x+w-i,a.width),min(y+h-j,a.height))),(i,j))
def stamp(a):
    return hashlib.sha256(trim(a).tobytes()).hexdigest()
def light(x,y,r,c):
    lights.append((x,y,r,c))
def prop(a,x,y,foot=10,wall=False):
    a=trim(a)
    used.add(stamp(a))
    u=x-a.width//2
    v=y-a.height
    assert 0<=u and v>=0 and u+a.width<=640 and y<=448,(n,x,y,a.size)
    if not wall:
        shadow=Image.new('L',scene.size)
        ImageDraw.Draw(shadow).ellipse((u-3,y-10,u+a.width+4,y+3),155)
        scene.paste((12,7,19,255),mask=shadow.filter(ImageFilter.GaussianBlur(3)))
    scene.alpha_composite(a,(u,v))
    if foot:
        low=a.getchannel(3).crop((0,max(0,a.height-foot),a.width,a.height)).getbbox()
        inset=min(3,(low[2]-low[0])//5)
        mask.paste(255,(u+low[0]+inset,y-foot,u+low[2]-inset,y))
        depth.paste((0,y>>8,y&255),(u,v,u+a.width,y),a.getchannel(3).point(lambda v:255 if v>=128 else 0))
def block(x,y,w,h,mat=255):
    mask.paste(mat,(x,y,x+w,y+h))
def crates(sites):
    for x,y,i,j,*dims in sites: prop(cut(C,i,j,*dims),x,y,13)
def start(k,ground,wall,mat,tone):
    global n,scene,depth,mask,lights,used,tint
    n=k
    scene=Image.new('RGBA',(640,448),'#090819')
    depth=Image.new('RGB',scene.size)
    mask=Image.new('L',scene.size,255)
    lights=[]; used=set(); tint=tone
    tile(ground,32,96,576,320)
    if wall: tile(wall,32,0,576,98)
    block(36,103,568,306,mat)
    if k!=31:
        for i in [0,608]:
            tile(wall,i,0,32,448)
        tile(wall,0,416,640,32)
    # A common flight of steps is the way back to daylight.
    if k!=31:prop(S,320,433,0,True)
    block(277,385,86,28,1)
    light(320,416,86,(.65,.45,.21))
def finish():
    # Linear light falloffs. Keep all ground pixels visible beyond the pools.
    y,x=np.mgrid[0:448,0:640]
    rgb=np.asarray(scene.convert('RGB')).astype(float)
    mul=np.zeros_like(rgb)+tint
    for xx,yy,r,c in lights:
        mul+=np.exp(-((x-xx)**2+(y-yy)**2)/(r*r))[:,:,None]*c
    edge=np.clip(np.minimum.reduce((x,639-x,y,447-y))/66,.08,1)
    edge[:98]*=np.linspace(.37,1,98)[:,None]
    rgb=(rgb*mul+np.maximum(mul-.62,0)*29)*edge[:,:,None]
    Image.fromarray(rgb.clip(0,255).astype('uint8')).save(f'assets/zone{n}.png')
    mask.save(f'assets/solid{n}.png')
    depth.save(f'assets/depth{n}.png')
    sets[n]=used
sets={}
# The Crown's night office. All three clocks stopped at different hours.
start(28,cut(R,13,1),cut(D,4,2,2,2),2,(.45,.38,.54))
for i,x in enumerate([100,165,475,540]):
    prop(px(A,320+32*(i%2),128,64,82),x,115,19)
for i in range(3):prop(px(A,256+i*32,748,32,73),287+i*33,101,0,True)
prop(px(A,0,231,96,50),320,172,24)
for i in range(3):prop(cut(C,5+i,32),287+i*32,149,0,True)
prop(px(A,415,224,34,43),245,189,16)
prop(px(A,64,704,64,96),85,266,28)
prop(px(A,128,704,64,96),554,266,28)
prop(cut(C,5,32),90,236,0,True)
crates([(135,314,7,19),(170,328,9,19),(102,350,7,16),(489,329,4,13,2,2),(547,353,10,11)])
for i in range(2):prop(px(A,320+i*32,64,32,64),219+i*202,107,12)
for x,y in [(315,140),(100,257),(512,305)]:light(x,y,133,(.85,.55,.19))
finish()
# Foundry. Islands of brass, casting sand and two banks of sleeping iron.
start(29,cut(R,3,8,2,2),cut(R,20,8),6,(.52,.4,.46))
for x in [48,496]:
    for y in [98,194,290]:
        tile(cut(R,3*(y//96-1),2,3,3),x,y,96,96)
        block(x+7,y+5,82,82)
        light(x+48,y+48,105,(1.12,.42,.08))
for i in range(3):prop(px(R,704,0,64,63),241+i*79,88,0,True)
prop(px(R,654,416,79,65),320,153,18)
for x in [185,455]:prop(cut(R,22,4),x,128,14)
prop(size(cut(C,14,32,2,2),53),187,235,24)
prop(size(px(C,481,1887,31,65),29),447,238,19)
prop(px(R,352,352,32,32),222,337,14)
prop(px(R,416,352,32,32),420,344,14)
crates([(186,342,6,21,1,2),(454,348,8,21,1,2)])
light(317,146,122,(1.15,.66,.25))
finish()
# Sluice built over an underground stream. The court's voices are bottled here.
start(30,cut(D,7,6),cut(R,3,12),1,(.27,.44,.62))
for x in (32,416):
    tile(cut(F,5,8),x,96,192,160);block(x,96,192,160)
    tile(px(R,288,384,32,14),x,256,192,14);block(x,256,192,12)
    light(x+96,180,132,(.03,.61,.84))
prop(cut(R,9,12,6,3),320,115,16,True)
for i in (76,567):prop(px(R,546,434,98,42),i+10 if i==76 else i-10,110,0,True)
for x in [254,386]:prop(cut(R,18,7,1,2),x,178,16)
prop(px(E,168,22,80,42),130,323,18)
for i in range(3):prop(cut(C,6+i,46),106+24*i,305,0,True)
crates([(504,314,12,37),(546,321,13,37),(449,352,9,38),(84,372,7,35)])
for x in [134,505,320]:light(x,310 if x!=320 else 138,112,(.51,.74,.67))
finish()
# A moonlit bank, a bee skep and a winter bed in a hollow tree.
start(31,cut(F,0,0,3,3),None,5,(.26,.47,.56))
tile(cut(F,2,6,2,2),0,0,640,96)
for x in [0,576]:tile(cut(F,0,10,2,2),x,96,64,352)
tile(cut(F,0,10,2,2),0,401,640,47)
prop(S,320,433,0,True)
block(0,0,640,117);block(0,100,62,322);block(578,100,62,322)
for x,y in [(64,135),(128,109),(164,124),(203,98),(420,110),(473,104),(568,129),(44,213),(600,204),(53,338),(588,361),(83,409),(504,402),(177,412)]:
    prop(cut(F,0,6,2,2) if x%3 else cut(F,0,8,2,2),x,y,13)
# This LPC hollow includes an opaque grass tile. Keep the earth lip, not
# the square of lawn or the square shadow and depth mask it used to cast.
hollow=np.asarray(cut(F,6,0,3,3)).copy()
hollow[hollow[:,:,1]>hollow[:,:,0],3]=0
hollow=trim(Image.fromarray(hollow))
prop(hollow,320,174,64,True)
for x in [261,379]:prop(cut(F,0,6,2,2),x,131,13)
for x,y in [(266,168),(385,160),(300,92),(318,91),(341,95)]:prop(cut(F,3,3),x,y,0,True)
tile(cut(F,4,7,3,3),98,191,96,96);block(105,200,82,78)
prop(cut(F,14,2,2,2),500,184,42)
prop(cut(F,7,3,2,1),377,292,16)
prop(cut(F,12,4,2,2),145,381,0,True)
prop(cut(F,1,5),225,334,11)
for x,y,i,j in [(101,165,4,3),(460,182,5,3),(540,195,4,3),(467,227,13,2),(213,247,3,3),(132,318,2,3),(429,298,0,3),(497,341,1,3),(269,142,6,3),(415,316,10,6)]:
    prop(cut(F,i,j),x,y,0,True)
light(295,170,128,(.26,.73,.87));light(480,184,91,(1,.57,.1));light(153,290,110,(.47,.48,.96))
finish()
# Shelter below the pilgrim room. An organ needs two hands and two feet.
start(32,cut(D,7,6),cut(R,15,1),2,(.41,.32,.5))
prop(px(A,160,831,96,93),320,142,24)
prop(px(A,64,658,32,43),320,182,15)
prop(px(A,385,752,94,72),507,93,0,True)
for i,x in enumerate([87,174,453,559]):
    prop(px(E,*[(8,89,48,71),(72,89,48,71),(6,168,52,88),(70,179,52,77)][i]),x,192,62)
    light(x,146,92,(.7,.46,.19))
prop(px(E,96,32,32,32),155,313,15)
prop(px(E,64,0,32,32),113,311,17)
prop(px(E,128,0,32,32),195,311,17)
crates([(476,302,7,25),(516,310,8,25),(466,345,11,22),(553,353,9,27)])

light(322,127,120,(.66,.46,.19));light(150,291,110,(.89,.55,.23));light(524,267,140,(.74,.37,.15))
finish()
# The hollow choir. A broken ring on the floor, the bell gate behind it.
start(33,cut(R,18,1),cut(R,4,11),1,(.37,.32,.56))
# Continuous masonry jambs and a crown join the recess to the wall.
mouth=size(cut(K,5,0,3,3),148)
prop(mouth,320,144,37,True)
for x in (244,396):prop(px(R,496,404,32,76),x,150,15)
prop(px(R,544,436,96,44).resize((182,55),0),320,59,0,True)

prop(px(R,192,384,96,66),320,230,0,True)
for x,y in [(99,170),(541,170),(140,304),(500,304)]:
    prop(cut(R,17,7,1,2),x,y,13)
    light(x,y-31,83,(.35,.5,.83))
for x,y,k in [(137,166,9),(513,166,10),(92,314,10),(543,327,9),(194,115,10),(445,122,9)]:
    prop(px(R,k*32,320,32,32 if k==9 else 64),x,y,17)
prop(px(R,481,298,62,54),168,363,18)
prop(cut(C,4,13,2,2),455,360,20)
light(322,174,127,(.91,.49,.57));light(443,343,69,(.79,.48,.14))
finish()
for a,b in combinations(sets,2):
    assert len(sets[a]&sets[b])<=2
print('Individual map crops', [len(s) for s in sets.values()], 'distinct',len(set.union(*sets.values())))
# One unique magnified object for each story, including items too small
# to make out at walking scale. Atlas cells are deliberately uncropped.
icons=[cut(I,x,y) for x,y in [(9,8),(1,0),(13,0),(14,7),(8,1),(0,7),(4,0),(6,1),(10,4),(6,0),(12,5),(7,3),(11,0),(5,1),(9,2),(10,7),(4,6),(8,4),(7,1),(2,7),(1,7),(5,6),(4,7),(8,6)]]
icons.extend([cut(C,x,y) for x,y in [(5,32),(10,11),(10,8),(6,32),(7,35),(13,59),(8,35),(0,32),(13,45),(13,37),(7,46),(10,38),(1,36),(5,35),(4,36),(8,26),(11,26),(1,59),(6,59),(8,59),(13,48),(12,48),(15,38),(14,45)]])
# Crops that span atlas cells (weapon grips, amphorae, organ, keys).
for idx,src,x,y,w,h in [
    (1,I,32,0,32,32),(3,I,448,224,32,32),(4,I,262,45,21,20),
    (6,I,192,37,31,27),(7,I,1,289,25,31),(8,I,66,68,30,30),
    (9,I,160,65,32,31),(10,I,260,138,22,24),(12,I,352,12,33,22),
    (13,I,325,234,25,23),(14,I,72,202,21,23),(15,I,134,207,16,18),(16,I,232,43,18,22),
    (17,I,257,224,34,32),(18,I,96,32,32,32),(19,I,326,131,24,28),(21,I,260,210,24,16),
    (22,I,160,259,31,32),(23,I,166,206,20,20),
    (26,C,130,258,58,53),(27,A,262,749,21,73),
    (28,C,454,1054,58,40),(29,C,481,1887,31,65),
    (30,R,416,352,32,32),(31,R,654,416,79,65),
    (33,C,418,1217,38,42),(34,C,230,1472,26,32),
    (36,C,0,1154,32,32),(37,C,65,1120,29,39),(38,F,224,96,64,32),
    (39,hollow,0,0,*hollow.size),(40,I,228,204,27,22),(42,E,8,89,48,71),
    (43,A,160,831,96,93),(44,R,288,320,32,32),(45,R,320,320,32,64),
    (46,C,129,416,61,64),(47,R,544,224,32,64)]:
    icons[idx]=px(src,x,y,w,h)
plate=Image.new('RGBA',(384,512))
for i,art in enumerate(icons):
    a=trim(art)
    scale=58/max(a.size)
    a=a.resize((round(a.width*scale),round(a.height*scale)),0)
    plate.alpha_composite(a,(i%6*64+32-a.width//2,i//6*64+32-a.height//2))
assert len(set(map(stamp,icons)))==48,[(i,j) for i,j in combinations(range(48),2) if stamp(icons[i])==stamp(icons[j])]
plate.save('assets/tokens.png')


# Carvings are lifted from exactly the cells used by keep.py and this map.
aster=Image.open(next(Path("pipeline/sheets").glob("7-*.png"))).convert("RGBA")
art=[cut(aster,17,4,1,2),cut(R,17,7,1,2),px(R,481,298,62,54),cut(R,18,7,1,2)]
stone=Image.new("RGBA",(4*80,80))
for i,a in enumerate(art):
    a=trim(a)
    assert max(a.size)<=64
    stone.alpha_composite(a,(i*80+40-a.width//2,72-a.height))
stone.save("assets/stones.png")
