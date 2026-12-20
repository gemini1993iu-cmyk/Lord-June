import struct,glob,os,math
from PIL import Image,ImageFont,ImageDraw
import numpy as np, trimesh as tm
from math import *
def geometry(name,tris,cols):
 T=np.asarray(tris);cl=np.clip(np.asarray(cols),0,255).astype(int)
 with open('assets/'+name+'.mesh','wb') as f:
  for p,c in zip(T,cl):
   f.write(struct.pack('<9fI',*p.flatten(),int(c[0])*65536+int(c[1])*256+int(c[2])))
for n in ['ppt','ppc','d2','d3','ppd','cottage3','windmill1','villager0','mountain2','skeleton0']:
 m=tm.load('raw/'+n+'.glb')
 t=[];colors=[]
 for k in m.graph.nodes_geometry:
  transform,j=m.graph[k]
  g=m.geometry[j];vis=g.visual;mat=vis.material
  points=tm.transform_points(g.vertices,transform)
  f=g.faces;tri=points[f]
  t.extend(tri)
  if mat.baseColorTexture is not None:
   uv=vis.uv[f].mean(axis=1)
   im=np.asarray(mat.baseColorTexture.convert('RGB'))
   c=im[((1-uv[:,1])*len(im)).astype(int)%len(im),(uv[:,0]*im.shape[1]).astype(int)%im.shape[1]].astype(float)
  else:
   c=np.array([255.]*3 if mat.baseColorFactor is None else mat.baseColorFactor[:3])
   c=np.tile((c/255.)**.52*255,(len(f),1))
  colors.extend(c)
 t=np.array(t);t-=[m.centroid[0],m.bounds[0][1],m.centroid[2]];t/=m.extents[1]
 print(n,t.min(axis=(0,1)).round(2),t.max(axis=(0,1)).round(2),np.mean(colors,axis=0).round())
 geometry(n,t,colors)
tr=[];cl=[]
def tri(p,q,r,c):
 tr.append([p,q,r]);cl.append(bytes.fromhex(c) if False else tuple(bytes.fromhex(c)))
def rings(cx,cz,rads,colors,N=14,s=1):
 for j,(h,r) in enumerate(rads[:-1]):
  H,R=rads[j+1]
  for i in range(N):
   def pt(l,y,z):return (cx+cos(l*2*pi/N)*z,y,cz+sin(l*2*pi/N)*z*s)
   a,b,c,d=pt(i,h,r),pt(i+1,h,r),pt(i+1,H,R),pt(i,H,R)
   tri(a,b,c,colors[j]);tri(a,c,d,colors[j])
rings(0,0,[(0,.28),(.04,.27),(.5,.095),(.53,.10),(.68,.16),(.72,.05)],['f5bb48','e6f6ee','faa944','3eb0ac','ffe5a4'])
rings(0,0,[(.674,.094),(.8,.139),(.915,.05),(.935,0)],['e3935a','ffe099','fff7de'])
rings(0,.08,[(.699,.025),(.78,.096),(.839,.09),(.86,.015)],['d69e61','ffe0af','fbd695'])
for s in [-1,1]:
 rings(.047*s,.16,[(.767,.012),(.797,.012)],['382747'])
 for y in range(6):
  v=.53-y*.024
  tip=(s*(.64-y*.042),1.11-y*.145,-.08)
  a=(s*.04,v,-.09);b=(tip[0]*.8,tip[1]-.13,-.16);c=(tip[0]*.74,tip[1]-.062,.005)
  for p,q,r,col in [(a,b,c,'f9ecc8'),(tip,b,c,'fff8da'),(a,c,tip,'ffe597'),(a,b,tip,'f1ba53')]:tri(p,q,r,col)
 for u,v,t,c in [((.1,.68),(.29,.53),.053,'e6f6ea'),((.28,.54),(.46,.69),.035,'f4ce8a')]:
  X,Y=u;U,V=v
  for i in range(6):
   def point(x,y,k):return (s*x,y+cos(k*pi/3)*t,.07+sin(k*pi/3)*t)
   a,b,d,e=point(X,Y,i),point(U,V,i),point(U,V,i+1),point(X,Y,i+1)
   tri(a,b,d,c);tri(a,d,e,c)
for i in range(48):
 def halo(j,r):return(cos(j*pi/24)*r,.81+sin(j*pi/24)*r,-.18)
 tri(halo(i,.235),halo(i,.255),halo(i+1,.255),'ffb533');tri(halo(i,.235),halo(i+1,.255),halo(i+1,.235),'ffed73')
geometry('omnia',tr,cl)
for j,(font,size,cell) in enumerate([('j10',24,32),('j10',32,40),('alm',26,36),('j',54,72),('alm',19,28),('j',77,100),('alm',34,45)]):
 f=ImageFont.truetype('raw/'+font+'.ttf',size)
 im=Image.new('RGBA',(cell*16,cell*6));d=ImageDraw.Draw(im)
 widths=[]
 for i in range(96):
  ch=chr(i+32)
  d.text((i%16*cell+3,i//16*cell+cell//2),ch,font=f,fill='white',anchor='lm')
  widths.append(round(f.getlength(ch)))
 im.save(f'assets/font{j}.png');open(f'assets/font{j}.dat','wb').write(bytes(widths))
for i,n in enumerate(['alm','j','j10']):open('assets/license'+str(i)+'.txt','wb').write(open('raw/'+n+'lic','rb').read())

