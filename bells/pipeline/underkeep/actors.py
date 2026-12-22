"""Pack direction-aware clips. Preserve authored pivot, never trim to a moving foot."""
from PIL import Image as I, ImageFilter,ImageEnhance, ImageOps
from pathlib import Path
import numpy as np
src=Path('out/ref52')
names=['goblin','antlion','zombie','skeleton','skeleton_archer','skeleton_mage','wyvern_air_boss','minotaur']
# Each row is one compass direction. Clip columns hold stance, run, strike and death.
stride=26
w=192
def compile_actor(j,t):
 defs={}
 for ln in (src/(t+'.txt')).read_text().splitlines():
  if ln.startswith('['):k=ln.strip('[]');defs[k]=[]
  if ln.startswith('frame='):defs[k].append([int(x) for x in ln[6:].split(',')[:8]])
 atlas=I.new('RGBA',(w*stride,w*8))
 parts=['stance','run',('shoot' if j in (4,11) else 'cast' if j==5 else 'swing'),'die']
 # Find one registration scale per actor. Shadow is supplied separately in the engine.
 S=[.63,.60,.50,.49,.50,.52,.29,.35,.59,.50,.57,.51][j]
 for name in parts:
  for f,b,x,y,s,h,u,v in defs[name]:
   if j==6: S=.19;continue
   S=min(S,70/max(u,s-u,1),102/max(v,1),40/max(h-v,1))
 for name,start,n in zip(parts,[0,4,12,18],[4,8,6,8]):
  pic=I.open(src/(t+('_'+name if j in (6,7) else '')+'.png')).convert('RGBA')
  frames=defs[name];num=max(r[0] for r in frames)+1
  for z in range(n):
   f=int(z*num/n) if name=='run' else round(z*(num-1)/(n-1))
   for k,b,x,y,s,h,u,v in frames:
    if k!=f:continue
    a=pic.crop((x,y,x+s,y+h))
    if j==6:
     a=a.crop((28,59,740,767));u-=28;v-=59;s,h=a.size
    scale=S*w/144
    a=a.resize((max(1,round(s*scale)),max(1,round(h*scale))),I.Resampling.LANCZOS)
    px=np.array(a);px[:,:,:3]=np.minimum(255,((np.maximum(px[:,:,:3]/255.,.001)**.76)*255)*[1.13,1.02,.92])
    # Drop the source's semitransparent ground shadow so it doesn't rise on death.
    alpha=np.clip((px[:,:,3].astype(float)-138)*2.42,0,255).astype("uint8");px[:,:,3]=alpha
    if j==6:
     # No baked oval below the wingbeat. Use the same shadow as every actor.
     alpha[(px[:,:,:3].max(axis=2)<33)&(np.arange(alpha.shape[0])[:,None]>104)]=0
     px[:,:,3]=alpha
    a=I.fromarray(px); m=I.fromarray(alpha).filter(ImageFilter.MaxFilter(3))
    out=I.new('RGBA',a.size,(22,11,16));out.putalpha(m.point(lambda v: int(v*.58)));out.alpha_composite(a)
    xp=w*(start+z)+96-round(u*scale);yp=b*w+137-round(v*scale)
    assert xp>=(start+z)*w and xp+a.width<=(start+z+1)*w and yp>=b*w and yp+a.height<=(b+1)*w
    atlas.alpha_composite(out,(xp,yp))
 print(j,t,S,flush=True)
 # Preserve partial coverage along silhouettes.
 atlas.quantize(256,method=I.Quantize.FASTOCTREE,dither=I.Dither.NONE).save('assets/hunt%d.png'%j,optimize=True)
if __name__=='__main__':
 for j,t in enumerate(names):compile_actor(j,t)
