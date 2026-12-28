import struct,glob,os
with open('june.pak','wb') as f:
 for file in sorted(glob.glob('assets/*')):
  name=os.path.basename(file)
  if name in ("flame.png","shout.dat","shout.png","fiends.png") or name.endswith((".tex",".bin")) or (name.endswith(".jpg") and not (name.startswith(("leaf","view")) or name=="bg0.jpg")) or name.startswith(("font7","font8","field")) or name in ["smith.png","bread.png","goods.png"]:continue
  # Overlay on the immutable 5.6 pack, including clean restores.
  override=os.path.join('soul',name)
  if name=='ex12.png':file='assets/icon54.png' # legacy slot, never show discarded art
  s=open(override if os.path.isfile(override) else file,'rb').read()
  f.write(struct.pack('24sI',name.encode(),len(s)));f.write(s);f.write(bytes(-len(s)%4))
 f.write(bytes(28))
