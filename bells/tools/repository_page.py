"""Small downloadable launcher for people who only have the GitHub repository."""
import json
from pathlib import Path
import page
original=json.dumps(page.files)
next(f for f in page.files if f["file"]=="Chapter-One.mp4")["parts"]=[{"file":"footage/"+p.name} for p in sorted(Path("release/footage").glob("Chapter-One.mp4.*"))]
doc=page.output.read_text().replace(original,json.dumps(page.files))
doc=doc[:doc.index('<script type="application/octet-stream"')]+doc[doc.index('<script>\nconst files='):]
start=doc.index(' let f=files[i]')
end=doc.index(' let blob=new Blob(',start)
doc=doc[:start]+"""
 const root="https://raw.githubusercontent.com/gemini1993iu-cmyk/Lord-June/main/bells/release/";
 const f=files[i],buf=[];
 if(!globalThis.crypto?.subtle)throw Error('Use a secure browser to verify the download');
 for(const p of f.parts){
   report('Loading '+(buf.length+1)+' of '+f.parts.length+'…');
   const r=await fetch(root+p.file.split('/').map(encodeURIComponent).join('/'),{credentials:'omit'});
   if(!r.ok)throw Error('Could not load '+p.file);
   buf.push(await r.arrayBuffer());
 }
 report('Checking file…');
""" + doc[end:]
doc=doc.replace('Includes the game and all five previews. Works offline.','Downloads from the Lord-June repository. The game plays offline.').replace('Open the self-contained HTML in a browser and retry.', 'Check your connection and download the latest launcher from GitHub.')
# Embed this update and the video covers. Load the rest of the album
# from the same repository as the movies, as each thumbnail comes into view.
for name,_ in page.scenes[10:]:
    if any(m[2]==name for m in page.reels):continue
    src=page.url(name+'.webp')
    remote='https://raw.githubusercontent.com/gemini1993iu-cmyk/Lord-June/main/bells/tools/art/'+name+'.webp'
    doc=doc.replace('<img src="'+src+'"','<img loading="lazy" src="'+remote+'"')
Path('Download-Lord-June.html').write_text(doc)
