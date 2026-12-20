"""Compare a fresh Build 1 pack and both Windows binaries, without launching them."""
from hashlib import sha256
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RELEASE = '4f3cced77ebba8344322a6a9026c054244040f77d4adb0d7a8dee0ce20db5e3f'
PACK = '3d287abecaed8a3fd2272c63e1c7471b9d19efeccce7bb690f1399214bebf232'


def verify(path, expected_hash=None, payload=None):
    data = (ROOT / path).read_bytes()
    if expected_hash and sha256(data).hexdigest() != expected_hash:
        raise SystemExit(f'{path} differs from the Build 1 reference')
    if payload is not None and payload not in data:
        raise SystemExit(f'{path} does not embed the original game data')
    print('OK', path, len(data), 'bytes')
    return data


if __name__ == '__main__':
    game = verify('june.pak', PACK)
    verify('release/LordJune-Chapter-I.exe', RELEASE, game)
    verify('out/LordJune.exe', payload=game)
