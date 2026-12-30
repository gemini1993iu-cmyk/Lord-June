"""Reconstruct the exact 5.7.0 release (5.8.0 with --580, 5.9.0 with --590, 6.0.0 with --600, 6.1.1 with --611, 6.2.0 with --620, 6.2.1 with --621, 6.3.3 with --latest) offline in an existing checkout."""
from pathlib import Path
import base64, gzip, hashlib, json, os
os.chdir(Path(__file__).resolve().parents[1])
import sys
latest='--latest' in sys.argv
version='6.3.3' if latest else '6.2.1' if '--621' in sys.argv else '6.2.0' if '--620' in sys.argv else '6.1.1' if '--611' in sys.argv else '6.0.0' if '--600' in sys.argv else '5.9.0' if '--590' in sys.argv else '5.8.0' if '--580' in sys.argv else '5.7.0'
s=Path('Download-Lord-June.html' if latest else f'release/Launcher-{version}.html').read_text()
meta=json.loads(s.split('<script type="application/json" id="patch">',1)[1].split('</script>',1)[0])
def check(b,h,n):
 if len(b)!=n or hashlib.sha256(b).hexdigest()!=h:raise SystemExit('Build check failed. No executable written.')
 return b
base=meta['base']
original=check(b''.join(Path('release',f['file']).read_bytes() for f in base['parts']),base['sha256'],base['bytes'])
parts=meta.get('updates') or ([meta['supplemental']] if meta.get('supplemental') else [])
prefix=b''.join(check(Path('release',part['file']).read_bytes(),part['sha256'],part['bytes']) for part in parts)
raw=gzip.decompress(prefix+base64.b64decode(meta['data']))
out=bytearray();pos=0
for i,n in meta['runs']:
 if i<0:out.extend(raw[pos:pos+n]);pos+=n
 else:out.extend(original[i:i+n])
check(out,meta['sha256'],meta['size'])
Path('out').mkdir(exist_ok=True)
dest=Path(f'out/Lord-June-Build-{version}.exe')
if not dest.exists() or dest.read_bytes()!=out:dest.write_bytes(out)
print('Verified',dest,meta['sha256'])
