"""Build the walking cast from pinned LPC sheets and generic Wesnoth unit portraits.
Run from bells/. The archive in git is the offline build input.
"""
from pathlib import Path as P
from io import BytesIO
from zipfile import ZipFile, ZipInfo
from functools import lru_cache
from urllib.request import urlopen
from PIL import Image as I
import csv
import numpy as np

root="https://raw.githubusercontent.com/LiberatedPixelCup/Universal-LPC-Spritesheet-Character-Generator/5062450da9533a28e24c80fb5da959af3c225b82/"
paths=P('pipeline/residents.txt').read_text().splitlines()
cache=P('out/walk')
cache.mkdir(exist_ok=True,parents=True)
def fetch(name,url):
    dest=cache/name
    if not dest.exists():dest.write_bytes(urlopen(url,timeout=45).read())
    return dest

# The outer layer, head covering, beard and trim follow the portrait.
wardrobe = [
 "m 23iron 22gold 17iron 27wine","m 39wine 10ash 7ash 19gold",
 "m 25bark 9ash 5ash 19coal","f 36earth 12coal 38berry",
 "m 39earth 8ash 44ash 42straw","f 36rust 11earth 19olive",
 "m 25earth 9coal 38slate","m 39bark 43coal 5coal 19rust",
 "f 36slate 14ash 47wool","m 39olive 10earth 42bark",
 "m 23iron 26iron 22iron 46iron 18iron","f 36wine 14coal 19gold",
 "m 39coal 8wool 6wool 19wine","f 36ink 11coal 15ink",
 "f 36wool 12straw 19ice","m 39slate 8ash 44ash 15bark",
 "f 36olive 11rust 38wool","m 39bark 9fire 19wool",
 "m 25coal 21iron 8ash 7ash 38rust",
 "m 25wine 9coal 44coal 19bark","f 36coal 12bark 15coal",
 "m 39ink 10wool 38gold","f 36berry 45bark 19wool",
 "m 39rust 8coal 5coal 42wine","m 25olive 43coal 19moss",
 "f 36ink 11coal 38slate","m 23iron 22iron 17coal 19rust",
 "m 23iron 25bark 46iron 18iron 19ink",
 "f 36coal 14coal 15wine","m 39wine 10wool 5wool 19ink",
 "m 23iron 22iron 46iron 17iron 27ink","f 36slate 12bark 38wool",
 "f 36coal 11coal 15ink","m 25bark 21iron 9ash 44ash",
 "f 36wine 45coal 19straw","m 39olive 10bark 19bark",
 "m 23iron 26iron 17iron 27slate","m 39coal 8coal 5coal 15coal",
 "m 25coal 10rust 7rust 19bark","f 36wool 12coal 19slate",
 "f 36bark 14bark 15olive","m 23iron 21iron 46iron 18coal"
]
dyes=dict(coal='42394b',iron='a1acb8',gold='d99844',wine='983246',earth='915c3d',ash='ac9a86',
          bark='694134',rust='be592e',olive='797143',berry='944067',straw='e3b773',ink='364772',
          wool='ddd1af',ice='67abc1',slate='647899',fire='ac4824',moss='528666')
used=set()
@lru_cache(None)
def layer(spec):
    i=int(''.join(k for k in spec if k.isdigit()))
    color=spec[len(str(i)):]
    used.add(paths[i].split('/walk')[0]+'/walk.png')
    a=I.open(fetch('%d.png'%i,root+'spritesheets/'+paths[i])).convert('RGBA')
    assert a.size==(576,256)
    if not color:return a
    ar=np.array(a)
    pal=sorted(np.unique(ar[ar[:,:,3]>0,:3],axis=0),key=lambda v:v@[.29,.56,.15])
    lut={tuple(v):j for j,v in enumerate(pal)}
    rgb=np.array(list(bytes.fromhex(dyes[color])))
    orig=ar[:,:,:3].copy()
    for v in pal:
        t=lut[tuple(v)]/max(1,len(pal)-1)
        c=np.array([22,17,31])*(1-t)+rgb*t*1.11
        if t>.83:c=c+(np.array([250,215,172])-c)*(t-.83)*2
        ar[np.all(orig==v,axis=2),:3]=np.clip(c,0,255)
    return I.fromarray(ar)

