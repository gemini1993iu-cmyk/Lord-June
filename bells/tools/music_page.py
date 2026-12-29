"""Build the verified lightweight HTML, owner page, and optional offline studio."""
from pathlib import Path as P
import json,io,re,os,sys
from zipfile import ZipFile,ZIP_DEFLATED
from PIL import Image
from delta import make_patch,encode
os.chdir(P(__file__).resolve().parents[1])
name='Lord-June-Build-6.1.0.exe'
meta=make_patch(name)
assert meta['size']%4==0
names=json.loads('['+P('main.c').read_text().split('static const char*places[]={')[1].split('};')[0]+']')
assert len(names)==42
names=names[:40]  # retain the 6.0 custom music format
names=[re.sub(r' +/ +',' · ',n) for n in names]
names[4]="June’s attic"
names+=['Title screen','Opening theme','The road duel']+re.findall(r'\{"[IV]+","([^"]+)"',P('descent.h').read_text())
assert len(names)==49
groups={'Opening':[41,40],'Aster':[4,17,25,10,14,15,16,18,11],
        'The castle':[13,8,9,12,7,24,5,6,0],
        'The road':[1,42],'Mondu':[2,19,20,21,22,26,27,23],
        'Hidden rooms':list(range(28,34)),'Lorkarada':[3,*range(34,40)],
        'Guardians':list(range(43,49))}
where=[
 'The throne room and June’s audience with the King.',
 'The King’s Way and Drowned Reach outside the road duel.',
 'The village streets, well and cattle shed.',
 'The cave entrance, before the descent into the six depths.',
 'The room above the Brass Hart, from June’s first morning to Perrin’s summons.',
 'The upper gallery on the third floor of the castle.',
 'Among the ledgers in the royal archives.',
 'The chapel between prayers. The playable spirit organ keeps its own sound.',
 'The hearth and worktables in the castle kitchen.',
 'The smithy inside the castle. Hammer strikes remain audible.',
 'Aster’s market streets and riverside. The river keeps its own sound.',
 'The watch at the eastern exit from Aster.',
 'The landing on the second floor of the keep.',
 'The lower court and the chamberlain’s warrants.',
 'Inside the apothecary in Aster.',
 'The public smithy in Aster, outside the castle.',
 'The cloth merchant in the capital.',
 'The common room of the Brass Hart, below June’s attic.',
 'The armour merchant in Aster.',
 'The village herbalist in Mondu.',
 'The smithy in Mondu.',
 'The village cloth shop in Mondu.',
 'The common room of Mondu’s inn.',
 'The equipment shop in Mondu.',
 'The castle sickroom, among the healers and their patients.',
 'The second guest room at the Brass Hart in Aster.',
 'The loft at the Grey Mare in Mondu.',
 'The pilgrim’s room at the Grey Mare in Mondu.',
 'Inside the hidden office, while June follows the records.',
 'Inside the hidden furnace, beneath the ringing of metal.',
 'Inside the flooded passage. Running water stays on the ambience channel.',
 'In the trees beyond the hidden threshold.',
 'Inside the concealed chamber of sleepers.',
 'In the secret choir, under the voices of the dead.',
]
where[22]+=" Also plays in the Merchants’ Guild."
where+=[f'Depth {i+1} exploration and roaming packs, until the guardian fight.' for i in range(6)]
where[22]+=" Also plays in the Merchants’ Guild."
where+=['The main menu, before you begin or resume the tale.',
 'War of Melior · The 66-second opening film. The title screen has a separate track.',
 'The confrontation with the stranger on the King’s Way.']
where[22]+=" Also plays in the Merchants’ Guild."
where+=[f'The guardian encounter in {names[34+i]}, including reinforcements and rematches.' for i in range(6)]
def image(path,w):
 im=Image.open(path).convert('RGB')
 im.thumbnail((w,w),Image.Resampling.LANCZOS)
 b=io.BytesIO();im.save(b,'WEBP',quality=85)
 return encode(b.getvalue())
def url(path,w):
 return 'data:image/webp;base64,'+image(path,w)
scenes=[dict(id=i,name=names[i],group=g,description=where[i],photo=url(f'out/still{1900+i}.webp',768)) for g,ids in groups.items() for i in ids]
assert sorted(s['id'] for s in scenes)==list(range(49))
shots=[[label,url(f'out/still{i}.webp',1152)] for i,label in [
 (2302,'The Drowned Reach · The ferryman’s bridge'),(2306,'June’s equipment'),(2305,'King’s Way · A roadside hunt'),
 (2301,'West bank · Merchants’ Guild'),(2303,'Maud at the weighing desk'),(2304,'Trading monster trophies'),
 (1904,'The Brass Hart · June’s attic'),(1900,'The King’s Hall'),(1910,'Aster · The capital'),
 (1902,'Mondu · The missing herd'),(1947,'The fifth guardian'),(2307,'The Gate of Morada')]]
html=P('tools/music.html').read_text()
def js(d):return json.dumps(d,separators=(',',':')).replace('<','\\u003c')
for k,v in dict(sha=meta['sha256'],meta=js(meta),scenes=js(scenes),shots=js(shots),
       code=P('tools/music.js').read_text(),cover=image('tools/art/horncover.webp',1100),
       **{k:encode(P('tools/art',k+'.ttf').read_bytes()) for k in ('cinzel','spectral')}).items():
 html=html.replace('@@'+k+'@@',v)
page=html.replace('@@exe@@','')
P('Download-Lord-June.html').write_text(page)
out=P('out');host=out/('staging' if '--stage' in sys.argv else 'downloads');host.mkdir(exist_ok=True)
def publish(path,s):
 tmp=path.with_suffix('.tmp');tmp.write_text(s);tmp.replace(path)
publish(host/'index.html',page.replace('<footer>', '''<footer><a href="/download/Music-Room.html" download>Save offline music room</a>''').replace('<a href="#music">Add','<a href="/download/Lord-June-Windows.zip" download>Windows ZIP</a> &nbsp; · &nbsp; <a href="#music">Add'))
if '--package' in sys.argv:
 publish((host if '--stage' in sys.argv else out)/'Music-Room.html', html.replace('@@exe@@',encode((out/name).read_bytes())))
 tmp=host/'latest.tmp'
 with ZipFile(tmp,'w',compression=ZIP_DEFLATED) as z:z.write(out/name,name)
 tmp.replace(host/'Lord-June-Windows.zip')
 if not (host/name).exists():(host/name).hardlink_to(out/name)
print(name,meta['size'],meta['sha256'],len(page))
