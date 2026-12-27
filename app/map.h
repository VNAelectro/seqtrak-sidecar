/* SPDX-License-Identifier: MPL-2.0 */
/* The mapping: every SEQTRAK parameter and the FM-1's pages. This is the file to edit to change what the knobs
 * do. Sources: SEQTRAK User Guide 18.2-18.6 (CC) and SEQTRAK Data List (SysEx).
 * The FM-1's fonts are ASCII only, so is the text on screen. */
#pragma once

#define NT 11                            /* tracks */
enum { T_DRUM, T_SYNTH, T_DX, T_SMP };
typedef struct { const char *name, *tag; uint8_t type; uint16_t col, snd0, snd1, snd; } track_t;
/* snd0..snd1: the range of sounds PRESETS scrolls through, snd: where it starts (Data List numbers, minus 1) */
static const track_t TRK[NT] = {
    {"KICK", "KICK", T_DRUM, RGB(255, 122, 69), 0, 854, 0},
    {"SNARE", "SNR", T_DRUM, RGB(255, 154, 61), 0, 854, 112},
    {"CLAP", "CLAP", T_DRUM, RGB(255, 184, 61), 0, 854, 248},
    {"HAT 1", "HAT1", T_DRUM, RGB(245, 213, 71), 0, 854, 311},
    {"HAT 2", "HAT2", T_DRUM, RGB(207, 224, 74), 0, 854, 384},
    {"PERC 1", "PRC1", T_DRUM, RGB(143, 220, 106), 0, 854, 548},
    {"PERC 2", "PRC2", T_DRUM, RGB(85, 214, 154), 0, 854, 650},
    {"SYNTH 1", "SYN1", T_SYNTH, RGB(79, 208, 230), 855, 1931, 855},
    {"SYNTH 2", "SYN2", T_SYNTH, RGB(111, 177, 255), 855, 1931, 950},
    {"DX", "DX", T_DX, RGB(183, 155, 255), 1932, 2031, 1932},
    {"SAMPLER", "SMP", T_SMP, RGB(255, 143, 192), 0, 391, 0},
};

/* ---- the parameters. K_CC: a = CC number. K_SX: a = SysEx address. K_LOC: stays in the FM-1.
 * In an address, F_PART puts the track number in the low nibble of the middle byte;
 * rb = read-back address (0: the SEQTRAK documents none, the value is unknown until the knob is turned). */
enum { K_NONE, K_CC, K_SX, K_LOC };
enum { F_GLOB = 1, F_PART = 2, F_PAD = 4, F_SIZE2 = 8, F_POINT = 16, F_DX = 32, F_OP = 64,
       F_ELM = 128 };                    /* one layer of a drum or synth sound: deep.c */
enum { V_NUM, V_SIGN64, V_SIGN, V_PAN, V_PCT, V_ONOFF, V_MODE, V_QUANT, V_KEY, V_WAVE, V_DEST, V_SPEED, V_ARP, V_FXT, V_FXM,
       V_FXR, V_FXD, V_SYNC, V_PLUS1, V_MEM, V_SCOPE,  V_USB, V_BPM, V_PMODE, V_THEME, V_VEL, V_ALERT, V_DXW, V_FBT, V_FQM,
       V_NOTE, V_TENTH, V_TENTHS, V_KF, V_FREQ2, V_FREQ3, V_LDST, V_BOX };        /* then the lists of deep.h, from V_LISTS */
typedef struct {
    const char *lab;
    uint8_t kind, fl, fmt;
    int16_t min, max, def, bias;         /* value sent = value + bias (SysEx) */
    uint32_t a, rb;
} param_t;

enum {
    P_NONE,
    P_VOL, P_PAN, P_REV, P_DLY, P_EQL, P_EQH, P_MUTE, P_SOLO, P_ATT, P_DEC, P_CUT, P_RES, P_PITCH, P_MODE, P_GLIDE, P_GLT, P_OCT,
    P_ALGO, P_MODL, P_MODF, P_FB,
    P_DLW, P_DLS, P_DLD, P_DLP, P_PR1, P_PR2, P_PR3, P_PR4, P_PL1, P_PL2, P_PL3, P_PL4,
    P_OLV, P_OFB, P_OFT, P_OVS, P_OFM, P_OFC, P_OFF, P_OFD, P_ER1, P_ER2, P_ER3, P_ER4, P_EL1, P_EL2, P_EL3, P_EL4,
    P_START, P_END, P_LOOP, P_LLEN, P_SGATE, P_SPIT, P_SLEV, P_SATT, P_SDEC, P_PAL, P_PAT, P_PDL, P_PDT,
    P_FXT, P_FX1, P_FX2, P_FX3, P_MXT, P_MX1, P_MX2, P_MX3, P_ME2, P_ME3, P_BY2, P_BY3,
    P_RVT, P_RV1, P_RV2, P_RV3, P_DLT, P_DL1, P_DL2, P_DL3,
    P_ARP, P_AGATE, P_ASPEED, P_SUST, P_ASWING, P_AOCT, P_AVEL, P_AQS,
    P_PATT, P_LEN, P_SWING, P_QUANT, P_KEY, P_SCALE,
    P_PROJ, P_TEMPO, P_PVOL, P_PMODE, P_CLICK, P_SYNC, P_CLKOUT, P_CLKVOL, P_PADVEL,
    P_LWAVE, P_LDEST, P_LSPEED, P_LDEPTH, P_MEM, P_SCOPE, P_MORPH, P_RECALL,
    P_USB, P_READ, P_FXBASE, P_GLOW, P_THEME, P_VEL, P_VFIX, P_ALERT,
    NP
};
#include "deep.h"                       /* the settings numbered after NP */

