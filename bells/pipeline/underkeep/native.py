"""Preserve the atlas pivots and separate travel from attack for the four LPC creatures."""
from PIL import Image as I, ImageOps
from zipfile import ZipFile
import subprocess
def diagonal(im):
 # xBR smooths stairsteps while retaining corners in the LPC source art.
 w,h=im.size
 pix=subprocess.check_output(['ffmpeg','-v','error','-f','rawvideo','-pix_fmt','bgra','-s',f'{w}x{h}','-i','-','-vf','xbr=3','-f','rawvideo','-pix_fmt','bgra','-'],input=im.tobytes('raw','BGRA'))
 # FFmpeg's xBR writes an opaque plane. Restore coverage from the
 # original isolated silhouette before compositing any of the layers.
 rgb=I.frombytes('RGBA',(w*3,h*3),pix,'raw','BGRA')
 rgb.putalpha(im.getchannel('A').resize(rgb.size,I.Resampling.BICUBIC))
 return rgb
z=ZipFile('pipeline/deep/lorkarada.zip')
a=I.new('RGBA',(128*10,128*16))
for j,(fn,w,h,r,pivot,scale) in enumerate([('a9',48,64,[0,3,2,1],43,2.78),('spider',64,64,[2,1,0,3],52,2.08),('a207',64,64,[0,3,2,1],56,1.76),('a209',128,128,[0,3,2,1],101,1.33)]):
 src=I.open(z.open(fn+'.png')).convert('RGBA')
 large=diagonal(src)
 for side,row in enumerate(r):
  for k in range(10):
   f=min(k,src.width//w-1)
   cell=src.crop((w*f,h*row,w*(f+1),h*(row+1)))
   box=cell.getbbox()
   if not box:continue
   u=64+round((box[0]-w/2)*scale);v=116+round((box[1]-pivot)*scale)
   obj=large.crop(tuple(3*(p+(w*f if n%2==0 else h*row)) for n,p in enumerate(box))).resize((round((box[2]-box[0])*scale),round((box[3]-box[1])*scale)),I.Resampling.LANCZOS)
   assert u>=0 and v>=0 and u+obj.width<=128 and v+obj.height<=128,(j,k,row,u,v,obj.size)
   a.alpha_composite(obj,(128*k+u,128*(4*j+side)+v))
a.save('assets/bestiary.png')

# Preserve the original 64-pixel character pivot. Only the combat camera
# uses the doubled texture, the field keeps its existing pixel pitch.
a=I.open('assets/garb.png').convert('RGBA')
batch=I.new('RGBA',(a.width*2,a.height*2))
for row in range(32):
 src=a.crop((0,64*row,a.width,64*row+64))
 batch.paste(diagonal(src).resize((2048,128),I.Resampling.LANCZOS),(0,row*128))
batch.quantize(256,method=I.Quantize.FASTOCTREE,dither=I.Dither.NONE).save('assets/mantle.png')
