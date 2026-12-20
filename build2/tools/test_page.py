from playwright.sync_api import sync_playwright
from pathlib import Path
import json, os, sys, hashlib, shutil, threading
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
os.chdir(Path(__file__).resolve().parents[1])
Path("out").mkdir(exist_ok=True)
server=ThreadingHTTPServer(("127.0.0.1",0),SimpleHTTPRequestHandler)
threading.Thread(target=server.serve_forever,daemon=True).start()
online='online' in sys.argv
source=Path('Download.html' if online else 'out/Lord-June-Download.html').resolve()
with sync_playwright() as playwright:
    browser=playwright.chromium.launch(headless=True,executable_path=shutil.which('chromium'),args=['--disable-dev-shm-usage','--autoplay-policy=no-user-gesture-required'])
    page=browser.new_page(viewport={'width':1340,'height':960})
    errors=[]
    page.on('pageerror',lambda e:errors.append(str(e)))
    
    page.goto(f'http://127.0.0.1:{server.server_port}/'+str(source.relative_to(Path.cwd())),timeout=50000)
    if not online:page.context.set_offline(True)
    page.evaluate('document.fonts.ready')
    page.screenshot(path='out/desktop.png',full_page=True)
    for i in range(3):
        with page.expect_download(timeout=65000) as event:
            page.locator(f'[data-index="{i}"]:not(.viewer)').click()
        download=event.value
        requested=download.suggested_filename
        path=download.path()
        h=hashlib.file_digest(path.open('rb'),'sha256').hexdigest()
        print(requested,h,flush=True)
        expected = json.loads(Path('release/manifest.json').read_text())['sha256'] if i==0 else hashlib.file_digest(Path('release',requested).open('rb'),'sha256').hexdigest()
        assert h==expected
        download.delete()
    page.locator('.viewer').first.click()
    page.wait_for_function('document.querySelector("video").currentTime>0.1',timeout=6000)
    page.locator('.viewer').last.click()
    page.wait_for_function('document.querySelectorAll("video")[1].currentTime>0.1',timeout=6000)
    print('Media',page.evaluate('[...document.querySelectorAll("video")].map(v=>[v.paused,v.duration,v.videoWidth])'))
    page.locator('.shot').first.click()
    page.keyboard.press('ArrowRight')
    assert page.locator('#caption').inner_text()=='Omnia at the ford'
    page.keyboard.press('Escape')
    page.set_viewport_size({'width':390,'height':820})
    page.evaluate('window.scrollTo({top:0,behavior:"instant"})')
    page.screenshot(path='out/phone.png')
    print('Viewport',page.evaluate('[document.documentElement.scrollWidth,window.innerWidth]'))
    assert not errors,errors
    browser.close()
server.shutdown()
print('Page test passed')
