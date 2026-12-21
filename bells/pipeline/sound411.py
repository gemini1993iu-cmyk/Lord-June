"""Rebuild 4.1.1 location beds and cues. python3 pipeline/sound411.py CACHE
CACHE may already contain the first 22 seconds of the numbered Mixkit WAVs,
losslessly stored as 24 kHz mono FLAC. Only mixed Vorbis goes in the game."""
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
        r=requests.get(u,timeout=60)
        r.raise_for_status()
        sp.run(cmd+['-i','-','-t','22','-ar',str(rate),'-ac','1',str(p)],input=r.content,check=True)
    return np.frombuffer(sp.check_output(cmd+['-i',str(p),'-f','f32le','-']),'<f4')
def norm(a):
    return a*min(.148/np.sqrt(np.mean(a*a)),.76/np.max(abs(a)))
def write(idx,*mix,loop=True):
    # Each layer is a recording, relative level, start, length and delay.
    layers=[]
    for num,gain,start,dur,delay in mix:
        a=source(num)[int(rate*start):int(rate*(start+dur))]
        a=norm(sosfilt(butter(3,[53,5250 if num in (870,657,2584,2628,2629,2014) else 3400],fs=rate,btype='bandpass',output='sos'),a))
        edge=min(len(a)//5,rate//2)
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
    out=norm(out).astype('<f4')
    assert np.isfinite(out).all()
    sp.run(cmd+['-f','f32le','-ar',str(rate),'-ac','1','-i','-','-c:a','libvorbis','-q:a','4',f'assets/s{idx}.ogg'],input=out.tobytes(),check=True)
    print(idx,len(out)/rate,round(float(out.std()),3))
write(126,(1172,1,1,20,0),(492,.56,1,15,2)) # inner office
write(127,(1329,1,1,13,0),(1177,.63,3,14,0))
write(128,(1177,1,1,19,0),(2584,.35,0,5,6),(2298,.44,2,12,2))
write(129,(2483,1,0,21,0),(1224,.63,1,19,1))
write(130,(1172,1,0,21,0),(2628,.45,0,6,8))
write(131,(664,1,0,13,0),(1177,.87,7,14,0))
write(132,(2658,1,1,20,0),(870,.28,0,4,6),(2014,.33,0,3,13))
write(133,(1172,1,0,17,0))
write(134,(360,.86,2,18,0),(1329,.52,0,14,2))
write(135,(1789,.68,0,22,0),(1736,.87,1,19,0))
write(136,(2500,1,0,22,0),(2298,.72,2,13,4))
write(137,(364,.87,0,21,0),(1213,.48,0,19,1))
write(138,(1213,.7,0,22,0),(2658,1,1,20,0))
for i,(num,sec) in enumerate([(587,7),(657,3),(1729,6),(2629,4),(2630,6),(2014,2.5),(2584,5)]):
    write(139+i,(num,1,0,sec,0),loop=False)
