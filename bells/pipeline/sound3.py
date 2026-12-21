"""Build the spatial effects bank. Run in bells with the source cache as argv[1]."""
import numpy as np
from pathlib import Path
import subprocess,sys
from scipy.signal import butter,sosfilt
from functools import lru_cache
cache=Path(sys.argv[1])
rate=24000
@lru_cache(None)
def read(key):
 p=cache/(f'{key}.wav' if isinstance(key,int) else key)
 return np.frombuffer(subprocess.check_output(['ffmpeg','-loglevel','error','-i',p,'-ac','1','-ar',str(rate),'-f','f32le','-']),'<f4')
def bake(n,key,start,end,low=80,high=5800):
 a=read(key)[round(start*rate):round(end*rate)]
 a=sosfilt(butter(3,[low,high],fs=rate,btype='bandpass',output='sos'),a)
 a*=min(.185/np.std(a),1.15/np.max(abs(a)))
 a=.86*np.tanh(a/.86)
 t=np.arange(len(a))/rate
 a*=np.minimum(t/.009,1)*np.minimum(t[::-1]/min(.13,len(t)/rate*.24),1)
 subprocess.run(['ffmpeg','-v','error','-y','-f','f32le','-ar',str(rate),'-ac','1','-i','-','-c:a','libvorbis','-q:a','5',f'assets/s{n}.ogg'],input=a.astype('<f4').tobytes(),check=True)
# Greetings in pasture.h order
bake(100,1762,.08,2.32,100,4850)
bake(101,17,4.32,5.41,1700,8150)
bake(102,316,.03,.8)
bake(103,80,.14,1.19,65,4350)
bake(104,1,0,1.33)
bake(105,'cat-purr-meow3.wav',.46,3.93,21,1800)
bake(106,1769,0,.78,140,1570)
bake(107,27,.06,1.12,600,8250)
bake(108,'sheep-baa1.ogg',0,2.4)
bake(109,1753,18.05,19.45,115,2450)
bake(110,1772,.05,.95)
bake(111,1748,.1,1.57,52,3100)
bake(112,1772,1.64,2.43)
bake(113,1769,3.93,5.1)
# Grazing, soft food, pecking, chewing, snuffling, purring
bake(114,2241,.01,1.41,75,4700)
bake(115,2246,.24,1.81,140,3950)
bake(116,'rabbit-eating0.wav',1.46,2.72,320,5200)
bake(117,1767,.47,2.54,48,3000)
bake(118,75,.19,.97,85,3550)
bake(119,52,.22,1.71,95,3120)
bake(120,'cat-purr-meow4.wav',1.49,3.85,22,1650)
# Individual hoof contacts, dirt and cobbles
bake(121,78,.218,.46,66,3300)
bake(122,78,.515,.79,66,3300)
bake(123,81,.015,.27,65,4000)
bake(124,81,.375,.64,65,4000)
bake(125,'cat-purr-meow5.wav',.25,1.32)
