"""Build six hand-routed cave plans. Units are world pixels. Run from bells/."""
from pathlib import Path
from underkeep.routes import expand
from underkeep.courts import asset
from PIL import Image as I, ImageOps as O, ImageDraw as D, ImageFilter as F
from scipy.ndimage import distance_transform_edt as edt
import numpy as np
import math
root=Path('pipeline/deep')
from zipfile import ZipFile
archive=ZipFile(root/"lorkarada.zip")
def art(name,b=None):
    a=I.open(archive.open(name+'.png')).convert('RGBA')
    return a.crop(b) if b else a
def cut(a):return a.crop(a.getbbox())
def size(a,w,h=0):return a.resize((w,h or round(w*a.height/a.width)),I.Resampling.LANCZOS if w<a.width else I.Resampling.NEAREST)
def put(canvas,a,x,y):
    canvas.alpha_composite(a,(int(x-a.width//2),int(y-a.height)))
def color(a,c,bright=1):
    q=np.asarray(a).copy()
    q[:,:,:3]=np.clip(np.array(c)*np.asarray(O.grayscale(a))[:,:,None]*bright/150,0,255)
    return I.fromarray(q)
def beasts():
    out=I.new('RGBA',(768,768))
    for i,(k,w,h,row,n,width) in enumerate([('a9',48,64,0,3,79),('spider',64,64,0,6,86),('a207',64,64,2,6,54),('a209',128,128,2,6,90),('a177',64,64,2,6,74),('wyrm',391,242,0,5,122)]):
        frames=[]
        for j in range(n):
            a=cut(art(k,(j*w,h*row,(j+1)*w,h*(row+1))) if i<5 else art(k,(0,max(10,j*h),275 if j==4 else w,(j+1)*h if j<4 else 1170)))
            frames.append(a)
        scale=min(width/max(f.width for f in frames),116/max(f.height for f in frames))
        for j in range(6):
            f=frames[([0,1,2,1,0,1] if i==0 else [0,1,2,3,4,2] if i==5 else range(6))[j]]
            f=size(f,round(f.width*scale),round(f.height*scale))
            put(out,f,128*j+64,i*128+123)
    out.save('assets/fiends.png')
beasts()
# Each plan starts with the return, relief, evidence, secret, lair and threshold.
# Named points and path widths feed rendering, collision and the C interaction table.
plans=[
 ([(486,810),(233,497),(694,630),(979,389),(551,289),(568,175),(400,649),(799,383),(424,384),(918,656)],[(76,0,6,1,8,4),(85,6,2,9,7,4,5),(48,7,3)]),
 ([(816,790),(930,351),(423,575),(195,274),(593,385),(383,203),(760,610),(207,440),(580,679),(722,253)],[(75,0,6,1,9,4,5),(68,6,8,2,7,3),(65,2,4),(44,7,5)]),
 ([(266,812),(602,645),(926,404),(152,464),(592,271),(965,188),(381,596),(784,645),(414,356)],[(68,0,6,1,7,2,4),(60,6,3,8,4),(78,4,5),(41,2,5)]),
 ([(676,809),(227,302),(922,606),(448,701),(633,455),(761,167),(814,635),(331,472),(941,345),(467,215)],[(83,0,6,2,8,5),(76,0,3,7,1,9,4,6),(64,7,4,5)]),
 ([(532,795),(954,511),(267,367),(940,206),(528,348),(196,185),(759,643),(284,649),(656,519),(706,250)],[(70,0,6,1,3,9,4,2,5),(77,0,7,2),(54,7,8,9),(62,6,8)]),
 ([(600,1070),(248,672),(967,693),(801,920),(600,684),(600,356),(406,915),(923,505),(303,509),(600,853)],[(90,0,6,1,8,4,7,2,3,0),(106,0,9,4,5),(65,6,9,3)])]
# Chalk, iron, water, copper, amethyst, honey-coloured stone.
pal=[((113,129,118),(138,243,204)),((142,97,92),(255,139,89)),((84,125,155),(104,229,255)),((89,137,111),(181,245,83)),((119,104,151),(204,165,255)),((141,114,87),(255,194,101))]
def alphabet(i,cell=27):
    # Each phrase embeds one distinct initial and a shared terminal.
    ids=[3,36,6,14,39,26]
    s=I.new('RGBA',(7*cell,cell+4))
    for j,k in enumerate([ids[i],47-i,82+i*3,ids[i],121-i,18+i,102]):
        x,y=(k%28)*16,128+k//28*16
        a=art('a156',(x,y,x+16,y+16))
        a.putalpha(O.grayscale(a))
        a=size(a,cell-3,cell)
        b=I.new('RGBA',a.size,(2,9,16));b.putalpha(a.getchannel('A'))
        s.alpha_composite(b,(cell*j+2,3));s.alpha_composite(color(a,pal[i][1],.69),(cell*j+2,1))
    return s
def carcass(i):
    s=I.new('RGBA',(160,104))
    a=art('a46') if i==0 else art('a171',(128,128,256,256)) if i==1 else art('a165')
    if i==2:
        a.putalpha(O.grayscale(a).point(lambda v:0 if v==64 else 255))
    else:
        a=(O.mirror(cut(a)) if i==0 else cut(a)).rotate(168 if i==0 else -160,expand=True)
    a=size(cut(a),[104,120,98][i])
    a=I.blend(a,color(a,(111,76,68)),.57 if i!=2 else .15)
    put(s,size(cut(art('b'+str(14+i))),138,58),80,98)
    put(s,a,79,89)
    if i==2:put(s,size(cut(art("misc",(6,99,19,112))),26),127,70)
    d=D.Draw(s)
    if i!=2:
        x=62 if i==0 else 73
        d.ellipse((x-13,53,x+23,76),fill='#481921')
        for j in range(5):
            b=x+j*5
            d.arc((b-13,54+j%3,b,71),-100,60,fill='#c7a989',width=2)
        for j in range(9):
            d.line((x+20+j,66,x+14+2*j,76+j%5),fill='#761e26')
    return s
def evidence(i):
    if i<3:return carcass(i)
    if i==3:return size(cut(art('misc',(84,86,113,127))),58)
    if i==4:return size(cut(art('misc',(44,6,77,86))),51)
    return size(cut(art('b202',(20,20,62,65))),77)
def cache(i):
    k,b,w=[('a26',(0,646,63,695),48),('misc',(98,61,119,86),37),('a73',(191,133,227,161),48),('misc',(26,88,38,110),31),('b107',None,84),('b202',(85,72,108,104),47)][i]
    return size(cut(art(k,b)),w)
def relief(i):
    a=I.new('RGBA',(237,86))
    d=D.Draw(a)
    col=pal[i][1]
    for p in range(2):
        for n in range(7):
            x=n*34
            d.polygon([(x+3,3+p*40),(x+32,2+p*40),(x+35,36+p*40),(x+4,41+p*40)],fill=(17+n*2,25+p*4,36,206),outline=(1,5,13,184))
    d.line((5,7,231,7),col+(132,),1);d.line((5,74,231,74),col+(108,),1)
    stone=O.grayscale(art('a26',(0,407,50,510)))
    worn=np.array(a)
    tex=np.array(stone.resize(a.size),dtype=float)
    worn[:,:,:3]=np.clip(worn[:,:,:3]+(tex[:,:,None]-22)*.48,0,255)
    a=I.fromarray(worn)
    d=D.Draw(a)
    put(a,alphabet(i),119,54)
    for x in [12,223]:
        for y in [22,41,60]:d.polygon([(x-3,y),(x,y-4),(x+3,y),(x,y+4)],fill=col)
    return a
def seal():
    a=I.new('RGBA',(461,300))
    d=D.Draw(a)
    for i in range(16):
        ang=180+i*11.25
        pts=[(230+math.cos(math.radians(ang+v))*r,198+math.sin(math.radians(ang+v))*r) for r,v in [(153,0),(193,0),(193,11.25),(153,11.25)]]
        d.polygon(pts,fill=('#403435','#534341','#473639')[i%3],outline='#191422',width=2)
    for x in [74,386]:
        for y in range(182,289,35):d.rectangle((x-28,y,x+28,y+30),fill='#352b2d',outline='#876a4e',width=2)
    gate=size(cut(art('a20')),276,258)
    put(a,color(gate,(138,113,77)),230,292)
    # Engraved copper lintel. An aurochs spans both leaves.
    d.rounded_rectangle((134,113,326,246),16,fill='#291f25',outline='#d0a75b',width=3)
    metal=O.colorize(O.autocontrast(O.grayscale(art('a7'))),'#130f22','#ecca76',mid='#765139')
    put(a,size(metal.convert('RGBA'),174,112),230,236)
    d.line((230,115,230,289),'#16111c',4);d.line((231,118,231,285),'#ffc15b',1)
    for j in range(6):
        u=math.radians(205+j*26)
        x,y=int(230+172*math.cos(u)),int(198+172*math.sin(u))
        put(a,alphabet(j,24).crop((0,0,24,28)),x,y+15)
    for j in range(2):
        face=art('tree',(114+j*108,449,211+j*108,574))
        put(a,color(size(face,98,119),(182,125,64)),56+348*j,260)
    put(a,alphabet(5,19),230,110)
    return a
def stair(i):
    a=I.new('RGBA',(158,104));d=D.Draw(a)
    if i==0:return size(art('a30',(48,10,96,48)),157,104)
    # A salt-scalloped stair, split runnel, collapsed arch, crystal descent.
    for side in [-1,1]:
        x=78+side*52
        d.ellipse((x-24,8,x+24,93),fill='#100f19')
    d.rectangle((23,8,135,92),fill='#100f19')
    for j in range(11):
        col=np.array(pal[i][0])*(.27+.046*j)
        c=tuple(map(int,col))
        x=14-j+i
        d.polygon([(x,92-j*7),(158-x,92-j*7),(146-x,82-j*7),(x+11,82-j*7)],fill=c,outline='#151323')
        d.line((x+1,91-j*7,157-x,91-j*7),tuple(map(int,col*1.33)),2)
    for side in [-1,1]:
        x=78+side*59
        if i==1:obj=size(art("a73",(168,141,183,224)),19,97)
        elif i==2:obj=size(cut(art("a26",(580,752,639,829))),37,70)
        elif i==3:obj=size(cut(art("misc",(5,118,20,131))),32)
        else:obj=size(cut(art("b"+str(102+side))),44)
        put(a,obj if side==1 else O.mirror(obj),x,101)
    return a
def make(i,pts,routes,n):
    w,h=1920,1920 if i==5 else 1680
    rng=np.random.default_rng(924+i)
    Y,X=np.indices((h,w),dtype='f')
    def cloud(m,n):
        return np.asarray(I.fromarray(rng.normal(size=(h//n,w//m)).astype('f')).resize((w,h),I.Resampling.BICUBIC))
    # Curve ravines around route centrelines. Keep a guaranteed crossing at each joint.
    field=np.full((h,w),-9999,dtype='f')
    for r,*path in routes:
        for u,v in zip(path,path[1:]):
            x,y=pts[u];a,b=pts[v];a-=x;b-=y
            ix=np.s_[max(0,min(y,y+b)-r-105):max(y,y+b)+r+105,max(0,min(x,x+a)-r-105):max(x,x+a)+r+105]
            xx=X[ix]-x;yy=Y[ix]-y
            t=np.clip((xx*a+yy*b)/(a*a+b*b),0,1)
            field[ix]=np.maximum(field[ix],r-np.hypot(xx-t*a,yy-t*b))
    def ring(x,y,aspect=1):return np.hypot(X-x,(Y-y)*aspect)
    for j,(x,y) in enumerate(pts[:6]):
        r=[67,155,103,68,173,194 if i==5 else 98][j]
        field=np.maximum(field,r-ring(x,y,2.6 if j in (1,5) else 1.28))
    for j,(x,y) in enumerate(pts[n:n+12]):
        field=np.maximum(field,(126 if j%3==0 else 89)-ring(x,y,1.18))
    floor=field+cloud(29,21)*7.7+cloud(7,5)*2.6>0
    walk=floor.copy()
    # Recessed wall face follows the north edge of each chamber.
    d=edt(~floor).astype('f')
    rim=edt(floor).astype('f')
    face=np.zeros_like(X)+260
    for y in range(h-2,-1,-1):face[y]=np.where(floor[y],0,face[y+1]+1)
    depth=np.zeros((h,w,3),np.uint8)
    # Six independent rock materials
    k,b=[('a30',(0,146,32,176)),('a73',(16,18,64,71)),('ash',(129,2,157,26)),('tree',(423,114,463,147)),('a33',(4,42,42,81)),('b185',(18,18,91,78))][i]
    tile=O.grayscale(art(k,b));tx=np.array(tile,dtype='f')
    tex=tx[(Y+cloud(33,40)*2).astype(int)%tile.height,(X+cloud(45,44)*2).astype(int)%tile.width]
    tex=(tex-tx.mean())/max(3,tx.std())
    base,glint=map(np.array,pal[i])
    noise=cloud(48,36)*.1+cloud(8,6)*.055+cloud(3,2)*.03
    layer=cloud(15,77)+cloud(5,30)*.56+cloud(2,10)*.23
    wall=(.44+noise+layer*.12+tex*.035)*np.clip((126-face)/65,0,1)*np.clip((face+11)/30,.44,1)
    cap=np.clip(1-d/44,0,1)*(.22+noise*.48)
    light=np.where(floor,(.75+noise+tex*.067)*(.49+.51*np.clip(rim/33,0,1)),np.maximum(wall,cap))
    light+=np.where((rim<3)&floor,.12,0)
    # Eroded rills and calcite seams, colder at the low-water mark.
    ripple=cloud(17,3)*.11+cloud(43,8)*.16
    wet=(cloud(135,85)+ripple+noise*.7>(.23 if i==2 else .9))&floor
    light=np.where(wet,light*.65+ripple*.4,light)
    light*=np.clip(.5+field/250,.5,.81)
    p=np.array([7,8,19])+np.maximum(light,0)[:,:,None]*base
    p+=wet[:,:,None]*np.array([0,9,16])
    for j,(x,y) in enumerate(pts[:6]):
        r=ring(x,y-(40 if j==1 else 0),1.25)
        p+=np.exp(-r[:,:,None]**2/(153 if j in (4,5) else 107)**2)*(.25+.58*np.maximum(light,0)[:,:,None])*(glint if j!=2 else [253,147,80])*.57
    a=I.fromarray(np.clip(p,0,255).astype('uint8')).convert('RGBA')
    def setprop(obj,x,y,block=False):
        if block:
            z=I.new('L',a.size)
            z.paste(obj.getchannel('A'),(x-obj.width//2,y-obj.height))
            m=np.array(z)>145
            walk[m&(Y>y-12)]=False
            depth[m]=[0,y//256,y%256]
        put(a,obj,x,y)
    # Place outcrops beyond the paths only. Cut individual silhouettes from the sheet.
    props=[[(0,725,58,832),(388,790,443,826)],[(72,725,136,832),(456,794,512,828)],[(148,769,181,825),(266,645,308,694)],[(203,749,252,824),(387,645,445,694)],[(259,729,320,827),(318,645,375,694)],[(325,727,384,831),(522,793,565,826)]][i]
    scatter=[]
    for j in range(1400):
        x=int(rng.integers(55,w-55));y=int(rng.integers(130,h-25))
        if not -42<field[y,x]<-7 or min(math.dist((x,y),u) for u in pts)<88:continue
        if any(math.dist((x,y),u)<67 for u in scatter):continue
        scatter.append((x,y))
        if i==3 and len(scatter)<6:obj=cut(art('b'+str(85+len(scatter))))
        elif i==4 and len(scatter)<5:obj=cut(art('b'+str([0,99,112,115,121][len(scatter)])))
        elif i<4 and len(scatter)==1:obj=color(cut(art('b'+str(135+i))),base,.67)
        else:
            obj=cut(art('a26',props[j%2]))
            obj=color(obj,base,1.5+rng.random())
        if j%3==0:obj=O.mirror(obj)
        peak=int(rng.integers(38,81))
        if j%2 and (i<2 or i==5):peak=32
        scale=min(peak/obj.height,68/obj.width)
        setprop(size(obj,round(obj.width*scale),round(obj.height*scale)),x,y,True)
    # Ruins along the approaches. Keep the centre of every path open.
    items=[
     ['c130','c131','c110','r272','c128','c162','c129','r271','c163','r186'],
     ['d126','d137','d181','d176','d163','d136','d183','d147','d150','d146'],
     ['c178','r289','r290','c149','c146','c134','c153','c110','c129','c130'],
     ['r245','r244','r312','r293','r246','r313','r291','r292','r316','r294'],
     ['r225','r185','r224','r187','r230','r201','r189','r191','r182','r284'],
     ['d128','d134','d131','d135','r243','d136','d151','d148','d133','d176']][i]
    for j,(x,y) in enumerate(pts[n:n+10]):
        side=(-1 if (i+j)%2 else 1)
        obj=asset(items[j],.64)[0]
        setprop(obj,x+side*75,y-30,True)
    for j,(x,y) in enumerate(pts[n+9:n+11]):
        put(a,asset(('r266','d160')[j],.54)[0],x,y+7)
    ex,ey=pts[5];wx,wy=pts[1];sx,sy=pts[0]
    if i==1:
        put(a,size(art('b1'),196),216,434);put(a,size(art('b2'),168),737,309)
    if i==3:put(a,size(art('tree',(507,431,639,636)),139),391,433)
    # Chalk hoof marks, a washed-out riverbed, root capillaries, and tool scars.
    # Every line is clipped back to the existing ground mask.
    details=I.new('RGBA',a.size);pen=D.Draw(details)
    if i==0:
        for j in range(17):
            t=j/17
            x=int(sx+(pts[2][0]-sx)*t)+(-9 if j%2 else 10);y=int(sy-36+(pts[2][1]-sy+22)*t)
            for u in [0,4]:pen.ellipse((x+u,y-5,x+3+u,y+1),fill=(28,19,23,132))
    if i==1:
        for j in range(16):
            x,y=pts[2]
            pen.line((x-55+j,y+9,x-123+int(rng.integers(-52,20)),y-42+j*3),fill=(214,205,203,99))
    if i==2:
        for x in range(w):
            y=round(387+78*math.sin((x-85)/148))
            pen.line((x,y-27,x,y+24),fill=(11,44,64,127))
            if rng.random()>.68:
                v=y+int(rng.integers(-23,23))
                pen.line((x,v,x+int(rng.integers(3,28)),v),fill=(129,228,246,int(rng.integers(33,118))))
    if i==3:
        for j in range(9):
            x,y=364,415
            for r in range(28):
                u=x+int(rng.integers(4,22));v=y+int(rng.integers(-16+j*2,12+j*2))
                pen.line((x,y,u,v),fill=(54,24,16,144),width=3 if r<10 else 2)
                pen.line((x,y-2,u,v-2),fill=(227,122,50,105));x,y=u,v
    if i==4:
        x,y=pts[2]
        for v in range(56,y-83,7):
            pen.ellipse((x-3,v,x+3,v+9),outline=(140,126,152,246),width=2)
    if i==5:
        for r in (79,86,147,153):
            pen.ellipse((600-r,677-r*2//3,600+r,677+r*2//3),outline=(235,181,84,128),width=2)
        for j in range(18):
            v=j*math.pi/9
            pen.line((600+86*math.cos(v),677+57*math.sin(v),600+147*math.cos(v),677+98*math.sin(v)),fill=(210,154,63,121),width=2)
    z=np.array(details);z[:,:,3]*=np.where(floor|(i==4),1,0).astype('uint8')
    a.alpha_composite(I.fromarray(z))
    # The ascent is the lit landing. Down passages are in shadow.
    d=D.Draw(a)
    for j in range(6):
        s=53-j*4
        d.polygon([(sx-s,sy+j*7),(sx+s,sy+j*7),(sx+s-4,sy+j*7+7),(sx-s+4,sy+j*7+7)],fill=tuple(map(int,np.array(base)*(.55+.09*j))),outline='#181422')
    for x,y,rx,ry in [(wx,wy-36,127,9),(*pts[2],53,14),(*pts[3],31,9),(ex,ey-20,195 if i==5 else 75,12)]:
        sh=I.new('RGBA',(rx*2+20,2*ry+20))
        D.Draw(sh).ellipse((10,10,rx*2+10,ry*2+10),fill=(9,6,18,149))
        put(a,sh.filter(F.GaussianBlur(5)),x,y+ry+10)
    put(a,relief(i),wx,wy-37)
    put(a,evidence(i),pts[2][0],pts[2][1]+21)
    put(a,cache(i),pts[3][0],pts[3][1]+4)
    put(a,seal() if i==5 else stair(i),ex,ey-23)
    walk[abs(X-wx)<117]=walk[abs(X-wx)<117]&~((Y<wy-29)&(Y>wy-116))[abs(X-wx)<117]
    walk[(abs(X-ex)<(214 if i==5 else 70))&(Y<ey-18)]=False
    name=str(34+i)+'.png'
    a.convert('RGB').quantize(245,dither=I.Dither.NONE).save('assets/zone'+name)
    I.fromarray(np.where(walk,2,255).astype('uint8')).save('assets/solid'+name)
    I.fromarray(depth).save('assets/depth'+name)
    return [relief(i),evidence(i),cache(i),seal() if i==5 else stair(i)]
if __name__=='__main__':
    patrols=[]
    dens=[]
    atlas=I.new('RGBA',(1920,1920))
    with open('deep_plan.h.tmp','w') as out:
        print('// Generated by pipeline/descent.py. Return, carving, evidence, secret, monster, exit.\nstatic const int deepSites[6][6][2]={',file=out)
        for i,(pts,routes) in enumerate(plans):
            pts,routes,n=expand(i,pts,routes)
            # 18 patrol territories. A pair may guard the same fork from opposite sides.
            patrols.append([pts[n+j] for j in [0,1,2,3,4,5,6,7,8,9,10,0,2,4,6,8,9,3]])
            dens.append(pts[n+9:n+11])
            print('Building floor',i+1,flush=True)
            print(' {'+', '.join('{%d,%d}'%p for p in pts[:6])+'},',file=out)
            for j,obj in enumerate(make(i,pts,routes,n)):
                obj=size(obj,min(460,int(292*obj.width/obj.height)))
                put(atlas,obj,240+480*j,160+320*i+obj.height//2)
        print('};',file=out)
        for name,data in [('patrolSites',patrols),('stores',dens)]:
            print('static const int '+name+'[6][%d][2]={'%len(data[0]),file=out)
            for row in data: print(' {'+', '.join('{%d,%d}'%p for p in row)+'},',file=out)
            print('};',file=out)
    atlas.save('assets/deeps.png')
    Path('deep_plan.h.tmp').replace('deep_plan.h')
