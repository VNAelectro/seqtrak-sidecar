#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Where does a SEQTRAK keep the settings of a kit's sounds? It only reads: nothing is changed on the SEQTRAK.

  python3 -m pip install mido python-rtmidi
  python3 kit_probe.py

The SEQTRAK on the Mac by USB, one drum track turned into a kit. Follow the questions; the result goes to kit_probe.txt."""
import sys
import time

try:
    import mido
except ImportError:
    sys.exit("mido is missing: python3 -m pip install mido python-rtmidi")

HEAD = (0x43, 0x10, 0x7F, 0x1C, 0x0C)
KNOBS = ["PITCH", "PAN", "VOLUME", "ATTACK", "DECAY", "FILTER", "REVERB", "EQ HIGH (OTHER)"]
log = open("kit_probe.txt", "w")


def say(*a):
    print(*a)
    print(*a, file=log, flush=True)


def port(names):
    hits = [n for n in names if "seqtrak" in n.lower()]
    if not hits:
        sys.exit("No SEQTRAK found. MIDI ports: " + (", ".join(names) or "none"))
    return next((n for n in hits if "1" in n), hits[0])


def request(out, a):
    out.send(mido.Message("sysex", data=(0x43, 0x30, 0x7F, 0x1C, 0x0C, a >> 16, a >> 8 & 127, a & 127)))


def answers(inp, got):
    for m in inp.iter_pending():
        if m.type == "sysex" and tuple(m.data[:5]) == HEAD and len(m.data) > 8:
            d = m.data
            got[d[5] << 16 | d[6] << 8 | d[7]] = tuple(d[8:])


def read(inp, out, addrs, tries=3):
    got = {}
    for _ in range(tries):
        for a in [a for a in addrs if a not in got]:
            request(out, a)
            time.sleep(0.004)
            answers(inp, got)
        time.sleep(0.4)
        answers(inp, got)
        addrs = [a for a in addrs if a in got or _ == 0]        # the silent ones: one more try is enough
    return {a: v for a, v in got.items()}


def name(a):
    return "%02X %02X %02X" % (a >> 16, a >> 8 & 127, a & 127)


def hexa(v):
    return " ".join("%02X" % x for x in v) if v else "--"


def main():
    inp, out = mido.open_input(port(mido.get_input_names())), mido.open_output(port(mido.get_output_names()))
    say("SEQTRAK kit probe, ports:", inp.name, "/", out.name)
    types = read(inp, out, [0x01103C + (p << 8) for p in range(7)])
    if not types:
        sys.exit("The SEQTRAK does not answer. Unplug it, plug it in again, and close the Yamaha app.")
    say("types:", {p + 1: types.get(0x01103C + (p << 8), ("?",))[0] for p in range(7)}, "(3 = kit)")
    kits = [p for p in range(7) if types.get(0x01103C + (p << 8)) == (3,)]
    if not kits:
        sys.exit("No kit here: turn one drum track into a kit first.")
    p = kits[-1]
    say("track", p + 1, "is used")
    addrs = [h << 16 | e << 12 | p << 8 | x for h in (0x41, 0x42) for e in range(8) for x in range(128)]
    addrs += [b + (p << 8) + x for b in (0x311000, 0x305000, 0x011000) for x in range(128)] + [0x180000 + x for x in range(8)]
    input("\nOn the SEQTRAK: select track %d and its sound 3 (third key). Then press Enter here. " % (p + 1))
    print("Reading, about 20 seconds...")
    old = read(inp, out, addrs)
    known = sorted(old)
    say(len(known), "settings read")
    for x in (0x0B, 0x2E, 0x4F):
        say("41 .. %02X, sounds 1 to 8:" % x, " | ".join(hexa(old.get(0x410000 | e << 12 | p << 8 | x)) for e in range(8)))
    for a in range(0x180000, 0x180008):
        say(name(a), hexa(old.get(a)))
    for k in KNOBS:
        if input("\nOn the SEQTRAK, turn %s a lot for sound 3, then press Enter (s: skip). " % k).strip().lower() == "s":
            continue
        say("\n==", k)
        seen = []
        for m in inp.iter_pending():
            t = "sysex " + hexa(m.data) if m.type == "sysex" else str(m)
            if m.type not in ("clock", "active_sensing"):
                seen.append(t)
        say("sent by itself:", len(seen), "messages")
        for t in seen[:3] + (["..."] if len(seen) > 6 else []) + (seen[-3:] if len(seen) > 3 else []):
            say("   ", t)
        print("Reading...")
        new = read(inp, out, known)
        for a in known:
            if a in new and new[a] != old[a]:
                say("    changed", name(a), ":", hexa(old[a]), "->", hexa(new[a]))
        old.update(new)
    say("\nDone.")
    print("The result is in kit_probe.txt")


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        print("\nStopped. What was read is in kit_probe.txt")
