#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Writes docs/MENUS.md (every page, from app/map.h and app/deep.h) and takes every picture of the documentation, in the simulator,
with the simulated SEQTRAK of app/fake.c.
    ./build.sh --host && python3 tools/gen_docs.py        (needs Pillow)"""
import os, re, subprocess, sys, tempfile
from pathlib import Path
from PIL import Image, ImageChops
ROOT = Path(__file__).resolve().parent.parent
HOST, IMG = ROOT / "app/build/host/sidecar_host", ROOT / "docs/images"
MENU = IMG / "menus"
MENU.mkdir(parents=True, exist_ok=True)
GREY = (128, 132, 137)
SLIDERS = "".join(f"midi {c} {n:02X} {v:02X}\n" for c, n, v in
                  [("B7", 0x1C, 0x50)])
SMP = "sysex F0 43 10 7F 1C 0C 50 0A 00 00 56 6F 63 61 6C 20 31 F7\n"
DARK = "tap GLO\nturn ALGO 3 100\nturn K1 1 100\nwait 60\ntap HOME\nwait 100\n"

def run(script, wait=9000, dark=False, **env):
    """Plays a script on the simulator; its screenshots, by name."""
    with tempfile.TemporaryDirectory() as d:
        (Path(d) / "s.txt").write_text((f"wait {wait}\n" if wait else "") + (DARK if dark else "") + (SLIDERS if wait else "") + script)
        e = {**os.environ, "FM1B_FLASH": "", "SIDECAR_FAKE": "0", "SIDECAR_FAKE_DEMO": "1", "SIDECAR_FAKE_BATT": "78", **env}
        r = subprocess.run([HOST, f"{d}/s.txt", d], env=e, capture_output=True, text=True)
        if r.returncode:
            sys.exit(r.stdout[-2000:] + r.stderr[-2000:])
        return {p.stem: Image.open(p).convert("RGB").resize((240, 240), 0) for p in sorted(Path(d).glob("*.png"))}

def sheet(name, pics, cols=4):
    """Pictures side by side, on a grey that suits a light page and a dark one."""
    cols = min(cols, len(pics))
    rows = (len(pics) + cols - 1) // cols
    s = Image.new("RGBA", (cols * 250 - 10, rows * 250 - 10), (0, 0, 0, 0))
    for i, p in enumerate(pics):
        s.paste(p, (i % cols * 250, i // cols * 250))
    s.save(IMG / f"{name}.png", optimize=True)

# ---- the pages, read from the code
src = (ROOT / "app/map.h").read_text()
deep = (ROOT / "app/deep.h").read_text()
LAB = dict(re.findall(r"\[(\w+)\] = (?:CC|CCG|SX|LOC)\(\"([^\"]*)\"", src)) | dict(re.findall(r"\[(\w+)\] = \{\"([^\"]*)\"", src + deep))
SEC = re.findall(r'"([^"]*)"', re.search(r"SEC\[\] = \{(.*?)\};", deep, re.S)[1])
ENTRY = r'\{"([^"]+)", (G_\w+), \{(\w+), (\w+), (\w+), (\w+)(?:, (\d+))?\}\}'
def pages(name):
    m = re.search(rf"PG_{name}\[\] = \{{(.*?)\}};", src, re.S)[1]
    if m.startswith("DEEP_"):
        m = re.search(rf"#define {m.strip()} (.*?)\n(?!    )", deep, re.S)[1]
    return [(t, g, k, int(s or 0)) for t, g, *k, s in re.findall(ENTRY, m)]
PG = {n: pages(n) for n in "HOME SEL ENV LFO DRUM SYNTH DX SMP FX ARP SEQ GLO SAVE COPY".split()}
assert all(PG.values()) and len(PG["SYNTH"]) > 50, "map.h or deep.h: pages not understood"

def label(p, page):
    if p == "P_NONE":
        return ""
    if p == "P_FX1" and page == "Mute & FX":
        return "Effect"
    m = re.fullmatch(r"Setting (\d)", LAB[p])
    return f"setting {m[1]} *" if m else LAB[p]
def title(t, short=False): return t.replace("Op # ", "Op " if short else "Operator: ").replace("Layer # ", "Layer ").replace(" #", "")
def table(ps):
    o = ["| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |", "| --- | --- | --- | --- | --- |"]
    return "\n".join(o + [f"| **{title(t)}** | " + " | ".join(label(p, t) for p in k) + " |" for t, g, k, s in ps]) + "\n"

# ---- the pictures, button by button
def walk(btn, n, before="", gap=300):
    r = run(before + f"tap {btn}\nwait 1200\n" + "".join(f"shot p{i:02d}.png\nturn ALGO 1 60\nwait {gap}\n" for i in range(n)))
    return [r[f"p{i:02d}"] for i in range(n)]
NOTES = "midi 90 3C 70\nmidi 91 3C 48\nmidi 93 3C 44\nmidi 94 3C 60\nmidi 97 3C 68\nmidi 98 3C 48\nmidi 99 3C 60\nmidi 9A 3C 52\nwait 70\n"
print("menus")
h = run("wait 100\n" + NOTES + "shot a.png\nwait 900\ntap HOME\nwait 200\n" + NOTES + "shot b.png\ntap HOME\nwait 200\nshot c.png\n")
ty = run("turn SELECT -2 100\nwait 1500\ntap HOME\ntap HOME\nwait 200\nshot a.png\nturn K1 2 100\nwait 60\nshot b.png\npress HOME\nwait 2200\nrelease HOME\nwait 6000\nshot c.png\n")
h = [h["a"], h["b"], h["c"]]
sheet("menus/home", h, 3)
sheet("track-setup", [ty["a"], ty["b"], ty["c"]], 3)
ty["b"].save(IMG / "type-change.png")
run("turn SELECT -2 100\nwait 1500\ntap HOME\ntap HOME\nwait 200\nturn K1 1 100\nwait 60\npress HOME\nwait 2200\nrelease HOME\nwait 4000\ntap EDIT\nwait 1500\n"
    "key w5 down\nwait 60\nkey w5 up\nwait 100\nturn PRESET 4 100\nwait 3000\nshot a.png\n")["a"].save(IMG / "kit.png")
h[0].save(IMG / "home-keys.png"); h[1].save(IMG / "home-mix.png")
s = walk("SEL", 2)
sheet("menus/sel", s)
sheet("menus/fx", walk("FX", 6), 3)
sheet("menus/env-lfo", walk("ENV", 1) + walk("LFO", 1, "tap LFO\nturn K4 12 60\ntap HOME\n"))
sheet("menus/arp", walk("ARP", 2))
sheet("menus/seq", walk("SEQ", 2))
sheet("menus/save", walk("SAVE", 1))
g = walk("GLO", 6, "key w5 down 96\nwait 100\nkey w5 up\nwait 60\n")
vel = run("tap GLO\nturn ALGO 4 100\nturn K1 1 100\nwait 100\nkey w5 down 100\nwait 60\nkey w5 up\nwait 100\nshot a.png\n")["a"]
sheet("menus/glo", g, 3)
sheet("velocity", [g[4], vel])
bat = [run("tap GLO\nturn ALGO -1 100\nwait 480000\nshot a.png\n", SIDECAR_FAKE_BATT="82,100", SIDECAR_FM_BATT="570")["a"],
       run("wait 30000\ntap GLO\nturn ALGO -1 100\nwait 500000\nshot a.png\n", SIDECAR_FAKE_BATT="21,125", SIDECAR_FM_BATT="540")["a"]]
sheet("batteries", bat)
sheet("menus/dx", walk("EDIT", 9, "turn SELECT 2 100\nwait 1500\n", 500), 3)
sheet("menus/sampler", walk("EDIT", 3, "turn SELECT 3 100\nwait 1500\n" + SMP, 500), 3)
syn = walk("EDIT", len(PG["SYNTH"]), "", 900)
drum = walk("EDIT", len(PG["DRUM"]), "turn SELECT -7 100\nwait 1500\n", 900)
for i, name in enumerate(SEC[1:], 1):
    sheet(f"menus/synth-{i:02d}", [p for p, q in zip(syn, PG["SYNTH"]) if q[3] == i])
sheet("menus/drum", [p for p, q in zip(drum, PG["DRUM"]) if q[3] <= 2], 3)
syn[[q[1] for q in PG["SYNTH"]].index("G_XLFILT")].save(IMG / "edit-filter.png")

print("the others")
W = {1: "w0", 2: "w1", 3: "w2"}
c = run("tap REC\nwait 500\nshot a.png\nkey b0 down\nwait 40\nkey b0 up\nkey w1 down\nwait 40\nkey w1 up\nwait 100\nshot b.png\npress REC\nwait 60\n"
        "key b1 down\nwait 40\nkey b1 up\nwait 100\nshot c.png\nrelease REC\n")
sheet("menus/copy", [c["a"], c["b"], c["c"]])
c["c"].save(IMG / "copy-step.png")
f = run("turn SELECT -6 100\nwait 2000\npress OCT+\nwait 500\nshot a.png\nrelease OCT+\nturn SELECT 6 100\nwait 2000\npress OCT+\nwait 500\nturn PRESET 1 100\nwait 300\n"
        "shot b.png\nrelease OCT+\nturn SELECT 3 100\nwait 2000\npress OCT+\nwait 500\nshot c.png\nrelease OCT+\n")
sheet("families", [f["a"], f["b"], f["c"]])
a = run("turn SELECT 2 100\nwait 1500\ntap EDIT\nwait 900\nturn K1 -12 200\nwait 700\n" + "".join(f"shot a{i:02d}.png\nturn K1 1 200\nwait 700\n" for i in range(12)))
sheet("algorithms", [a[f"a{i:02d}"] for i in range(12)])
t = "tap HOME\nwait 100\n" + NOTES + "shot b.png\ntap GLO\nturn ALGO 3 100\nwait 100\nshot c.png\n"
li, dk = run(t), run(t, dark=True)
li["b"].save(IMG / "theme-light.png"); dk["b"].save(IMG / "theme-dark.png")
sheet("themes", [li["c"], dk["c"]])

print("the animations")
def gif(name, fr, ms, last=None):
    k, du = [], []
    for x in fr:
        if k and not ImageChops.difference(k[-1], x).getbbox():
            du[-1] += ms
        else:
            k.append(x); du.append(ms)
    if last:
        du[-1] = last
    q = [x.quantize(64, dither=0) for x in k]
    q[0].save(IMG / f"{name}.gif", save_all=True, append_images=q[1:], duration=du, loop=0)
HIT = {0: (0, {0: 127, 4: 120, 8: 127, 12: 118}), 1: (1, {4: 108, 12: 112, 15: 50}), 3: (3, {i: 60 + 30 * (i % 4 == 2) for i in range(0, 16)}), 4: (4, {2: 90, 10: 96}),
       6: (6, {3: 100, 11: 92}), 8: (8, {0: 110, 3: 90, 6: 100, 10: 104}), 9: (9, {2: 96, 6: 80, 9: 90, 14: 100}), 10: (10, {8: 110})}
def song():
    o, n = "", 0
    for step in range(64):
        s = step % 16
        for tr, (ch, on) in HIT.items():
            if tr in (8, 9):
                o += f"midi {0x80 | ch:02X} 3C 00\n" if (s - 1) in on else ""
            if s in on:
                o += f"midi {0x90 | ch:02X} 3C {on[s]:02X}\n"
        if step % 32 == 0:
            o += "midi 97 3C 6C\n"
        if step % 32 == 26:
            o += "midi 87 3C 00\n"
        for _ in range(2):
            o += "wait 60\n"
            if step >= 32:
                o += f"shot h{n:03d}.png\n"; n += 1
    return o
for d, name in ((False, "home"), (True, "home-dark")):
    r = run("tap HOME\nwait 100\n" + song(), dark=d)
    gif(name, list(r.values()), 60)
boot = "".join(f"wait 50\nshot f{i:03d}.png\n" for i in range(1, 76))
r = run(boot, 0, SIDECAR_FAKE="", SIDECAR_FAKE_DEMO="")
gif("boot", list(r.values()), 50, 1500)
with tempfile.TemporaryDirectory() as d:                             # the same with a flash that says Dark
    run(f"tap GLO\nturn ALGO 3 100\nturn K1 1 100\nwait 4500\nflash_dump {d}/dark.img\n", 5500, SIDECAR_FAKE="", SIDECAR_FAKE_DEMO="")
    r = run(boot, 0, SIDECAR_FAKE="", SIDECAR_FAKE_DEMO="", FM1B_FLASH=f"{d}/dark.img")
gif("boot-dark", list(r.values()), 50, 1500)

# ---- docs/MENUS.md
def tree():
    o = ["SEQTRAK Sidecar"]
    def branch(pre, items):
        for i, (txt, sub) in enumerate(items):
            end = i == len(items) - 1
            o.append(pre + ("└─ " if end else "├─ ") + txt)
            branch(pre + ("   " if end else "│  "), sub)
    def leaf(n):
        return [(f"{title(t):<24}" + " · ".join(x.replace(" *", "") for x in (label(p, t) for p in k) if x), []) for t, g, k, s in PG[n]]
    def groups(n):
        return [(f"{title(SEC[i]):<14}" + f"{sum(q[3] == i for q in PG[n]):>2} page{'s' * (sum(q[3] == i for q in PG[n]) > 1)}", []) for i in range(1, len(SEC))]
    branch("", [("HOME", leaf("HOME")), ("SEL", leaf("SEL")), ("FX", leaf("FX")), ("ENV", leaf("ENV")), ("LFO", leaf("LFO")),
                ("EDIT, depending on the active track", [
                    (f"KICK to PERC 2: {len(PG['DRUM'])} pages in {len(SEC) - 1} groups", groups("DRUM")),
                    (f"SYNTH 1 and 2: {len(PG['SYNTH'])} pages in {len(SEC) - 1} groups", groups("SYNTH")),
                    ("DX", leaf("DX")), ("SAMPLER", leaf("SMP"))]),
                ("ARP (synths and DX only)", leaf("ARP")), ("SEQ", leaf("SEQ")), ("GLO", leaf("GLO")), ("SAVE", leaf("SAVE")),
                ("REC", leaf("COPY")), ("OCT held", [("Sound families          the 15 families of the active track's type", [])])])
    return "\n".join(o)
def pic(name, alt): return f"![{alt}](images/{name}.png)\n"
o = [f"""# Every menu

