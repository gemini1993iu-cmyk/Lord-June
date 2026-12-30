"""Compare line detail on both sides of the shipped resident reply shots.

Run after WEBP_STILLS=1 ./acting_test. The optional argument points to
a directory of stills from another build. This is a rendering regression
check. Composition, gesture and character design still need visual review.
"""
from math import sqrt
from pathlib import Path
from statistics import median, quantiles
import sys
from PIL import Image

def detail(pixels, x0):
    # Equal windows above the subtitles, centred on the two actors.
    rows = [[sum(pixels[x, y][:3]) for x in range(x0, x0 + 363)]
            for y in range(88, 360)]

    def variation(step):
        vertical = sum((a - b) ** 2
                       for row, other in zip(rows, rows[step:])
                       for a, b in zip(row, other))
        horizontal = sum((a - b) ** 2 for row in rows
                         for a, b in zip(row, row[step:]))
        height, width = len(rows), len(rows[0])
        return vertical / ((height - step) * width) + horizontal / (height * (width - step))

    return sqrt(variation(1) / variation(4))

def compare(directory):
    cast, june = [], []
    for index in range(2700, 2742):
        with Image.open(directory / f"still{index}.webp") as shot:
            assert shot.size == (1152, 648) and shot.mode in ("RGB", "RGBA")
            pixels = shot.load()
            cast.append(detail(pixels, 92))
            june.append(detail(pixels, 627))
    lower, middle, upper = quantiles(cast, n=4, method="inclusive")
    score = median(june)
    print(f"42 replies. Cast median {middle:.3f}, middle half {lower:.3f} to {upper:.3f}, June {score:.3f}")
    # Allow some variation between lighting set-ups and WebP encoders.
    if abs(score / middle - 1) > .15:
        raise SystemExit("Check June's ink and sampling against the cast at native resolution.")

if __name__ == "__main__":
    compare(Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).resolve().parents[1] / "out")
