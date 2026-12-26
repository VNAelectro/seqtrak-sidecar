#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Draws the boot logo and writes app/logo.h: four 4-bit masks (SEQTRAK, then the panel, SIDECAR and its edge).
An original drawing: the FM-1's own panel, SIDECAR over it, and SEQTRAK above, both in the same monoline letters.
    python3 tools/gen_logo.py        (needs Pillow; app/logo.h is committed, so a build does not)"""
from math import cos, sin, pi
from pathlib import Path
from PIL import Image, ImageDraw
W, H, S = 224, 102, 8
def new(): 
    im = Image.new("L", (W * S, H * S), 0)
    return im, ImageDraw.Draw(im)
def box(d, x, y, w, h, r=0, **k): d.rounded_rectangle([x * S, y * S, (x + w) * S - 1, (y + h) * S - 1], r * S, **k)

# the panel: ink, with the FM-1's layout left bare in thin lines
panel, d = new()
box(d, 0, 6, W, H - 6, 9, fill=255)
box(d, 150, 0, 34, 14, 3, fill=255)                      # the coupling on top
def ring(x, y, r):
    d.ellipse([(x - r) * S, (y - r) * S, (x + r) * S, (y + r) * S], outline=0, width=S)
    d.line([x * S, y * S, (x + r * .6) * S, (y - r * .6) * S], fill=0, width=S)
for x in (16, 40):
    for y in (22, 44): ring(x, y, 8)
for x in (132, 156, 180, 204): ring(x, 22, 8)
box(d, 58, 13, 56, 42, 3, outline=0, width=S)
for i in range(12):
    for j in range(9): d.ellipse([(63 + i * 4) * S, (17 + j * 4) * S, (65 + i * 4) * S, (19 + j * 4) * S], fill=0)
for i in range(6):
    for j in range(2): box(d, 125 + i * 15, 36 + j * 12, 12, 9, 2, outline=0, width=S)
for i in range(16): box(d, 9 + i * 13, 80, 11, 17, 2, outline=0, width=S)
for i in (0, 1, 2, 4, 5, 7, 8, 9, 11, 12, 14): box(d, 15.5 + i * 13, 62, 11, 15, 2, outline=0, width=S)

# the letters, as centre lines: up to w wide, y 0 (top)..h, corners of radius R
def arc(cx, cy, r, a, b): return [(cx + r * cos(t * pi / 180), cy + r * sin(t * pi / 180)) for t in range(a, b + (1 if b > a else -1), 3 if b > a else -3)]
def glyphs(h, R, w=20):
    m, k = h / 2, h / 62
    ring_ = arc(w - R, R, R, 0, -90) + arc(R, R, R, -90, -180) + arc(R, h - R, R, 180, 90) + arc(w - R, h - R, R, 90, 0) + [(w, R)]
    r2 = min(R, m / 2)                                   # S: two half-height bowls
    return {
        "S": (w, [arc(w - r2, r2, r2, 0, -90) + arc(r2, r2, r2, -90, -180) + arc(r2, m - r2, r2, 180, 90) + arc(w - r2, m + r2, r2, -90, 0) + arc(w - r2, h - r2, r2, 0, 90) + arc(r2, h - r2, r2, 90, 180)]),
        "I": (0, [[(0, 0), (0, h)]]),
        "D": (w, [[(0, h), (0, 0)] + arc(w - R, R, R, -90, 0) + arc(w - R, h - R, R, 0, 90) + [(0, h)]]),
        "E": (17, [[(17, 0), (0, 0), (0, h), (17, h)], [(0, m), (14, m)]]),
        "C": (w, [[(w, max(R, 14 * k))] + arc(w - R, R, R, 0, -90) + arc(R, R, R, -90, -180) + arc(R, h - R, R, 180, 90) + arc(w - R, h - R, R, 90, 0) + [(w, h - max(R, 14 * k))]]),
        "A": (w, [[(0, h)] + arc(R, R, R, 180, 270) + arc(w - R, R, R, -90, 0) + [(w, h)], [(0, 38 * k), (w, 38 * k)]]),
        "R": (w, [[(0, h), (0, 0)] + arc(w - r2, r2, r2, -90, 0) + arc(w - r2, 34 * k - r2, r2, 0, 90) + [(0, 34 * k)], [(9, 34 * k), (w, h)]]),
        "Q": (w, [ring_, [(w - 8, h - 9), (w + 1, h + 1)]]),
        "T": (w, [[(0, 0), (w, 0)], [(w / 2, 0), (w / 2, h)]]),
        "K": (w - 2, [[(0, 0), (0, h)], [(w - 2, 0), (0, 36 * k)], [(6, 27 * k), (w - 2, h)]]),
    }
def word(text, width, x, y, gap, G, h):
    im = Image.new("L", (W * S, h * S), 0)
    d = ImageDraw.Draw(im)
    for c in text:
        w, paths = G[c]
        for p in paths:
            q = [((x + a) * S, (y + b) * S) for a, b in p]
            d.line(q, fill=255, width=int(width * S), joint="curve")
            for a, b in q: d.ellipse([a - width * S / 2, b - width * S / 2, a + width * S / 2, b + width * S / 2], fill=255)
        x += w + gap
    return im
def sidecar(width): return word("SIDECAR", width, 14.5, 22, 13, glyphs(62, 9), H)
SEQ_H, SEQ = 36, glyphs(28, 7)
def seqtrak():
    x, gap = 14.5, 0
    gap = (W - 2 * x - sum(SEQ[c][0] for c in "SEQTRAK")) / 6     # as wide as SIDECAR
    return word("SEQTRAK", 5, x, 4, gap, SEQ, SEQ_H)
def out(name, im):
    px = im.resize((W, im.height // S), Image.BOX).load()
    v = [(px[x, y] + 8) // 17 | (px[x + 1, y] + 8) // 17 << 4 for y in range(im.height // S) for x in range(0, W, 2)]
    rows = "\n".join("    " + ",".join(map(str, v[i:i + 32])) + "," for i in range(0, len(v), 32))
    return f"static const uint8_t {name}[{len(v)}] = {{\n{rows}\n}};\n"
Path(__file__).parents[1].joinpath("app/logo.h").write_text(
    "/* SPDX-License-Identifier: MPL-2.0 */\n/* Made by tools/gen_logo.py: do not edit. 4 bits a pixel, the left pixel in the low nibble. */\n#pragma once\n"
    f"#define LOGO_W {W}\n#define LOGO_H {H}\n#define SEQ_H {SEQ_H}\n" + out("LOGO_SEQ", seqtrak()) + out("LOGO_PANEL", panel) + out("LOGO_WORD", sidecar(7)) + out("LOGO_EDGE", sidecar(11)))
