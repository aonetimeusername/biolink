"""Draw the BioLink calculator icons (92x64 RGB PNG): a leaf with veins and a flower."""
import struct, zlib, sys
from pathlib import Path
W, H = 92, 64
def png(pixels, path):
    raw = b"".join(b"\0" + bytes(c for px in row for c in px) for row in pixels)
    def chunk(t, d): return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d) & 0xffffffff)
    Path(path).write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", W, H, 8, 2, 0, 0, 0))
                           + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))
def draw(bg, leaf, vein, petal, centre, stem):
    p = [[bg] * W for _ in range(H)]
    def put(x, y, c):
        if 0 <= x < W and 0 <= y < H: p[y][x] = c
    for y in range(8, 58):                       # leaf: lens shape, tip at top
        half = int(17 * (1 - ((y - 33) / 25.0) ** 2))
        for x in range(30 - half, 30 + half + 1): put(x, y, leaf)
    for y in range(8, 62): put(30, y, vein); put(31, y, vein)          # midrib + stalk
    for k in range(5):                                                 # side veins
        y0 = 18 + k * 8
        for d in range(9): put(30 - d, y0 + d // 2, vein); put(31 + d, y0 + d // 2, vein)
    for y in range(34, 62): put(68, y, stem); put(69, y, stem)          # flower stem
    cx, cy = 68, 22
    for dx, dy in ((0, -9), (9, 0), (0, 9), (-9, 0), (6, -6), (6, 6), (-6, 6), (-6, -6)):
        for y in range(-4, 5):
            for x in range(-4, 5):
                if x * x + y * y <= 16: put(cx + dx + x, cy + dy + y, petal)
    for y in range(-4, 5):
        for x in range(-4, 5):
            if x * x + y * y <= 14: put(cx + x, cy + y, centre)
    return p
png(draw((255, 255, 255), (70, 170, 70), (20, 90, 20), (230, 90, 160), (250, 210, 40), (30, 120, 30)), sys.argv[1])
png(draw((255, 220, 120), (40, 140, 40), (10, 70, 10), (210, 50, 130), (240, 180, 0), (20, 100, 20)), sys.argv[2])
print("icons written")