#define CC(l, n, lo, hi, d, f, rb) {l, K_CC, F_PART, f, lo, hi, d, 0, n, rb}
#define CCG(l, n) {l, K_CC, F_GLOB, V_NUM, 0, 127, 64, 0, n, 0}
#define SX(l, ad, fl, lo, hi, d, b, f) {l, K_SX, fl, f, lo, hi, d, b, ad, ad}
#define LOC(l, fl, lo, hi, d, f) {l, K_LOC, fl, f, lo, hi, d, 0, 0, 0}
static const param_t PRM[NALL] = {
    [P_NONE] = {"", K_NONE, 0, V_NUM, 0, 0, 0, 0, 0, 0},
    /* the track's sound */
    [P_VOL] = CC("Volume", 7, 0, 127, 100, V_NUM, 0x305000u),
    [P_PAN] = CC("Pan", 10, 1, 127, 64, V_PAN, 0x305001u),
    [P_REV] = CC("Reverb", 91, 0, 127, 0, V_NUM, 0x311019u),
    [P_DLY] = CC("Delay", 94, 0, 127, 0, V_NUM, 0x31101Au),
    [P_EQL] = CC("EQ low", 21, 40, 88, 64, V_SIGN64, 0x311048u),
    [P_EQH] = CC("EQ high", 20, 40, 88, 64, V_SIGN64, 0x31104Du),
    [P_MUTE] = CC("Mute", 23, 0, 1, 0, V_ONOFF, 0x305029u),
    [P_SOLO] = CC("Solo", 24, 0, 1, 0, V_ONOFF, 0),
    [P_ATT] = CC("Attack", 73, 0, 127, 64, V_NUM, 0x31102Cu),
    [P_DEC] = CC("Decay", 75, 0, 127, 64, V_NUM, 0x31102Du),
    [P_CUT] = CC("Cutoff", 74, 0, 127, 64, V_NUM, 0x311036u),
    [P_RES] = CC("Reso", 71, 0, 127, 64, V_NUM, 0x311037u),
    [P_PITCH] = CC("Pitch", 25, 40, 88, 64, V_SIGN64, 0x31101Cu),
    [P_MODE] = CC("Voice", 26, 0, 2, 1, V_MODE, 0x311023u),
    [P_GLIDE] = CC("Glide", 65, 0, 1, 0, V_ONOFF, 0x31101Eu),
    [P_GLT] = CC("Glide time", 5, 0, 127, 64, V_NUM, 0x31101Fu),
    [P_OCT] = SX("Octave", 0x30500Cu, F_PART, -2, 2, 0, 64, V_SIGN),
    /* DX */
    [P_ALGO] = CC("Algo", 116, 0, 11, 0, V_PLUS1, 0x480000u),
    [P_MODL] = CC("Mod level", 117, 0, 127, 64, V_NUM, 0x311003u),
    [P_MODF] = CC("Mod freq.", 118, 0, 127, 64, V_NUM, 0x311004u),
    [P_FB] = CC("Feedback", 119, 0, 127, 64, V_NUM, 0x311005u),
    /* DX, what the SEQTRAK's own panel does not reach: common to the sound (F_DX), then one operator (F_OP: its number, 0 to 3, is
     * in the address; the one chosen with the white keys) */
    [P_DLW] = SX("Wave", 0x480904u, F_DX, 0, 6, 0, 0, V_DXW),
    [P_DLS] = SX("Speed", 0x480905u, F_DX, 0, 127, 64, 0, V_NUM),
    [P_DLD] = SX("Delay", 0x480906u, F_DX, 0, 127, 0, 0, V_NUM),
    [P_DLP] = SX("Depth", 0x480907u, F_DX, 0, 127, 0, 0, V_NUM),
    [P_PR1] = SX("Rate 1", 0x48090Au, F_DX, 0, 127, 64, 0, V_NUM),
    [P_PR2] = SX("Rate 2", 0x48090Bu, F_DX, 0, 127, 64, 0, V_NUM),
    [P_PR3] = SX("Rate 3", 0x48090Cu, F_DX, 0, 127, 64, 0, V_NUM),
    [P_PR4] = SX("Rate 4", 0x48090Du, F_DX, 0, 127, 64, 0, V_NUM),
    [P_PL1] = SX("Level 1", 0x48090Eu, F_DX, 16, 112, 64, 0, V_SIGN64),
    [P_PL2] = SX("Level 2", 0x48090Fu, F_DX, 16, 112, 64, 0, V_SIGN64),
    [P_PL3] = SX("Level 3", 0x480910u, F_DX, 16, 112, 64, 0, V_SIGN64),
    [P_PL4] = SX("Level 4", 0x480911u, F_DX, 16, 112, 64, 0, V_SIGN64),
    [P_OLV] = SX("Output", 0x490913u, F_OP, 0, 127, 100, 0, V_NUM),
    [P_OFB] = SX("Feedback", 0x490914u, F_OP, 0, 127, 0, 0, V_NUM),
    [P_OFT] = SX("FB type", 0x490915u, F_OP, 0, 1, 0, 0, V_FBT),
    [P_OVS] = SX("Velocity", 0x490912u, F_OP, 0, 127, 0, 0, V_NUM),
    [P_OFM] = SX("Mode", 0x490919u, F_OP, 0, 1, 0, 0, V_FQM),
    [P_OFC] = SX("Coarse", 0x49091Au, F_OP, 0, 31, 1, 0, V_NUM),
    [P_OFF] = SX("Fine", 0x49091Bu, F_OP, 0, 99, 0, 0, V_NUM),
    [P_OFD] = SX("Detune", 0x49091Cu, F_OP, 0, 127, 64, 0, V_SIGN64),
    [P_ER1] = SX("Rate 1", 0x490902u, F_OP, 0, 127, 127, 0, V_NUM),
    [P_ER2] = SX("Rate 2", 0x490903u, F_OP, 0, 127, 127, 0, V_NUM),
    [P_ER3] = SX("Rate 3", 0x490904u, F_OP, 0, 127, 127, 0, V_NUM),
    [P_ER4] = SX("Rate 4", 0x490905u, F_OP, 0, 127, 100, 0, V_NUM),
    [P_EL1] = SX("Level 1", 0x490906u, F_OP, 0, 127, 127, 0, V_NUM),
    [P_EL2] = SX("Level 2", 0x490907u, F_OP, 0, 127, 127, 0, V_NUM),
    [P_EL3] = SX("Level 3", 0x490908u, F_OP, 0, 127, 127, 0, V_NUM),
    [P_EL4] = SX("Level 4", 0x490909u, F_OP, 0, 127, 0, 0, V_NUM),
    /* SAMPLER: the address holds the sample's number, 0 to 6 (F_PAD): the one chosen with the white keys; points are in % of the length read (F_POINT) */
    [P_START] = SX("Start", 0x500A66u, F_PAD | F_POINT, 0, 100, 0, 0, V_PCT),
    [P_END] = SX("End", 0x500A6Au, F_PAD | F_POINT, 0, 100, 100, 0, V_PCT),
    [P_LOOP] = SX("Loop", 0x500A5Fu, F_PAD, 0, 1, 0, 0, V_ONOFF),
    [P_LLEN] = SX("Loop len", 0x500A60u, F_PAD | F_POINT, 0, 100, 100, 0, V_PCT),
    [P_SGATE] = SX("Gate mode", 0x410A08u, F_PAD, 0, 1, 0, 0, V_ONOFF),   /* on no page: it says which address P_SDEC has */
    [P_SPIT] = SX("Pitch", 0x410A4Fu, F_PAD, 40, 88, 64, 0, V_SIGN64),
    [P_SLEV] = SX("Level", 0x410A2Eu, F_PAD, 0, 127, 100, 0, V_NUM),
    [P_SATT] = SX("Attack", 0x410A33u, F_PAD, 0, 127, 0, 0, V_NUM),
    [P_SDEC] = SX("Decay", 0x410A34u, F_PAD, 0, 127, 64, 0, V_NUM),       /* two decays, or the release: seqtrak.c */
    [P_PAL] = SX("Atk level", 0x410A5Eu, F_PAD | F_SIZE2, -128, 127, 0, 128, V_SIGN),
    [P_PAT] = SX("Atk time", 0x410A58u, F_PAD, 0, 127, 40, 0, V_NUM),
    [P_PDL] = SX("Dec level", 0x410A60u, F_PAD | F_SIZE2, -128, 127, 0, 128, V_SIGN),
    [P_PDT] = SX("Dec time", 0x410A59u, F_PAD, 0, 127, 64, 0, V_NUM),
    /* effects: the template number, then the three sliders */
    [P_FXT] = SX("Effect", 0x312002u, F_PART, 0, 64, 0, 0, V_FXT),
    [P_FX1] = CC("Param 1", 107, 0, 127, 64, V_NUM, 0),
    [P_FX2] = CC("Param 2", 108, 0, 127, 64, V_NUM, 0),
    [P_FX3] = CC("Param 3", 109, 0, 127, 64, V_NUM, 0),
    [P_MXT] = SX("Effect", 0x304302u, F_GLOB, 0, 64, 0, 0, V_FXM),
    [P_MX1] = CCG("Param 1", 102), [P_MX2] = CCG("Param 2", 103), [P_MX3] = CCG("Param 3", 104),
    [P_ME2] = CCG("Master 2", 105), [P_ME3] = CCG("Master 3", 106),
    [P_BY2] = SX("Active 2", 0x304447u, F_GLOB, 0, 1, 1, 0, V_ONOFF),
    [P_BY3] = SX("Active 3", 0x304547u, F_GLOB, 0, 1, 1, 0, V_ONOFF),
    [P_RVT] = SX("Reverb", 0x304102u, F_GLOB, 0, 8, 0, 0, V_FXR),
    [P_RV1] = CCG("Param 1", 110), [P_RV2] = CCG("Param 2", 111), [P_RV3] = CCG("Param 3", 112),
    [P_DLT] = SX("Delay", 0x304202u, F_GLOB, 0, 8, 0, 0, V_FXD),
    [P_DL1] = CCG("Param 1", 113), [P_DL2] = CCG("Param 2", 114), [P_DL3] = CCG("Param 3", 115),
    /* arpeggio: the type goes through the template number (0 = Off), without CC 27's ambiguity */
    [P_ARP] = SX("Type", 0x315000u, F_PART, 0, 15, 0, 0, V_ARP),
    [P_AGATE] = CC("Gate", 28, 0, 127, 64, V_NUM, 0),
    [P_ASPEED] = CC("Speed", 29, 0, 9, 3, V_NUM, 0x315008u),
    [P_SUST] = CC("Sustain", 64, 0, 1, 0, V_ONOFF, 0),
    [P_ASWING] = SX("Swing", 0x315016u, F_PART | F_SIZE2, -60, 60, 0, 128, V_SIGN),
    [P_AOCT] = SX("Octaves", 0x31501Cu, F_PART, -3, 3, 0, 64, V_SIGN),
    [P_AVEL] = SX("Velocity", 0x315012u, F_PART | F_SIZE2, 0, 200, 100, 0, V_PCT),
    [P_AQS] = SX("Quant.", 0x315011u, F_PART, 0, 100, 0, 0, V_PCT),
    /* sequencer */
    [P_PATT] = SX("Pattern", 0x30500Fu, F_PART, 0, 5, 0, 0, V_PLUS1),
    [P_LEN] = SX("Length", 0x305016u, F_PART | F_SIZE2, 1, 128, 16, 0, V_NUM),   /* + 2 per pattern: prm_addr */
    [P_SWING] = SX("Swing", 0x30407Cu, F_GLOB | F_SIZE2, -58, 58, 0, 128, V_SIGN),
    [P_QUANT] = SX("Quantize", 0x00001Fu, F_GLOB, 0, 5, 3, 0, V_QUANT),
    [P_KEY] = SX("Key", 0x30407Fu, F_GLOB, 0, 11, 0, 64, V_KEY),
    [P_SCALE] = SX("Scale", 0x30407Eu, F_GLOB, 0, 7, 0, 0, V_PLUS1),
    /* project and system */
    [P_PROJ] = LOC("Project", F_GLOB, 0, 7, 0, V_PLUS1),
    [P_TEMPO] = SX("Tempo", 0x304076u, F_GLOB | F_SIZE2, 5, 300, 120, 0, V_BPM),
    [P_PVOL] = SX("Proj vol", 0x304066u, F_GLOB, 0, 127, 127, 0, V_NUM),
    [P_PMODE] = SX("Patterns", 0x304079u, F_GLOB, 0, 1, 0, 0, V_PMODE),   /* 3 or 6 a track; read and confirmed in copy.c */
    [P_CLICK] = SX("Click", 0x000025u, F_GLOB, 0, 1, 0, 0, V_ONOFF),
    [P_SYNC] = SX("Sync", 0x00002Au, F_GLOB, 0, 1, 1, 0, V_SYNC),
    [P_CLKOUT] = SX("Clock out", 0x00002Du, F_GLOB, 0, 1, 1, 0, V_ONOFF),
    [P_CLKVOL] = SX("Click vol", 0x000027u, F_GLOB, 0, 127, 64, 0, V_NUM),
    [P_PADVEL] = SX("Pad vel.", 0x000020u, F_GLOB, 1, 127, 100, 0, V_NUM),
    /* computed in the FM-1 */
    [P_LWAVE] = LOC("Wave", 0, 0, 4, 0, V_WAVE),
    [P_LDEST] = LOC("Target", 0, 0, 5, 0, V_DEST),
    [P_LSPEED] = LOC("Speed", 0, 0, 6, 3, V_SPEED),
    [P_LDEPTH] = LOC("Depth", 0, 0, 100, 0, V_PCT),
    [P_MEM] = LOC("Memory", F_GLOB, 0, 3, 0, V_MEM),
    [P_SCOPE] = LOC("Scope", F_GLOB, 0, 2, 0, V_SCOPE),
    [P_MORPH] = LOC("Morph", F_GLOB, 0, 100, 0, V_PCT),
    [P_RECALL] = LOC("Recall", F_GLOB, 0, 1, 0, V_ONOFF),
    [P_USB] = LOC("USB", F_GLOB, 0, 1, 0, V_USB),
    [P_READ] = LOC("Readback", F_GLOB, 0, 1, 1, V_ONOFF),
    [P_FXBASE] = LOC("FX base", F_GLOB, 0, 1, 1, V_NUM),
    [P_GLOW] = LOC("Glow", F_GLOB, 0, 2, 1, V_NUM),
    [P_THEME] = LOC("Theme", F_GLOB, 0, 1, 0, V_THEME),
    [P_VEL] = LOC("Velocity", F_GLOB, 0, 1, 0, V_VEL),
    [P_VFIX] = LOC("Level", F_GLOB, 1, 127, 100, V_NUM),
    [P_ALERT] = LOC("Alert at", F_GLOB, 0, 50, 20, V_ALERT),
    DEEP_PARAMS
};

