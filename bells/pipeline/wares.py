from PIL import Image,ImageFont,ImageDraw
from pathlib import Path
src=Path("pipeline/field")
for i in range(33,72):
 a=Image.open(src/f'piece{i}.png').convert('RGBA')
 a=a.crop(a.getbbox());a.save(f'assets/icon{i}.png')
 if i in (35,36,42,43,44,45,46,47,59,60,61,62,63,64):
  a=a.rotate(45,expand=True)
  # The inventory silhouettes include a cast shadow. A carried blade
  # needs its one-pixel outline, but no second blade in mid-air.
  import numpy as np
  from PIL import ImageFilter
  b=np.array(a)
  interior=(b[:,:,:3].max(2)>12)&(b[:,:,3]>0)
  rim=Image.fromarray(interior.astype('uint8')*255).filter(ImageFilter.MaxFilter(3))
  b[np.array(rim)==0]=0
  a=Image.fromarray(b)
  a.crop(a.getbbox()).save(f'assets/grip{i}.png')
for i,size in enumerate((23,31,44),11):
 f=ImageFont.truetype(src/'jersey10.ttf',size)
 cell=58;a=Image.new('RGBA',(cell*16,cell*6));d=ImageDraw.Draw(a);w=[]
 for j in range(96):
  c=chr(j+32);d.text((j%16*cell+3,j//16*cell+cell//2),c,font=f,fill='white',anchor='lm')
  w.append(round(f.getlength(c)))
 a.save(f'assets/font{i}.png');Path('assets/font%d.dat'%i).write_bytes(bytes(w))
# Farm provisions, from the same LPC food sheets as the market stalls.
for i,(sheet,u,v,w,h) in enumerate([('fruits-veggies',6,0,1,1),('animal-products',13,25,2,1.35),('fruits-veggies',17,35,1,1)],72):
 a=Image.open(src/(sheet+'.png')).convert('RGBA').crop((u*32,v*32,(u+w)*32,int((v+h)*32)))
 a.crop(a.getbbox()).save(f'assets/icon{i}.png')
