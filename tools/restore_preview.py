"""Join the original game trailer and verify that it matches the first release."""
from hashlib import sha256
from pathlib import Path

FOLDER = Path(__file__).resolve().parents[1] / 'release/Previews'
EXPECTED = '5d7d626afd086a7db00cd2e8071d7c5f4fa717ef6e68a1dd9596ad9aebbfe8c5'


def main():
    target = FOLDER / 'First-Look.mp4'
    if target.exists():
        if sha256(target.read_bytes()).hexdigest() != EXPECTED:
            raise SystemExit('Existing video differs from Build 1. Move it before restoring.')
        print('Already verified', target)
        return
    data = b''.join((FOLDER / 'original' / f'First-Look.mp4.part{i:02}').read_bytes()
                    for i in range(3))
    if sha256(data).hexdigest() != EXPECTED:
        raise SystemExit('Original video parts failed verification.')
    with target.open('xb') as f:
        f.write(data)
    print('Restored and verified', target)


if __name__ == '__main__':
    main()