/* ---- the pages: title, drawing, KNOB1 to KNOB4 */
enum { G_TRACKS, G_MIX, G_EQ, G_ENV, G_DRUM, G_LFO, G_VOICE, G_FM, G_SMP, G_PEG, G_BARS, G_FXT, G_FXM, G_FXR, G_FXD, G_ARP, G_NOARP,
       G_PAT, G_KEY, G_BPM, G_SNAP, G_THEME, G_VEL, G_BATT, G_DLFO, G_OP, G_PENV, G_OPEG, G_COPY,
       G_XADSR, G_XAR, G_XFADSR, G_XFILT, G_XLFO, G_XUSER, G_XLAYER, G_XZONE, G_XAEG, G_XASCL, G_XPEG, G_XLFILT, G_XFEG, G_XFSCL, G_XLLFO };
typedef struct { const char *title; uint8_t g; uint16_t k[5]; } page_t;
#define SEC_OF(p) ((p)->k[4])            /* its group (deep.h), 0: none */
static const page_t PG_HOME[] = {{"Keyboard", G_TRACKS, {P_CUT, P_FX1, P_DLY, P_REV}},
                                 {"Mix & mute", G_TRACKS, {P_VOL, P_PAN, P_SOLO, P_PATT}}};
static const page_t PG_SEL[] = {{"Mixer", G_MIX, {P_VOL, P_PAN, P_REV, P_DLY}},
                                {"Equalizer", G_EQ, {P_EQL, P_EQH, P_MUTE, P_SOLO}}};
