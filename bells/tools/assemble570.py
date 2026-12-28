"""Reconstruct the exact 5.7.0 release offline in an existing checkout."""
from pathlib import Path
import base64, gzip, hashlib, json, os
os.chdir(Path(__file__).resolve().parents[1])
s=Path('Download-Lord-June.html').read_text()
meta=json.loads(s.split('<script type="application/json" id="patch">',1)[1].split('</script>',1)[0])
def check(b,h,n):
 if len(b)!=n or hashlib.sha256(b).hexdigest()!=h:raise SystemExit('Build check failed. No executable written.')
 return b
base=meta['base']
original=check(b''.join(Path('release',f['file']).read_bytes() for f in base['parts']),base['sha256'],base['bytes'])
raw=gzip.decompress(base64.b64decode(meta['data']))
out=bytearray();pos=0
for i,n in meta['runs']:
 if i<0:out.extend(raw[pos:pos+n]);pos+=n
 else:out.extend(original[i:i+n])
check(out,meta['sha256'],meta['size'])
Path('out').mkdir(exist_ok=True)
dest=Path('out/Lord-June-Build-5.7.0.exe')
dest.write_bytes(out)
print('Verified',dest,meta['sha256'])
