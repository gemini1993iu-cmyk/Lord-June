"""Rebuild the dialogue art archive from the release's pinned image manifest.
Run from bells/. Pack font metrics like fonts.py, with extra room for swashes."""
from hashlib import sha256
from io import BytesIO
from pathlib import Path
from urllib.request import urlopen
from zipfile import ZipFile, ZipInfo
from PIL import Image, ImageFont, ImageDraw
import csv

def source(name,digest,url):
    path=Path('out/paintings')/name
    path.parent.mkdir(exist_ok=True,parents=True)
    if not path.exists():
        path.write_bytes(urlopen(url,timeout=45).read())
    raw=path.read_bytes()
    if sha256(raw).hexdigest()!=digest:
        raise ValueError('Unexpected source bytes for '+name)
    return raw

def handwriting(archive,raw):
    font=ImageFont.truetype(BytesIO(raw),44)
    cell=74
    atlas=Image.new('RGBA',(cell*16,cell*6))
    draw=ImageDraw.Draw(atlas)
    widths=[]
    for i in range(96):
        c=chr(i+32)
        draw.text((i%16*cell+9,i//16*cell+cell//2),c,font=font,fill='white',anchor='lm')
        widths.append(round(font.getlength(c)))
    buf=BytesIO()
    atlas.save(buf,'PNG',optimize=True)
    archive.writestr(ZipInfo('font24.dat'),bytes(widths))
    archive.writestr(ZipInfo('font24.png'),buf.getvalue())

with Path('notes/Echoes.tsv').open() as manifest, ZipFile('out/echoes.zip','w') as archive:
    rows=csv.reader(manifest,delimiter='\t')
    next(rows)
    for name,digest,url in rows:
        raw=source(name,digest,url)
        if name.endswith('.ttf'):
            handwriting(archive,raw)
            continue
        art=Image.open(BytesIO(raw))
        buf=BytesIO()
        if name.startswith('face'):
            art.convert('RGBA').save(buf,'PNG',optimize=True)
        else:
            art=art.convert('RGB')
            art.thumbnail((1152,864),Image.Resampling.LANCZOS)
            art.save(buf,'JPEG',quality=92)
        archive.writestr(ZipInfo(name),buf.getvalue())
Path('out/echoes.zip').replace('pipeline/echoes.zip')
