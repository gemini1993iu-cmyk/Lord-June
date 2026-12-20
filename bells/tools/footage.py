"""Reassemble the original gameplay MP4 from the versioned binary parts."""
from pathlib import Path
from hashlib import sha256
folder = Path(__file__).resolve().parents[1] / 'release'
def restore():
    filename = folder/'Chapter-One.mp4'
    if filename.is_file():
        return
    digest = (folder/'footage'/'sha256').read_text().strip()
    data = b''.join(p.read_bytes() for p in sorted((folder/'footage').glob('Chapter-One.mp4.*')))
    if sha256(data).hexdigest() != digest:
        raise ValueError('Gameplay footage does not match release')
    filename.write_bytes(data)
if __name__=='__main__':
    restore()
