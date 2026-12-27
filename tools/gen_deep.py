# SPDX-License-Identifier: MPL-2.0
"""EDIT on the drum and synth tracks: every setting of their sound, from the tables of Yamaha's SEQTRAK Data List.
    python3 tools/gen_deep.py EQ_TABLES.csv        writes app/deep.h
    python3 tools/gen_deep.py EQ_TABLES.csv --js   prints the same pages for the prototype
EQ_TABLES.csv: data/eq-frequency-tables.csv of github.com/jaeggerr/seqtrak-docs. Change the pages here, not in deep.h."""
import csv, sys
from pathlib import Path

FREQ = {"2bandEQ Frequency": [], "3bandEQ Frequency": []}
for r in list(csv.reader(open(sys.argv[1])))[1:]:
    s = r[4].replace(",", "")
    FREQ[r[0]].append(round(float(s[:-1]) * 1000 if s.endswith("k") else float(s)))
F2, F3 = FREQ["2bandEQ Frequency"], FREQ["3bandEQ Frequency"]
assert len(F2) == len(F3) == 256


def span(t, lo, hi):  # the indexes of a table nearest to two frequencies
    near = lambda f: min(range(256), key=lambda i: abs(t[i] - f))
    return near(lo), near(hi)


LISTS = {  # format: first value, names
    "GATE": (0, ["Trigger", "Gate", "Sound"]), "LAYGATE": (0, ["Trigger", "Gate"]), "KEYAS": (0, ["Single", "Multi"]),
    "PORTA": (0, ["Legato", "Always"]), "PORTT": (0, ["Rate 1", "Time 1", "Rate 2", "Time 2"]),
    "TUNING": (0, ["Equal", "Major", "Minor", "Werck.", "Kirnb.", "Valloti", "1/4 shift", "1/4 tone", "1/8 tone", "Indian",
                   "Arabic 1", "Arabic 2", "Arabic 3"]),
    "EQT": (0, ["Thru", "LPF", "HPF", "Lo shelf", "Hi shelf", "Peak"]), "FXSW": (0, ["Off", "On"]),
    "LWAVE2": (0, ["Tri", "Tri +", "Saw up", "Saw dn", "Sq 1/4", "Sq 1/3", "Square", "Sq 2/3", "Sq 3/4", "Trapez.", "S&H 1",
                   "S&H 2", "User"]),
    "TEMPO": (5, ["1/16", "1/8T", "1/16.", "1/8", "1/4T", "1/8.", "1/4", "1/2T", "1/4.", "1/2", "1/1T", "1/2.", "4 x 1/4",
                  "5 x 1/4", "6 x 1/4", "7 x 1/4", "8 x 1/4", "16 x 1/4", "32 x 1/4", "64 x 1/4"]),
    "RESET": (0, ["Off", "Each", "First"]), "PLAY1": (0, ["Loop", "Once"]),
    "PHASE": (0, ["0", "90", "120", "180", "240", "270"]), "STEPS": (0, ["2", "3", "4", "6", "8", "12", "16"]),
    "SLOPE": (0, ["Off", "Up", "Down", "Up+Down"]), "WSRC": (0, ["Preset", "User"]),
    "XA": (0, ["Normal", "Legato", "Key off", "Cycle", "Random", "6", "7", "8"]), "INS": (0, ["Thru", "Ins A", "Ins B"]),
    "SEG": (0, ["Attack", "Atk+Dec", "Decay", "Atk+Rel", "All"]),
    "FTYPE": (0, ["LP24D", "LP24A", "LP18", "LP18s", "LP+HP", "LP6+HP", "HP24D", "HP12", "BP12D", "-", "BPw", "BP6", "BE12",
                  "BE6", "Dual LP", "Dual HP", "Dual BP", "Dual BE", "-", "LP+BP", "-", "Thru"]),
    "EQL": (0, ["2-band", "Param.", "Boost 6", "Boost 12", "Boost 18", "Thru"]), "SAW3": (0, ["Saw", "Tri", "Square"]),
    "RANGE": (0, ["Normal", "Extend."]),
}
N, S = ("NUM", 0, 127, 0), ("SIGN64", 0, 127, 64)
G24, G32 = ("SIGN64", 40, 88, 64), ("SIGN64", 32, 96, 64)
W = ("SIGN", -128, 127, 0, 128, 2)          # two bytes, -128 to 127
NOTE = ("NOTE", 0, 127, 60)


