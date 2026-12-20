from shape import *
import trimesh
dest='../assets/'
# casting, facial presets, skins, costumes
cast={
 0:('m',.14,0,-.74,1,'186368','66341f','tunicviking Monks_Hood_Off hair_03 scruffy_beard'),
 1:('m',.89,0,-.14,2,'821f31','eee4c4','tunicviking Monks_Hood_Off short02 elvs_beard1_longscruffy3 moustacheviking warrior_helmet'),
 2:('m',.59,0,1,3,'b57834','703c21','tunicviking short01 full_beard moustacheviking'),
 3:('m',.66,0,-.91,4,'304572','867263','tunicviking hair_08 beardviking'),
 4:('f',.07,0,0,5,'9e3d3b','8e4b23','mycenaean_tunic hair_07'),
 5:('f',.93,0,.21,6,'366758','cbc1a6','Monks_Robe wig_bun_blonde'),
 6:('m',.21,0,-.4,7,'812833','362926','Monks_Robe Monks_Hood scruffy_beard'),
 7:('m',.33,2,-.47,8,'334c85','212023','tunicviking short04 corinthian_helmet'),
 8:('m',.35,0,-.2,9,'59764a','61371d','tunicviking short02 full_beard'),
 16:('m',0,0,0,10,'9a3944','402821','tunicviking short02'),
 17:('m',.84,0,.12,11,'604444','d5c2ac','Monks_Robe Monks_Hood_Off short03 elvs_beard1_longscruffy3'),
 18:('f',.17,0,0,12,'365386','432622','Monks_Robe Monks_Hood'),
 19:('f',.5,0,.49,13,'7b8244','392523','mycenaean_tunic wig_bun_blonde'),
 20:('m',.45,1,-.8,14,'87503d','261d20','tunicviking afro01 full_beard'),
 21:('m',.17,2,0,15,'684780','331b19','tunicviking short02'),
 22:('m',.54,0,-.57,16,'8b2830','80381a','tunicviking beard_sigmund short04 corinthian_helmet'),
 23:('m',.27,0,-.66,17,'8b2830','a05d36','tunicviking beardviking short02'),
 24:('f',.05,0,0,18,'663878','c78c4b','mycenaean_tunic curly'),
 25:('m',.62,2,.25,19,'465774','aa9a8c','tunicviking short01 full_beard'),
 26:('m',0,1,-.2,20,'335849','271a17','tunicviking Monks_Hood_Off short04'),
 27:('f',.02,0,-.43,21,'e6cc87','f6d993','mycenaean_tunic long2_alpha7 warrior_helmet'),
 28:('m',.46,0,-1,22,'4e1823','160e1c','tunicviking minotaur_horns elvs_dragonwing1 warrior_helmet_02'),
 29:('m',.6,0,-.9,23,'412337','15101a','tunicviking warrior_helmet_02')}
textures=[]
def texture(name,a,mode):
 if name in textures:return textures.index(name)
 i=len(textures);textures.append(name)
 if isinstance(a,tuple):
  z,path=a
  a=Image.open(io.BytesIO(z.read(path)))
 if a is None:a=Image.new('RGB',(4,4), '#c7ab8d')
 mx=1024 if mode==1 else 512 if mode in (3,4,5,6,7) else 256
 a=a.convert("RGBA");a.thumbnail((mx,mx),Image.Resampling.LANCZOS)
 if a.getchannel(3).getextrema()[0]!=255:
  a.save(dest+f'ma{i}.tex',format='PNG')
 else:a.convert("RGB").save(dest+f'ma{i}.tex',format='JPEG',quality=94)
 return i
