from PIL import Image,ImageFont,ImageDraw
from pathlib import Path
# Use block lettering at a two-pixel grid for dialogue and the smaller answers.
for i,size in enumerate((14,16),7):
 f=ImageFont.truetype('Jersey10.ttf',size)
 c=24
 im=Image.new('RGBA',(c*16,c*6));d=ImageDraw.Draw(im);w=[]
 for j in range(96):
  ch=chr(32+j);x=j%16*c;y=j//16*c
  d.text((x+2,y+c//2-1),ch,font=f,anchor='lm',fill='white')
  w.append(2*round(f.getlength(ch)))
 im.putalpha(im.getchannel(3).point(lambda x:255 if x>92 else 0))
 im.resize((im.width*2,im.height*2),0).save(f'assets/font{i}.png')
 Path('assets/font%d.dat'%i).write_bytes(bytes(w))
