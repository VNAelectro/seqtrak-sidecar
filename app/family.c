/* SPDX-License-Identifier: MPL-2.0 */
/* The sound families. Hold OCT- or OCT+: PRESETS jumps from family to family, white keys 1 to 16 choose one, and the
 * screen lists them. A short press alone still changes the keyboard's octave, when the button is let go. */
#define NFAM 15                          /* Yamaha's; one more on drums, synths and DX: the user sounds (user.c) */
#define OCT_MS 400                       /* held this long: the list, and no octave change */

typedef struct { const char *name; uint16_t first; } family_t;      /* first: the sound's number, as TRK's snd0 */
/* by track type; the order and the numbers of the SEQTRAK Data List's sound list */
static const family_t FAM[4][NFAM] = {
    [T_DRUM] = {{"Kick", 0}, {"Snare", 112}, {"Rim", 214}, {"Clap", 248}, {"Snap", 296}, {"Closed HH", 311}, {"Open HH", 384},
                {"Shaker", 456}, {"Ride", 497}, {"Crash", 527}, {"Tom", 548}, {"Bell", 618}, {"Conga", 650}, {"World", 676},
                {"SFX", 787}},
    [T_SYNTH] = {{"Bass", 855}, {"Lead", 950}, {"Piano", 1102}, {"Keyboard", 1134}, {"Organ", 1214}, {"Pad", 1289},
                 {"Strings", 1438}, {"Brass", 1516}, {"Woodwind", 1589}, {"Guitar", 1642}, {"World", 1738}, {"Mallet", 1773},
                 {"Bell", 1793}, {"Rhythmic", 1827}, {"SFX", 1891}},
    [T_DX] = {{"Bass", 1932}, {"Lead", 1945}, {"Piano", 1959}, {"Keyboard", 1963}, {"Organ", 1972}, {"Pad", 1975},
              {"Strings", 1991}, {"Brass", 1993}, {"Woodwind", 1999}, {"Guitar", 2001}, {"World", 2006}, {"Mallet", 2009},
              {"Bell", 2012}, {"Rhythmic", 2015}, {"SFX", 2029}},
    [T_SMP] = {{"Count", 0}, {"Phrase", 24}, {"Singing", 75}, {"Robotic", 98}, {"Riser", 119}, {"Laser", 136}, {"Impact", 196},
               {"Noise", 208}, {"Ambient", 242}, {"SFX", 254}, {"Scratch", 268}, {"Nature", 292}, {"Hit", 300},
               {"Percussion", 319}, {"Recorded", 390}},
};

static struct {
    uint32_t t;                          /* OCT held since (0: no) */
    uint32_t b;                          /* which one */
    uint8_t used, both, list, trk;
    uint8_t sure[NT];                    /* 1: set.snd is the sound the SEQTRAK has */
    uint8_t heard[NT];                   /* otherwise the family it gave, plus 1 (0: not known) */
} oc;

