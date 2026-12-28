"""Check the actual delivery page and hash files downloaded with its controls."""
from pathlib import Path
from playwright.sync_api import sync_playwright
from zipfile import ZipFile
from hashlib import sha256
import io, shutil, sys, threading
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from functools import partial
from download_page import out, release, exe, manifest
base=out/'unpack-test'/Path(exe).stem
hosted=len(sys.argv)>1
if not hosted:
    with ZipFile(out/'Lord-June-Offline.zip') as z:
        assert z.testzip() is None
        z.extractall(base)
    # Restrict the test to loopback. The managed Chromium blocks file URLs.
    handler=partial(SimpleHTTPRequestHandler, directory=str(base))
    server=ThreadingHTTPServer(('127.0.0.1',0),handler)
    threading.Thread(target=server.serve_forever,daemon=True).start()
    source='http://127.0.0.1:%s/Lord-June.html'%server.server_port
    media = base/'media'
else:
    source = sys.argv[1]
    media = release
with sync_playwright() as pw:
    b=pw.chromium.launch(executable_path=shutil.which('chromium'),headless=True,args=['--disable-dev-shm-usage'])
    page=b.new_page(viewport={'width':1360,'height':860}, accept_downloads=True)
    errors=[]
    page.on('pageerror',lambda e:errors.append(str(e)))
    page.on('response',lambda r:errors.append(str(r.status)+r.url) if r.status>=400 else None)
    page.goto(source)
    page.wait_for_selector('.get',timeout=4000)
    page.evaluate('document.fonts.ready')
    page.screenshot(path=str(out/'delivery.png'))
    for loc in ['.get','.download']+(['.zip'] if hosted else []):
        for a in page.locator(loc).all():
            with page.expect_download(timeout=45000) as d:
                a.click()
            file=d.value
            n=file.suggested_filename
            data=file.path().read_bytes()
            file.delete()
            if n==exe:
                assert sha256(data).hexdigest()==manifest['sha256']
            elif n=='Lord-June-Download.html':
                assert data==(out/n).read_bytes()
            elif n.endswith('.zip'):
                with ZipFile(io.BytesIO(data)) as archive:
                    assert sha256(archive.read(exe)).hexdigest()==manifest['sha256']
            else:
                assert data==(media/n).read_bytes()
            print(n,len(data),'verified')
    for v in page.locator('video').all():
        v.evaluate('(video)=>{video.muted=true;video.play()}')
        page.wait_for_function('v=>v.currentTime>0.1',arg=v.element_handle(),timeout=7500)
        print(v.evaluate('v=>[v.duration,v.videoWidth]'))
    page.locator('.shot').first.click()
    page.keyboard.press('ArrowRight')
    assert page.locator('#caption').inner_text()=='Maelin at the counter'
    page.keyboard.press('Escape')
    page.set_viewport_size({'width':390,'height':824})
    assert page.evaluate('document.documentElement.scrollWidth<=390')
    assert not errors, errors
    print('Videos, gallery, phone layout and downloads passed')
    b.close()
