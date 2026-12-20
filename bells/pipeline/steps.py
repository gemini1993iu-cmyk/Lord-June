"""Make consistent, short impacts from the original on-location foley."""
import subprocess as sp
from pathlib import Path
credits=[]
for i,s in enumerate(['tile','wood','boots','gravel','grass','metal']):
    root=Path('out/art/footsteps')/s
    credits.append(s+'\n'+(root/'license.txt').read_text())
    for j in range(4):
        file=str(root/f'{j}.ogg')
        o=sp.run(['ffmpeg','-i',file,'-af','volumedetect','-f','null','-'],capture_output=True,text=True,check=True)
        gain=-2.6-float(o.stderr.split('max_volume: ')[-1].split()[0])
        sp.run(['ffmpeg','-loglevel','error','-y','-i',file,'-af',f'volume={gain}dB,silenceremove=start_periods=1:start_threshold=-47dB:start_silence=0.008,afade=t=out:st=0.37:d=0.07','-t','0.45','-ar','24000','-ac','1','-q:a','6',f'assets/s{75+i*4+j}.ogg'],check=True)
Path('notes/footsteps.txt').write_text('https://opengameart.org/content/footsteps-on-different-surfaces\nNormalized and trimmed to the walking cadence.\n\n'+'\n\n'.join(credits))
