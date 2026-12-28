"""Build the small HTML front page. No embedded EXE, videos or JS download API."""
import json
from pathlib import Path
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
    ('Service.mp4','Fifteen seals','veyran560','1:23','Follow June from his rented attic to his first hearing with the chamberlain. Captured in Build 5.6.0 with cuts between locations and a later checkpoint for the royal audience.'),
    ('Inscriptions.mp4','The names in stone','iven','1:08','Read the names by the fountain and hear the foundry, the sluice and the Hollow Choir. Recorded in Build 4.1.1.'),
    ('Build3-Prologue.mp4','The war of Melior','battle','1:08','Listen for the bell beneath the hill in the remixed prologue.'),
]
scenes = [
    ('veyran560', 'Chamberlain Veyran'),
    ('attic560', 'June’s rented attic'),
    ('perrin560', 'Perrin brings word'),
    ('market560', 'Aster market'),
    ('lower560', 'Lower court'),
    ('tarn560', 'A closed door'),
    ('kitchen560', 'The castle kitchen'),
    ('bess560', 'An extra bowl'),
    ('adra560', 'Maid Adra'),
    ('king560', 'The King’s account'),
    ('report560', 'A signed report'),
    ('reply560', 'An answer for the King'),
    ('landing560', 'The Crown landing'),
    ('proof560', 'A mark in the ash'),
    ('hart560', 'The Brass Hart'),
    ('feed560', 'The feed merchant'),
    ('draught550', 'The apothecary’s stock'),
    ('shield550', 'Trading between towns'),
    ('hedge550', 'Hedge Remedies'),
    ('smith550', 'A commission for Torr'),
    ('supper550', 'Bread and cheese'),
    ('village550', 'Oak and Iron'),
    ('chain540', 'June and Agaroth'),
    ('silk540', 'Nimora'),
    ('chart540', 'The Meluva Steps'),
    ('gate540', 'The last descent'),
    ('worm540', 'Goramad surfaces'),
    ('sentinel540', 'Toragund'),
    ('bat540', 'Vesara'),
    ('maw540', 'Olinara'),
    ('rally540', 'Agaroth calls the guard'),
    ('bell540', 'The bell strike'),
    ('loot540', 'Guardian loot'),
    ('chalk540', 'Meluva Steps patrol'),
    ('violet540', 'Vault of Kharun ambush'),
    ('target540', 'Choosing a target'),
    ('spring','The spring at Aster'),('iven','Iven of the Ford'),('esme','Dame Esme'),
    ('gauge','The west flood mark'),('eater','The Tongue Eater'),
    ('choir','The Hollow Choir'),('lostbook','The Book of Lost Things'),('hushwood','The Hushwood'),
    ('clerk','The clerk’s cup'),('nightoffice','The Night Office'),('sluice','The Drowned Sluice'),
    ('furnace','The First Furnace'),('shelter','The House of Sleep'),('lastcall','The last call'),
    ('equipped','June’s equipment'),('yseld','Queen Yseld of Melior'),('controls','Illustrated controls'),
    ('staff','Ash staff'),('hide','Tanned hide and axe'),('ringmail','Mail and kite shield'),
    ('sunplate','Sun plate and amber mantle'),('mare','Thistle in the lower court'),('purr','The market cat'),
    ('roll','The death roll'),('decree','Royal decree'),
    ('dray','Edrin’s market dray'),('timber','The firewood barrow'),('hay','Mondu hay cart'),
    ('wreck','The broken wagon'),('votive','The memorial table'),('token','The ferryman’s token'),
    ('demon','Hagaraga'),('omnia','Omnia answers'),('seal','The Force of Amina'),
]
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
    html = html.replace('@cinzel@','art/cinzel.ttf').replace('@spectral@','art/spectral.ttf').replace('@cover@','art/horncover.webp')
    html = html.replace('<button class="get" data-index="0">',f'<a class="get" download href="download/{exe}">')
    html = html.replace('Download Build 5.6.0</button>','Download Build 5.6.0</a>')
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
