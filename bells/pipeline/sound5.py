"""Build Chapter II sound banks. Run with a writable FLAC cache as argument."""
import json
import subprocess as sp
from pathlib import Path
import sys
import numpy as np
from scipy.signal import butter,sosfilt
from functools import lru_cache
cache=Path(sys.argv[1])
cache.mkdir(exist_ok=True,parents=True)
rate=24000
cmd=['ffmpeg','-v','error','-y']
@lru_cache(None)
def source(i):
    p=cache/f'{i}.flac'
    if not p.exists():
        import requests
        u=f'https://assets.mixkit.co/active_storage/sfx/{i}/{i}.wav'
        if isinstance(i,str):u=json.loads(Path("pipeline/deep/music.json").read_text())[i]
        r=requests.get(u,timeout=60)
        r.raise_for_status()
        sp.run(cmd+['-i','-','-t','40','-ar',str(rate),'-ac','1',str(p)],input=r.content,check=True)
    return np.frombuffer(sp.check_output(cmd+['-i',str(p),'-f','f32le','-']),'<f4')
def norm(a):
    return a*min(.148/np.sqrt(np.mean(a*a)),.76/np.max(abs(a)))
def write(idx,*mix,loop=True):
    # Each layer is a recording, relative level, start, length and delay.
    layers=[]
    for num,gain,start,dur,delay in mix:
        a=source(num)[int(rate*start):int(rate*(start+dur))]
        a=norm(sosfilt(butter(3,[53,5250 if num in (870,657,2584,2628,2629,2014) else 3400],fs=rate,btype='bandpass',output='sos'),a))
        edge=min(len(a)//5,rate//2 if loop else 250)
        fade=np.sin(np.linspace(0,np.pi/2,edge))**2
        a[:edge]*=fade
        a[-edge:]*=fade[::-1]
        layers.append((int(delay*rate),a*gain))
    out=np.zeros(max(n+len(a) for n,a in layers))
    for n,a in layers:out[n:n+len(a)]+=a
    if loop:
        n=rate*2
        fade=np.linspace(0,np.pi/2,n)
        out[:n]=out[:n]*np.sin(fade)+out[-n:]*np.cos(fade)
        out=out[:-n]
        # Keep the Vorbis boundary in a quiet stretch of the overlap.
        quiet=np.argmin(np.sum(out[:n].reshape(-1,480)**2,axis=1))*480+240
        out=np.roll(out,-quiet)
        taper=np.sin(np.linspace(0,np.pi/2,180))**2
        out[:180]*=taper
        out[-180:]*=taper[::-1]
    if idx in (149,158):out=np.tanh(out/(3*out.std()))
    out=norm(out).astype('<f4')
    assert np.isfinite(out).all()
    sp.run(cmd+['-f','f32le','-ar',str(rate),'-ac','1','-i','-','-c:a','libvorbis','-q:a','4',f'assets/s{idx}.ogg'],input=out.tobytes(),check=True)
    print(idx,len(out)/rate,round(float(out.std()),3))

for i,track in enumerate(('damp-cavern0','dark-cavern-ambient0','caves-of-sorrow0','loopable-dungeon-ambience0','the-ice-cavern0','dark-cavern-ambient1')):
    write(146+i,(track,1,0,36,0))
for i,num in enumerate((12,13,14,16,1728,1737,1271,1272,1528,3179,1301)):
    write(152+i,(num,1,0,6,0),loop=False)
