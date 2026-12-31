"""Generate original, transparent Orbit bezels for a 1024x600 display."""
from pathlib import Path
import struct
import zlib

out = Path(__file__).resolve().parent
W, H = 1024, 600
sizes = {"4x3": 800, "8x7": 686, "3x4": 450}
colors = {"graphite": (103, 128, 145), "neon": (50, 231, 225), "amber": (255, 172, 70)}

def chunk(kind, data):
    return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data) & 0xffffffff)

for shape, width in sizes.items():
    left = (W-width)//2
    right = left+width
    for theme, accent in colors.items():
        rows = bytearray()
        for y in range(H):
            rows.append(0)
            for x in range(W):
                if left <= x < right:
                    rows.extend((0, 0, 0, 0))
                    continue
                d = min(abs(x-left), abs(x-right+1))
                edge = min(x, W-1-x, y, H-1-y)
                base = 15 + (y//24 % 2)*2 + max(0, 8-edge)
                c = (base, base+5, base+11)
                if d < 3 or edge == 3:
                    c = accent
                elif d in (7, 8) or (y % 48 == 0 and d > 13):
                    c = tuple(v//3 for v in accent)
                elif d > 18 and (y + (x if x < left else W-x)) % 96 in (0, 1):
                    c = tuple(v//4 for v in accent)
                elif d > 22 and 265 < y < 335 and y % 9 < 3:
                    c = tuple(v//2 for v in accent)
                rows.extend((*c, 255))
        png = b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack(">IIBBBBB", W,H,8,6,0,0,0))
        png += chunk(b'IDAT', zlib.compress(rows, 9)) + chunk(b'IEND', b'')
        (out / f"bezel-{theme}-{shape}.png").write_bytes(png)
