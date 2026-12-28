"""Use isolated browser storage and generated tones. No personal music is loaded."""
from pathlib import Path as P
from http.server import ThreadingHTTPServer
from playwright.sync_api import sync_playwright
from download_server import routes,Handler,exe
import os,shutil,struct,subprocess,sys,threading
os.chdir(P(__file__).resolve().parents[1])
out=P('out')
if '--stage' in sys.argv:
 for path in ['/','/music/','/music','/index.html']:routes[path]=out/'staging/index.html'
 routes['/download/'+exe]=out/'staging'/exe
server=ThreadingHTTPServer(('127.0.0.1',0),Handler)
threading.Thread(target=server.serve_forever,daemon=True).start()
url=f'http://127.0.0.1:{server.server_port}/music/'
for hz in [330,440,660,880]:
 subprocess.run(['ffmpeg','-loglevel','error','-y','-f','lavfi','-i',f'sine=frequency={hz}:sample_rate=24000:duration=5',str(out/f'{hz}.wav')],check=True)
with sync_playwright() as p:
 browser=p.chromium.launch(headless=True,executable_path=shutil.which('chromium'),args=['--disable-dev-shm-usage','--autoplay-policy=no-user-gesture-required'])
 page=browser.new_page(viewport={'width':1366,'height':885},accept_downloads=True)
 errors=[];urls=[]
 page.on('pageerror',lambda err:errors.append(str(err)))
 page.on('request',lambda r:urls.append((r.method,r.url[:100])) if r.url.startswith('http') else None)
 page.set_default_timeout(15000)
 def wait():
  page.wait_for_function("!document.querySelector('#export').disabled && document.querySelectorAll('.scene').length===49")
 def press(selector):
  page.click(selector);wait()
 def shot(name):
  page.evaluate('document.fonts.ready')
  page.screenshot(path=str(out/(name+'.jpg')),quality=92,full_page=True)
 def upload(selector,files):
  page.locator(selector).set_input_files([str(out/f'{i}.wav') for i in files]);wait()
  assert 'error' not in page.locator('#report').get_attribute('class') if page.locator('#report').get_attribute('class') else True
 def export(n):
  with page.expect_download(timeout=60000) as download:page.click('#export')
  file=download.value
  path=out/'playlist590.exe';file.save_as(str(path));file.delete()
  with path.open('rb') as f:
   f.seek(-16,2)
   assert struct.unpack('<II8s',f.read())==(n,48000,b'BELLPCM2')
  return subprocess.check_output(['./score_test',str(path)]).decode()
 page.goto(url);wait()
 assert page.inner_text('#sceneTitle')=='Opening theme'
 shot('opening590')
 upload('#file',[660]);press('#cue4');upload('#file',[880])
 press('#queueMode');shot('emptyqueue590')
 upload('#songFiles',[440,330,880])
 assert page.locator('#songs li').count()==3
 press('#songs li:nth-child(2) [title="Move up"]')
 press('#songs li:nth-child(3) [title="Remove"]')
 assert '330.wav' in page.inner_text('#songs li:first-child')
 page.select_option('#crossfade','2');wait()
 page.reload();wait()
 assert page.inner_text('#queueCount')=='2'
 assert page.inner_text('#cue40 small')=='Playlist'
 assert page.inner_text('#cue41 small')=='660.wav'
 assert page.inner_text('#cue4 small')=='880.wav'
 press('#queueMode')
 assert page.input_value('#crossfade')=='2'
 press('#mixAction')
 page.wait_for_function("document.querySelector('#mixPlayer').currentTime>.05")
 assert '330.wav → 440.wav' in page.inner_text('#mixLabel')
 assert abs(page.evaluate('mixPlayer.duration')-5.25)<.02
 shot('mix590')
 press('#songs li:nth-child(2) .listen');press('#mixAction')
 page.wait_for_function("document.querySelector('#mixLabel').textContent.includes('440.wav → 330.wav')")
 page.set_viewport_size({'width':375,'height':812});shot('mobilemix590')
 assert page.evaluate('document.documentElement.scrollWidth<=innerWidth')
 page.set_viewport_size({'width':1366,'height':885})
 assert all(u==('GET',url) for u in urls),urls
 result=export(2);print(result)
 assert 'song 0, frames 119999, frequency 330' in result and 'song 1, frames 119999, frequency 440' in result
 assert 'cue 41,' in result and 'cue 4,' in result
 press('#songs li:first-child [title="Remove"]')
 press('#mixAction');page.wait_for_function("document.querySelector('#mixLabel').textContent.includes('440.wav → 440.wav')")
 page.locator('#songFiles').set_input_files({'name':'bad.mp3','mimeType':'audio/mpeg','buffer':b'not music'})
 wait();assert 'unchanged' in page.inner_text('#report')
 press('#songs li:first-child [title="Remove"]')
 press('#sceneMode');assert page.inner_text('#cue40 small')=='Original'
 assert page.inner_text('#cue4 small')=='880.wav'
 assert not errors,errors
 browser.close()
print('PASS opening selection, priority, import order, removal, persistence, crossfade preview, loop, errors, desktop, mobile, trailer and browser privacy')
server.shutdown()
