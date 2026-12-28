"""Build each display from a complete furniture sprite and its own trade inventory.
Pass a directory containing the unpacked 5.4.0 assets as the first argument.
"""
from pathlib import Path
from PIL import Image, ImageEnhance, ImageDraw, ImageFilter
import sys
base=Path(sys.argv[1])
dst=Path('assets')
def img(key):
 return Image.open(next(Path('pipeline/sheets').glob(f'{key}-*'))).convert('RGBA')
def crop(k,box):
 a=img(k).crop(box)
 assert a.getbbox()
 return a.crop(a.getbbox())
def tile(k,x,y,w=1,h=1):
 return crop(k,(32*x,32*y,32*(x+w),32*(y+h)))
def goods(i):
 a=Image.open(dst/f'good{(z-14)*64+i:03d}.png').convert('RGBA')
 return a.crop(a.getbbox())
def put(a,x,y,w,h,front=0,foot=0,level=.86):
 if not w:w=round(a.width*h/a.height)
 if not h:h=round(a.height*w/a.width)
 a=a.resize((w,h),0)
 a=ImageEnhance.Brightness(ImageEnhance.Color(a).enhance(.82)).enhance(level)
 l=x-w//2;t=y-h
 assert l>36 and l+w<605 and t>=0 and y<=408,(z,l,t)
 shadow=Image.new('RGBA',a.size,(20,11,26,0))
 shadow.putalpha(a.getchannel('A').point(lambda v:v//2))
 scene.alpha_composite(shadow,(l+2,t+3))
 scene.alpha_composite(a,(l,t))
 if front:depth.paste((0,front//256,front%256),(l,t,l+w,y),a.getchannel('A').point(lambda v:255 if v>80 else 0))
 if foot:ImageDraw.Draw(mask).rectangle((l+2,front-foot,l+w-3,front),255)
def bench(a,x,y,w,h,items,top,shade=.9):
 put(a,x,y,w,h,y,20,shade)
 for i,u,size in items:put(goods(i),x+u,y-top,0,size,y,0,.98)
def hang(a,x,y,w,h,items,top):
 put(a,x,y,w,h)
 for i,u,size in items:put(goods(i),x+u,y-top,0,size)
def bottles(x,y,ids):
 for k,i in enumerate(ids):put(goods(i),x+k*22,y,0,19,0,0,.99)
for z in [4,*range(14,25)]:
 scene=Image.open(base/f'zone{z}.png').convert('RGBA')
 depth=Image.open(base/f'depth{z}.png').convert('RGB')
 mask=Image.open(base/f'solid{z}.png').convert('L')
 if z==4:
  # The west eaves hold June's work clothes. Supper has been cleared off the desk.
  put(tile(14,0,0,1,3),70,123,42,92,123,0,.75)
  put(tile(19,1,1),537,205,25,0,238)
  put(tile(19,1,0),124,250,0,14,282)
 if z==14:
  # Two top shelves of vials are visible above the existing ingredient drawers.
  for x,first in [(109,12),(484,17)]:
   hang(tile(10,4,4,3,1),x,62,113,23,[(first+i,-40+20*i,16) for i in range(5)],11)
  bench(crop(20,(101,113,187,164)),121,310,123,49,[(55,-36,19),(45,0,23),(29,37,24)],31,.72)
 if z==15:
  # Commissions waiting to be collected by the furnace.
  bench(crop(20,(102,114,186,163)),126,232,141,54,[(22,-41,36),(23,-3,34),(25,36,32)],33,.71)
  hang(tile(14,3,6,2,1),521,177,114,45,[(0,-35,21),(3,0,21),(7,35,21)],18)
  put(goods(16),364,189,0,16,222)
 if z==16:
  # Four brooches in a fitted case. Finished pieces in the alcove.
  hang(tile(14,4,4,1,2),317,121,98,62,[(43,-31,20),(45,0,20),(48,32,20)],23)
  put(goods(36),375,194,0,20,222)
  put(goods(38),350,194,0,20,222)
  put(goods(17),508,233,0,25,242)
  put(goods(24),110,135,0,41,199)
 if z==17:
  # Long loaves on the serving board and a second dining table under the stair.
  bench(tile(20,0,7,3,2),123,237,132,68,[(1,-44,15),(6,-17,17),(21,19,18),(36,45,17)],37)
  put(tile(19,2,1),174,208,0,21,237)
  put(tile(19,4,0),164,302,0,23,344)
  put(tile(19,5,0),474,321,0,26,360)
  put(tile(19,4,1),489,321,0,22,360)
  put(goods(41),321,192,0,17,222)
 if z==18:
  # A crossbow and lamellar shields on separate sides of the armourer.
  bench(crop(20,(101,180,187,227)),228,333,94,42,[(5,-16,28),(16,19,26)],23,.69)
  put(goods(29),495,288,0,27,351)
  put(goods(15),545,184,0,36,207)
 if z==19:
  hang(tile(14,2,3,1,3),195,135,52,102,[(49,0,22)],39)
  bottles(177,67,[18,22])
  hang(tile(14,0,3,1,3),489,137,83,108,[(0,-24,18),(3,0,18),(5,23,18)],34)
  bottles(468,68,[21,24,28])
  put(goods(15),338,193,0,22,222)
  put(goods(12),374,193,0,20,222)
 if z==20:
  # Battered workbench for the tools beside the quench trough.
  bench(tile(24,5,0,3,2),119,189,142,53,[(32,-40,29),(37,0,31),(44,41,30)],28,.81)
  put(goods(12),352,188,0,22,222)
  put(goods(10),114,332,0,25,367)
 if z==21:
  # The dyer hangs samples by the swatches. Thread baskets remain unobstructed.
  hang(tile(14,3,0,1,3),133,135,104,84,[(27,-31,33),(28,0,33),(29,32,33)],21)
  put(goods(43),271,192,0,19,222)
  put(goods(42),298,192,0,18,222)
  put(goods(7),511,222,0,30,242)
  put(goods(39),400,311,0,27,354)
 if z==22:
  # A market kitchen, the sideboard separates the tavern from the music corner.
  bench(crop(20,(101,242,187,288)),474,258,104,58,[(59,-29,17),(11,0,23),(12,34,25)],34)
  put(tile(19,0,0),165,350,0,19,378)
  put(tile(19,5,2),133,351,0,19,378)
  put(tile(19,4,2),197,351,0,19,378)
  put(tile(11,9,40,1,1),290,119,59,71)
  put(goods(45),343,194,0,18,222)
 if z==23:
  # Loose bows are tied to the backing. Helmets, rather than blades, sit upright.
  bench(tile(24,8,0,3,2),504,211,137,53,[(22,-41,29),(25,0,27),(28,40,30)],31,.8)
  put(goods(1),90,333,0,39,365)
  put(goods(4),149,324,0,34,365)
  put(goods(17),239,198,0,24,222)
 if z==24:
  put(tile(14,1,3,1,3),304,131,83,110,131,0)
  put(tile(19,2,1),376,165,0,23,190)
 scene.convert('RGB').save(dst/f'zone{z}.png')
 mask.save(dst/f'solid{z}.png')
 depth.save(dst/f'depth{z}.png')
