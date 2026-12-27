#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Writes app/fx.h: the SEQTRAK's effects and the three main settings of each, from the tables of Yamaha's Data List as
https://github.com/jaeggerr/seqtrak-docs has them.
    python3 tools/gen_fx.py .../seqtrak-docs/data"""
import csv, re, sys
from pathlib import Path
D = Path(sys.argv[1])
types = list(csv.DictReader(open(D / "effect-types.csv")))
params = list(csv.DictReader(open(D / "effect-parameters.csv")))
CAT = {"FILTER": "C_FLT", "REVERB": "C_REV", "DELAY": "C_DLY", "COMPRESSOR / DUCKER": "C_CMP", "DISTORTION": "C_DST", "MODULATION": "C_MOD", "OTHER": "C_OTH"}
ALIAS = {"UNI COMP DOWN": "UNIVERSAL COMPRESSOR DOWN", "UNI COMP UP": "UNIVERSAL COMPRESSOR UP", "PARALLEL COMP": "PARALLEL COMPRESSOR",
         "SPIRALIZER P": "SPIRALIZER P / SPIRALIZER F", "SPIRALIZER F": "SPIRALIZER P / SPIRALIZER F",
         "TEMPO SPIRALIZER P": "TEMPO SPIRALIZER P / TEMPO SPIRALIZER F", "TEMPO SPIRALIZER F": "TEMPO SPIRALIZER P / TEMPO SPIRALIZER F"}
NAME = {"LO-FI": "Lo-Fi", "CONTROL FILTER": "Filter", "VCM MINI FILTER": "VCM Mini Filter", "LP-HP FILTER": "LP-HP Filter", "UNI COMP DOWN": "Compressor Down", "UNI COMP UP": "Compressor Up",
        "PARALLEL COMP": "Parallel Comp", "VCM COMPRESSOR 376": "Compressor 376", "CLASSIC COMPRESSOR": "Classic Comp", "MULTI BAND COMP": "Multi Band Comp",
        "DYNAMIC RING MODULATOR": "Dyn Ring Mod", "RING MODULATOR": "Ring Modulator", "STEREOPHONIC OPTIMIZER": "Stereo Optimizer", "NOISE GATE+COMP+EQ": "Gate + Comp + EQ",
        "COMP DISTORTION DELAY": "Comp Dist Delay", "2 MODULATOR": "2 Modulator", "TALKING MODULATOR": "Talking Mod", "HARMONIC ENHANCER": "Harm. Enhancer",
        "TEMPO SPIRALIZER P": "Tempo Spiral P", "TEMPO SPIRALIZER F": "Tempo Spiral F"}
UP = {"SPX", "HD", "R3", "US", "FX", "VCM", "EQ", "LR", "LCR", "REV-X", "LO-FI", "G", "P", "F"}
LAB = {"Dry/Wet Balance": "Dry/Wet", "Reverb Time": "Time", "LPF Cutoff Frequency": "LPF", "HPF Cutoff Frequency": "HPF", "High Damp Frequency": "Damp", "Feedback High Damp": "Damp",
       "Delay Time L>R": "Time", "Delay Time L": "Time", "Delay Time": "Time", "Feedback Level": "Feedback", "Delay Input Level": "Input", "Cutoff Frequency Control": "Cutoff",
       "Cutoff Frequency": "Cutoff", "LPF/HPF Cutoff Frequency (*)": "Cutoff", "Resonance": "Reso", "Resonance Offset": "Reso", "Output Level": "Output", "Input Level": "Input", "Threshold": "Thresh.",
       "Make Up Gain": "Gain", "Overdrive": "Drive", "Comp. Sustain": "Sustain", "Dist Drive": "Drive", "Dist Tone": "Tone", "Dist Presence": "Presence",
       "Sampling Frequency Control": "Freq.", "Word Length": "Bits", "Sample Rate": "Rate", "Bit": "Bits", "Noise Level": "Noise", "Click Level": "Clicks", "Dry Send to Noise": "Dry send",
       "LFO Speed": "Speed", "LFO Depth": "Depth", "PM Depth": "PM", "AM Depth": "AM", "L/R Depth": "Depth", "LFO Wave": "Wave", "OSC Frequency Coarse": "Freq.", "Sensitivity": "Sens.",
       "Flanger Control": "Control", "Phase Control": "Control", "Pedal Control": "Pedal", "Damper Control": "Damper", "Speed Control": "Speed", "Rotor/ Horn Balance": "Balance", "Mic L-R Angle": "Mic",
       "Modulation Depth": "Mod", "Mod Speed": "Speed", "Mod Depth": "Mod", "Delay Level": "Delay", "Low Level": "Low", "Mid Level": "Mid", "High Level": "High", "Gate Time": "Gate", "Divide Type": "Division",
       "Speed Adjust": "Adjust", "Play Speed": "Speed", "EQ1(LSH) Gain": "Low", "EQ3 Gain": "Mid", "EQ5(HSH) Gain": "High", "Mix Level": "Mix", "Width Low": "Low", "Width Mid2": "Mid", "Width High": "High",
       "Move Speed": "Speed", "EQ Frequency": "Freq.", "Noise Gate Threshold": "Gate", "Comp Ratio": "Ratio", "Comp Threshold": "Thresh.", "Dyna Threshold Level": "Thresh.", "Plate Type": "Plate",
       "Low Ratio": "Low", "Mid Ratio": "Mid", "High Ratio": "High", "Distortion": "Dist.", "Filter Type": "Type", "Compression": "Comp.", "Spiral Speed": "Speed", "Room Size": "Size", "Side Chain Input Level": "Sidechain"}
def fmt(r, lo, hi):
    """How a value is written: FF_* of app/map.h, and an offset."""
    d, t, n = r["display_range"], r["data_assign_table"], r["parameter"]
    if n == "Dry/Wet Balance": return "FF_WET", 0
    if t in ("3",): return "FF_HZ", 0
    if t in ("4", "23/24"): return "FF_SEC" if t == "4" else "FF_SEC2", 0
    if t in ("1", "Table No. 1"): return "FF_LFO", 0
    if t == "13": return "FF_BEAT", 0
    if d == "Off, On": return "FF_ONOFF", 0
    if d == "Slow, Fast": return "FF_ROT", 0
    if d.startswith("a, i, u"): return "FF_VOWEL", 0
    if d.startswith("LPF(12dB)"): return "FF_FILT", 0
    if d.startswith("Fast, Middle"): return "FF_BRK", 0
    if "ms-1486" in d or "ms-1638" in d: return "FF_MS10", 0
    if n == "LPF/HPF Cutoff Frequency (*)": return "FF_OFS", -256
    if (lo, hi) == (0, 120) and d[:3] in ("-60", "-40", "-20"): return "FF_HALF", int(d[:3])
    if (lo, hi) == (0, 120) and d.startswith("-"): return "FF_PCT", 0
    if (lo, hi) == (24, 84): return "FF_HALF", -32
    if (lo, hi) == (0, 80): return "FF_HALF", -20
    if (lo, hi) in ((79, 121), (54, 97)): return "FF_OFS", -127
    if (lo, hi) == (0, 20): return "FF_OFS", -10
    if (lo, hi) in ((64, 127), (52, 76), (40, 88), (14, 114)) or d in ("-64 - +63", "R63>H - R=H - R<H63"): return "FF_OFS", -64
    if (lo, hi) == (1, 3): return "FF_OFS", 0
    return ("FF_PCT" if hi - lo > 127 else "FF_OFS"), 0

def rng(r):
    v = [int(x) for x in re.findall(r"\d+", r["value_range"])]
    return v[0], v[-1]
def rows(t, block):
    n = ALIAS.get(t, t)
    return {int(r["parameter_number"]): r for r in params if r["block"].startswith(block) and r["parameter_number"].isdigit() and r["parameter"] != "---" and
            (r["effect_types"].replace("  Data Default", "") == n or n in [x.strip() for x in r["effect_types"].split(",")])}
def main3(t, block):
    ps = rows(t, block)
    if t == "CONTROL FILTER": pick = [(2, 10), (3, 0), (1, 0)]                 # cutoff, resonance, and which filter it is
    elif t == "VCM MINI FILTER": pick = [(1, 10), (2, 0), (11, 0)]
    elif t == "BEAT REPEAT": pick = [(1, 0), (2, 0), (4, 0)]
    else:
        pick = []
        for s in "123":
            k = [n for n, r in ps.items() if re.fullmatch(rf"(Assign No\. )?{s}", r["default_slider"].strip())]
            if not k and s == "1" and t.startswith("LP-HP"): k = [1]
            k.sort(key=lambda n: ps[n]["parameter"] == "Dry/Wet Balance")
            pick.append((k[0], k[1] if len(k) > 1 else 0) if k else (0, 0))
    out = []
    for n, n2 in pick:
        if not n: out.append('{"", 0, 0, 0, 0, 0, 0}'); continue
        r = ps[n]; lo, hi = rng(r); f, o = fmt(r, lo, hi)
        l = LAB.get(r["parameter"], r["parameter"])
        if len(l) > 10: LONG.add(l)
        out.append(f'{{"{l}", {n}, {n2}, {f}, {o}, {lo}, {hi}}}')
    assert out[0][2] != '"', t
    return out
def title(t):
    return NAME.get(t) or " ".join(w if w in UP or w[0].isdigit() else w.capitalize() for w in t.split())
L = ['    {"Unknown effect", 0x7F, 0x7F, C_OTH, 0, {{"", 0, 0, 0, 0, 0, 0}, {"", 0, 0, 0, 0, 0, 0}, {"", 0, 0, 0, 0, 0, 0}}}', '    {"No effect", 0x00, 0x00, C_OTH, S_TRK | S_DLY | S_REV, {{"", 0, 0, 0, 0, 0, 0}, {"", 0, 0, 0, 0, 0, 0}, {"", 0, 0, 0, 0, 0, 0}}}']
skip = []; LONG = set()
for order in ("FILTER", "REVERB", "DELAY", "COMPRESSOR / DUCKER", "DISTORTION", "MODULATION", "OTHER"):
    for x in types:
        a = [s.strip() for s in x["assignable_to"].split(",")]
        if x["category"] != order: continue
        n = title(x["type_name"]); assert len(n) <= 19, n
        for block, slots, cat in (("Single", [s for s, k in (("S_TRK", "Single"), ("S_M1", "Master 1"), ("S_M23", "Master 2")) if k in a], CAT[order]),
                                  ("Send", ["S_REV" if order == "REVERB" else "S_DLY"] if "Send" in a else [], {"REVERB": "C_SRV"}.get(order, "C_SDL"))):
            if not slots: continue
            if not rows(x["type_name"], block): skip.append(x["type_name"]); continue
            L.append(f'    {{"{n}", 0x{x["msb"]}, 0x{x["lsb"]}, {cat}, {" | ".join(slots)}, {{{", ".join(main3(x["type_name"], block))}}}}}')
t = {}
for r in csv.DictReader(open(D / "effect-data-assign-tables.csv")): t.setdefault(r["table"], []).append(r["value"])
hz = [int(re.sub(r"\D", "", v)) * (100 if "k" in v else 1) for v in t["3"]]; hz = [min(h, 20000) for h in hz]
nums = lambda name, ty, v: f"static const {ty} {name}[] = {{" + ", ".join(map(str, v)) + "};"
def beat(v):                             # "16th/3" is a triplet, "16th." is dotted, "4thx5" is five quarter notes
    m = re.fullmatch(r"(\d+)(?:nd|th)(/3|\.|x(\d+))?|Whole/3", v)
    if not m[1]: return "1/1T"
    return f"{m[3]}/4" if m[3] else f"1/{m[1]}" + {"/3": "T", ".": ".", None: ""}[m[2]]
import textwrap
wrap = lambda s: "\n".join(textwrap.wrap(s, 128, subsequent_indent="    ", break_on_hyphens=False))
o = ["/* SPDX-License-Identifier: MPL-2.0 */",
     "/* Generated by tools/gen_fx.py from the tables of Yamaha's SEQTRAK Data List: the effects by type, where each may be used, and",
     " * their three main settings: name, number in the effect's block, a second one that goes with it, how to write it, range. */",
     "#pragma once", "static const fx_t FXL[] = {", ",\n".join(L) + "};", "#define NFX (sizeof FXL / sizeof FXL[0])",
     wrap(nums("FX_HZ", "uint16_t", hz)), wrap(nums("FX_SEC", "uint16_t", [round(float(v) * 10) for v in t["4"]])),
     wrap(nums("FX_SEC2", "uint16_t", [round(float(v) * 10) for v in t["23"]])), wrap(nums("FX_LFO", "uint16_t", [round(float(v) * 100) for v in t["1"]])),
     wrap("static const char *const FX_BEAT[] = {" + ", ".join('"' + beat(v) + '"' for v in t["13"]) + "};"), ""]
Path(__file__).resolve().parent.parent.joinpath("app/fx.h").write_text("\n".join(o))
print("long:", LONG); print(len(L), "effects; not in the parameter tables:", skip)
