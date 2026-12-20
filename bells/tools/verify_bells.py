"""Check the actual sprites and maps against the original bells/June.part* archive."""
import hashlib,json,struct
from pathlib import Path
root=Path(__file__).resolve().parents[1]
def read(p,m):
 b=(p/m['file']).read_bytes()
 assert hashlib.sha256(b).hexdigest()==m['sha256']
 return b
def unpack(p):
 m=json.loads((p/'manifest.json').read_text())
 b=b''.join(read(p,x) for x in m['parts'])
 assert hashlib.sha256(b).hexdigest()==m['sha256']
 off=m['pack']['offset']
 result={}
 while True:
  name,n=struct.unpack_from('<24sI',b,off)
  name=name.strip(b'\0').decode()
  if not name:return result
  off+=28
  assert name not in result
  result[name]=b[off:off+n]
  off+=(n+3)&~3
old=unpack(root)
new=unpack(root/'release')
for k in ('people.png','steel.png','zone3.png','font0.png','font1.png','font6.png','bg0.jpg','cow.png'):
 assert new[k]==old[k],k
 print(k,hashlib.sha256(new[k]).hexdigest())
assert len([k for k in new if k.startswith('face')])==20
assert len([k for k in new if k.startswith('leaf')])==8
assert all(not k.endswith(('.tex','.bin')) for k in new)
assert len([k for k in new if k.startswith('zone')])==28
assert len([k for k in new if k.endswith('.ogg')])==100
print('Verified original June and swords, cave, type, title and cattle. Eight leaves, 28 maps and 100 audio clips. No model data.')
