"""Generate the self-contained local Windows launcher and preview gallery."""
import base64, json, os, sys
from pathlib import Path
from footage import restore
restore()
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
 ('Along-the-Leat.mp4','Along the leat','thistle','0:30','Feed Thistle, name a stray and listen by the river'),
    ('Pause.mp4','The pause menu','pause','0:17','Journal, manual save slots and audio controls'),
    ('Melior.mp4','The war of Melior','battle','1:08','Eight illustrated leaves under moonlight'),
 ('Chapter-One.mp4','The road to Mondu','audience','3:16','A commission, a bow purchase and a duel on the King’s Way')
],1):
    b=(release/file).read_bytes()
    media.append(b)
    files.append(dict(file=file,bytes=len(b),sha256=sha256(b).hexdigest(),parts=[dict(file=file)]))
    movies+=f'''<article><button class="viewer" data-index="{index}" aria-label="Play {title}"><img alt="" src="{url(poster+'.webp')}"><span class="start"></span><time>{duration}</time></button><div class="row"><h3>{title}</h3><button class="download" data-index="{index}" aria-label="Download {title}"><svg><use href="#arrow"/></svg>Save MP4</button></div><div class="muted">{blurb}</div><div class="status" role="status"></div></article>'''
gallery=''
for name,label in [('pause','The King’s Way at rest'),('errands','Castle errands'),('thistle','Thistle, the grey mare'),('grain','The feed merchant'),('mouser','A name for the mouser'),('pantry','The castle kitchen'),('ink','The scribe’s desk'),('blades','The weapon racks'),('bay','Bracken in Aster'),('ford','At the water’s edge'),('records','Saving a journey'),('options','Audio and display'),('hallmenu','The King’s Hall menu'),('demon','Hagaraga'),('omnia','The prayer to Omnia'),('fullpack','Loadout with all stock unlocked'),('forgework','Designing a steel hammer'),('shop','West Armoury'),('commission','June’s new hammer'),('mill','Water along the south bank'),('paddock','The west croft'),('inventory','Stowing the oak shield'),('bells','Chapel arrangement'),('duelfield','The highwayman'),('stag','Stag chamber'),('loft','Loft at the Bell'),('stalls','Guild street in Aster'),('trade','Moon Apothecary'),('royalforge','Royal Forge'),('inn','Brass Hart Inn'),('storefront','Mondu lane'),('loom','Wool & Linen'),('armoury','Oak & Iron'),('reading','Kitchen ledger'),('letter','A knight’s rule'),('clock','The royal clock'),('music','At the Ford'),('wagon','The abandoned cart'),('seal','The Force of Amina'),('return','Rebuilding Mondu'),('quarters','June’s quarters'),('summons','The summons'),('gallery','High gallery'),('stairs','Crown landing'),('audience','The King’s Hall'),('duel','The lesson'),('capital','Aster market'),('carter','Edrin’s wagon'),('forest','Omnia’s spring'),('road','The stranger'),('village','The well at Mondu')]:
    gallery+=f'<button class="shot"><img src="{url(name+".webp")}" alt="{label}"><span>{label}</span></button>'
text=text.replace('@gallery@',gallery).replace('@movies@',movies).replace('@sha@',m['sha256']).replace('@files@',json.dumps(files))
text=text.replace('</head>','<!--\n'+'\n'.join(Path('tools/art',s).read_text() for s in ['OFL.txt','Spectral-OFL.txt'])+'\n-->\n</head>')
text=text.replace('@size@',str(round(m["bytes"]/1e6,1)))
Path('out').mkdir(exist_ok=True)
data=''.join('<script type="application/octet-stream" id="d%d">%s</script>'%(i,encode(b)) for i,b in enumerate(media))
output=Path('out/Lord-June-Download.html')
output.write_text(text.replace('@note@','Includes the game and all four previews. Works offline.').replace('@data@',data))
print(output,output.stat().st_size)
