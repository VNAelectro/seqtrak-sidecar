#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Is a SEQTRAK's user sound a drum's, a synth's or a DX's? Loads each user sound on SYNTH 1, KICK and DX, and notes what the SEQTRAK then
says. It CHANGES THE SOUNDS of these three tracks: use a project that does not matter. The user sounds are only loaded, never written.

  python3 -m pip install mido python-rtmidi
  python3 user_types.py

First load a user sound on each track that has one: KICK, SYNTH 1, SYNTH 2, DX, and the SAMPLER's sound 1. They are read as they are, before
anything is changed. The SEQTRAK on the Mac by USB, Yamaha's app closed, the FM-1 off. The result goes to user_types.txt."""
import sys
import time

try:
    import mido
except ImportError:
    sys.exit("mido is missing: python3 -m pip install mido python-rtmidi")

HEAD = (0x43, 0x10, 0x7F, 0x1C, 0x0C)
TRACKS = {7: ("SYNTH 1", 855), 0: ("KICK", 0), 9: ("DX", 1932)}        # and a factory sound of each, counted from 0
ALL = ["KICK", "SNARE", "CLAP", "HAT 1", "HAT 2", "PERC 1", "PERC 2", "SYNTH 1", "SYNTH 2", "DX", "SAMPLER"]
USER = 32 * 128
PLACES = 10
log = None


def say(*a):
    print(*a)
    print(*a, file=log, flush=True)


def note(*a):                            # to the file only
    print(*a, file=log, flush=True)


def port(names):
    hits = [n for n in names if "seqtrak" in n.lower()]
    if not hits:
        sys.exit("No SEQTRAK found. MIDI ports: " + (", ".join(names) or "none"))
    return next((n for n in hits if "1" in n), hits[0])


def text(d):                             # groups of 8, the first holding the seven others' top bits
    o = bytearray()
    for i in range(0, len(d), 8):
        o += bytes(v | (d[i] >> (6 - k) & 1) << 7 for k, v in enumerate(d[i + 1:i + 8]))
    return bytes(o).split(b"\0")[0].decode("utf-8", "replace")


class Seqtrak:
    def __init__(self):
        self.inp = mido.open_input(port(mido.get_input_names()))
        self.out = mido.open_output(port(mido.get_output_names()))
        self.said = []                   # bank and program changes it sent by itself

    def take(self, got):
        for m in self.inp.iter_pending():
            if m.type == "sysex" and tuple(m.data[:5]) == HEAD and len(m.data) > 8:
                got[m.data[5] << 16 | m.data[6] << 8 | m.data[7]] = tuple(m.data[8:])
            elif m.type == "program_change" or (m.type == "control_change" and m.control in (0, 32)):
                self.said.append(str(m))

    def read(self, addrs, tries=3):
        got, old = {}, {}
        self.take(old)                   # late answers: not these
        for _ in range(tries):
            left = [a for a in addrs if a not in got]
            if not left:
                break
            for a in left:
                self.out.send(mido.Message("sysex", data=(0x43, 0x30, 0x7F, 0x1C, 0x0C, a >> 16, a >> 8 & 127, a & 127)))
                time.sleep(0.004)
                self.take(got)
            end = time.time() + (0.15 if len(left) < 4 else 0.35)
            while time.time() < end and any(a not in got for a in left):
                self.take(got)
                time.sleep(0.002)
        return got

    def load(self, p, n):                # a sound, counted from 0
        self.out.send(mido.Message("control_change", channel=p, control=0, value=63))
        self.out.send(mido.Message("control_change", channel=p, control=32, value=n >> 7))
        self.out.send(mido.Message("program_change", channel=p, program=n & 127))

    def now(self, p):
        a = 0x011033 | p << 8, 0x011035 | p << 8, 0x01103C | p << 8
        g = self.read(a)
        n = g.get(a[0], ())
        return (n[0] << 7 | n[1] if len(n) > 1 else -1, text(g[a[1]]) if a[1] in g else "?", g.get(a[2], (-1,))[0])


def details(sq, p):
    """Everything that may tell one kind of sound from another."""
    addrs = [0x310000 + (p << 8) + x for x in range(0x58, 0x6A)] + [0x311000 + (p << 8) + x for x in range(128)]
    addrs += [0x410000 + (p << 8) + x for x in range(16)] + [0x011000 + (p << 8) + x for x in range(0x30, 0x40) if x != 0x35]
    g = sq.read(addrs, 2)
    for base, n in ((0x310058, 0x12), (0x311000, 128), (0x410000, 16), (0x011030, 16)):
        got = [(a, g[a]) for a in range(base + (p << 8), base + (p << 8) + n) if a in g]
        note("      %02X %02X:" % (base >> 16, base >> 8 & 127 | p), " ".join("%02X=%s" % (a & 127, "".join("%02X" % v for v in d)) for a, d in got) or "nothing")