static const page_t PG_ENV[] = {{"Envelope + filter", G_ENV, {P_ATT, P_DEC, P_CUT, P_RES}}};
static const page_t PG_LFO[] = {{"FM-1 LFO", G_LFO, {P_LWAVE, P_LDEST, P_LSPEED, P_LDEPTH}}};
/* EDIT on drums and synths: tools/gen_deep.py */
static const page_t PG_DRUM[] = {DEEP_DRUM};
static const page_t PG_SYNTH[] = {DEEP_SYNTH};
static const page_t PG_DX[] = {{"FM engine", G_FM, {P_ALGO, P_MODL, P_MODF, P_FB}},
                               {"Voice", G_VOICE, {P_MODE, P_GLIDE, P_GLT, P_OCT}},
                               {"DX LFO", G_DLFO, {P_DLW, P_DLS, P_DLD, P_DLP}},
                               {"Pitch env rates", G_PENV, {P_PR1, P_PR2, P_PR3, P_PR4}},
                               {"Pitch env levels", G_PENV, {P_PL1, P_PL2, P_PL3, P_PL4}},
                               {"Op # level", G_OP, {P_OLV, P_OFB, P_OFT, P_OVS}},          /* #: the operator */
                               {"Op # frequency", G_OP, {P_OFM, P_OFC, P_OFF, P_OFD}},
                               {"Op # env rates", G_OPEG, {P_ER1, P_ER2, P_ER3, P_ER4}},
                               {"Op # env levels", G_OPEG, {P_EL1, P_EL2, P_EL3, P_EL4}}};
