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
# Compare prior release bytes before updating a locally restored asset.
previous={}
if not Path('assets/face44.png').exists() and Path('assets/zone13.png').exists():
    version,expected,off=('2.6.1','1d91c516c3aa08f7dc500872008171f1042c59d630ac23c6f0744e61714b7820',326976) if Path('assets/zone23.png').exists() else ('2.6','f998130f53f97d05b7496519762502aff3d33b2fe47485b644e05cfc4972e4bd',326464)
    if Path('assets/zone27.png').exists():version,expected,off='2.7.0','27c8144af4c0f0a6e83dd0dccea2aaab9c74695476937c7bd6f01c69c4a22229',341312
    if Path('assets/good639.png').exists():version,expected,off='5.5.0','0ebc4256098fb31de55bd13cb3e7650fbeda00bb5066cdbaa56721d0cbc6f058',719680
    elif Path('assets/hunt11.png').exists():version,expected,off='5.4.0','d7d36362fd62aca04f36f0443134d0f75fa50d86cc181f5da2048625a7fd8d72',682816
    elif Path('assets/chart0.png').exists():version,expected,off='5.3.0','c9459a1ead4271c2dc86023dbf137c795f0722b6e07bbcbb7adf20798208d7c3',657216
    elif Path('assets/hunt0.png').exists():version,expected,off='5.2.0','bb1bc04304001502cb674a035d1e22fabe9e87bcd765f23404f5107fbcb3d4a0',649536
    elif Path('assets/ring5.png').exists():version,expected,off='5.1.2','961b460a1ede4cec69633e88495b61cf4ea07599321062da1c52464e7aa10ca8',614208
    elif Path('assets/fiends.png').exists():version,expected,off='5.0.0','3e42fd97fc9edd9dd0b54689a93d9e3faa851778560210f97b7576b454fb2bb3',550208
    elif Path('assets/stones.png').exists():version,expected,off='4.1.1','a2bb7ede65462081f4a1651ccf9afb962e6078c77cdb9c60d6d12409abd3d22e',513344
    elif Path('assets/tokens.png').exists():version,expected,off='4.1.0','4631ebfe54c8baabaad16f699847a7abb9c088fa10385b4263343679ed3ebb0a',488256
    elif Path('assets/garb.png').exists():version,expected,off='3','754d6300167f228dab81cc822e5cd8d7f2ada84866580af272443ffbf836d353',460608
    elif Path('assets/relic12.png').exists():version,expected,off='2.11.0','8350655f9856a4504758b4348e58ac003d4a81eab78aa2b06cc053fb8087f791',448320
    elif Path('assets/s99.ogg').exists():version,expected,off='2.10.0','5819374e45fcbc6e35f2cf782b62dc63ce8dd2d4d11d969576336e13fbe4a4bb',431424
    elif Path('assets/font18.png').exists():version,expected,off='2.9.0','a739729ffb393655ea38bfcb4659f1b2608e6c5fdae8d99e9c79e4ac5b946fa9',415552
    elif Path('assets/icon33.png').exists():
        version,expected,off='2.8.0','be1c7995e9834bb3a897523ffb54aa161df7fac7dec31996301fa8d3bbf13b19',383296
    old=b''.join(p.read_bytes() for p in sorted(Path('release').glob(f'Lord-June-Build-{version}.exe.??')))
    if hashlib.sha256(old).hexdigest()==expected:
        while True:
            key,n=struct.unpack_from('<24sI',old,off)
            if not n:break
            off+=28
            previous[key.rstrip(b'\0').decode()]=old[off:off+n]
            off+=(n+3)&~3
pos = cnt = 0
while pos+28 <= len(pak):
    name, length = struct.unpack_from("<24sI",pak,pos)
    name = name.rstrip(b"\0").decode("ascii")
    pos += 28
    if not name: break
    if not all(c.isalnum() or c in "._-" for c in name) or name in ['.','..'] or pos+length>len(pak):raise ValueError(name)
    target=Path("assets",name)
    if not target.exists() or (name in previous and target.read_bytes()==previous[name]):target.write_bytes(pak[pos:pos+length])
    pos += (length+3)&~3
    cnt+=1
if pos!=len(pak):raise ValueError("Unexpected pack size")
print(f'Game restored to out/{manifest["file"]}, {cnt} packed assets verified.')
