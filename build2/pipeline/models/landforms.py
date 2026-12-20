# Additional CC0 glTF props, converted to the native static mesh stream.
def scenery(trimesh,texture,push,np,Image):
 for i in range(4):
  a=trimesh.load('valley%d.glb'%i)
  for n,node in enumerate(a.graph.nodes_geometry):
   m,k=a.graph[node];g=a.geometry[k];v=trimesh.transform_points(g.vertices,m)
   c=g.visual.material;im=c.baseColorTexture
   if im is None:
    col=tuple((255*(c.baseColorFactor[:3]/255.)**.46).astype(int))
    im=Image.new('RGB',(4,4),col)
   tx=texture('land'+str(i)+'-'+str(n),im,0)
   uv=g.visual.uv if g.visual.uv is not None else np.zeros((len(v),2))
   if i==1 and k.endswith('_4'):continue
   push(54+i,6 if i==0 else 0,tx,'f8b74e',v,uv,g.faces,g.faces)
