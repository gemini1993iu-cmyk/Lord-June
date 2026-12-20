import numpy as np,struct,json,shutil
files=['gothic_statue','kite_shield','ornate_medieval_dagger','large_castle_door','brass_candleholders']
out=open('assets/relics.bin','wb')
tx=[]
for i,f in enumerate(files):
 j=json.load(open('raw/'+f+'.gltf'));data=open('raw/'+f+'.bin','rb').read()
 def acc(idx):
  a=j['accessors'][idx];v=j['bufferViews'][a['bufferView']]
  return np.frombuffer(data,{5123:'u2',5125:'u4',5126:'f4'}[a['componentType']],offset=v.get('byteOffset',0)+a.get('byteOffset',0),count=a['count']*{'VEC3':3,'SCALAR':1,'VEC2':2}[a['type']]).reshape(a['count'],-1)
 for n in j['nodes']:
  for p in j['meshes'][n['mesh']]['primitives']:
   m=j['materials'][p['material']]
   t=j['images'][j['textures'][m['pbrMetallicRoughness']['baseColorTexture']['index']]['source']]['uri'].split('/')[-1]
   if t not in tx:
    print(len(tx),t);shutil.copyfile('raw/'+t,'assets/t'+str(len(tx))+'.jpg');tx.append(t)
   vertices=np.column_stack([acc(p['attributes'][a]) for a in ['POSITION','NORMAL','TEXCOORD_0']])
   vertices[:,:3]+=n.get('translation',[0,0,0])
   print(i,n['mesh'],np.round(vertices[:,:3].min(0),3),np.round(vertices[:,:3].max(0),3))
   idx=acc(p['indices']).astype('u4')
   out.write(struct.pack('iiiii',i,n['mesh'],tx.index(t),len(vertices),len(idx)//3));out.write(vertices.astype('f4').tobytes());out.write(idx.tobytes())
out.write(struct.pack('i',-1))

