"""Re-light LPC actors at their real frame pivots and darken Flare courts.
Run once on the 5.3 source pack (or after native.py and courts.py)."""
from pathlib import Path
from PIL import Image
from scipy.ndimage import gaussian_filter as blur, distance_transform_edt
import numpy as np,shutil
base=Path("out/clean")
base.mkdir(parents=True,exist_ok=True)
def original(file):
 path=base/file
 if not path.exists():shutil.copyfile("assets/"+file,path)
 return np.array(Image.open(path).convert("RGBA"))
# Light silhouettes from the upper left. Derive local normals from smooth
# value gradients and the contour of each clump of fur, bark or carapace.
for file in ["bestiary.png","mantle.png"]:
 a=original(file)
 for band in range(a.shape[0]//128):
  z=a[band*128:(band+1)*128]
  m=z[:,:,3].astype('float32')/255.
  c=z[:,:,:3].astype('float32')
  if not m.any():continue
  lum=c@[.28,.6,.12]
  bump=blur(lum*m,1.3)/255
  inside=np.minimum(1,distance_transform_edt(m>.4)/6)
  nx,ny=np.gradient(blur(inside,1)+bump*1.75)
  edge=np.clip((nx+ny*.64),-.27,.42)
  k=band//4 if file.startswith('b') else 4
  c=c*[.65,.55,.72,.49,.73][k]+lum[:,:,None]*[.35,.45,.28,.51,.27][k]
  c*=np.array([[1.14,1.07,.98],[1.13,1.05,.95],[1.03,.9,.86],[1.24,.96,.78],[1.06,.99,.91]])[k]
  c+=(lum-blur(lum,1.4))[:,:,None]*.58
  c+=edge[:,:,None]*np.array([112,99,82])
  c+=(np.maximum(0,1-inside)[:,:,None]**2)*np.array([30,27,32])
  if k==3:
   # Change the brilliant green leaves to the dry olive of the Omina Grove.
   c[:,:,1]*=.91
  z[:,:,:3]=np.uint8(np.clip(c,0,255))
 img=Image.fromarray(a)
 if file.startswith('m'):img=img.quantize(256,method=Image.Quantize.FASTOCTREE,dither=Image.Dither.NONE)
 img.save('assets/'+file)
for i in range(6):
 file=f"ring{i}.png";a=original(file)[:,:,:3].astype("float32")
 y,x=np.indices(a.shape[:2]);x=x-72;y=y-36
 # Narrow skylight cutting across the chamber. Torchlight and hanging
 # particles use the very same coordinates in battle_art.h.
 cold=np.array([[.63,.83,1.14],[.7,.89,1.18],[.57,.91,1.12],[.68,1,.93],[.91,.84,1.21],[.87,.84,1.04]])[i]
 def beam(x,y,w,h):return np.exp(-((x/w)**2+(y/h)**2))[:,:,None]
 key=beam(x-547+(y-330)*.76,y-330,339,317)
 left=beam(x-144,y-191,187,163)
 right=beam(x-1008,y-155,175,148)
 lum=a@np.array([.28,.6,.12])
 albedo=.81*a+.19*lum[:,:,None]
 a=albedo*((.34+key*.52)*cold+(.74*left+.68*right)*np.array([1.13,.82,.5]))
 a+=np.array([4,7,14])+key*np.array([11,16,23])
 for u,v in [(144,191),(1008,155)]:
  a+=(beam(x-u,y-v,53,67)*.74+beam(x-u,y-v,160,153)*.19)*np.array([245,115,34])
 # Local contrast survives the fog, independently of average light.
 a+=(lum-blur(lum,2))[:,:,None]*.21
 Image.fromarray(np.uint8(np.clip(a,0,255))).quantize(256,dither=Image.Dither.NONE).save('assets/'+file)
