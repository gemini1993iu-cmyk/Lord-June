"""Run with Bleed's cart_isometric_0.zip. See notes/BUILD2110.md."""
from pathlib import Path
from PIL import Image, ImageEnhance
from zipfile import ZipFile
import sys
with ZipFile(sys.argv[1]) as src:
 for i in (3,6,10,13,14):
  a=Image.open(src.open('cart_%d0000.png'%i)).convert('RGBA')
  a=a.crop(a.getbbox())
  # Resolve the carved spokes and harness before reducing to the local pixel grid.
  a=a.resize((98,round(98*a.height/a.width)),Image.Resampling.LANCZOS)
  mask=a.getchannel('A').point(lambda x:255 if x>=108 else 0)
  a=ImageEnhance.Color(a).enhance(1.43).convert('RGB').quantize(40,dither=Image.Dither.NONE).convert('RGBA')
  a.putalpha(mask)
  a.crop(a.getbbox()).save(Path(__file__).parent/('wain%d.png'%i))