def as_loaded(sq):
    """The sounds the project has now, each on the track it was made for."""
    say("\n== The sounds loaded now")
    free = sq.read([0x011009]).get(0x011009, ())
    say("  user sounds stored:", 2048 - (free[0] << 7 | free[1]) if len(free) > 1 else "?")
    start = {}
    for p, name in enumerate(ALL):
        s = start[p] = sq.now(p)
        say("  %-8s number %5d  type %d  %s%s" % (name, s[0], s[2], s[1], "  <- user place %d" % (s[0] - USER) if USER <= s[0] < USER + 2048 else ""))
        details(sq, p)
    say("  SAMPLER, its seven sounds:")
    for e in range(7):
        g = sq.read([0x500A00 + (e << 12) + x for x in range(32)] + [0x410A00 + (e << 12) + x for x in range(8)], 2)
        letters = "".join(chr(g[a][0]) for a in sorted(g) if a >> 16 >= 0x50 and a & 7 and 32 <= g[a][0] < 127)
        say("    %d  %-20s" % (e + 1, letters), " ".join("%02X %02X %02X=%s" % (a >> 16, a >> 8 & 127, a & 127, "".join("%02X" % v for v in g[a]))
                                                        for a in sorted(g) if a >> 16 < 0x50))
    return start


def sampler(sq):
    say("\n== The SAMPLER's user samples")
    input("On the SEQTRAK: select SAMPLER and its sound 1. Press Enter here, then within 15 seconds choose another sample, and your USER one again. ")
    sq.take({})
    sq.said.clear()
    end = time.time() + 15
    while time.time() < end:
        sq.take({})
        time.sleep(0.01)
    for m in sq.said[-30:]:
        say("  ", m)
    if not sq.said:
        say("   nothing was sent")


def put_back(sq, start):
    say("\n== The sounds of before")
    for p in TRACKS:
        n, name, _ = start[p]
        sq.load(p, n if 0 <= n < USER + 2048 else TRACKS[p][1])
        time.sleep(1)
        s = sq.now(p)
        say("  %-8s %s%s" % (TRACKS[p][0], s[1], "" if s[1] == name else "  (it was %s: choose it again on the SEQTRAK)" % name))


def one(sq, p, k):
    name, factory = TRACKS[p]
    sq.load(p, factory)
    time.sleep(0.8)
    before = sq.now(p)
    sq.said.clear()
    sq.load(p, USER + k)
    t0, seen, last = time.time(), [], None
    while time.time() - t0 < 2.0:        # when does it change?
        s = sq.now(p)
        if s != last:
            seen.append((time.time() - t0, s))
            last = s
        time.sleep(0.05)
    loaded = last != before
    say("  place %2d on %-8s %s" % (k, name, "LOADED" if loaded else "nothing"))
    for t, s in seen:
        say("      after %.2f s: number %5d  type %d  %s" % (t, s[0], s[2], s[1]))
    if sq.said:
        say("      it said:", "; ".join(sq.said))
    if loaded:
        details(sq, p)
    return loaded


def main():
    global log
    log = open("user_types.txt", "w", encoding="utf-8")
    sq = Seqtrak()
    say("SEQTRAK user sound types, ports:", sq.inp.name, "/", sq.out.name)
    if sq.now(0)[0] < 0:
        sys.exit("The SEQTRAK does not answer. Unplug it, plug it in again, and close the Yamaha app.")
    print("\nThis changes the sounds of KICK, SYNTH 1 and DX in the open project, and SEQTRAK projects save themselves.")
    if input("Is an unimportant project open? (y/n) ").strip().lower() not in ("y", "yes", "o", "oui"):
        sys.exit("Open one, then start again. Nothing was changed.")
    print("\nReading what is loaded...")
    start = as_loaded(sq)
    sampler(sq)
    print("\nNow take your hands off the SEQTRAK, for two to three minutes.")
    on_dx = []
    for p in TRACKS:
        say("\n==", TRACKS[p][0])
        sq.load(p, TRACKS[p][1])
        time.sleep(0.8)
        say("  its factory sound: number %d  %s  type %d" % (sq.now(p)[0], sq.now(p)[1], sq.now(p)[2]))
        details(sq, p)
        for k in range(PLACES):
            if one(sq, p, k) and p == 9:
                on_dx.append(k)
    say("\n== By ear, on DX")
    for k in on_dx[:4] or [0]:
        sq.load(9, TRACKS[9][1])
        time.sleep(0.8)
        sq.load(9, USER + k)
        time.sleep(1)
        say("  place %d, the screen says %s:" % (k, sq.now(9)[1]),
            input("Select DX on the SEQTRAK and play. What do you hear (its name, FM, nothing...)? "))
    put_back(sq, start)
    say("\nDone.")
    print("The result is in user_types.txt")


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        print("\nStopped. What was read is in user_types.txt")
