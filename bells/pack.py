import struct,glob,os
# Readers may be capturing previews while a build runs.
temp=f'june.pak.{os.getpid()}.tmp'
with open(temp,'wb') as f:
 for file in sorted(glob.glob('assets/*')):
  name=os.path.basename(file)
  if name in ("face0.png","flame.png","shout.dat","shout.png","fiends.png") or name.endswith((".tex",".bin")) or (name.endswith(".jpg") and not (name.startswith(("leaf","view")) or name=="bg0.jpg")) or name.startswith(("font7","font8","field")) or name in ["smith.png","bread.png","goods.png"]:continue
  # Overlay on the immutable 5.6 pack, including clean restores.
  override=os.path.join('soul',name)
  if name=='ex12.png':file='assets/icon54.png' # legacy slot, never show discarded art
  s=open(override if os.path.isfile(override) else file,'rb').read()
  f.write(struct.pack('24sI',name.encode(),len(s)));f.write(s);f.write(bytes(-len(s)%4))
 from zipfile import ZipFile
 for archive in ('pipeline/ward.zip','pipeline/undertow.zip','pipeline/echoes.zip','pipeline/ensemble.zip'):
  with ZipFile(archive) as arc:
   for name in arc.namelist():
    if name.startswith("ward") or name in {"face%d.png"%k for k in (68,69,70,71,72,73,74)}:continue
    if len(name.encode())>=24:raise ValueError(name)
    s=arc.read(name)
    f.write(struct.pack('24sI',name.encode(),len(s)));f.write(s);f.write(bytes(-len(s)%4))
 with ZipFile('pipeline/shadows/LPC_forest_0.zip') as arc:
  s=arc.read('LPC_forest/forest_tiles.png')
  f.write(struct.pack('24sI',b'reach.png',len(s)));f.write(s);f.write(bytes(-len(s)%4))
 with open("reach/devourer.png","rb") as skull:
  s=skull.read()
  f.write(struct.pack('24sI',b'devourer.png',len(s)));f.write(s);f.write(bytes(-len(s)%4))
 for name in ("june-dialogue.png","june-emotion.png"):
  with open("pipeline/"+name,"rb") as image:s=image.read()
  f.write(struct.pack("24sI",name.encode(),len(s))+s+bytes(-len(s)%4))
 f.write(bytes(28))

os.replace(temp,'june.pak')
