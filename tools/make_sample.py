"""Writes samples/plate_scratch.pgm: a synthetic brushed-metal plate with a scratch and a dent."""
import math
import random
from pathlib import Path

W, H = 800, 600
rng = random.Random(7)
rows = [rng.gauss(0, 7) for _ in range(H)]
out = bytearray()
for y in range(H):
    for x in range(W):
        v = 150 + 25 * math.cos((x - W / 2) / W * 2) + rows[y] + rng.gauss(0, 3)
        if 250 < x < 520 and abs(y - (180 + (x - 250) * 0.45)) < 1.6:
            v -= 75
        d = math.hypot(x - 590, y - 420)
        if d < 26:
            v += 45 * math.sin(d / 26 * math.pi * 2)
        out.append(max(0, min(255, round(v))))
path = Path(__file__).resolve().parent.parent / "samples" / "plate_scratch.pgm"
path.write_bytes(b"P5\n%d %d\n255\n" % (W, H) + out)
print(path.name, len(out))