def enum(f, d=0):
    lo, l = LISTS[f]
    return f, lo, lo + len(l) - 1, d


def fr(t, lo, hi, d):
    a, b = span(t, lo, hi)
    return "FREQ2" if t is F2 else "FREQ3", a, b, d, 0, 2


ONOFF = lambda d=0: ("ONOFF", 0, 1, d)
c = lambda i, lab, al, k: (i, lab, 0x311000 + al, 0) + k      # common to the sound: 31 1p xx
f = lambda i, lab, al, k: (i, lab, 0x314000 + al, 0) + k      # its LFO: 31 4p xx
a = lambda i, lab, al, k: (i, lab, 0x410000 + al, 1) + k      # one layer: 41 ep xx
b = lambda i, lab, al, k: (i, lab, 0x420000 + al, 1) + k      # one layer: 42 ep xx
Y, D, YD = 1, 2, 3                                              # synth tracks, drum tracks, both


def four(fn, i, labs, al, step, k):
    return [fn(f"{i}{n + 1}", l, al + n * step, k) for n, l in enumerate(labs)]


NP4 = ["Point 1", "Point 2", "Point 3", "Point 4"]
OF4 = ["Offset 1", "Offset 2", "Offset 3", "Offset 4"]
ENVT = ["Hold", "Attack", "Decay 1", "Decay 2"]
ENVL = ["Hold lvl", "Atk lvl", "Dec 1 lvl", "Dec 2 lvl"]
bp = lambda fn, i, al: [fn(f"{i}{n + 1}", NP4[n], al + n, ("NOTE", n, 124 + n, 36 + 12 * n)) for n in range(4)]
SECTIONS = [
    ("Sound", [
        (Y, "Voice", "VOICE", ["P_MODE", "P_GLIDE", "P_GLT", "P_OCT"]),
        (D, "Percussion", "DRUM", ["P_PITCH", "P_ATT", "P_DEC", "P_CUT"]),
        (Y, "Glide and keys", "BARS", [c("KASG", "Keys", 0x22, enum("KEYAS", 1)), c("PMOD", "Glide on", 0x20, enum("PORTA", 1)),
                                       c("PTMD", "Glide by", 0x21, enum("PORTT")), c("LSLP", "Slope", 0x27, ("NUM", 0, 7, 0))]),
        (Y, "Tuning", "BARS", [c("NSFT", "Note shift", 0x1C, G24), c("DETU", "Detune", 0x17, ("TENTHS", -128, 127, 0, 128, 2)),
                               c("TSCL", "Tuning", 0x24, enum("TUNING") + (0, 2)), c("TROO", "Root", 0x26, ("KEY", 0, 11, 0))]),
        (YD, "Velocity and bend", "BARS", [c("VDEP", "Vel depth", 0x12, ("NUM", 0, 127, 64)), c("VOFS", "Vel offset", 0x13, ("NUM", 0, 127, 64)),
                                           c("BUP", "Bend up", 0x10, ("SIGN64", 16, 88, 66)), c("BDN", "Bend dn", 0x11, ("SIGN64", 16, 88, 62))]),
        (YD, "Sound level", "BARS", [c("SVOL", "Sound vol", 0x14, ("NUM", 0, 127, 100)), c("SPAN", "Sound pan", 0x15, ("PAN", 1, 127, 64)),
                                     c("DRY", "Dry level", 0x1B, ("NUM", 0, 127, 127)), c("EPAN", "Pans", 0x2B, ONOFF(1))]),
        (D, "Detune", "BARS", ["X_DETU"]),
    ]),
    ("Envelopes", [
        (Y, "Amp envelope", "XADSR", ["P_ATT", c("DEC", "Decay", 0x2D, S), c("SUS", "Sustain", 0x2E, S), c("REL", "Release", 0x2F, S)]),
        (D, "Amp envelope", "XAR", ["P_ATT", "P_DEC", "X_REL", c("GATE", "Gate mode", 0x0D, enum("GATE", 2))]),
        (Y, "Filter envelope", "XFADSR", [c("FATT", "Attack", 0x30, S), c("FDEC", "Decay", 0x31, S), c("FSUS", "Sustain", 0x32, S), c("FREL", "Release", 0x33, S)]),
        (Y, "Filter and gate", "XFILT", ["P_CUT", "P_RES", c("FDEP", "Env depth", 0x34, S), "X_GATE"]),
    ]),
    ("Sound LFO", [
        (YD, "LFO", "XLFO", [f("LW", "Wave", 0x01, enum("LWAVE2")), f("LSPD", "Speed", 0x02, ("NUM", 0, 63, 32)),
                             f("LSYN", "Sync", 0x04, ONOFF()), f("LTMP", "Tempo", 0x03, enum("TEMPO", 11))]),
        (YD, "LFO fades", "XLFO", [f("LDEL", "Delay", 0x05, N), f("LFIN", "Fade in", 0x06, N), f("LHLD", "Hold", 0x07, ("NUM", 0, 127, 127)), f("LFOU", "Fade out", 0x08, ("NUM", 0, 127, 64))]),
        (YD, "LFO start", "XLFO", [f("LRST", "Restart", 0x09, enum("RESET", 2)), f("LPLY", "Play", 0x0A, enum("PLAY1")),
                                   f("LPHA", "Phase", 0x00, enum("PHASE")), f("LRND", "Random", 0x26, N)]),
        (YD, "LFO targets 1, 2", "BARS", [f("LDS1", "Target 1", 0x0B, ("LDST", 0, 68, 64)), f("LDP1", "Depth 1", 0x0C, N),
                                             f("LDS2", "Target 2", 0x0E, ("LDST", 0, 68, 65)), f("LDP2", "Depth 2", 0x0F, N)]),
        (YD, "LFO target 3", "BARS", [f("LDS3", "Target 3", 0x11, ("LDST", 0, 68, 66)), f("LDP3", "Depth 3", 0x12, N),
                                      f("LSTP", "Steps", 0x14, enum("STEPS", 6)), f("LSLO", "Slope", 0x15, enum("SLOPE"))]),
    ] + [(YD, f"User wave {4 * n + 1}-{4 * n + 4}", "XUSER", [f(f"U{4 * n + i + 1}", f"Step {4 * n + i + 1}", 0x16 + 4 * n + i, S) for i in range(4)]) for n in range(4)]),
    ("Sound EQ", [
        (YD, "EQ low", "BARS", [c("Q2LT", "Type", 0x45, enum("EQT", 3)), c("Q2LF", "Freq.", 0x46, fr(F2, 63, 18000, 102)), "P_EQL", c("Q2LQ", "Q", 0x49, ("TENTH", 1, 120, 1))]),
        (YD, "EQ high", "BARS", [c("Q2HT", "Type", 0x4A, enum("EQT", 4)), c("Q2HF", "Freq.", 0x4B, fr(F2, 63, 18000, 144)), "P_EQH", c("Q2HQ", "Q", 0x4E, ("TENTH", 1, 120, 1))]),
        (YD, "EQ out and effect", "BARS", [c("Q2OG", "EQ out", 0x4F, G24), c("FXSW", "Effect", 0x29, enum("FXSW") + (2,))]),
        (YD, "3-band low, high", "BARS", [c("Q3LF", "Low freq.", 0x39, fr(F3, 50.1, 2000, 111)), c("Q3LG", "Low gain", 0x3B, G32),
                                             c("Q3HF", "High freq.", 0x41, fr(F3, 503.8, 14000, 157)), c("Q3HG", "High gain", 0x43, G32)]),
        (YD, "3-band mid", "BARS", [c("Q3MF", "Mid freq.", 0x3D, fr(F3, 139.7, 10100, 141)), c("Q3MG", "Mid gain", 0x3F, G32), c("Q3MQ", "Mid Q", 0x40, ("NUM", 0, 31, 0))]),
    ]),
    ("Layer #", [
        (YD, "Layer #", "XLAYER", [a("ON", "Layer", 0x00, ONOFF(1)), a("LEV", "Level", 0x2E, ("NUM", 0, 127, 100)), a("PAN", "Pan", 0x0B, ("PAN", 1, 127, 64)), a("LGAT", "Gate mode", 0x08, enum("LAYGATE"))]),
        (YD, "Layer # wave", "BARS", [a("WSRC", "Source", 0x01, enum("WSRC")), a("WNUM", "Wave", 0x03, ("NUM", 1, 4095, 1, 0, 2)), a("EGRP", "Group", 0x02, ("PLUS1", 0, 7, 0))]),
        (YD, "Layer # zone", "XZONE", [a("NLO", "Note low", 0x10, ("NOTE", 0, 127, 0)), a("NHI", "Note high", 0x11, ("NOTE", 0, 127, 127)), a("VLO", "Vel low", 0x12, ("NUM", 1, 127, 1)), a("VHI", "Vel high", 0x13, ("NUM", 1, 127, 127))]),
        (YD, "Layer # playing", "BARS", [a("XFAD", "Vel xfade", 0x14, N), a("XA", "Plays on", 0x0F, enum("XA")), a("ALTG", "Alt group", 0x0A, N), a("INS", "Effect", 0x18, enum("INS", 1))]),
        (YD, "Layer # delay", "BARS", [a("KDEL", "Key delay", 0x15, N), a("KSYN", "Sync", 0x16, ONOFF()), a("KTMP", "Tempo", 0x2B, ("TEMPO", 5, 21, 11))]),
        (YD, "Layer # pan moves", "BARS", [a("PRND", "Random", 0x0C, N), a("PALT", "Alternate", 0x0D, S), a("PSCL", "By key", 0x0E, S)]),
        (YD, "Layer # by touch", "BARS", [a("LVS", "Vel sens", 0x2F, ("SIGN64", 0, 127, 84)), a("LVO", "Vel offset", 0x30, N), a("LVC", "Vel curve", 0x31, ("NUM", 0, 4, 3)), a("LKF", "By key", 0x4D, S)]),
    ]),
    ("Layer # amp", [
        (YD, "Amp times", "XAEG", [a("AT1", "Attack", 0x33, N), a("AT2", "Decay 1", 0x34, ("NUM", 0, 127, 64)), a("AT3", "Decay 2", 0x35, ("NUM", 0, 127, 64)), a("AT4", "Release", 0x37, ("NUM", 0, 127, 20))]),
        (YD, "Amp levels", "XAEG", [a("AL1", "Start", 0x38, N), a("AL2", "Atk lvl", 0x39, ("NUM", 0, 127, 127)), a("AL3", "Dec 1 lvl", 0x3A, ("NUM", 0, 127, 127)), a("AL4", "Dec 2 lvl", 0x3B, ("NUM", 0, 127, 127))]),
        (YD, "Amp times, touch", "BARS", [a("ASEG", "Acts on", 0x3D, enum("SEG", 4)), a("AVS", "Vel sens", 0x3E, S), a("AKS", "By key", 0x3F, S), a("AKC", "Center", 0x40, ("NOTE", 0, 127, 24))]),
        (YD, "Release and pedal", "BARS", [a("HDS", "Half pedal", 0x2C, ONOFF()), a("HDT", "Pedal time", 0x36, ("NUM", 0, 127, 127)), a("AKR", "Rel key", 0x4E, ("NUM", 0, 127, 64))]),
        (YD, "Level key points", "XASCL", bp(a, "LB", 0x41)),
        (YD, "Level key offsets", "XASCL", four(a, "LO", OF4, 0x45, 2, W)),
    ]),
    ("Layer # pitch", [
        (YD, "Pitch", "BARS", [a("CTUN", "Coarse", 0x4F, G24), a("FTUN", "Fine", 0x50, S), a("RPIT", "Random", 0x53, N), a("PVEL", "By vel", 0x51, S)]),
        (YD, "Pitch by key", "BARS", [a("PKF", "By key", 0x54, ("KF", 0, 127, 96)), a("PKC", "Center", 0x55, NOTE), a("PFS", "Fine scale", 0x56, S)]),
        (YD, "Pitch env times", "XPEG", four(a, "PT", ENVT, 0x57, 1, ("NUM", 0, 127, 64))),
        (YD, "Pitch env levels", "XPEG", four(a, "PL", ENVL, 0x5C, 2, W)),
        (YD, "Pitch env release", "XPEG", [a("PT5", "Release", 0x5B, ("NUM", 0, 127, 64)), a("PL5", "Rel lvl", 0x64, W), a("PDEP", "Env depth", 0x66, ("SIGN64", 0, 127, 84))]),
        (YD, "Pitch env by touch", "BARS", [a("PSEG", "Acts on", 0x67, enum("SEG", 4)), a("PTV", "Time vel", 0x68, S), a("PDV", "Depth vel", 0x69, S), a("PDC", "Vel curve", 0x6A, ("NUM", 0, 4, 2))]),
        (YD, "Pitch env by key", "BARS", [a("PTK", "Time key", 0x6B, S), a("PTC", "Center", 0x6C, NOTE)]),
    ]),
    ("Layer # filter", [
        (YD, "Filter", "XLFILT", [b("FTYP", "Type", 0x00, enum("FTYPE", 4)), b("FCUT", "Cutoff", 0x01, ("NUM", 0, 255, 160, 0, 2)), b("FRES", "Reso", 0x05, N), b("FGAI", "Gain", 0x0C, ("NUM", 0, 255, 230, 0, 2))]),
        (YD, "High-pass and pair", "BARS", [b("FHP", "HP cutoff", 0x07, ("NUM", 0, 255, 0, 0, 2)), b("FDIS", "Distance", 0x0A, W), b("FKF", "Cut key", 0x30, ("KF", 0, 127, 74)), b("FHK", "HP key", 0x31, ("KF", 0, 127, 64))]),
        (YD, "Filter by touch", "BARS", [b("FCV", "Cut vel", 0x03, S), b("FRV", "Reso vel", 0x06, S)]),
        (YD, "Filter env times", "XFEG", four(b, "FT", ENVT, 0x0E, 1, ("NUM", 0, 127, 64))),
        (YD, "Filter env levels", "XFEG", four(b, "FL", ENVL, 0x13, 2, W)),
        (YD, "Filter env release", "XFEG", [b("FT5", "Release", 0x12, ("NUM", 0, 127, 80)), b("FL5", "Rel lvl", 0x1B, W), b("FEGD", "Env depth", 0x1D, ("SIGN64", 0, 127, 104))]),
        (YD, "Filter env by touch", "BARS", [b("FSEG", "Acts on", 0x1E, enum("SEG", 4)), b("FTV", "Time vel", 0x1F, S), b("FDV", "Depth vel", 0x20, S), b("FDC", "Vel curve", 0x21, ("NUM", 0, 4, 2))]),
        (YD, "Filter env by key", "BARS", [b("FTK", "Time key", 0x22, S), b("FTC", "Center", 0x23, ("NOTE", 0, 127, 24))]),
        (YD, "Cutoff key points", "XFSCL", bp(b, "FB", 0x24)),
        (YD, "Cutoff key offsets", "XFSCL", four(b, "FO", OF4, 0x28, 2, W)),
    ]),
    ("Layer # EQ", [
        (YD, "Layer EQ", "BARS", [b("EQT", "Type", 0x32, enum("EQL")), b("EQQ", "Q", 0x33, ("NUM", 0, 31, 0))]),
        (YD, "Layer EQ bands", "BARS", [b("E1F", "Freq. 1", 0x34, fr(F3, 50.1, 12900, 54)), b("E1G", "Gain 1", 0x36, G32), b("E2F", "Freq. 2", 0x37, fr(F3, 503.8, 10100, 231)), b("E2G", "Gain 2", 0x39, G32)]),
    ]),
    ("Layer # LFO", [
        (YD, "Layer LFO", "XLLFO", [b("EW", "Wave", 0x3A, enum("SAW3", 1)), b("ESPD", "Speed", 0x3D, ("NUM", 0, 63, 38)), b("EDEL", "Delay", 0x3C, N), b("EFIN", "Fade in", 0x41, N)]),
        (YD, "Layer LFO depths", "XLLFO", [b("EAM", "To level", 0x3E, N), b("EPM", "To pitch", 0x3F, N), b("EFM", "To filter", 0x40, N), b("EKS", "Restart", 0x3B, ONOFF(1))]),
        (YD, "Layer LFO speed", "BARS", [a("ERNG", "Range", 0x26, enum("RANGE")), a("EXSP", "Ext. speed", 0x27, ("NUM", 0, 415, 0, 0, 2)), a("EBOX", "Sound LFO", 0x2A, ("BOX", 0, 7, 7)), b("EPHA", "Phase", 0x43, enum("PHASE"))]),
        (YD, "Sound LFO here", "BARS", [b("ER1", "Target 1", 0x44, ("NUM", 0, 127, 127)), b("ER2", "Target 2", 0x45, ("NUM", 0, 127, 127)), b("ER3", "Target 3", 0x46, ("NUM", 0, 127, 127))]),
    ]),
]

