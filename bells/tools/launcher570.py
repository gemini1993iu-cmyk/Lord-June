"""Assemble a browser launcher with checksum-verified copy ranges and no external scripts."""
from pathlib import Path
import gzip,hashlib,base64,json,struct,sys
P=Path
sha=lambda d:hashlib.sha256(d).hexdigest()
encode=lambda b:base64.b64encode(b).decode('ascii')
base=json.loads(P('release/manifest.json').read_text())
old=P('out',base['file']).read_bytes()
assert sha(old)==base['sha256']
name='Lord-June-Build-5.7.0.exe'
new=P('out',name).read_bytes()
pack=P('june.pak').read_bytes()
idx=new.index(pack)
def assets(data,start):
 while True:
  title,n=struct.unpack_from('24sI',data,start)
  if not n:break
  end=start+28+((n+3)&~3)
  yield title,start,end
  start=end
where={k:(u,v) for k,u,v in assets(old,base['pack']['offset'])}
runs=[];end=0;raw=bytearray()
def emit(b):
 if b:runs.append([-1,len(b)]);raw.extend(b)
for k,u,v in assets(new,idx):
 if k not in where:continue
 i,j=where[k]
 if new[u:v]!=old[i:j]:continue
 emit(new[end:u])
 if runs and runs[-1][0]>=0 and sum(runs[-1])==i:runs[-1][1]+=j-i
 else:runs.append([i,j-i])
 end=v
emit(new[end:])
print(len(runs),'operations,',len(raw),'replacement bytes')
meta=dict(base=base,url='https://raw.githubusercontent.com/gemini1993iu-cmyk/Lord-June/0138367790d243bb0e90d55e47750217af10dda1/bells/release/',file=name,sha256=sha(new),size=len(new),runs=runs,data=encode(gzip.compress(raw,mtime=0)))
html=P('tools/soul.html').read_text()
for i in (0,1,5,7,3):
 html=html.replace(f'@@{i}@@',encode(P('out',f'still180{i}.webp').read_bytes()))
html=html.replace('@@meta@@',json.dumps(meta,separators=(',',':'))).replace('@@sha@@',meta['sha256'])
P('Download-Lord-June.html').write_text(html)
print(name,len(new),sha(new),len(html))
