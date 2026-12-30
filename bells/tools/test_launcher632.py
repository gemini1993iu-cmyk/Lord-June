from pathlib import Path
from playwright.sync_api import sync_playwright
from zipfile import ZipFile
import shutil,os
os.chdir(Path(__file__).resolve().parents[1])
with ZipFile('release/Lord-June-6.3.2-Launcher.zip') as z:
 pagefile=Path(z.extract(z.namelist()[0],'out')).resolve()
with sync_playwright() as p:
 b=p.chromium.launch(headless=True,executable_path=shutil.which('chromium'),args=['--disable-dev-shm-usage'])
 page=b.new_page(accept_downloads=True)
 errors=[];queries=[]
 page.on("pageerror",lambda exc:errors.append(str(exc)))
 def routefn(route):
  part=Path(route.request.url).name
  queries.append(part)
  if part.startswith("June-6.3.2-2-") and queries.count(part)==1:
   route.fulfill(status=503,body="testing retry",headers={'access-control-allow-origin':'*'})
   return
  route.fulfill(path='release/'+part,headers={'access-control-allow-origin':'*'})
 page.route('https://raw.githubusercontent.com/**',routefn)
 page.route('http://127.0.0.1:31465/',lambda route:route.fulfill(path=pagefile,content_type='text/html'))
 page.goto('http://127.0.0.1:31465/')
 assert page.locator('#get').is_visible()
 assert page.locator('.scene').count()==49
 captions=set()
 for i in range(27):
  page.locator('#shot').evaluate('(img)=>img.decode()')
  captions.add(page.locator('#caption').inner_text())
  page.click('#forward')
 assert len(captions)==27
 print('All previews decoded',flush=True)
 with page.expect_download(timeout=60000) as download:page.click('#get')
 f=download.value
 assert f.suggested_filename=='Lord-June-Build-6.3.2.exe'
 assert f.path().read_bytes()==Path('out/Lord-June-Build-6.3.2.exe').read_bytes()
 assert len(set(queries))==11 and len(queries)==12,queries
 assert not errors,errors
 print('Original download matches verified exe',flush=True)
 b.close()
