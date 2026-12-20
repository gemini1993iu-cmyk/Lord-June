"""Compare a rebuilt PE with the reference, allowing a different COFF timestamp."""
from pathlib import Path
from hashlib import sha256
import json, os, struct
os.chdir(Path(__file__).resolve().parents[1])
m=json.loads(Path("release/manifest.json").read_text())
parts=[]
for p in m["parts"]:
    data=Path("release",p["file"]).read_bytes()
    if sha256(data).hexdigest()!=p["sha256"]:raise SystemExit("Bad part "+p["file"])
    parts.append(data)
reference=b"".join(parts)
if sha256(reference).hexdigest()!=m["sha256"]:raise SystemExit("Bad EXE")
def normalized(b):
    h=struct.unpack_from("<I",b,60)[0]
    if b[:2]!=b"MZ" or b[h:h+4]!=b"PE\0\0":raise ValueError("Expected a PE")
    return b[:h+8]+bytes(4)+b[h+12:]
if normalized(reference)!=normalized(Path('out',m['file']).read_bytes()):raise SystemExit("Rebuild differs beyond the timestamp")
if sha256(Path('june.pak').read_bytes()).hexdigest()!=m["pack"]["sha256"]:raise SystemExit("Media differs")
print("Release verified. Rebuild matches after ignoring the linker timestamp.")