pieces=[]
def push(id,mat,tex,col,x,t,faces,uv,w=None,blink=None):
 if w is None:
  w=np.zeros((len(x),13));w[:,0]=1
 if blink is None:blink=np.zeros_like(x)
 d=np.zeros(x.shape);q=x[faces]
 norm=np.cross(q[:,1]-q[:,0],q[:,2]-q[:,0]);norm/=np.maximum(1e-7,np.linalg.norm(norm,axis=1)[:,None])
 for k in range(3):np.add.at(d,faces[:,k],norm)
 d/=np.maximum(.000001,np.linalg.norm(d,axis=1)[:,None])
 which,ind=np.unique((faces.astype('int64')*1000000+uv).flatten(),return_inverse=True)
 v=which//1000000;u=which%1000000
 assert len(v)<65535
 joints=np.argsort(-w[v],axis=1)[:,:2];ws=np.take_along_axis(w[v],joints,axis=1)
 pct=ws[:,1]/np.maximum(.00001,ws.sum(1))
 out=np.empty(len(v),np.dtype("3i2,2u2,3i1,3u1,3i1,u1"))
 out['f0']=np.round(x[v]*1500);out['f1']=np.round(np.clip(t[u],0,1)*65535);out['f2']=np.round(d[v]*127);out['f3']=np.column_stack([joints,np.round(pct*255)])
 out['f4']=np.clip(np.round(blink[v]*385),-127,127);out['f5']=0
 p=struct.pack('6i',id,mat,tex,int(col,16),len(out),len(ind)//3)+out.tobytes()+ind.astype('u2').tobytes()
 pieces.append(p+bytes((-len(p))%4))
def actor(id):
 g,age,r,mass,l,dye,hair,clothes=cast[id];sex='female' if g=='f' else 'male'
 shape={}
 def add(n,k):shape[n]=k
 if g=='m':
  add('chin-width-incr',.65 if id in [0,2,3,22,28]else .2);add('eyebrows-trans-down',.32)
  if id in (0,3,8,26,28):add("head-square",.53);add("chin-prominent-incr",.38)
  if id in [1,17,23,28]:add("nose-hump-incr",.62);add("head-diamond",.5)
  if id in [2,25,20]:add('nose-scale-horiz-incr',.44)
 if id in [4,18,21]:add("head-triangular",.47)
 if id in [16,4,24]:add('mouth-angles-up',.26)
 if id in [22,28,6,3]:add('eyebrows-angle-down',.55)
 if id in [2,5,19]:add('mouth-laugh-lines-in',.61);add('head-round',.49)
 if id==2:add('head-fat-incr',1.0);add('mouth-angles-down',.41)
 if id in [5,17,1]:add('head-age-incr',.34)
 for side in ('l','r'):
  if id in [1,4,8,17,20,27,28]:add(side+'-cheek-bones-incr',.47)
  if id==2:add(side+'-cheek-volume-incr',.73)
 x=person(sex,age,[[.94,.03,.03],[.08,.9,.02],[.1,.03,.87]][r],mass,shape)
 j=joints(x)
 # put all characters on a common ground plane
 ground=x[F].min((0,1))[1]
 def offset(v):
  u=v-[0,ground,0]
  if id==2:
   u=u.copy();k=np.exp(-((v[:,1]-3)/2.7)**2)
   u[:,2]+=k*.68*np.maximum(v[:,2],0)
   u[:,0]*=1+.28*k
  return u
 sk=('young' if age<.31 else 'old' if age>.72 else 'middleage')+'_'+['caucasian','african','asian'][r]+'_'+sex
 z=packs['makehuman_system_assets'];tex=texture(sk,(z,next(p for p in z.namelist() if p.startswith('skins/'+sk+'/') and p.endswith('.png'))),1)
 w=weights.copy()
 w[x[:,1]>j[1,1]-.66]=np.eye(13)[1]
 jaw=x[list(G['mouth'])].mean(0);jawweight=((jaw[1]-x[:,1])/.095+.1).clip(0,1)*((x[:,2]-jaw[2]+.49)/.34).clip(0,1)*((x[:,1]-jaw[1]+.53)/.18).clip(0,1)
 w*=1-jawweight[:,None];w[:,2]+=jawweight
 mask=(x[:,1]>j[1,1]-1.52)|(np.abs(x[:,0])>np.abs(j[4,0])-.28)
 if 'mycenaean' in clothes:mask|=(np.abs(x[:,0])>np.abs(j[4,0])-.45)
 ok=np.any(mask[F],1)
 push(id,1,tex,('683344' if id in [28,29]else 'fff9ee'),offset(x),T,F[ok],I[ok],w,blink)
 items=['low-poly','eyebrow00'+str(1+l%8)]+clothes.split()
 if not 'Monks_Robe' in items:items+=['pantsviking']
 items+=['bootsviking']
 if id in [0,3,7,22,23,28,29]:items+=['MC-SciFi-Armor_Jupiter7']
 if id==27:items+=['dress_long_fluted_skirt']
 for n in items:
  f,t,h,q,bw,img=clothing(n);v=f(x);b=bw.copy()
  mat=0;col='ffffff'
  if n=='MC-SciFi-Armor_Jupiter7':
   # use the breastplate, bracers and pauldrons
   use=np.all(v[h,1]>j[0,1]+.21,axis=1) & (np.max(abs(v[h,0]),axis=1)<3.45)
   h=h[use];q=q[use]
   v[:,0]*=1.035;v[:,2]*=1.16;v[:,2]+=.054
   v[:,1]+=.071
   mat=6;col={0:'5499ab',1:'d19845',3:'7285ae',7:'7785a6',22:'b5844c',23:'9a7670',27:'dfad43',28:'533043',29:'624652'}[id]
  elif n=='dress_long_fluted_skirt':
   use=np.all(v[h,1]<j[0,1]+2.54,axis=1)
   h=h[use];q=q[use];v[:,0]*=1.13;v[:,2]*=1.18
   mat=5;col='efe0ac'
  elif n=='low-poly':mat=2;img=(z,'eyes/materials/'+('ice'if id in [0,27,28]else 'brown')+'_eye.png')
  elif n.startswith('elvs_beard') or n.startswith('eyebrow') or n in clothes.split() and not n.startswith(('Monks','tunic','mycenaean','warrior','corinthian','minotaur','elvs_')):mat=3;col=hair
  elif n in ('tunicviking','mycenaean_tunic','Monks_Robe'):mat=4;col=dye
  elif n.startswith('Monks_Hood'):mat=5;col='1a99a4' if id==0 else 'dcbc7e' if id==1 else 'd6c6a7' if id==18 else dye
  elif n in ['pantsviking','bootsviking']:mat=4;col='322f41' if n.startswith('pants')else '5b392d'
  elif n.startswith('elvs'):mat=8;col='9e2432'
  else:mat=6;col='e9ad4f' if id in [1,27,22] else '353043' if id>=28 else 'a2b7c6'
  if mat in (2,3,6) and not n.startswith('MC-') or n=='Monks_Hood':
   b[:]=np.eye(13)[1]
   if n.startswith(('long','braid','curly')):b[v[:,1]<j[1,1]-1.45]=np.eye(13)[0]
  if n=='Monks_Hood_Off':b[:]=np.eye(13)[0];v[:,0]*=1.49;v[:,2]=v[:,2]*1.14+.25
  if n=='low-poly':
   v[:,2]+=.017
  if n=='warrior_helmet':
   v[:,0]*=1.14;v[:,1]=j[1,1]+(v[:,1]-j[1,1])*1.23+.19
  if n in ('elvs_beard1_longscruffy3','moustacheviking') and id==1:
   v[:,1]-=np.maximum(j[1,1]-.42-v[:,1],0)*.64;v[:,0]*=1.1;v[:,2]+=.1
  if n=='hair_03' and id==0:v[:,1]+=.16
  if n=='short01' and id==2:v[:,1]+=.04;v[:,2]-=.05
  if n=='corinthian_helmet':
   # lift the visor clear of the eyes
   v[:,1]+=.31
   v[:,0]*=1.06
  if n=='warrior_helmet' and id==1:v[:,1]+=.05
  if n=='elvs_dragonwing1':b[:]=np.eye(13)[0]
  if n=='short02' and id==16:v[:,1]+=.1
  if n=='tunicviking' and id in [0,3,7,22,23,28,29]:v[:,2]-=.15*np.exp(-((v[:,1]-j[0,1]-3.1)/1.7)**2)*(abs(v[:,0])<2.48)
  if n=='short03':v[:,1]+=.1
  if n=='moustacheviking' and id==2:v[:,0]*=1.27;v[:,2]+=.06
  if n=='bootsviking':v[:,1]+=.08
  tx=texture(n+(str(id==0 or id in (27,28)) if mat==2 else ''),img,mat)
  push(id,mat,tx,col,offset(v),t,h,q,b)
 # Fit the upper panel of a second dyed tunic as a two-tone shoulder mantle.
 if id not in (6,28,29,18):
  fit,t,h,q,bw,img=clothing('tunicviking')
  v=fit(x)
  d=v[:,1]-j[3,1]
  hem=d+.43+.32*np.abs(v[:,0])-.64*np.maximum(v[:,2]-.25,0)
  use=(hem[h].mean(1)>0)&(np.abs(v[h,0]).max(1)<3.28)
  v[:,0]*=1.12;v[:,2]=(v[:,2]-.16)*1.47+.29;v[:,1]+= .17
  v[:,2]+=.11*np.clip(v[:,2],0,1)
  tone={0:'118e8e',1:'9c183b',2:'23615e',3:'193968',4:'e4c485',5:'f5dfbb',7:'1d477b',8:'834d33',16:'d79d50',17:'744333',19:'f6cd8a',20:'64331f',21:'d89051',22:'883b2a',23:'8a3235',24:'391c4d',25:'5e5743',26:'1a747f',27:'fff6cf'}[id]
  low=use&(hem[h].mean(1)<.23)
  for filt,mat,col in [(low,6,'eda84f'),(use&~low,5,tone)]:
   if filt.any():push(id,mat,texture('tunicviking',img,4),col,offset(v),t,h[filt],q[filt],bw)
 return offset(j)
props="sword_1handed shield_badge_color staff building_home_A_blue building_watermill_blue building_castle_blue building_church_blue tree_single_A tree_single_B mountain_B floor_tile_large wall wall_arched wall_broken pillar_decorated banner_patternA_blue banner_patternA_red building_tower_A_blue building_bridge_A rock_single_C floor_tile_small_broken_A".split()
def prop(n,id):
 path=next(iter(glob.glob(n+'.gltf*')));a=trimesh.load(path,force='mesh',process=False)
 im=a.visual.material.baseColorTexture
 tx=texture('prop'+str(id),im,0)
 push(id,0,tx,'ffffff',a.vertices,a.visual.uv,a.faces,a.faces)
def portal():
 a=open('../assets/relics.bin','rb').read();k=0
 tx=texture('gate',Image.open('../assets/t4.jpg'),0)
 while k+20<=len(a):
  id,p,im,n,m=struct.unpack_from('5i',a,k)
  if id<0:break
  if id==3:
   v=np.frombuffer(a,dtype='f4',count=n*8,offset=k+20).reshape(n,8)
   f=np.frombuffer(a,dtype='i4',count=m*3,offset=k+20+32*n).reshape(m,3)
   u=v[:,6:].copy();u=u-np.floor(u);u[:,1]=1-u[:,1]
   print('gate',p,v[:,:3].min(0),v[:,:3].max(0))
   push(51+p,0,tx,'ffffff',v[:,:3],u,f,f)
  k+=20+n*32+m*12
if __name__=='__main__':
 rig=np.zeros((64,13,3),np.float32)
 for i in cast:
  rig[i]=actor(i);print(i,len(pieces),flush=True)
 for j,n in enumerate(props):prop(n,j+30)
 portal()
 from landforms import scenery
 scenery(trimesh,texture,push,np,Image)
 b=struct.pack('2i',len(textures),len(pieces))+rig.tobytes()+b''.join(pieces)
 print('baked',len(b),len(textures));open(dest+'cast.bin','wb').write(zlib.compress(b,4))
 open('tx','w').write('\n'.join(textures))
