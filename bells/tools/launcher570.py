"""Regenerate the older 5.7.0 launcher with that build's executable and stills."""
from delta import *
name='Lord-June-Build-5.7.0.exe'
meta=make_patch(name)
html=P('tools/soul.html').read_text()
for i in (0,1,5,7,3):
 html=html.replace(f'@@{i}@@',encode(P('out',f'still180{i}.webp').read_bytes()))
html=html.replace('@@meta@@',json.dumps(meta,separators=(',',':'))).replace('@@sha@@',meta['sha256'])
P('release/Launcher-5.7.0.html').write_text(html)
print(name,meta['size'],meta['sha256'],len(html))
