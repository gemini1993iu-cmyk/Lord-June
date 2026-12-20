"""Build the small HTML front page. No embedded EXE, videos or JS download API."""
import json
from pathlib import Path
from footage import restore
restore()
from hashlib import sha256
from zipfile import ZipFile, ZIP_DEFLATED

root = Path(__file__).resolve().parents[1]
release = root / 'release'
out = root / 'out'
tools = root / 'tools'
out.mkdir(exist_ok=True)
manifest = json.loads((release / 'manifest.json').read_text())
exe = manifest['file']
movies = [
    ('High-Gallery.mp4','The fourth lock','court','0:46','Explore the hall and the wagon routes, then solve Orin’s portrait puzzle'),
    ('Along-the-Leat.mp4','Along the leat · 2.10','thistle','0:30','Feed Thistle, name a stray and listen by the river'),
    ('Pause.mp4','The pause menu · Archive','pause','0:17','Journal, manual save slots and audio controls'),
    ('Melior.mp4','The war of Melior','battle','1:08','Eight illustrated leaves under moonlight'),
    ('Chapter-One.mp4','The road to Mondu · Archive','audience','3:16','A commission, a bow purchase and a duel on the King’s Way'),
]
scenes = [('court','The cloth of estate'),('yseld','Queen Yseld of Melior'),('carriages','Edrin’s spare wheel'),('friends','A trusted friend'),('courtwain','The court wain'),('lute','The returning air'),('newroad','A bell on the King’s Way'),('croftwain','Delivery to Mondu'),('orin','The fourth lock'),('planter','Aster’s north row'),('pause','The King’s Way at rest'),('errands','Castle errands'),('thistle','Thistle, the grey mare'),('grain','The feed merchant'),('mouser','A name for the mouser'),('pantry','The castle kitchen'),('ink','The scribe’s desk'),('blades','The weapon racks'),('bay','Bracken in Aster'),('ford','At the water’s edge'),('records','Saving a journey'),('options','Audio and display'),('hallmenu','The King’s Hall menu'),('demon','Hagaraga'),('omnia','The prayer to Omnia'),('fullpack','Loadout with all stock unlocked'),('forgework','Designing a steel hammer'),('shop','West Armoury'),('commission','June’s new hammer'),('mill','Water along the south bank'),('paddock','The west croft'),('inventory','Stowing the oak shield'),('bells','Chapel arrangement'),('duelfield','The highwayman'),('stag','Stag chamber'),('loft','Loft at the Bell'),('stalls','Guild street in Aster'),('trade','Moon Apothecary'),('royalforge','Royal Forge'),('inn','Brass Hart Inn'),('storefront','Mondu lane'),('loom','Wool & Linen'),('armoury','Oak & Iron'),('reading','Kitchen ledger'),('letter','A knight’s rule'),('clock','The royal clock'),('music','At the Ford'),('wagon','The abandoned cart'),('seal','The Force of Amina'),('return','Rebuilding Mondu'),('quarters','June’s quarters'),
          ('summons','The summons'),('gallery','High gallery'),('stairs','Crown landing'),('audience','The King’s Hall'),('duel','The lesson'),
          ('capital','Aster market'),('carter','Edrin’s wagon'),('forest','Omnia’s spring'),('road','The stranger'),('village','The well at Mondu')]

def build():
    data = b''.join((release / part['file']).read_bytes() for part in manifest['parts'])
    if sha256(data).hexdigest() != manifest['sha256']:
        raise ValueError('Corrupt game archive')
    target = out / 'downloads'
    target.mkdir(exist_ok=True)
    binary = out / exe
    if not binary.exists() or binary.read_bytes()!=data:
        binary.write_bytes(data)
    dest = target / exe
    if not dest.exists():
        dest.hardlink_to(binary)
    elif not dest.samefile(binary):
        dest.write_bytes(data)
    with ZipFile(target / 'Lord-June-Windows.zip','w',compression=ZIP_DEFLATED) as archive:
        archive.writestr(exe, data)
    html = (tools / 'page.in.html').read_text()
    html = html[:html.index('@data@')] + '''<script>
document.querySelectorAll('video').forEach(v=>v.onplay=()=>document.querySelectorAll('video').forEach(other=>{if(other!==v)other.pause()}));
const $=s=>document.querySelector(s),all=s=>Array.from(document.querySelectorAll(s));
''' + html[html.index('const gallery='):]
    html = html.replace('</style>', '''
    .get{display:inline-flex;text-shadow:none;text-decoration:none}
    .download{text-decoration:none}
    .zip{display:inline-block;color:var(--gold);font-size:16px;margin-top:6px;text-underline-offset:3px}
    .previews video{aspect-ratio:16/9;height:auto;background:#051117;outline:1px solid var(--line)}
    @media(max-width:450px){.copy .caps{letter-spacing:.65px;gap:7px}.copy h1{margin-top:14px}
    .copy p{font-size:17px;margin-bottom:15px}.sub{font-size:13px}.chapter{height:auto;min-height:485px}
    .copy{margin-bottom:0}.copy .get{padding:14px 16px}.zip{font-size:15px}}
    </style>''')
    html = html.replace('@cinzel@','art/cinzel.ttf').replace('@spectral@','art/spectral.ttf').replace('@cover@','art/cover.webp')
    html = html.replace('<button class="get" data-index="0">',f'<a class="get" download href="download/{exe}">')
    html = html.replace('Download Build 2.11.0</button>','Download Build 2.11.0</a>')
    html = html.replace('<div class="status" role="status"></div>', '<a class="zip" href="download/Lord-June-Windows.zip" download>Download as ZIP</a>')
    html = html.replace('@note@','The game runs offline once downloaded.').replace('@size@',str(round(len(data)/1e6,1))).replace('@sha@',manifest['sha256'])
    html = html.replace('@movies@', ''.join(f'''
    <article><video controls playsinline preload="none" aria-label="{title}" poster="art/{poster}.webp" src="watch/{file}"></video>
    <div class="row"><h3>{title}</h3><a class="download" download href="download/{file}" aria-label="Download {title}"><svg><use href="#arrow"/></svg>Save MP4</a></div>
    <div class="muted">{duration} · {blurb}</div></article>''' for file,title,poster,duration,blurb in movies))
    html = html.replace('@gallery@',''.join(f'<button class="shot"><img loading="lazy" src="art/{name}.webp" alt="{label}"><span>{label}</span></button>' for name,label in scenes))
    html = html.replace('</head>', '<!--\n'+'\n'.join((tools / 'art' / item).read_text() for item in ['OFL.txt','Spectral-OFL.txt'])+'\n-->\n</head>')
    (target / 'index.html').write_text(html)
    print('Page:',len(html.encode()),'bytes. Game:',len(data),'bytes.',flush=True)

if __name__ == '__main__':
    build()