book=I.new('RGBA',(7*64,6*64),'#373036')
seen=set()
with ZipFile('pipeline/ward.zip','w') as arc:
    def put(name,im):
        mem=BytesIO()
        im.save(mem,'PNG',optimize=True)
        arc.writestr(ZipInfo(name),mem.getvalue())
        seen.add(im.convert('RGBA').tobytes())
    for i,outfit in enumerate(wardrobe):
        gender,*cloth=outfit.split()
        top=cloth[0][2:]
        if gender=='m':
            head='2' if '8ash' in cloth or '8wool' in cloth else '3' if i in (4,7,23,38) else '4'
            base=['0','30coal','34bark',head]
        else:
            base=['1','40coal','35earth','32'+top,'37']
            if any(k.startswith('12') for k in cloth):base.insert(0,'13'+cloth[1][2:])
        im=I.new('RGBA',(576,256))
        for piece in base+cloth:im.alpha_composite(layer(piece))
        # Four resting directions plus eight steps for each way along the route.
        dirs=[(d,0) for d in range(4)]+[(d,k) for d in ((0,2) if i in (9,27) else (1,3)) for k in range(1,9)]
        for j,(d,k) in enumerate(dirs):
            cell=im.crop((k*64,d*64,k*64+64,d*64+64))
            if j==2:book.alpha_composite(cell,(i%7*64,i//7*64))
            put('ward%03d.png'%(20*i+j),cell)
    for i,p in enumerate(P('notes/ward-portraits.txt').read_text().splitlines()):
        face=I.open(fetch(p.split('/')[-1],p)).convert('RGBA')
        face.thumbnail((296,296),I.Resampling.LANCZOS)
        put('face%d.png'%(45+i),face)
    # Register the existing LPC gate to the sill of the deep map. Keep
    # the iron straps and knocker rings visible around the votive relief.
    with ZipFile("pipeline/deep/lorkarada.zip") as source:
        gate=I.open(source.open('a20.png')).convert("RGBA")
        bull=I.open(source.open('a7.png')).convert("RGBA")
    from PIL import ImageOps as O
    gate=gate.crop(gate.getbbox()).resize((276,258),I.Resampling.NEAREST)
    wood=O.colorize(gate.convert("L"),"#100c1a","#a78b71",mid="#53332d").convert("RGBA")
    wood.putalpha(gate.getchannel('A'))
    # The bas-relief heightmap has a grey field and two coloured guides.
    # Take the median channel and retain the outline and enclosed detail.
    from scipy.ndimage import binary_fill_holes, binary_closing
    relief=np.median(np.asarray(bull)[:,:,:3],axis=2).astype('uint8')
    mask=binary_fill_holes(binary_closing(abs(relief.astype(int)-128)>5,iterations=5))
    bull=I.fromarray(relief).convert("RGBA")
    bull.putalpha(I.fromarray(mask.astype('uint8')*255))
    bull=bull.crop(bull.getbbox()).resize((157,112),I.Resampling.LANCZOS)
    brass=O.colorize(O.autocontrast(bull.convert('L')),"#210f13","#f3d089",mid="#995525").convert("RGBA")
    brass.putalpha(bull.getchannel("A"))
    shadow=I.new("RGBA",bull.size,"#0c0911")
    shadow.putalpha(bull.getchannel("A"))
    wood.alpha_composite(shadow,(61,114))
    wood.alpha_composite(brass,(59,110))
    put("morada.png",wood)
book.save('out/ward.png')
rows=list(csv.reader(fetch('credits',root+'CREDITS.csv').read_text().splitlines()))
with open('notes/ward-layers.csv','w') as dest:
    out=csv.writer(dest,lineterminator='\n')
    out.writerow(rows[0])
    for row in rows[1:]:
        if row and row[0] in used:out.writerow([s.replace('\n',' ').strip() for s in row])
    print('Missing credits:',used-set(r[0] for r in rows if r))
print(len(seen),'different RGBA frames and portraits')
