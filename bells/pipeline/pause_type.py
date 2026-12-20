"""Bake pause lettering from the bundled OFL faces using the engine's glyph layout."""
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
for index,(name,size) in enumerate([('spectral',33),('cinzel',35),('spectral',24),('spectral',20),('spectral',28)],14):
    face=ImageFont.truetype('tools/art/'+name+'.ttf',size)
    cell=58
    sheet=Image.new('RGBA',(16*cell,6*cell))
    pen=ImageDraw.Draw(sheet)
    widths=[]
    for j in range(96):
        letter=chr(32+j)
        # The baseline stays fixed when moving between capitals and mixed case.
        pen.text((j%16*cell+3,j//16*cell+cell//2+round(.33*size)),letter,font=face,anchor='ls',fill='white')
        widths.append(round(face.getlength(letter)))
    sheet.save('assets/font%d.png'%index)
    Path('assets/font%d.dat'%index).write_bytes(bytes(widths))
Path('assets/pause-licenses.txt').write_text('\n\n'.join(Path('tools/art',f).read_text() for f in ('OFL.txt','Spectral-OFL.txt')))
