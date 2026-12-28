"""Compare the actual shipping packs. Requires Pillow and the nine 5.5.0 parts."""
from pathlib import Path
from hashlib import sha256
from io import BytesIO
from PIL import Image
import json,struct,os
os.chdir(Path(__file__).resolve().parents[1])
def packed(v,h,offset):
    data=b''.join(p.read_bytes() for p in sorted(Path('release').glob(f'Lord-June-Build-{v}.exe.??')))
    assert sha256(data).hexdigest()==h
    result={}
    while True:
        raw,n=struct.unpack_from('<24sI',data,offset)
        if not n:break
        offset+=28
        name=raw.rstrip(b'\0').decode('ascii')
        assert name not in result
        result[name]=data[offset:offset+n]
        offset+=(n+3)&~3
    return result
def art(files):
    images={}
    for name,data in files.items():
        if not name.endswith('.png'):continue
        a=Image.open(BytesIO(data)).convert('RGBA')
        if name.startswith('good'):
            x,y,r,b=a.getbbox()
            assert x>=2 and y>=2 and r<=a.width-2 and b<=a.height-2
        a=a.crop(a.getbbox())
        images[name]=sha256(a.tobytes()).digest()
    return images
m=json.loads(Path('release/manifest.json').read_text())
old=packed('5.5.0','0ebc4256098fb31de55bd13cb3e7650fbeda00bb5066cdbaa56721d0cbc6f058',719680)
new=packed('5.6.0',m['sha256'],m['pack']['offset'])
assert len(new)>=len(old) and not set(old)-set(new)
before=set(art({k:v for k,v in old.items() if not k.startswith("good")}).values())
db=art(new)
after=set(db.values())
lots={db[f'good{n:03d}.png'] for n in range(640)}
assert len(lots)==640 and not before&lots and len(after)>=len(before)
print('Packed files',len(old),len(new),'Distinct cropped PNGs',len(before),len(after),'Original stock overlap',len(before&lots))
