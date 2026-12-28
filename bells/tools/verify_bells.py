"""Check the actual sprites and maps against the original Bells asset digests."""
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
old={
  "people.png": "cb2c9504c88c279ca0d3108c5846cbe787adcd429dfcf1563c018e0aa731e66c",
  "steel.png": "addbb767b0680c6dcb57c3c94cc62a8d91f6569ebf37878d2717f4dc596acd48",
  "zone3.png": "8b5f20321abe29300328df33998c3e8f3e2b37ebf3b8870181b610f8692bd7a7",
  "font0.png": "5eff45e9c7f968fa845bef69905b1e32cf2850199d3d826a19ba0717c0f0fc0f",
  "font1.png": "527fef1254bf873f1330edb26ca22df471023ca488a7b943c9fab7516d3c6041",
  "font6.png": "00bc930175c5a50ef00a5396fcf926d01f78024086725d1973acc3afbc55b6b6",
  "bg0.jpg": "f1f171b3596a12bb667f633ca95848ffbf3f04bd878320e8c22de5f57584670b",
  "cow.png": "61bf45f6a448a9bda98d5f92e4263d821f2f8860e1a6438e70c745708275145f"
}
new=unpack(root/'release')
for k in ('people.png','steel.png','zone3.png','font0.png','font1.png','font6.png','bg0.jpg','cow.png'):
 assert hashlib.sha256(new[k]).hexdigest()==old[k],k
 print(k,hashlib.sha256(new[k]).hexdigest())
assert len([k for k in new if k.startswith('face')])==38
assert len([k for k in new if k.startswith('leaf')])==8
assert all(not k.endswith(('.tex','.bin')) for k in new)
assert len([k for k in new if k.startswith('zone')])==40
assert len([k for k in new if k.startswith('ring') and k[4:5].isdigit()])==6
assert all('hunt%d.png'%n in new for n in range(12)) and 'pillars.png' in new and 'shout.dat' not in new
assert all("chart%d.png"%n in new for n in range(6)) and "mantle.png" in new
assert len([k for k in new if k.endswith('.ogg')])==163
print('Verified original June and swords, cave, type, title and cattle. Eight leaves, 40 maps and 163 audio clips. No model data.')
