"""Rebuild the shared registry, licensed paper dolls and painted portrait imports.
Run from bells/. Normal builds consume the checked-in archive without network access."""
from pathlib import Path as P
import subprocess,csv,hashlib,io,zipfile,functools,re
from urllib.request import urlopen
from PIL import Image as I
import numpy as np

LPC='https://raw.githubusercontent.com/LiberatedPixelCup/Universal-LPC-Spritesheet-Character-Generator/5062450da9533a28e24c80fb5da959af3c225b82/'
folios={int(i):(digest,url) for i,digest,url in (line.split('\t') for line in P("notes/Folios.tsv").read_text().splitlines()[1:])}
paths=P('pipeline/ensemble-layers.txt').read_text().splitlines()
pins=dict(row.split('\t',1) for row in P('notes/Company.tsv').read_text().splitlines()[1:])
used={}
def fetch(name,url):
    p=P('out',name)
    if not p.exists():
        p.parent.mkdir(exist_ok=True,parents=True)
        p.write_bytes(urlopen(url,timeout=35).read())
    raw=p.read_bytes()
    used[name]=hashlib.sha256(raw).hexdigest()+'\t'+url
    if name in pins and pins[name]!=used[name]:raise ValueError('Wrong LPC or portrait import: '+name)
    return raw

dyes=dict(coal='352f3b',iron='8493a6',gold='e0a944',wine='933449',earth='966342',ash='a3988b',
          bark='674137',rust='b55331',olive='797143',berry='944067',straw='edd18f',ink='324775',
          wool='ddd3bd',snow='f7f3ec',oat='cfb993',slate='728395',moss='517149',steel='bbc6cf',
          azure='3a6c94',night='373b59',blood='c22332',violet='7f5c88',honey='c18448',
          teal='237577',sky='96b6cf',pink='ba5261',pine='255440')
skin={'w':dict(zip(['faece7','f9d5ba','e4a47c','cc8665','99423c'],['f5d3b1','e5ad80','bf775b','9e5f4d','703a34'])),
      'd':dict(zip(['faece7','f9d5ba','e4a47c','cc8665','99423c'],['c78e6e','a66a51','834b39','66372f','4f2a2a']))}
credits=set()
@functools.lru_cache(None)
def layer(n,dye=''):
    path=paths[n]
    credits.add(path.split('/walk')[0]+'/walk.png')
    raw=fetch('walk/%d.png'%n,LPC+'spritesheets/'+path)
    im=I.open(io.BytesIO(raw)).convert('RGBA')
    assert im.size==(576,256)
    if not dye:return im
    data=np.array(im)
    orig=data[:,:,:3].copy()
    if dye in skin:
        for a,b in skin[dye].items():
            data[(orig==list(bytes.fromhex(a))).all(2),:3]=list(bytes.fromhex(b))
    else:
        pal=sorted(np.unique(data[data[:,:,3]>0,:3],axis=0),key=lambda c:c@[.29,.56,.15])
        target=np.array(list(bytes.fromhex(dyes[dye])))
        for j,v in enumerate(pal):
            t=j/max(1,len(pal)-1)
            c=np.array([26,19,32])*(1-t)+target*t*1.10
            if t>.86:c+=(np.array([255,232,200])-c)*(t-.86)*1.7
            data[(orig==v).all(2),:3]=np.clip(c,0,255)
    return I.fromarray(data)

def dress(body,clothes):
    tone=body[1:]
    parts=[(int(i),s) for i,s in (re.fullmatch(r'(\d+)([a-z]*)',c).groups() for c in clothes)]
    layers=[]
    for i,s in parts:
        if i in (12,76,27):layers.append(({12:13,76:75,27:28}[i],s))
    if body[0]=='f':layers.extend([(1,tone),(40,'coal'),(35,'bark'),(37,tone)])
    else:layers.extend([(0,tone),(30,'coal'),(34,'bark'),(dict(m=4,e=2,p=3)[body[0]],tone)])
    layers.extend(parts)
    im=I.new('RGBA',(576,256))
    for n,dye in layers:im.alpha_composite(layer(n,dye))
    return im

seen=set()
table=['// Built by pipeline/ensemble.py from pipeline/company.txt.','static const unsigned char likeness[88]={']
with zipfile.ZipFile('pipeline/ensemble.zip','w') as arc:
    for row in P('pipeline/company.txt').read_text().splitlines():
        if not row or row.startswith('#'):continue
        num,name,face,base,*items=row.split()
        slot=int(num)
        if face!='-' and int(face) in folios:
            digest,url=folios[int(face)]
            raw=fetch('bust/sources/'+face+'.'+url.rsplit('.',1)[1],url)
            if hashlib.sha256(raw).hexdigest()!=digest: raise ValueError(url)
            png=subprocess.check_output(['convert','-','-strip','-depth','8','PNG32:-'],input=raw)
            arc.writestr(zipfile.ZipInfo('face%s.png'%face),png)
        if face!='-':
            assert int(face) not in seen,(name,face)
            seen.add(int(face))
            table.append(' [%d]=%s, // %s'%(slot,face,name))
        pic=dress(base,items)
        if slot<46:pic=pic.crop((0,0,64,256))
        mem=io.BytesIO()
        pic.save(mem,'PNG')
        arc.writestr(zipfile.ZipInfo('person%d.png'%slot),mem.getvalue())
assert len(seen)==85
P('company.h').write_text('\n'.join(table)+'\n};\n')
records=csv.reader(fetch('walk/credits',LPC+'CREDITS.csv').decode().splitlines())
with open('notes/Company-LPC.csv','w') as f:
    dest=csv.writer(f,lineterminator='\n')
    dest.writerow(next(records))
    for row in records:
        if row and row[0] in credits:
            dest.writerow([s.replace('\n',' ').strip() for s in row])
            credits.remove(row[0])
assert not credits,credits
P('notes/Company.tsv').write_text('cache\tsha256\tsource\n'+''.join(k+'\t'+v+'\n' for k,v in sorted(used.items())))
print('Verified %d speaking roles, %d downloads'%(len(seen),len(used)))
