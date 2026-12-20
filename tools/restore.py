"""Restore missing game sounds from the archived game without executing it."""
import csv
from hashlib import sha256
from pathlib import Path
import struct

ROOT = Path(__file__).resolve().parents[1]
EXE_HASH = '4f3cced77ebba8344322a6a9026c054244040f77d4adb0d7a8dee0ce20db5e3f'


def main():
    with (ROOT / 'notes/audio.tsv').open() as f:
        clips = {row['name']+'.ogg': row['ogg_sha256'] for row in csv.DictReader(f, delimiter='\t')}
    assets = ROOT / 'assets'
    missing = {name for name in clips if not (assets / name).exists()}
    if not missing:
        return
    data = (ROOT / 'release/LordJune-Chapter-I.exe').read_bytes()
    if sha256(data).hexdigest() != EXE_HASH:
        raise SystemExit('The reference EXE has changed. Restore it from the Build 1 archive.')
    pos = 229552  # .incbin start in this exact release
    while missing:
        field, size = struct.unpack_from('<24sI', data, pos)
        name = field.rstrip(b'\0').decode('ascii')
        if not name:
            raise SystemExit(f'Incomplete package. Missing {sorted(missing)}')
        pos += 28
        if name in missing:
            sound = data[pos:pos+size]
            if sha256(sound).hexdigest() != clips[name]:
                raise SystemExit(f'Unexpected sound data for {name}')
            (assets / name).write_bytes(sound)
            missing.remove(name)
            print('Restored', name)
        pos += (size+3) & ~3


if __name__ == '__main__':
    main()
