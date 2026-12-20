"""Prepare a self-contained web directory for a static HTTP server."""
from pathlib import Path
from shutil import copyfile
import hashlib, json, os, re
os.chdir(Path(__file__).resolve().parents[1])
site=Path('out/site')
site.mkdir(parents=True,exist_ok=True)
m=json.loads(Path('release/manifest.json').read_text())
for f in [Path('out',m['file']),Path('out/Lord-June-Download.html'),Path('release/Chapter-One.mp4'),Path('release/Melior.mp4')]:
    if f.suffix=='.exe' and hashlib.sha256(f.read_bytes()).hexdigest()!=m['sha256']:
        raise SystemExit('Run python3 tools/restore.py before preparing the preview.')
    dst=site/f.name
    if dst.exists(): dst.unlink()
    try: os.link(f,dst)
    except OSError: copyfile(f,dst)
s=Path('Download.html').read_text()
s=re.sub("base='https://raw[^']+'","base='./'",s)
s=s.replace('const cache=[];',"""files[0].parts=[{file:files[0].file}];
const cache=[];""")
s=s.replace('The game and videos download from GitHub.', 'Windows x64 · Build 2.3.0')
s=s.replace('<div class="status" role="status"></div></div></div>','''<div class="status" role="status"></div>
<a style="color:var(--gold);font-size:16px;display:inline-block;margin-top:10px" download href="Lord-June-Download.html">Save the whole page for offline use · 80 MB</a></div></div>''',1)
(site/'index.html').write_text(s)
