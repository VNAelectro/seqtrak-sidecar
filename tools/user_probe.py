#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""How does a SEQTRAK answer when its user sounds are called over MIDI? It CHANGES THE SOUNDS of KICK, SYNTH 1 and DX: use a project that
does not matter. The user sounds themselves are only loaded, never written.

  python3 -m pip install mido python-rtmidi
  python3 user_probe.py

The SEQTRAK on the Mac by USB, Yamaha's app closed, the FM-1 off. The result goes to user_probe.txt."""
import sys
import time

try:
    import mido
except ImportError:
    sys.exit("mido is missing: python3 -m pip install mido python-rtmidi")

HEAD = (0x43, 0x10, 0x7F, 0x1C, 0x0C)
ENGINE = {0: "-", 1: "drum", 2: "synth", 4: "DX", 5: "sampler"}
TYPE = {1: "drum", 2: "synth", 3: "kit", 4: "DX", 5: "sampler"}
FACTORY = {7: 855, 0: 0, 9: 1932}        # a factory sound of each track, counted from 0
NAMES = {7: "SYNTH 1", 0: "KICK", 9: "DX"}
USER = 32 * 128                          # the first user sound: bank 63, LSB 32, program 0
EMPTY_STOP = 20                          # this many empty places in a row: the end of the list
log = None


def say(*a):
    print(*a)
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

    def ask(self, a, tries=4):
        """One setting: its bytes, or None without an answer."""
        for _ in range(tries):
            for _m in self.inp.iter_pending():
                pass
            self.out.send(mido.Message("sysex", data=(0x43, 0x30, 0x7F, 0x1C, 0x0C, a >> 16, a >> 8 & 127, a & 127)))
            end = time.time() + 0.4
            while time.time() < end:
                for m in self.inp.iter_pending():
                    if m.type == "sysex" and tuple(m.data[:8]) == HEAD + (a >> 16, a >> 8 & 127, a & 127) and len(m.data) > 8:
                        return tuple(m.data[8:])
                time.sleep(0.002)
        return None

    def state(self, p):
        name, num = self.ask(0x011035 | p << 8), self.ask(0x011033 | p << 8)
        eng, typ = self.ask(0x310065 | p << 8), self.ask(0x01103C | p << 8)
        return {"name": text(name) if name else "?", "num": num[0] << 7 | num[1] if num and len(num) > 1 else -1,
                "engine": ENGINE.get(eng[0], eng[0]) if eng else "?", "type": TYPE.get(typ[0], typ[0]) if typ else "?"}

    def load(self, p, n):                # a sound, counted from 0
        self.out.send(mido.Message("control_change", channel=p, control=0, value=63))
        self.out.send(mido.Message("control_change", channel=p, control=32, value=n >> 7))
        self.out.send(mido.Message("program_change", channel=p, program=n & 127))
        time.sleep(0.3)


def show(s):
    return "%-26s number %5d  engine %-7s track type %s" % (s["name"], s["num"], s["engine"], s["type"])


def try_user(sq, p, k):
    """The state after user sound k was called, and whether something was loaded. Always from a factory sound: a place that loads nothing
    cannot be told from one that loads the same sound again."""
    sq.load(p, FACTORY[p])
    before = sq.state(p)
    sq.load(p, USER + k)
    after = sq.state(p)
    if after == before:                  # slow, or nothing there
        time.sleep(0.5)
        after = sq.state(p)
    return after, after != before


def listen(sq):
    """What the SEQTRAK says by itself when a user sound is chosen on it."""
    say("\n== 1. Chosen on the SEQTRAK")
    input("On the SEQTRAK: select SYNTH 1. Press Enter here, then choose 3 or 4 USER sounds within 20 seconds. ")
    bank, end = {}, time.time() + 20
    for _m in sq.inp.iter_pending():
        pass
    while time.time() < end:
        for m in sq.inp.iter_pending():
            if m.type == "control_change" and m.control in (0, 32):
                bank[m.channel, m.control] = m.value
            elif m.type == "program_change":
                b = bank.get((m.channel, 0), -1), bank.get((m.channel, 32), -1)
                say("  channel %d: bank %d / %d, program %d" % (m.channel + 1, b[0], b[1], m.program),
                    "= user place %d" % (b[1] * 128 + m.program - USER) if b[0] == 63 and b[1] >= 32 else "")
        time.sleep(0.005)
    say("  now:", show(sq.state(7)))


def sweep(sq):
    say("\n== 2. Every place, called on three tracks")
    count, empty, k = 0, 0, 0
    while k < 2048 and empty < EMPTY_STOP:
        hits = []
        for p in NAMES:
            s, ok = try_user(sq, p, k)
            if ok:
                hits.append("on %-8s %s" % (NAMES[p], show(s)))
        say("  place %4d  %s" % (k, "\n              ".join(hits) or "nothing"))
        count += bool(hits)
        empty = 0 if hits else empty + 1
        k += 1
    say("  %d places hold a sound, the last one tried is %d" % (count, k - 1))


def main():
    global log
    log = open("user_probe.txt", "w", encoding="utf-8")
    sq = Seqtrak()
    say("SEQTRAK user sound probe, ports:", sq.inp.name, "/", sq.out.name)
    if sq.ask(0x01103C) is None:
        sys.exit("The SEQTRAK does not answer. Unplug it, plug it in again, and close the Yamaha app.")
    print("\nThis changes the sounds of KICK, SYNTH 1 and DX in the open project, and SEQTRAK projects save themselves.")
    if input("Is an unimportant project open? (y/n) ").strip().lower() not in ("y", "yes", "o", "oui"):
        sys.exit("Open one, then start again. Nothing was changed.")
    for p in NAMES:
        say("  before, %-8s" % NAMES[p], show(sq.state(p)))
    v = sq.ask(0x011009), sq.ask(0x01100B)
    say("  free places for user sounds, elements:", *(x[0] << 7 | x[1] if x and len(x) > 1 else x for x in v))
    listen(sq)
    print("\nNow leave the SEQTRAK alone: about 5 seconds per place, until %d empty ones in a row." % EMPTY_STOP)
    sweep(sq)
    for p in NAMES:                      # no user sound left, the tracks back on a factory one
        sq.load(p, FACTORY[p])
    say("\nFactory sounds are back on the three tracks:")
    for p in NAMES:
        say("  %-8s" % NAMES[p], show(sq.state(p)))
    say("Done.")
    print("The result is in user_probe.txt")


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        print("\nStopped. What was read is in user_probe.txt")
