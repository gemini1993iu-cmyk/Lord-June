"""Optional WAV inputs for editing the mix. Only accept the original source bytes."""
import csv
from hashlib import sha256
from pathlib import Path
from urllib.request import urlopen

ROOT = Path(__file__).resolve().parents[1]


def main():
    with (ROOT / 'notes/audio.tsv').open() as f:
        rows = list(csv.DictReader(f, delimiter='\t'))
    for row in rows:
        key = row['mixkit_id']
        if not key.isdecimal():
            raise ValueError(key)
        wav = ROOT / 'raw' / (key + '.wav')
        url = f'https://assets.mixkit.co/active_storage/sfx/{key}/{key}.wav'
        if wav.exists():
            content = wav.read_bytes()
        else:
            with urlopen(url, timeout=60) as response:
                content = response.read()
        if sha256(content).hexdigest() != row['wav_sha256']:
            raise SystemExit(f'Hash mismatch. Check {wav.name} against {url} before continuing.')
        if not wav.exists():
            wav.write_bytes(content)
        print('Verified', row['name'], wav.name)


if __name__ == '__main__':
    main()
