"""Download the selected generic portrait assets. Only the container format changes."""
import hashlib, subprocess, urllib.request, concurrent.futures, pathlib, os
os.chdir(pathlib.Path(__file__).resolve().parents[1])
def get(line):
    ident, digest, url = line.split()
    data = urllib.request.urlopen(url, timeout=35).read()
    if hashlib.sha256(data).hexdigest()!=digest: raise ValueError(url)
    subprocess.run(['convert','webp:-','-strip','PNG32:assets/face'+ident+'.png'],input=data,check=True)
with concurrent.futures.ThreadPoolExecutor(5) as executor:
    list(executor.map(get,pathlib.Path("notes/portraits.tsv").read_text().splitlines()))
