"""Field recording by kurt, CC BY 3.0, see notes/BUILD2100.md."""
import numpy as np,subprocess as sp
ff=['ffmpeg','-y','-v','error']
pcm=['-ar','24000','-ac','2','-f','f32le']
a=np.frombuffer(sp.check_output(ff+['-i','pipeline/field/stream1.ogg','-af','highpass=f=95,lowpass=f=4200']+pcm+['-']),np.float32).reshape(-1,2)
# Equal-power overlap at the splice. Keep both channels if present.
n=24000
t=np.linspace(0,np.pi/2,n)[:,None]
b=a[n:].copy()
b[-n:]=a[-n:]*np.cos(t)+a[:n]*np.sin(t)
b*=min(.13/np.std(b),.88/np.max(abs(b)))
sp.run(ff+pcm+['-i','-','-c:a','libvorbis','-q:a','4','assets/s99.ogg'],input=b.tobytes(),check=True)