params, seen = [], {}
pages = {Y: [], D: []}
for si, (_, pl) in enumerate(SECTIONS):
    for who, title, g, ks in pl:
        ids = []
        for k in ks:
            if isinstance(k, str):
                ids.append(k)
                continue
            i, lab, ad, layer, fmt, lo, hi, d, *more = k
            bias, size = (more + [0, 1])[:2] if len(more) != 1 else (more[0], 1)
            assert i not in seen and ad not in seen.values() and lo <= d <= hi, k
            seen[i] = ad
            params.append((i, lab, ad, layer, fmt, lo, hi, d, bias, size))
            ids.append("X_" + i)
        for w in (Y, D):
            if who & w:
                pages[w].append((si + 1, title, g, ids))
for w in pages:
    for p in pages[w]:
        for i in p[3]:
            assert i[0] == "P" or i[2:] in seen, i

if "--js" in sys.argv:
    import json
    by = {"X_" + p[0]: p for p in params}
    ad = lambda p: "SysEx %02X %s %02X" % (p[2] >> 16, ("ep" if p[3] else "%Xp" % (p[2] >> 12 & 15)), p[2] & 255)
    J = lambda x: json.dumps(x, separators=(",", ":"))
    print("  /* generated by tools/gen_deep.py --js */")
    print("  const DLS=" + J({k: v[1] for k, v in LISTS.items()}) + ",DF2=" + J(F2) + ",DF3=" + J(F3) + ";")
    print("  const DX={" + ",".join(f"{p[0]}:{J([p[1], ad(p), p[5], p[6], p[7], p[4]])}" for p in params) + "};")
    print("  const DS=" + J([s for s, _ in SECTIONS]) + ";")
    for w, n in ((Y, "DPY"), (D, "DPD")):
        print(f"  const {n}=" + J([[s, t, g, [i[2:] if i[0] == "X" else i for i in ks]] for s, t, g, ks in pages[w]]) + ";")
    sys.exit()