static const page_t PG_SMP[] = {{"Sample", G_SMP, {P_START, P_END, P_LOOP, P_LLEN}},
                                {"Sample sound", G_BARS, {P_SPIT, P_SLEV, P_SATT, P_SDEC}},
                                {"Pitch envelope", G_PEG, {P_PAL, P_PAT, P_PDL, P_PDT}}};
static const page_t PG_FX[] = {{"Track effect", G_FXT, {P_FXT, P_FX1, P_FX2, P_FX3}},
                               {"Master 1", G_FXM, {P_MXT, P_MX1, P_MX2, P_MX3}},
                               {"Master 2 and 3", G_BARS, {P_ME2, P_ME3, P_BY2, P_BY3}},
                               {"Send reverb", G_FXR, {P_RVT, P_RV1, P_RV2, P_RV3}},
                               {"Send delay", G_FXD, {P_DLT, P_DL1, P_DL2, P_DL3}}};
static const page_t PG_ARP[] = {{"Arpeggio", G_ARP, {P_ARP, P_AGATE, P_ASPEED, P_SUST}},
                                {"Arpeggio, feel", G_ARP, {P_ASWING, P_AOCT, P_AVEL, P_AQS}}};
static const page_t PG_NOARP[] = {{"Arpeggio", G_NOARP, {P_NONE, P_NONE, P_NONE, P_NONE}}};
static const page_t PG_SEQ[] = {{"Pattern", G_PAT, {P_PATT, P_LEN, P_SWING, P_QUANT}},
                                {"Key and scale", G_KEY, {P_KEY, P_SCALE, P_OCT, P_CLICK}}};
