"""Generate the small GitHub-connected page and optionally the offline page."""
import base64, json, os, sys
from pathlib import Path
from hashlib import sha256
os.chdir(Path(__file__).resolve().parents[1])
def encode(b):
    return base64.b64encode(b).decode('ascii')
def url(asset):
    return 'data:'+('font/ttf' if asset.endswith('ttf') else 'image/webp')+';base64,'+encode(Path('tools/art',asset).read_bytes())
release=Path('release')
m=json.loads((release/'manifest.json').read_text())
files=[m]
media=[b''.join((release/part['file']).read_bytes() for part in m['parts'])]
assert sha256(media[0]).hexdigest()==m['sha256']
text=Path('tools/page.in.html').read_text()
for name in ['cinzel','spectral','cover']:
    text=text.replace('@'+name+'@',url(name+('.webp' if name=='cover' else '.ttf')))
movies=''
for index,(file,title,poster,duration,blurb) in enumerate([
 ('Melior.mp4','The war of Melior','battle','1:45','Full prologue · Contains fantasy violence and blood'),
 ('Chapter-One.mp4','The road to Mondu','audience','1:36','Gameplay highlights · From the summons to the village')
],1):
    b=(release/file).read_bytes()
    media.append(b)
    files.append(dict(file=file,bytes=len(b),sha256=sha256(b).hexdigest(),parts=[dict(file=file)]))
    movies+=f'''<article><button class="viewer" data-index="{index}" aria-label="Play {title}"><img alt="" src="{url(poster+'.webp')}"><span class="start"></span><time>{duration}</time></button><div class="row"><h3>{title}</h3><button class="download" data-index="{index}" aria-label="Download {title}"><svg><use href="#arrow"/></svg>Save MP4</button></div><div class="muted">{blurb}</div><div class="status" role="status"></div></article>'''
gallery=''
for name,label in [('demon','Hagaraga'),('omnia','Omnia at the ford'),('summons','The summons'),('audience','The King’s Hall'),('capital','Aster market'),('forest','Omnia’s spring'),('road','The stranger'),('village','Chief Kirodu')]:
    gallery+=f'<button class="shot"><img src="{url(name+".webp")}" alt="{label}"><span>{label}</span></button>'
text=text.replace('@gallery@',gallery).replace('@movies@',movies).replace('@sha@',m['sha256']).replace('@files@',json.dumps(files))
text=text.replace('</head>','<!--\n'+'\n'.join(Path('tools/art',s).read_text() for s in ['OFL.txt','Spectral-OFL.txt'])+'\n-->\n</head>')
Path('Download.html').write_text(text.replace('@note@','The game and videos download from GitHub.').replace('@data@',''))
if '--offline' in sys.argv:
    Path('out').mkdir(exist_ok=True)
    data=''.join('<script type="application/octet-stream" id="d%d">%s</script>'%(i,encode(b)) for i,b in enumerate(media))
    Path('out/Lord-June-Download.html').write_text(text.replace('@note@','This page contains the game and both previews. It works offline.').replace('@data@',data))
# Zip forces a download from hosts that display raw HTML as text.
import zipfile
with zipfile.ZipFile('Download-Page.zip','w') as z:
    info=zipfile.ZipInfo('Lord-June-Download.html',(2026,1,1,0,0,0))
    z.writestr(info,Path('Download.html').read_bytes(),compress_type=zipfile.ZIP_DEFLATED)
