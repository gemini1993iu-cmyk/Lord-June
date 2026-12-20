"""Verify and join release parts. Restore missing assets without overwriting edits."""
import hashlib, json, os, struct
from pathlib import Path
os.chdir(Path(__file__).resolve().parents[1])
manifest = json.loads(Path("release/manifest.json").read_text())
def checked(data, meta):
    if len(data)!=meta["bytes"] or hashlib.sha256(data).hexdigest()!=meta["sha256"]:
        raise SystemExit("Wrong size or checksum for "+meta.get("file","asset pack"))
    return data
exe = checked(b"".join(checked(Path("release", part["file"]).read_bytes(), part) for part in manifest["parts"]),manifest)
pack = manifest["pack"]
base = pack["offset"]
pak = checked(exe[base:base+pack["bytes"]], pack)
Path("out").mkdir(exist_ok=True)
Path("out",manifest["file"]).write_bytes(exe)
Path("assets").mkdir(exist_ok=True)
pos = cnt = 0
while pos+28 <= len(pak):
    name, length = struct.unpack_from("<24sI",pak,pos)
    name = name.rstrip(b"\0").decode("ascii")
    pos += 28
    if not name: break
    if not all(c.isalnum() or c in "._-" for c in name) or name in ['.','..'] or pos+length>len(pak):raise ValueError(name)
    target=Path("assets",name)
    if not target.exists():target.write_bytes(pak[pos:pos+length])
    pos += (length+3)&~3
    cnt+=1
if pos!=len(pak):raise ValueError("Unexpected pack size")
print(f'Game restored to out/{manifest["file"]}, {cnt} packed assets verified.')