o = ["/* SPDX-License-Identifier: MPL-2.0 */",
     "/* Generated by tools/gen_deep.py from the tables of Yamaha's SEQTRAK Data List: the settings of a drum or synth sound that",
     " * EDIT reaches, beyond those of map.h, and their pages. F_ELM: about one layer of the sound, 1 to 8 (deep.c). */", "#pragma once"]
o.append("enum {")
o.append("    X_FIRST = NP, X_START = X_FIRST - 1,")
line = "   "
for p in params:
    t = f" X_{p[0]},"
    if len(line + t) > 118:
        o.append(line)
        line = "   "
    line += t
o += [line, "    NALL", "};", f"#define NX {len(params)}u", ""]
for k, (lo, l) in LISTS.items():
    o.append(f"static const char *const N_{k}[] = {{" + ", ".join(f'"{x}"' for x in l) + "};")
o.append("typedef struct { const char *const *name; uint8_t lo; } names_t;")
o.append("enum { V_LISTS = 64, " + ", ".join(f"V_{k}" + (" = V_LISTS" if n == 0 else "") for n, k in enumerate(LISTS)) + " };")
o.append("static const names_t LISTS[] = {" + ", ".join(f"{{N_{k}, {v[0]}}}" for k, v in LISTS.items()) + "};")
for n, t in (("F2_HZ", F2), ("F3_HZ", F3)):
    o.append(f"static const uint16_t {n}[256] = {{")
    o += ["    " + ", ".join(map(str, t[i:i + 16])) + "," for i in range(0, 256, 16)] + ["};"]
