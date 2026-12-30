"""End-to-end tests using local tones, no external audio or browser profile."""
from pathlib import Path as P
import os,sys,subprocess,re,shutil,threading
from http.server import BaseHTTPRequestHandler,ThreadingHTTPServer
from playwright.sync_api import sync_playwright
os.chdir(P(__file__).resolve().parents[1])
out=P('out')
url=sys.argv[1] if len(sys.argv)>1 else 'http://127.0.0.1:3000/music/'
base=(out/'Lord-June-Build-6.3.2.exe').read_bytes()
for freq,ext in [(440,'wav'),(660,'mp3'),(220,'ogg')]:
 subprocess.run(['ffmpeg','-loglevel','error','-y','-f','lavfi','-i',f'sine=frequency={freq}:sample_rate=44100:duration=2',str(out/f'check{freq}.{ext}')],check=True)
with sync_playwright() as p:
 browser=p.chromium.launch(headless=True,executable_path=shutil.which('chromium'),args=['--disable-dev-shm-usage','--autoplay-policy=no-user-gesture-required'])
 page=browser.new_page(viewport={'width':1366,'height':880},accept_downloads=True)
 errors=[];network=[]
 page.on('pageerror',lambda e:errors.append(str(e)))
 page.on('request',lambda r:network.append(r.url[:110]) if r.url.startswith('http') else None)
 page.set_default_timeout(20000)
 def shot(file):
  page.evaluate("document.fonts.ready")
  page.screenshot(path=str(out/(file+'.jpg')),quality=93,full_page=True)
 def wait():page.wait_for_function("!document.querySelector('#export').disabled && document.querySelectorAll('.scene').length>0")
 def visit(url):
  page.goto(url,timeout=90000);wait()
 def take(selector):
  with page.expect_download(timeout=90000) as d:page.click(selector)
  result=d.value
  print(result.suggested_filename,flush=True)
  path=result.path()
  b=path.read_bytes();result.delete();return b
 def add(file):
  page.locator('#file').set_input_files(str(out/file));wait()
  assert file in page.inner_text('#trackName'),page.inner_text('#report')
  page.evaluate("document.querySelector('#player').play()")
  page.wait_for_function("document.querySelector('#player').currentTime>0.1")
  page.evaluate("document.querySelector('#player').pause()")
 visit(url)
 assert page.locator('.scene').count()==49
 assert page.evaluate('scenes.every(s=>!!document.getElementById("cue"+s.id))')
 shot('studio590')
 assert page.locator('#preview').bounding_box()['y']<400
 assert page.locator('#pick').bounding_box()['y']<880
 page.click('#cue4');add('check440.wav')
 shot('added590')
 page.click('#nextScene');add('check660.mp3')
 page.fill('#search','Agaroth');assert page.inner_text('#sceneTitle')=='Agaroth'
 add('check220.ogg')
 page.reload();wait();assert '3 tracks' in page.inner_text('#count')
 page.select_option('#filter','custom')
 assert page.locator('.scene').count()==3
 page.click('#cue17');page.click('#remove');wait()
 assert page.locator('.scene').count()==2
 page.click('#cue4');add('check660.mp3')
 page.locator('#file').set_input_files({'name':'bad.wav','mimeType':'audio/wav','buffer':b'NOT AUDIO'})
 wait();assert 'could not' in page.inner_text('#report')
 assert 'check660.mp3' in page.inner_text('#trackName')
 page.select_option('#filter','');page.click('#cue40');add('check440.wav')
 assert len(network)==2,network
 page.set_viewport_size({'width':390,'height':844})
 shot('phone590')
 assert page.evaluate('document.documentElement.scrollWidth<=innerWidth')
 page.set_viewport_size({'width':1366,'height':880})
 b=take('#export');assert b.startswith(base) and b.endswith(b'BELLPCM1')
 dest=out/'studio-test.exe';dest.write_bytes(b)
 result=subprocess.check_output(['./score_test',str(dest)]).decode()
 print(result,flush=True)
 for cue,hz in [(4,660),(40,440),(48,220)]:
  actual=re.search(fr'cue {cue}, frames (\d+), frequency (\d+), peak (\d+)',result)
  assert actual and abs(int(actual[1])-48000)<1500 and abs(hz-int(actual[2]))<4 and int(actual[3])>200
 page.click('#gameTab');shot('gallery590')
 assert take('#get')==base
 page.click('#forward');assert page.inner_text('#caption').startswith('June')
 page.click('#musicTab')
 for i in (40,4,48):
  page.click('#cue'+str(i));page.click('#remove');wait()
 assert '0 tracks' in page.inner_text('#count')
 assert take('#export')==base
 assert not errors,errors
 print('PASS scene list, privacy, preview, persistence, replacement, rejection, removal, exports, gallery, small screen')
 if (out/'Music-Room.html').exists():
  # The test browser restricts file: navigation. Serve only the exact standalone
  # document on loopback, then disable all network activity before importing.
  class Local(BaseHTTPRequestHandler):
   def do_GET(self):
    if self.path!='/':return self.send_error(404)
    path=out/'Music-Room.html'
    self.send_response(200)
    self.send_header('Content-Type','text/html')
    self.send_header('Content-Length',str(path.stat().st_size))
    self.end_headers()
    with path.open('rb') as f:shutil.copyfileobj(f,self.wfile)
  server=ThreadingHTTPServer(('127.0.0.1',0),Local)
  threading.Thread(target=server.serve_forever,daemon=True).start()
  visit(f'http://127.0.0.1:{server.server_port}/#music')
  server.shutdown()
  page.context.set_offline(True)
  page.click('#cue40');add('check440.wav')
  offline=take('#export');assert offline.startswith(base) and offline.endswith(b'BELLPCM1')
  assert not errors,errors
  page.click('#remove');wait()
  page.click('#queueMode')
  page.locator('#songFiles').set_input_files([str(out/'check440.wav'),str(out/'check660.mp3')]);wait()
  assert page.inner_text('#queueCount')=='2'
  offline=take('#export')
  assert offline.startswith(base) and offline.endswith(b'BELLPCM2')
  assert int.from_bytes(offline[-16:-12],'little')==2
  assert int.from_bytes(offline[-12:-8],'little')==4*24000
  assert not any(offline[-16-4*(49+2):-16-8])
  assert not errors,errors
  print('PASS offline music room with single cue and playlist-only exports')
 browser.close()
