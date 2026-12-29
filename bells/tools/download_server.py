"""Serve only the game download, gallery and videos on the owner's Cloud preview."""
import mimetypes
import re
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import urlsplit
from download_page import movies, out, release, tools
exe="Lord-June-Build-6.2.1.exe"

folder = out / 'downloads'
routes = {'/':folder/'index.html', '/index.html':folder/'index.html'}
routes.update({'/music':folder/'index.html', '/music/':folder/'index.html',
               '/download/Music-Room.html':out/'Music-Room.html'})
routes['/watch/June-6.2.1.mp4']=release/'June-6.2.1.mp4'
routes['/download/June-6.2.1.mp4']=release/'June-6.2.1.mp4'
for name in [exe,'Lord-June-Windows.zip']:
    routes['/download/'+name] = folder/name
for name,*_ in movies:
    for prefix in ('/watch/', '/download/'):
        routes[prefix+name] = release/name
for path in (tools/'art').iterdir():
    if path.suffix in ('.webp','.ttf'):
        routes['/art/'+path.name] = path

class Handler(BaseHTTPRequestHandler):
    def do_HEAD(self):
        self.serve(False)

    def do_GET(self):
        try:
            self.serve(True)
        except (ConnectionResetError, BrokenPipeError):
            pass

    def serve(self, send_body):
        key = urlsplit(self.path).path
        path = routes.get(key)
        if not path or not path.is_file():
            return self.send_error(404)
        size = path.stat().st_size
        first, last = 0, size-1
        request = self.headers.get('Range')
        if request:
            match = re.fullmatch(r'bytes=(\d{0,16})-(\d{0,16})',request)
            if match and any(match.groups()):
                a, b = match.groups()
                first = int(a) if a else max(0,size-int(b))
                if a and b:
                    last = min(int(b),size-1)
            else:
                first = size
            if first > last:
                self.send_response(416)
                self.send_header('Content-Range',f'bytes */{size}')
                self.end_headers()
                return
        length = last-first+1
        self.send_response(206 if request else 200)
        if request:
            self.send_header('Content-Range',f'bytes {first}-{last}/{size}')
        self.send_header('Accept-Ranges','bytes')
        self.send_header('Content-Length',str(length))
        self.send_header('Cache-Control','private, no-store')
        self.send_header('X-Content-Type-Options','nosniff')
        self.send_header('Referrer-Policy','no-referrer')
        self.send_header('Content-Type', 'application/octet-stream' if path.name == exe else mimetypes.guess_type(path.name)[0] or 'application/octet-stream')
        if key.startswith('/download/'):
            self.send_header('Content-Disposition',f'attachment; filename="{path.name}"')
        self.end_headers()
        if send_body:
            with path.open('rb') as file:
                file.seek(first)
                while length:
                    block = file.read(min(length,256*1024))
                    if not block:
                        break
                    self.wfile.write(block)
                    length -= len(block)

if __name__ == '__main__':
    ThreadingHTTPServer(('0.0.0.0',3000), Handler).serve_forever()
