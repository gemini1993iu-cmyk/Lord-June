"""Project CC0 panorama assets into camera views for the conversation renderer."""
from pathlib import Path
from PIL import Image,ImageFilter,ImageEnhance
import numpy as np, subprocess, hashlib, io
cache=Path("out/ref56/hdri")
cache.mkdir(parents=True,exist_ok=True)
shots=[
 ("industrial_wooden_attic",.392,.443,1.36),
 ("monkstown_castle",.406,.463,1.32),
 ("old_hall",.31,.464,1.23),
 ("chapel_day",.375,.404,1.25),
 ("castle_zavelstein_cellar",.59,.496,1.35),
 ("medieval_cafe",.365,.495,1.40),
 ("hayloft",.185,.452,1.47),
 ("teutonic_castle_moat",.443,.512,1.35),
 ("drachenfels_cellar",.205,.505,1.32),
]
rows=[]
for i,(name,u,v,fov) in enumerate(shots):
 p=cache/(name+'.hdr')
 url=f'https://dl.polyhaven.org/file/ph-assets/HDRIs/hdr/2k/{name}_2k.hdr'
 if not p.exists():subprocess.run(['curl','-fsSL',url,'-o',str(p)],check=True)
 rows.append(f'{i}\t{hashlib.sha256(p.read_bytes()).hexdigest()}\t{url}\n')
 src=Image.open(io.BytesIO(subprocess.check_output(['convert',str(p),'-auto-gamma','png:-']))).convert("RGB")
 y,x=np.indices((648,1152),np.float32)
 j=(x-576)*fov/1152
 xx=((u+np.arctan(j)/np.pi/2)*src.width).astype(int)%src.width
 yy=((v+np.arctan((y-324)*fov/1152/np.sqrt(1+j*j))/np.pi)*src.height).astype(int)
 a=Image.fromarray(np.array(src)[yy,xx])
 a=ImageEnhance.Color(a).enhance(.76).filter(ImageFilter.GaussianBlur(2.9))
 a.save(f'assets/view{i}.jpg',quality=91)
Path('notes/views.tsv').write_text(''.join(rows))
