"""Split the offline Windows build for Git transport and pin the packed media."""
import hashlib, json, pathlib, os
from pathlib import Path
os.chdir(Path(__file__).resolve().parents[1])
path = Path("out/Lord-June-Build-2.11.0.exe")
pak = Path("june.pak").read_bytes()
exe = path.read_bytes()
def entry(data):
    return dict(bytes=len(data), sha256=hashlib.sha256(data).hexdigest())
manifest = dict(file=path.name, **entry(exe), pack=dict(offset=exe.index(pak), **entry(pak)), parts=[])
step=9950000
for n, start in enumerate(range(0, len(exe), step)):
    data = exe[start:start+step]
    name = f"{path.name}.{n:02d}"
    Path("release", name).write_bytes(data)
    manifest["parts"].append(dict(file=name, **entry(data)))
Path("release/manifest.json").write_text(json.dumps(manifest, indent=2)+"\n")
print(manifest["sha256"], path)
