import numpy as np, subprocess as sp
from math import pi
S=24000
def write(n,wave):
 wave=wave/np.max(np.abs(wave))*.9
 sp.run(['ffmpeg','-loglevel','error','-y','-f','f32le','-ar',str(S),'-ac','1','-i','-','-c:a','libvorbis','-q:a','4','assets/'+n+'.ogg'],input=wave.astype('f').tobytes(),check=True)
def note(n,dur,i):
 t=np.arange(int(dur*S))/S
 f=440*2**((n-69)/12);p=2*pi*f*t
 if i==0:
  w=sum((np.sin(p*k*(1+.0001*k))*np.exp(-t*k*1.7))*(1/k**1.32) for k in range(1,7))
  w+=np.sin(p*1.003)*np.exp(-t*2.6)*.6
  return w*np.minimum(t*140,1)*np.minimum((dur-t)*7,1)
 if i==1:
  p=p+.09*np.sin(2*pi*5*t)
  return ((np.sin(p)+.3*np.sin(p*2)+.1*np.sin(p*3))*.65+np.sin(p*1.006)*.45+np.sin(p*.998)*.32)*np.sin(t*pi/dur)**1.5
 return (np.sin(p+.12*np.sin(t*27))+.11*np.sin(p*2)+.03*np.sin(p*3))*np.minimum(t*13,1)*np.minimum((dur-t)*6,1)
def music(name,rate,chords,melody):
 D=rate*8*len(chords); x=np.zeros(round(D*S))
 def play(n,when,dur,instr,v):
  b=note(n,dur,instr)*v
  t=int(S*when);j=min(len(x)-t,len(b));x[t:t+j]+=b[:j]
  if j<len(b):x[:len(b)-j]+=b[j:]
 for i,(root,third) in enumerate(chords):
  t=i*8*rate
  for n,g in [(root,.3),(root+7,.15),(root+12,.14),(root+12+third,.1)]:play(n,t,rate*10,1,g)
  for j,n in enumerate([0,7,12,12+third,19,12+third,12,7]):
   play(root+12+n,j*rate+t,1.5,0,.34 if j%4==0 else .18)
  for j,(n,k) in enumerate(melody[i%len(melody)]):
   if n:play(n,t+j*2*rate,rate*k,2 if name in ['lane','hearth'] else 0,.17 if name=='lane' else .22)
 for j in [.177,.35,.53,.89]:x+=np.roll(x,int(j*S))*.125
 write(name,x)
music('fable',.405,[(38,3),(34,4),(41,4),(36,4),(38,3),(34,4),(31,3),(33,4)],[
[(74,3),(0,1),(77,2),(76,2)],[(74,4),(69,2),(65,3)],[(72,3),(69,1),(67,2),(65,2)],[(67,4),(0,1),(64,2),(60,2)],[(62,3),(69,2),(74,3)],[(77,4),(74,3),(70,3)],[(67,4),(70,3),(69,2),(67,2)],[(69,4),(73,4)]])
music('hearth',.36,[(38,4),(43,4),(38,4),(33,4),(35,3),(31,4),(33,4),(38,4)],[
 [(62,3.8),(0,1),(66,1.9),(69,1.9)],[(71,3.5),(0,1),(69,1.9),(67,2)],[(66,3),(64,1.8),(62,3)],[(64,5)],[(66,1.8),(69,2),(71,3.7)],[(74,4),(0,1),(71,2),(67,2)],[(69,3),(64,2),(61,3)],[(62,5)]])
music('lane',.264,[(41,4),(36,4),(38,3),(34,4),(41,4),(36,4),(31,3),(36,4),(41,4),(36,4),(38,3),(34,4),(41,4),(36,4),(34,4),(41,4)],[
[(69,2),(72,3.5),(0,1),(69,2)],[(67,2),(64,3.5),(0,1),(67,2)],[(65,2),(69,3.5),(0,1),(72,2)],[(70,3.5),(0,1),(69,2),(67,2)],[(65,2),(72,2),(77,3.5)],[(76,2),(74,2),(72,3.5)],[(70,2),(67,2),(65,3.5)],[(67,5)],[(69,2),(72,2),(74,2),(77,2)],[(76,3.5),(0,1),(72,2),(67,2)],[(69,3),(72,2),(74,3)],[(70,3),(67,2),(65,2),(64,2)],[(65,2),(69,2),(72,2),(77,2)],[(79,4),(0,1),(76,4)],[(77,2),(74,2),(70,2),(67,2)],[(65,6)]])
for n,notes in [('pick',[72,76,79,84]),('tick',[76]),('go',[64,71]),('fall',[49,48,40]),('win',[62,69,74,78,81,86])]:
 x=np.zeros(S*3)
 for j,m in enumerate(notes):
  i=int(j*S*(.18 if n=='win' else .08));x[i:i+S]+=note(m,1,0,.4) if False else note(m,1,0)
 write(n,x[:S//7] if n=='tick' else x[:i+S])
for n,k,dur,offset in [('page',1105,1,0),('paper',1101,1.4,0),('birds',1213,26,3),('crickets',2414,20,0),('wind',1237,19,0),('stone',1270,.36,.08),('grass',1920,.32,.02),('blade',1506,.8,0),('strike',2169,.4,0),('fire',1330,18,2),('moo',1747,2,0),('bell',1743,1.4,0),('chime',619,6,0),('aura',2628,5,0),('storm',1339,5,0),('march',461,6,0),('river',1216,16,1),('rumble',1528,3,0)]:
 w=np.frombuffer(sp.check_output(['ffmpeg','-loglevel','error','-ss',str(offset),'-i',f'raw/{k}.wav','-t',str(dur),'-ar',str(S),'-ac','1','-f','f32le','-']),dtype='f').copy()
 fade=int(min(dur*.08,.42)*S);w[:fade]*=np.linspace(0,1,fade);w[-fade:]*=np.linspace(1,0,fade);write(n,w)

