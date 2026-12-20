import numpy as np,re,subprocess as sp,base64,math,random,os,functools
R=24000
rnd=random.Random(327)
names=dict(zip("OHVBPCGLTDQA","ocarina orchestral_harp string_ensemble_1 french_horn pizzicato_strings clarinet glockenspiel flute timpani bassoon choir_aahs acoustic_guitar_nylon".split()))
sounds={i:dict(re.findall(r'"([A-G]b?\d)": "data:audio/mp3;base64,([^"]+)"',open("pool/"+s+".js").read()))for i,s in names.items()}
os.makedirs('notes',exist_ok=True)
def read(f=None,raw=None):
 cmd=['ffmpeg','-loglevel','error','-i',f or 'pipe:0','-ac','1','-ar',str(R),'-f','f32le','-']
 return np.frombuffer(sp.check_output(cmd,input=raw),np.float32).copy()
@functools.lru_cache(None)
def sample(t,n):
 pitch="C Db D Eb E F Gb G Ab A Bb B".split()[n%12]+str(n//12-1)
 f='notes/'+t+str(n)+'.f'
 if not os.path.isfile(f):
  a=read(raw=base64.b64decode(sounds[t][pitch]))
  a=a[max(0,np.argmax(abs(a)>np.max(abs(a))*.004)-180):]
  a*=min(.94/np.max(abs(a)),.155/np.mean(a[:11300]**2)**.5)
  a.tofile(f)
 return np.fromfile(f,'f')
def init(tempo,bars,k=4):
 global music,unit
 unit=60/tempo
 music=np.zeros((round(R*unit*k*bars),2),np.float32)
def note(t,p,b,lenb=1,v=.65,pan=0):
 if p==0:return
 a=sample(t,p);s=int(R*(b*unit+rnd.uniform(.001,.019)))
 tail=.51 if t in 'AHGP' else .22 if t in 'LCOB' else .38
 end=int(R*unit*lenb);n=min(len(a),end+int(tail*R))
 a=a[:n].copy();a[:120]*=np.linspace(0,1,120)
 if end<n:a[end:]*=np.cos(np.linspace(0,np.pi/2,n-end))**2
 a*=v*rnd.uniform(.91,1.06)
 for i in range(2):
  x=(s+int(16*(1-2*i)*pan))%len(music);k=min(n,len(music)-x)
  gain=(1+pan*(2*i-1))**.5
  music[x:x+k,i]+=a[:k]*gain
  if k<n:music[:n-k,i]+=a[k:]*gain
def printogg(idx,a,rms=.127):
 a=a*(rms/np.mean(a*a)**.5);a=.965*np.tanh(a)
 sp.run(['ffmpeg','-loglevel','error','-y','-f','f32le','-ar','24000','-ac',str(1 if a.ndim==1 else 2),'-i','-','-c:a','libvorbis','-q:a','3.8','assets/s%d.ogg'%idx],input=a.astype('f').tobytes(),check=True)
 print(idx,round(len(a)/R,2),flush=True)
def mix(n,echo=.17,hit=False):
 a=music.copy()
 for j,ms in enumerate([41,67,127,185,247,315,387,423,591,704]):
  a+=np.roll(music[:,::(-1 if j%2==0 else 1)],ms*24,axis=0)*echo*.835**j
 if hit:a[-4500:]*=np.linspace(1,0,4500)[:,None];a[:300]*=np.linspace(0,1,300)[:,None]
 printogg(n,a)
def phrase(inst,b,seq,vol=.75,trans=0,k=.5,pan=.12):
 for i,p in enumerate(seq):
  if p>0:
   j=i+1
   while j<len(seq) and seq[j]==-1:j+=1
   note(inst,p+trans,b+k*i,(j-i)*k*.84,vol*(1 if i%2==0 else .84),pan)
chords={'D':(38,57,62,66),'B':(35,54,59,62),'G':(31,55,59,62),'E':(40,55,59,64),'A':(33,57,61,64),'F':(30,54,57,61),'C':(36,55,60,64),'d':(38,57,62,65),'a':(33,57,60,64),'g':(31,55,58,62),'f':(41,57,60,65),'b':(34,53,58,62),'s':(33,55,62,64)}
def setpiece(idx,bpm,prog,lead,style):
 init(bpm,len(prog)*2)
 for m,t in enumerate(prog*2):
  b=m*4;r,i,j,k=chords[t];v=m>=len(prog)
  if style in ['dawn','royal','forest','mercy']:
   for q,n in enumerate([r,i,j,k]):
    if style!='forest' or m%4!=3:note('V',n,b,4,.40 if q==0 else .23 if style!='dawn' else .16,[-.3,-.4,.55,.32][q])
   for a,x in enumerate([r+12,i,j,k,i+12,k,j,i] if m%2==0 else [r+12,j,i,k,0,j+12,i+12,k]):
    if x and (style!='forest' or a in (0,2,3,6)):note('H',x,b+.5*a,.99,.59 if a%4==0 else .32,-.44+.08*a)
   if style=='royal' and m%2==0:note('B',i,b,3,.31,.23)
   if style=='forest':
    if m%2==1:phrase("L",b+2,[k+12,j+12,i+12,-1],.32,pan=-.59)
    if m%4==2:note("G",j+12,b,2,.24,.53)
   if v and m%4==0:note('Q',k,b,3.6,.19,-.6)
  if style in ['field','fair']:
   for u in [0,2]:
    note("P",r+u*0+7*(u>0),b+u,.6,.68,-.16)
    for n in (i,j,k):note("A",n,b+u+1,.45,.38,.37)
   for u,n in enumerate([r+12,i,j,k,k+5,k,j,i]):
    if (m+u)%4!=0:note('H',n,b+u*.5,.47,.3,-.31)
   if v:note('V',j,b,3.8,.3,-.34)
   if style=='fair':
    phrase('D',b,[r+12,0,i,0,r+19,r+12,i,0],.31,pan=-.23)
    if m%2==0:note('G',j+12,b,.6,.24,.55)
  if style in ['war','storm']:
   for x,n in enumerate([r,i,j,k]):note("V" if x<3 else "Q",n,b,3.93,.65 if not x else .34,-.44+.27*x)
   for h in [0,1.5,2.0,3.5]:
    note("T",38 if h<2 else 45,b+h,.6,.93 if h==0 else .38,-.26)
   for u in range(8):note("P",r+12+7*(u%3==1),b+u*.5,.38,.52,.46)
   if m%2==1:note('B',i,b,2.3,.55,-.48)
  if style=='hush':
   note('V',r,b,4,.7,-.27);note('Q',k,b,4,.29,.25)
   if m%2==0:note('H',i,b+.5,2,.42,-.2)
   if m%2:note("G",k+12,b+2,2,.23,.4)
  ins={'dawn':'OL','royal':'BO','forest':'OC','fair':'CL','field':'LO','war':'BQ','storm':'BB','mercy':'LO','hush':'CO'}[style][int(v)]
  phrase(ins,b,lead[m%len(lead)],.8 if style!='hush' else .43,-12 if ins in 'BQ' else 0)
 mix(idx,.2 if style in ('royal','hush','mercy','dawn') else .12)
motif=[[74,-1,78,81,-1,-1,76,-1],[71,-1,-1,-1,69,71,74,76],[78,-1,76,74,71,-1,69,-1],[73,-1,76,-1,-1,0,69,-1],[71,74,79,-1,78,76,74,-1],[69,-1,66,-1,-1,0,69,74],[76,-1,74,71,69,-1,64,-1],[69,-1,-1,-1,0,0,0,0]]
fair=[[74,76,78,81,-1,78,76,74],[71,-1,67,69,71,74,71,69],[66,69,74,-1,78,-1,76,74],[76,-1,73,69,-1,0,69,71],[74,-1,71,78,-1,74,71,69],[67,71,74,76,79,-1,78,74],[76,73,69,-1,76,73,69,76],[74,-1,78,-1,74,-1,0,0]]
grove=[[0,0,74,-1,78,81,-1,-1],[76,-1,-1,-1,0,0,0,0],[71,74,78,-1,-1,76,74,-1],[71,-1,-1,-1,0,0,0,0],[79,-1,78,-1,76,74,71,-1],[69,-1,74,-1,-1,0,0,0],[76,-1,79,-1,78,76,71,69],[73,-1,-1,0,69,-1,0,0]]
war=[[74,-1,77,81,-1,82,81,77],[70,-1,74,77,-1,-1,0,0],[79,-1,76,72,76,-1,79,-1],[81,-1,-1,-1,0,0,69,70],[74,-1,79,82,-1,79,77,74],[77,-1,-1,76,74,-1,69,-1],[73,76,81,-1,79,-1,76,73],[74,-1,-1,-1,-1,0,0,0]]
for i,(style,bpm,ch,theme) in enumerate([('dawn',87,'DBDAGDEA',motif),('royal',99,'DBDAGDEA',motif),('forest',96,'DGBEGDEA',grove),('field',111,'DGDABGAD',fair),('hush',70,'dbCAgdAd',war),('fair',132,'DGDABGAD',fair),('war',136,'dbCAgdAd',war),('mercy',79,'DBDAGDEA',motif),('storm',108,'dbCAgdAd',war)]):
 setpiece([0,1,2,3,4,35,36,37,38][i],bpm,ch,theme,style)
for k,seq in enumerate([[74,78,81,76,86],[69,76,78,73],[78,74,67],[74],[78],[81],[76],[62,67,69,74,78,81],[66,69]]):
 init(100,1,6 if len(seq)>1 else 3)
 for j,p in enumerate(seq):
  if k in [3,4,5,6]:note('O',p,0,.82,.86)
  else:
   note('H',p,j*.32,1.37,.55,-.31);note('O' if k==0 else 'G',p,j*.32,1.27 if j==len(seq)-1 else .24,.68,.23)
 mix(39+k,.15,1)
for i,f in enumerate([2785,2784,351,2776,2775,2781,1296,368,195,197,187,2175,2199,2400,2782]):
 a=read("pool/%s.wav"%f)[:R*18]
 a[:120]*=np.linspace(0,1,120);a[-4000:]*=np.linspace(1,0,4000)
 printogg(i+48,a,.123)

