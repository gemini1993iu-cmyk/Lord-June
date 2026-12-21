from PIL import Image, ImageDraw,ImageOps
import numpy as np,os
from zipfile import ZipFile
from io import BytesIO
z=ZipFile("pipeline/garb.zip")
from functools import lru_cache
# Apply the same dye to each layer of clothing across all downloaded action sheets.
COL=dict(sea='208594',blue='284478',wine='922b49',umber='603925',dark='403047',ash='626982',gold='da9030',cream='eecc97',iron='919ba7',grass='425940',hair='4c2428',fire='a44220',white='f3e4c9',red='ba3b23',violet='854467',black='2b2f3f',moss='718340')
used=set()
@lru_cache(None)
def part(id,t,color):
 p=f'p{id}_{t}.png'
 if p not in z.namelist():p=f'p{id}_walk.png'
 im=Image.open(BytesIO(z.read(p))).convert('RGBA')
 if color:
  ar=np.array(im);a=ar[:,:,:3].astype(float);values=np.unique(a[ar[:,:,3]>128],axis=0)
  v=np.array(list(bytes.fromhex(COL[color])));mx=np.max(v);luma=np.array([.29,.56,.15])
  inds=np.argsort(values@luma);N=len(values)
  for j,k in enumerate(inds):
   b=values[k];t=j/max(N-1,1)
   c=np.array([23,18,39])*(1-t)+v*t/.8
   if t>.8:c=v+(np.array([250,232,194])-v)*(t-.8)*2.45
   ar[np.all(a==b,2),:3]=np.clip(c,0,255)
  im=Image.fromarray(ar)
 return im
# Body, boots, jacket, bracers, gloves and hood each keep their own motion.
suits=['10black 6ash 16black','10fire 6fire 16gold 7umber',
       '10black 4iron 16iron 7ash','9gold 11gold 4 5gold 16iron 7gold']
atlas=Image.new('RGBA',(16*64,8*4*64))
for row in range(8):
 coat=suits[row%4]
 cloak='gold' if row>=4 else 'sea'
 layers=f'14{cloak} 0 8black {coat} 17 18umber 1 2hair 15{cloak} 13sea 12{cloak}'
 for t,off,n in [('idle',0,2),('walk',2,8),('slash',10,6)]:
  for j in range(n):
   for layer in layers.split():
    k=layer.rstrip('abcdefghijklmnopqrstuvwxyz')
    sheet=part(int(k),t,layer[len(k):])
    u=64*(j+(t=='walk'))
    if u>=sheet.width:u=0
    atlas.alpha_composite(sheet.crop((u,0,u+64,256)),((off+j)*64,row*256))
atlas.save('assets/garb.png')
