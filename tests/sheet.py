# SPDX-License-Identifier: MPL-2.0
# python3 tests/sheet.py FOLDER OUTPUT.png: a sheet of the screenshots
import sys
from pathlib import Path
from PIL import Image
f = sorted(p for p in Path(sys.argv[1]).glob("[0-9][0-9]*-*.png"))
w = 6
s = Image.new("RGB", (w * 250 + 10, (len(f) + w - 1) // w * 250 + 10), (200, 204, 208))
for i, p in enumerate(f):
    s.paste(Image.open(p).convert("RGB").resize((240, 240)), (10 + i % w * 250, 10 + i // w * 250))
s.save(sys.argv[2])