o.append("#define DEEP_PARAMS \\")
for i, lab, ad, layer, fmt, lo, hi, d, bias, size in params:
    fl = "F_PART" + (" | F_ELM" if layer else "") + (" | F_SIZE2" if size == 2 else "")
    o.append(f'    [X_{i}] = {{"{lab}", K_SX, {fl}, V_{fmt}, {lo}, {hi}, {d}, {bias}, 0x{ad:06X}u, 0x{ad:06X}u}}, \\')
o.append("")
o.append("static const char *const SEC[] = {\"\", " + ", ".join(f'"{s}"' for s, _ in SECTIONS) + "};   /* the groups of pages */")
o.append(f"#define SEC_LAYER {[s for s, _ in SECTIONS].index('Layer #') + 1}u          /* from this one on: one layer */")
o.append("#define DEEP_SYNTH \\")
for w, n in ((Y, "DEEP_SYNTH"), (D, "DEEP_DRUM")):
    if w == D:
        o += ["", "#define DEEP_DRUM \\"]
    for s, t, g, ks in pages[w]:
        ks = ks + ["P_NONE"] * (4 - len(ks))
        o.append(f'    {{"{t}", G_{g}, {{{", ".join(ks)}, {s}}}}}, \\')
# a kit: the drums' pages, but the first about a layer lists the seven sounds, with what the SEQTRAK's own knobs set for each
o += ["", "#define DEEP_KIT \\"]
i = next(i for i, x in enumerate(o) if x == "#define DEEP_DRUM \\")
drum = o[i + 1:len(o) - 2]
assert sum("G_XLAYER" in x for x in drum) == 1 and len(drum) == len(pages[D])
o += ['    {"Kit sounds", G_XLAYER, {P_PITCH, X_LEV, X_PAN, P_DEC, 5}}, \\' if "G_XLAYER" in x else x for x in drum]
o.append("")
Path(__file__).resolve().parent.parent.joinpath("app/deep.h").write_text("\n".join(o) + "\n")
print(len(params), "settings;", {("synth" if w == Y else "drum"): len(p) for w, p in pages.items()}, "pages")