static const page_t PG_SEQD[] = {{"Pattern", G_PAT, {P_PATT, P_LEN, P_SWING, P_QUANT}},
                                 {"Key and scale", G_KEY, {P_KEY, P_SCALE, P_NONE, P_CLICK}}};
static const page_t PG_GLO[] = {{"Project", G_BPM, {P_PROJ, P_TEMPO, P_PVOL, P_PMODE}},
                                {"System", G_BARS, {P_SYNC, P_CLKOUT, P_CLKVOL, P_PADVEL}},
                                {"Connection", G_BARS, {P_USB, P_READ, P_FXBASE, P_NONE}},
                                {"Display", G_THEME, {P_THEME, P_GLOW, P_NONE, P_NONE}},
                                {"Key velocity", G_VEL, {P_VEL, P_VFIX, P_NONE, P_NONE}},
                                {"Batteries", G_BATT, {P_ALERT, P_NONE, P_NONE, P_NONE}}};
static const page_t PG_SAVE[] = {{"Snapshots", G_SNAP, {P_MEM, P_SCOPE, P_MORPH, P_RECALL}}};

static const page_t PG_COPY[] = {{"Pattern copy", G_COPY, {P_PMODE, P_NONE, P_NONE, P_NONE}}};   /* REC: copy.c */

#define PAGES(a) (*n = sizeof(a) / sizeof((a)[0]), (a))
/* the pages a button opens for a track type */
static const page_t *pages_of(uint32_t btn, uint32_t type, uint32_t *n)
{
    switch (btn) {
    case B_FX: return PAGES(PG_FX);
    case B_SEL: return PAGES(PG_SEL);
    case B_ENV: return PAGES(PG_ENV);
    case B_LFO: return PAGES(PG_LFO);
    case B_EDIT:
        if (type == T_DRUM)
            return PAGES(PG_DRUM);
        if (type == T_SYNTH)
            return PAGES(PG_SYNTH);
        if (type == T_DX)
            return PAGES(PG_DX);
        return PAGES(PG_SMP);
    case B_GLO: return PAGES(PG_GLO);
    case B_SAVE: return PAGES(PG_SAVE);
    case B_REC: return PAGES(PG_COPY);
    case B_ARP:
        if (type == T_SYNTH || type == T_DX)
            return PAGES(PG_ARP);
        return PAGES(PG_NOARP);
    case B_SEQ:
        if (type == T_SYNTH || type == T_DX)
            return PAGES(PG_SEQ);
        return PAGES(PG_SEQD);
    default: return PAGES(PG_HOME);
    }
}

