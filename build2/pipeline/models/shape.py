import numpy as np,io,zipfile,json,os,glob,struct,functools,re,zlib,math
from PIL import Image
from collections import defaultdict
cache=functools.lru_cache(None)
packs={};files={}
for n in glob.glob("*.names"):
 z=zipfile.ZipFile(n.replace('.names','.zip'));packs[n[:-6]]=z
 for a in z.namelist():
  if a.endswith('.obj'):files[a.split('/')[-1][:-4]]=(z,a)
def obj(text,base=False):
 v=[];uv=[];ind=[];groups=defaultdict(set);g=''
 for l in text.splitlines():
  if l.startswith('v '):v.append(l.split()[1:4])
  if l.startswith('vt '):uv.append(l.split()[1:3])
  if l.startswith('g '):g=l.split()[1]
  if l.startswith('f '):
   if base and g!='body':
    if g.startswith('joint'):groups[g[6:]].update([int(a.split('/')[0])-1 for a in l.split()[1:]])
    continue
   ids=[]
   for a in l.split()[1:]:
    b=a.split('/');ids.append((int(b[0])-1,int(b[1])-1 if len(b)>1 and b[1] else 0))
   for j in range(2,len(ids)):ind.extend([ids[0],ids[j-1],ids[j]])
 ind=np.array(ind).reshape(-1,3,2)
 return np.array(v,float),np.array(uv or [(0,0)],float),ind[:,:,0],ind[:,:,1],groups
V,T,F,I,G=obj(open("base.obj").read(),True)
weights=np.zeros((len(V),13))
# axes front Z, vertical Y. Bones in bind pose
jointnames='pelvis head jaw l-shoulder l-elbow r-shoulder r-elbow l-upper-leg l-knee r-upper-leg r-knee l-hand r-hand'.split()
def bone(n):
 s=int(n.endswith('.R'))
 if n.startswith('upperarm'):return 3+2*s
 if n.startswith(('lowerarm','wrist','metacarp','finger')):return 4+2*s
 if n.startswith('upperleg'):return 7+2*s
 if n.startswith(('lowerleg','toe','foot')):return 8+2*s
 if n=='jaw':return 2
 if n.startswith(('spine','pelvis','root','shoulder','breast','clavicle','neck01')):return 0
 return 1
for n,vs in json.load(open("rig"))["weights"].items():
 b=bone(n)
 for u,k in vs:weights[u,b]+=k
def norm(w):return w/np.maximum(.00001,w.sum(axis=1,keepdims=True))
weights=norm(weights)
@cache
def delta(name):
 d=np.zeros_like(V);
 if 'averagemuscle-averageweight' in name:return d
 v=np.loadtxt(name+'.target');d[v[:,0].astype(int)]=v[:,1:];return d
blink=delta('eye-left-closure')+delta('eye-right-closure')
def person(gender,age,ancestry,mass,shape):
 x=V.copy()
 for s,t in [('old',age),('young',1-age)]:
  for k,c in zip(['caucasian','african','asian'],ancestry):x+=t*c*delta(k+'-'+gender+'-'+s)
  for j,c in zip(['averagemuscle-averageweight','averagemuscle-maxweight','maxmuscle-averageweight'],[1-abs(mass),max(mass,0),max(-mass,0)]):
   x+=t*c*delta('universal-'+gender+'-'+s+'-'+j)
 for n,c in shape.items():x+=delta(n)*c
 return x
def joints(x):return np.array([x[list(G[k])].mean(0) for k in jointnames])
@cache
def clothing(n):
 z,path=files[n];folder=path[:path.rfind('/')+1]
 names=[k for k in z.namelist() if k.startswith(folder)]
 cfg=next(q for q in names if q.endswith(('.mhclo','.proxy')))
 info=z.read(cfg).decode(errors='ignore')
 def scales(x):
  return [abs(x[int(a),i]-x[int(b),i])/float(c)for i,s in enumerate('xyz') for a,b,c in re.findall(s+r'_scale\s+(\d+)\s+(\d+)\s+([\d.]+)',info)]
 m=next((q for q in names if q.endswith('.mhmat')),None)
 txt=z.read(m).decode(errors='ignore') if m else ''
 diff=re.findall('diffuseTexture\\s+([^\\n\\r]+)',txt)
 tex=next((k for k in names if diff and k.lower().endswith(diff[0].strip().split('/')[-1].lower())),None)
 if not tex:tex=next((k for k in names if k.endswith('.png') and not re.search('bump|disp|norm|rough|spec',k,re.I)),None)
 v,uv,f,i,_=obj(z.read(path).decode(errors='ignore'))
 clean=re.split(r'\nverts(?:\s+0)?\s*\n',info,1)[1]
 data=[]
 for l in clean.splitlines():
  l=l.strip()
  if l and l[0].isdigit():
   q=l.split()
   if len(q)==1:q=q*3+[1,0,0,0,0,0]
   if len(q)==6:q+=list([0,0,0])
   data.append(q[:9])
  if len(data)==len(v):break
 p=np.array(data,float)
 idx=p[:,:3].astype(int);b=p[:,3:6];w=norm((weights[idx]*b[:,:,None]).sum(1).clip(0,1))
 def fit(x):
  s=scales(x)
  return (x[idx]*b[:,:,None]).sum(1)+p[:,6:9]*(s if len(s)==3 else 1)
 return fit,uv,f,i,w,(z,tex) if tex else None
if __name__=='__main__':
 x=person('male',.1,[.9,.05,.05],-.55,{})
 print(V.shape,F.shape,x[F].min((0,1)),x[F].max((0,1)))
 print(list(zip(jointnames,np.round(joints(x),2))))
 for n in ('tunicviking Monks_Robe Monks_Hood Monks_Hood_Down pantsviking warrior_helmet warrior_helmet_02 corinthian_helmet scruffy_beard beardviking hair_01 hair_04 hair_08 long_alpha7 curly elvs_dragonwing1 minotaur_horns mycenaean_tunic'.split()):
  try:
   f,t,i,j,w,m=clothing(n);v=f(x);print(n,len(v),len(i),np.round(v.min(0),2),np.round(v.max(0),2),m and m[1].split('/')[-1])
  except Exception as e:print(n,e)

