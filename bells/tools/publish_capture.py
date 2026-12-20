"""Split the capture, record the hash, update the gallery runtime labels."""
from pathlib import Path
from hashlib import sha256
from subprocess import check_output
import re
folder=Path(__file__).resolve().parents[1]
clip=folder/'game.mp4'
duration=round(float(check_output(['ffprobe','-v','error','-show_entries','format=duration','-of','csv=p=0',str(clip)])))
data=clip.read_bytes()
step=(len(data)+2)//3
for i in range(3):
 (folder/f'release/footage/Chapter-One.mp4.{i:02}').write_bytes(data[i*step:(i+1)*step])
(folder/'release/footage/sha256').write_text(sha256(data).hexdigest()+'\n')
(folder/'release/Chapter-One.mp4').write_bytes(data)
for f in ('page','download_page'):
 p=folder/f'tools/{f}.py'
 p.write_text(re.sub("'audience','[0-9]+:[0-9]+'",f"'audience','{duration//60}:{duration%60:02}'",p.read_text()))
print(duration,len(data))
