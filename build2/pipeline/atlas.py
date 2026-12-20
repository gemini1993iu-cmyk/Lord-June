from PIL import Image,ImageDraw,ImageFont
import glob,sys
dct={'building':'ref/lpc-rev*/lpc*buildings.png','terr':'ref/lpc-ter*/l*/terrain-v7.png','summer':'ref/lpc-rev*/lpc*summer.png','tree':'ref/tree/l*/trees-green.png','flower':'ref/lpc-flo*/l*/plants.png','farm':'ref/lpc-farm/l*/barn.png','mount':'ref/mount*/s*/mountains-v6.png','fence':'ref/dec*/d*/fence_medieval.png','dec':'ref/dec*/d*/decorations-medieval.png','castle':'raw/castle8dark.png','lights':'raw/lights_0.png','ct':'raw/castle_2.png','well':'raw/lpc-well.png','hall':'raw/castle9.png','cliff':'raw/cave-opening.png'}
dct.update(inside="tiles/LPC_city_inside/city_inside.png",house="tiles/LPC_house_interior/interior.png",outside="tiles/LPC_city_outside/city_outside.png",smith="tiles/lpc-revised-blacksmith.png")
def im(k):return Image.open(glob.glob(dct.get(k,k))[0]).convert('RGBA')
if __name__=='__main__':
 for arg in sys.argv[1:]:
  p,*c=arg.split(',');x,y,w,h,r=([int(i) for i in c]+[0,0,40,34,24])[:5] if not c else [int(i) for i in c]
  a=im(p)
  w=min(w,a.width//32-x);h=min(h,a.height//32-y)
  a=a.crop((x*32,y*32,(x+w)*32,(y+h)*32)).resize((w*r,h*r),0)
  b=Image.new('RGB',(a.width+20,a.height+18),(65,72,86));b.paste(a,(20,18),a);d=ImageDraw.Draw(b,'RGBA')
  for i in range(w):
   d.text((20+r*i,2),str(i+x));d.line((20+r*i,18,20+r*i,b.height),(255,255,255,48))
  for i in range(h):
   d.text((1,18+r*i),str(i+y));d.line((20,18+r*i,b.width,18+r*i),(255,255,255,48))
  b.save(p+'P.png')
