"""Bundle a lightweight, file-based launcher for local use after extracting the ZIP."""
from pathlib import Path
from shutil import copyfile
from zipfile import ZipFile, ZIP_DEFLATED
from download_page import exe, release, out, tools, manifest, sha256, movies

p = out/'portable'/Path(exe).stem
(p/'media').mkdir(exist_ok=True,parents=True)
(p/'art').mkdir(exist_ok=True)
for f in (tools/'art').iterdir():
    if f.suffix in ('.webp','.ttf','.txt'):
        copyfile(f,p/'art'/f.name)
for movie,*_ in movies:
    copyfile(release/movie,p/'media'/movie)
copyfile(out/'downloads'/exe,p/'media'/exe)
assert sha256((p/'media'/exe).read_bytes()).hexdigest()==manifest['sha256']
html = (out/'downloads'/'index.html').read_text()
html = html.replace('<a class="zip" href="download/Lord-June-Windows.zip" download>Download as ZIP</a>', '<a class="zip" href="#previews">Watch the previews ↓</a>')
html = html.replace('href="download/','href="media/').replace('src="watch/','src="media/')
html = html.replace('The game runs offline once downloaded.','Open this page beside the art and media folders. Everything runs offline.')
html = html.replace('Open the downloaded EXE on a Windows PC.', 'Open the downloaded EXE on a Windows PC. You can also run the game directly from the media folder.')
(p/'Lord-June.html').write_text(html)
with ZipFile(out/'Lord-June-Offline.zip','w',compression=ZIP_DEFLATED) as z:
    for f in sorted(p.rglob('*')):
        if f.is_file() and (f.suffix!='.exe' or f.name==exe):
            z.write(f,f.relative_to(p))
print('Offline page bytes:',(p/'Lord-June.html').stat().st_size)
print('Offline ZIP bytes:',(out/'Lord-June-Offline.zip').stat().st_size)