/* ---- the names */
static const char *const N_ONOFF[] = {"Off", "On"}, *const N_MODE[] = {"Mono", "Poly", "Chord"},
    *const N_QUANT[] = {"Off", "1/32", "1/16T", "1/16", "1/8T", "1/8"},
    *const N_KEY[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"},
    *const N_WAVE[] = {"Sine", "Tri", "Square", "Ramp", "Random"},
    *const N_DEST[] = {"Cutoff", "Reso", "Pan", "Volume", "Reverb", "Delay"},
    *const N_SPEED[] = {"4 bars", "2 bars", "1 bar", "1/2", "1/4", "1/8", "1/16"},
    *const N_ARP[] = {"Off", "Up", "Up 2 Oct", "Down", "Down 2 Oct", "Random", "Random 2 Oct", "Up/Down A", "Up/Down A 2 Oct",
                      "Up/Down B", "Up/Down B 2 Oct", "Thumb Up", "Unison", "Chord 1", "Chord 2", "As Played"},
    *const N_SYNC[] = {"Internal", "Auto"}, *const N_MEM[] = {"A", "B", "C", "D"}, *const N_SCOPE[] = {"Track", "Mix", "All"},
    *const N_USB[] = {"Device", "Host"},
    *const N_THEME[] = {"Light", "Dark"}, *const N_VEL[] = {"Fixed", "Touch"},
    *const N_DXW[] = {"Sine", "Tri", "Saw up", "Saw dn", "Square", "S&H 8", "S&H"}, *const N_FBT[] = {"Saw", "Square"},
    *const N_FQM[] = {"Ratio", "Fixed"};
static const uint8_t LFO_DEST[] = {P_CUT, P_RES, P_PAN, P_VOL, P_REV, P_DLY};
static const float LFO_BEATS[] = {16.0f, 8.0f, 4.0f, 2.0f, 1.0f, 0.5f, 0.25f};

/* the effects: family, name, and what the three sliders set */
enum { C_FLT, C_REV, C_DLY, C_CMP, C_DST, C_MOD, C_DCK, C_OTH, C_SRV, C_SDL };
static const char *const N_CAT[] = {"FILTER", "REVERB", "DELAY", "COMPRESSOR", "DISTORTION", "MODULATION", "DUCKER", "OTHER",
                                    "SEND REVERB", "SEND DELAY"};
typedef struct { uint8_t cat; const char *name, *p[3]; } fx_t;
#define FLT "Cutoff", "Reso", "Level"
#define RVB "Dry/Wet", "Time", "LPF"
#define DLX "Dry/Wet", "Time", "Feedback"
#define PPX "Dry/Wet", "Time", "Feedback"
#define CPX "Ratio", "Thresh.", "Gain"
#define DKX "Sidechain", "Attack", "Release"
#define ODX "Dry/Wet", "Drive", "LPF"
#define FX_HEAD                                                                                                                \
    {C_FLT, "LPF no reso", {FLT}}, {C_FLT, "LPF low reso", {FLT}}, {C_FLT, "LPF mid reso", {FLT}},                        \
    {C_FLT, "LPF high reso", {FLT}}, {C_FLT, "HPF no reso", {FLT}}, {C_FLT, "HPF low reso", {FLT}},                       \
    {C_FLT, "HPF mid reso", {FLT}}, {C_FLT, "HPF high reso", {FLT}}, {C_REV, "Small Room 1", {RVB}},                         \
    {C_REV, "Small Room 2", {RVB}}, {C_REV, "Mid Room", {RVB}}, {C_REV, "Small Hall", {RVB}}, {C_REV, "Mid Hall", {RVB}},      \
    {C_REV, "Stage", {RVB}}, {C_REV, "Gated Reverb", {"Dry/Wet", "Size", "LPF"}},                                            \
    {C_REV, "Reverse Reverb", {"Dry/Wet", "Size", "LPF"}}, {C_DLY, "Tempo 4th", {DLX}}, {C_DLY, "Ping Pong 4th", {PPX}},     \
    {C_DLY, "Tempo 8th Dot", {DLX}}, {C_DLY, "Tempo 8th", {DLX}}, {C_DLY, "Ping Pong 8th", {PPX}},                             \
    {C_DLY, "Tempo 16th", {DLX}}, {C_DLY, "Analog Modern", {DLX}}, {C_DLY, "Analog Retro", {DLX}},                             \
    {C_CMP, "Comp 1", {CPX}}, {C_CMP, "Comp 2", {CPX}}, {C_CMP, "Comp 3", {CPX}}, {C_CMP, "Comp 4", {CPX}},                    \
    {C_CMP, "Comp 5", {CPX}}, {C_CMP, "Comp 6", {CPX}}, {C_CMP, "Comp 7", {CPX}}, {C_CMP, "Comp 8", {CPX}}
#define FX_TAIL(third)                                                                                                         \
    {C_DST, "Bit Crusher", {"Freq.", "Bits", "Dry/Wet"}}, {C_DST, "Dig. Turntable", {"Noise", "Clicks", "Dry"}},            \
    {C_MOD, "SPX Chorus", {"Dry/Wet", "Speed", "Depth"}}, {C_MOD, "Tempo Flanger", {"Dry/Wet", "Speed", "Depth"}},   \
    {C_MOD, "Tempo Phaser", {"Depth", "Speed", "Feedback"}}, {C_MOD, "Ens. Detune", {"Dry/Wet", "Detune", "Spread"}},     \
    {C_MOD, "Auto Pan", {"Depth", "Speed", "Wave"}}, {C_MOD, "Tremolo", {"AM", "Speed", "PM"}},                         \
    {C_MOD, "VCM Auto Wah", {"Speed", "Reso", "Output"}}, {C_MOD, "Ring Mod", {"Dry/Wet", "Freq.", "LFO"}},              \
    {C_DCK, "Ducker 1", {DKX}}, {C_DCK, "Ducker 2", {DKX}}, {C_DCK, "Ducker 3", {DKX}}, {C_DCK, "Ducker 4", {DKX}},            \
    {C_DCK, "Ducker 5", {DKX}}, {C_DCK, "Ducker 6", {DKX}}, {C_DCK, "Ducker 7", {DKX}}, {C_DCK, "Ducker 8", {DKX}},            \
    {C_OTH, "Beat Repeat", {"Repeat", "Gate", third}}, {C_OTH, "Talking Mod", {"Vowel", "Speed", "Drive"}},                \
    {C_OTH, "Rotary Slow", {"Speed", "Balance", "Mic"}}, {C_OTH, "Rotary Fast", {"Speed", "Balance", "Mod"}},            \
    {C_OTH, "Harm. Enhancer", {"Mix", "Drive", "HPF"}}, {C_OTH, "Auto Synth", {"Mod", "AM", "Delay"}},                         \
    {C_OTH, "Slice", {"Dry/Wet", "Gate", "Division"}}, {C_OTH, "Vinyl Break", {"Break", "Speed", "Param 3"}}
static const fx_t FX_T[64] = {
    FX_HEAD,
    {C_DST, "Wave Folder Sat", {"Dry/Wet", "Fold", "Param 3"}}, {C_DST, "Amp Sim 2 A", {ODX}}, {C_DST, "Amp Sim 2 B", {ODX}},
    {C_DST, "Jazz Combo", {"Dist.", "Depth", "Treble"}}, {C_DST, "Amp Sim 1", {"Dry/Wet", "Drive", "Presence"}},
    {C_DST, "Small Stereo", {"Drive", "Tone", "Presence"}},
    FX_TAIL("Freeze")};
static const fx_t FX_M[64] = {
    FX_HEAD,
    {C_DST, "Wave Folder Sat", {"Dry/Wet", "Fold", "Param 3"}}, {C_DST, "Comp Distortion", {ODX}},
    {C_DST, "Wave Folder", {"Dry/Wet", "Fold", "Param 3"}}, {C_DST, "Amp Sim 2 A", {ODX}},
    {C_DST, "Amp Sim 1", {"Dry/Wet", "Drive", "Presence"}}, {C_DST, "Amp Sim 2 B", {ODX}},
    FX_TAIL("Play")};
#define RHD "Time", "Size", "Damp"
#define RR3 "Time", "Diffusion", "LPF"
#define DTP "Time", "Feedback", "Damp"
#define DAN "Time", "Feedback", "Input"
static const fx_t FX_R[8] = {{C_SRV, "HD Room", {RHD}}, {C_SRV, "R3 Room", {RR3}}, {C_SRV, "R3 Hall", {RR3}},
                             {C_SRV, "HD Hall", {RHD}}, {C_SRV, "R3 Plate", {RR3}}, {C_SRV, "HD Plate", {"Time", "Plate", "Damp"}},
                             {C_SRV, "SPX Stage", {RR3}}, {C_SRV, "REV-X Hall", {"Time", "Size", "LPF"}}};
static const fx_t FX_D[8] = {{C_SDL, "Tempo 4th", {DTP}}, {C_SDL, "Ping Pong 4th", {"L > R", "R > L", "Damp"}},
                             {C_SDL, "Tempo 8th Dot", {DTP}}, {C_SDL, "Tempo 8th", {DTP}},
                             {C_SDL, "Ping Pong 8th", {"L > R", "R > L", "Damp"}}, {C_SDL, "Tempo 16th", {DTP}},
                             {C_SDL, "Analog Modern", {DAN}}, {C_SDL, "Analog Retro", {DAN}}};
static const fx_t FX_BASIC = {C_OTH, "Basic", {"Param 1", "Param 2", "Param 3"}};
