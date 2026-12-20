import numpy as np,glob,subprocess as sp
raw=['Lament%*.mp3','42b4b.ogg','the_field_of_dreams.mp3','TownTheme.mp3','n353*.ogg','Forest_Ambience.mp3','1329.wav','1331.wav','603.wav','623.wav','../..//raw/1743.wav']
tiny=['sword-clash-01','sword-clash-04','seax-unsheathe-01','seax-sheathe-01','book-page-02','cloth-pouch-shake-01','vial-glass-uncork-01','quiver-leather-squeeze-02','coin-spin-fall-01','wood-twigs-break-01']
files=[glob.glob('raw/'+a)[0] for a in raw]+['ref/tiny/sfx-cc0/'+a+'.wav' for a in tiny]+['ref/rpg/RPG Sound Pack/battle/swing'+a+'.wav' for a in ('','2')]+[f'ref/foot/footsteps/{t}/{i}.ogg' for t in ('tile','grass','gravel') for i in (1,3,4,6)]
for i,f in enumerate(files):
 a=np.frombuffer(sp.check_output(['ffmpeg','-loglevel','error','-i',f,'-f','f32le','-ac','1','-ar','24000','-']),np.float32).copy()
 a=a[:24000*(300 if i<5 else 40 if i<8 else 10 if i<10 else 2)]
 if i==6:a=.79*np.tanh(20*a)
 peak=np.max(abs(a))
 if i>=10:
  v=np.where(abs(a)>peak*.04)[0]
  a=a[max(0,v[0]-350):min(v[-1]+4000,len(a))]
 a*=min(.88/peak,.15/(np.mean(a*a)**.5))
 n=min(len(a)//5,20000 if i<8 else 1800)
 a[:min(n,140)]*=np.linspace(0,1,min(n,140));a[-n:]*=np.linspace(1,0,n)
 sp.run(['ffmpeg','-loglevel','error','-y','-f','f32le','-ac','1','-ar','24000','-i','-','-c:a','libvorbis','-q:a','5',f'assets/s{i}.ogg'],input=a.tobytes(),check=True)
 print(i,len(a)//24,round(np.mean(a*a)**.5,3))

