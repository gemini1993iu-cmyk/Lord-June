import struct,glob,os,re
with open('june.pak','wb') as f:
 for file in sorted(glob.glob('assets/*')):
  name=os.path.basename(file)
  if re.match(r'(bg\d+|t\d+|c\d+|fp\d+|zp\d+|rider|fiend|people|steel|extras)\.',name) or name=='relics.bin':continue
  s=open(file,'rb').read()
  f.write(struct.pack('24sI',name.encode(),len(s)));f.write(s);f.write(bytes(-len(s)%4))
 f.write(bytes(28))
