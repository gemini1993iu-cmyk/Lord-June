from PIL import Image,ImageFont,ImageDraw
from pathlib import Path
src=Path("pipeline/field")
for i in range(33,72):
 a=Image.open(src/f'piece{i}.png').convert('RGBA')
 a=a.crop(a.getbbox());a.save(f'assets/icon{i}.png')
 if i in (35,36,42,43,44,45,46,47,59,60,61,62,63,64):
  a=a.rotate(45,expand=True)
  a.crop(a.getbbox()).save(f'assets/grip{i}.png')
for i,size in enumerate((23,31,44),11):
 f=ImageFont.truetype(src/'jersey10.ttf',size)
 cell=58;a=Image.new('RGBA',(cell*16,cell*6));d=ImageDraw.Draw(a);w=[]
 for j in range(96):
  c=chr(j+32);d.text((j%16*cell+3,j//16*cell+cell//2),c,font=f,fill='white',anchor='lm')
  w.append(round(f.getlength(c)))
 a.save(f'assets/font{i}.png');Path('assets/font%d.dat'%i).write_bytes(bytes(w))
