"""Rebuild the two graded outdoor sources. Supply the original LPC raw/ref workspace."""
from pathlib import Path
import os,sys
p=Path(__file__).resolve().parents[1]
os.chdir(sys.argv[1])
import maps
def write(i,b):
 maps.Image.fromarray(b.clip(0,255).astype('uint8')).save(p/f'assets/field{i}.png')
maps.finish=write
maps.forest()
maps.village()
