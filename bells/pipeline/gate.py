"""Mix a sliding portcullis from field recordings. No door-open sample."""
from pathlib import Path
import numpy as np, subprocess as sp,sys
root=Path(sys.argv[1])
rate=24000
out=np.zeros((int(rate*4.4),2))
cache={}
def layer(name,t,speed,level,pan=0,low=2300,end=3):
 p=root/('ken/OGG/'+name+'.ogg' if name.startswith(('creak','metalL','metalP')) else 'tiny/sfx-cc0/'+name+'.wav')
 k=name,speed,low
 if k not in cache:
  buf=sp.check_output(['ffmpeg','-v','error','-i',str(p),'-af',f'aresample=24000,asetrate={int(rate*speed)},aresample=24000,lowpass=f={low},highpass=f=34','-ac','1','-f','f32le','-'])
  x=np.frombuffer(buf,dtype='f')
  peak=np.max(abs(x));x=x[np.where(abs(x)>peak*.04)[0][0]:]/peak
  cache[k]=x
 j=round(t*rate)
 x=cache[k][:min(len(out)-j,int(rate*end))].copy()
 n=min(len(x)//3,2900);x[-n:]*=np.linspace(1,0,n);x[:80]*=np.linspace(0,1,80)
 out[j:j+len(x)]+=x[:,None]*level*[1-pan,1+pan]
for t in (0,2.85):
 layer('metalLatch',t,.52,.49,-.15)
 layer('metal-hammer-hit-02',t+.01,.235,.8,.18,930)
 layer('drawer-close-01',t+.08,.35,1,0,280)
layer('creak3',.31,.33,.63,-.12,820,2.55)
layer('creak1',.85,.26,.37,.24,1010,1.9)
layer('handsaw-sawing-wood-01',.3,.22,.66,0,246,2.52)
layer('floor-creak-01',.42,.29,.47,.08,445,2.44)
for j in range(12):
 t=.32+j*.207
 layer('handcuffs-metal-lock-0'+str(1+j%2),t,.65+.06*(j%3),.245,.27*(-1)**j,3250,.42)
 layer('metalPot3',t+.025,.195+j%4*.012,.28,.18*(-1)**j,465,.46)
out=np.tanh(out*1.65)
for i in (1984,3721,4653):out[i:]+=out[:-i,::-1]*.205
out*=.88/np.max(abs(out));print('peak, rms',np.max(abs(out)),np.mean(out**2)**.5)
sp.run(['ffmpeg','-v','error','-y','-f','f32le','-ar','24000','-ac','2','-i','-','-c:a','libvorbis','-q:a','6','assets/s58.ogg'],input=out.astype('f').tobytes(),check=True)
