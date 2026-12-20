from PIL import Image,ImageDraw,ImageFont,ImageFilter
import numpy as np
for j,(font,size,cell) in enumerate([('spectral',20,32),('spectral',25,40),('cinzel',18,30),('cinzel',30,46),('cinzel',47,66),('cinzel',84,120),('spectral',29,44)]):
 f=ImageFont.truetype('raw/'+font+'.ttf',size)
 if font=='cinzel':f.set_variation_by_axes([615])
 im=Image.new('RGBA',(cell*16,cell*6));d=ImageDraw.Draw(im);widths=[]
 for i in range(96):
  ch=chr(i+32)
  d.text((i%16*cell+3,i//16*cell+cell//2),ch,font=f,fill='white',anchor='lm')
  widths.append(round(f.getlength(ch))+(1 if font=='cinzel' else 0))
 im.save(f'assets/font{j}.png');open(f'assets/font{j}.dat','wb').write(bytes(widths))