[Back to the introduction](../README.md) · [The manual](MANUAL.md)

Every page of Sidecar, with what KNOB1 to KNOB4 set on it.

- **A button opens its family of pages.** Pressed again, it moves on one page.
- **ALGORITHM** goes through the pages of the family, both ways. The small squares at the top right show where you are. On EDIT, for drums and synths,
  they are the ten groups: each press of EDIT moves one to the right.
- **SELECT** changes the track, **PRESETS** its sound, on every page. On a kit or the SAMPLER, PRESETS opens EDIT first.
- The batteries are always at the top right: the FM-1's in bars, then the SEQTRAK's in percent. Left of them, when it is useful: the
  track's MIDI channel, or the group of pages on EDIT.

## The tree

```text
{tree()}
```

The pictures below come from the simulator, with a made-up project.

## HOME: play, mute, set up
""", pic("menus/home", "Play, Mute & FX, Track setup"), table(PG["HOME"]), """
On Play and Track setup, the keys play the active track. On Mute & FX, the black keys mute and white keys 1 to 11 choose the track.
Type is for KICK to PERC 2, and asks for a confirmation: HOME held for 2 seconds. Voice is for synths and DX, Glide too, in Mono. [More about Track setup](MANUAL.md#track-setup).

## SEL: the mix
""", pic("menus/sel", "Mixer, Equalizer"), table(PG["SEL"]), "\n## FX: the effects\n", pic("menus/fx", "The six effect pages"), table(PG["FX"]), """
\\* The three main settings of the effect chosen: their names are on screen (Dry/Wet, Time, Feedback...).

Track effect belongs to the active track. The five others are **global**: the whole project shares them, and the top bar says so.
[More about the effects](MANUAL.md#effects).

## ENV and LFO
""", pic("menus/env-lfo", "Envelope and filter, LFO"), table(PG["ENV"] + PG["LFO"]), """
The LFO is computed by the FM-1, one per track.

## EDIT: the sound

What EDIT shows depends on the active track.

### SYNTH 1 and SYNTH 2, and a drum track turned into a synth
""", f"{len(PG['SYNTH'])} pages in {len(SEC) - 1} groups. **EDIT again**: the next group. **ALGORITHM**: the next page. On the Layer groups, white keys 1 to 8 choose the layer.\n"]
for i in range(1, len(SEC)):
    ps = [q for q in PG["SYNTH"] if q[3] == i]
    o += [f"\n<details>\n<summary><b>{title(SEC[i])}</b>: {' · '.join(title(q[0]) for q in ps)}</summary>\n", pic(f"menus/synth-{i:02d}", title(SEC[i])), table(ps), "\n</details>\n"]
same = all([q[:3] for q in PG["DRUM"] if q[3] == i] == [q[:3] for q in PG["SYNTH"] if q[3] == i] for i in range(4, len(SEC)))
assert same, "drums and synths no longer share their last groups: write them out"
lfo = [q for q in PG["DRUM"] if q[3] == 3]
o += [f"""
### KICK to PERC 2

{len(PG['DRUM'])} pages in the same {len(SEC) - 1} groups. Only the first ones differ: the sound itself, and its envelopes. The others are those of the synths.
""", pic("menus/drum", "The first pages of a drum sound"), table([q for q in PG["DRUM"] if q[3] <= (2 if [x[:3] for x in lfo] == [x[:3] for x in PG['SYNTH'] if x[3] == 3] else 3)]),
      "\n### DX\n", pic("menus/dx", "The nine pages of the DX track"), table(PG["DX"]), """
On the Operator pages, white keys 1 to 4 choose the operator.

### SAMPLER
""", pic("menus/sampler", "The three pages of a sample"), table(PG["SMP"]), """
The first C, then C#, D, D#, E, F and F#, choose sample 1 to 7.

## ARP: the arpeggiator
""", pic("menus/arp", "Arpeggio"), table(PG["ARP"]), "\nOn SYNTH 1, SYNTH 2 and DX, and on a drum track turned into a synth.\n\n## SEQ: the pattern\n", pic("menus/seq", "Pattern, Key and scale"), table(PG["SEQ"]), """
No Octave on the drum tracks and the SAMPLER.

## GLO: the project and the FM-1
""", pic("menus/glo", "Project, System, Connection, Display, Key velocity, Batteries"), table(PG["GLO"]), """
Hold GLO on the Project page: load the chosen project. Anything not saved on the SEQTRAK is lost.

## SAVE: the snapshots
""", pic("menus/save", "Snapshots"), table(PG["SAVE"]), "\nHold SAVE: store in the chosen memory.\n\n## REC: pattern copy\n", pic("menus/copy", "Source, target, paste"), table(PG["COPY"]), """
The screen says what to press at each step. [How it works](MANUAL.md#copying-patterns).

## OCT held: the sound families
""", pic("families", "Drums, synths, sampler"), """Keep OCT− or OCT+ held, then turn PRESETS or press white key 1 to 15.

---

This page and its pictures are made by `tools/gen_docs.py`, from the code.
"""]
(ROOT / "docs/MENUS.md").write_text(re.sub(r"\n{3,}", "\n\n", "\n".join(o)))
print("docs/MENUS.md", len(PG["SYNTH"]), "synth pages,", len(PG["DRUM"]), "drum pages")