static uint32_t fam_n(uint32_t t) { return NFAM + (uint32_t)user_trk(t); }
static const char *fam_name(uint32_t t, uint32_t i) { return i < NFAM ? FAM[ttype(t)][i].name : "User"; }
static uint32_t fam_of(uint32_t t)
{
    const family_t *f = FAM[ttype(t)];
    uint32_t i = NFAM - 1u;
    if (!oc.sure[t] && oc.heard[t])
        return oc.heard[t] - 1u;
    if (is_user(set.snd[t]))
        return NFAM;
    while (i && f[i].first > set.snd[t])
        i--;
    return i;
}
static uint32_t fam_size(uint32_t t, uint32_t i)
{
    const family_t *f = FAM[ttype(t)];
    return (i + 1u < NFAM ? f[i + 1u].first : snd_hi(t) + 1u) - f[i].first;
}
static void kit_forget(uint32_t t, uint32_t fresh);      /* kit.c */
static void user_unsure(void);
static void user_family(int32_t way);
static int user_some(uint32_t t);
static void user_way(int32_t way);
static void fam_forget(void)             /* another SEQTRAK or another project: its sounds are not known */
{
    uint32_t t;
    user_unsure();
    for (t = 0; t < NT; t++) {
        oc.sure[t] = oc.heard[t] = 0;
        if (t < 7u)
            kit_forget(t, 0);
    }
}
static void snd_heard(uint32_t t) { oc.sure[t] = 1; }        /* chosen on the SEQTRAK: set.snd has it */
static void fam_ask(void)                /* which family is loaded? asked only when the FM-1 did not choose the sound */
{
    oc.trk = (uint8_t)ui.trk;
    rd_want(R_USER, 0, RD_TRIES);        /* one may have been saved or deleted */
    if (linked() && !oc.sure[ui.trk] && TRK[ui.trk].type != T_SMP && type_of(ui.trk) != 3u)
        (void)sx_ask(0x310067u + (ui.trk << 8));
}
static int fam_sysex(uint32_t a, const uint8_t *d, uint32_t n)
{
    uint32_t t = a >> 8 & 0x0Fu;
    if ((a & 0xFFF0FFu) != 0x310067u || !n || t >= NT)
        return 0;
    if (d[0] < NFAM && !oc.sure[t]) {
        oc.heard[t] = (uint8_t)(d[0] + 1u);
        redraw();
    }
    return 1;
}

static void snd_choose(uint32_t n, uint32_t wait)      /* a sound chosen here, sent after wait ms */
{
    set.snd[ui.trk] = (uint16_t)clamp((int32_t)n, (int32_t)snd_lo(ui.trk), (int32_t)snd_hi(ui.trk));
    user_off(ui.trk);
    oc.sure[ui.trk] = 1;
    ui.name[ui.trk][0] = 0;
    ui.snd_t = (plat_ms() + wait) | 1u;
    settings_save_soon();
    redraw();
}
static int snd_ok(void);                 /* type.c */
static void fam_choose(uint32_t i, uint32_t wait)      /* always its first sound */
{
    oc.used = 1;
    if (!snd_ok())
        return;
    if (i >= NFAM)
        user_family(0);
    else
        snd_choose(FAM[ttype(ui.trk)][i].first, wait);
    if (ann_on())
        ann_say(fam_name(ui.trk, i), 0, ANN_NOW);
}
static void fam_turn(int32_t e)          /* after the last family, the first */
{
    int32_t n = (int32_t)NFAM + user_some(ui.trk), i = (((int32_t)fam_of(ui.trk) + e) % n + n) % n;
    fam_choose((uint32_t)i, 120);
    if (i == NFAM)
        user_way(e > 0 ? 1 : -1);        /* no user sound after all: go on */
}

static void oct_down(uint32_t b)
{
    if (oc.t) {                          /* both: neither an octave nor the list */
        oc.both = 1;
        return;
    }
    oc.t = plat_ms() | 1u;
    oc.b = b;
    oc.used = oc.list = 0;
    oc.both = cp.rec;                    /* REC held: the keys paste */
    fam_ask();
}
static void oct_run(uint32_t now, uint32_t btn)
{
    char t[12];
    if (!oc.t)
        return;
    if (btn & (1u << B_OCTDN | 1u << B_OCTUP)) {
        if (oc.trk != ui.trk)            /* SELECT, meanwhile */
            fam_ask();
        if (!oc.list && !oc.both && (oc.used || (int32_t)(now - oc.t) >= OCT_MS)) {
            oc.list = 1;
            redraw();
        }
        return;
    }
    if (!oc.used && !oc.both && !oc.list && (int32_t)(now - oc.t) < OCT_MS) {
        set.kbd_oct = (int8_t)clamp(set.kbd_oct + (oc.b == B_OCTUP ? 1 : -1), -3, 3);
        sign_text(set.kbd_oct, t);
        app_say("KEYBOARD", t);
        settings_save_soon();
    }
    oc.t = 0;
    oc.list = 0;
    redraw();
}
