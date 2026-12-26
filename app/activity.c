/* SPDX-License-Identifier: MPL-2.0 */
/* The activity bars of HOME: which track plays, when and how hard. An estimate from the notes the SEQTRAK sends (velocity x
 * the track's volume, then a decay), not a measure of the sound: the SEQTRAK gives no audio level over MIDI. */
#define ACT_H 64                         /* the height of a full bar, in pixels */
#define ACT_MS 33u                       /* 30 images a second at most */

static struct {
    float lev[NT];                       /* 0..1, before the volume */
    uint32_t held[NT][4];                /* SYNTH and DX: the notes held, one bit each */
    uint8_t shown[NT];                   /* the bar's height on screen */
    uint32_t t;
} act;

static uint32_t act_holds(uint32_t t) { return TRK[t].type == T_SYNTH || TRK[t].type == T_DX; }

static void act_note(uint32_t t, uint32_t note, uint32_t vel)       /* vel 0: the note ends */
{
    uint32_t bit = 1u << (note & 31u), *w = &act.held[t][note >> 5 & 3u];
    if (!vel) {
        *w &= ~bit;
        return;
    }
    if (act_holds(t))                    /* drums and samples ring on their own: only their start counts */
        *w |= bit;
    act.lev[t] = (float)vel / 127.0f;
}
static void act_release(uint32_t t)      /* all of a track's notes end */
{
    uint32_t i;
    for (i = 0; i < 4u; i++)
        act.held[t][i] = 0;
}
static void act_stop(void)               /* Stop, or unplugged: a lost note off must not hold a bar up */
{
    uint32_t t;
    for (t = 0; t < NT; t++)
        act_release(t);
}

/* a muted track, or one left out by a solo started on the FM-1, shows nothing */
static uint32_t act_heard(uint32_t t)
{
    uint32_t i;
    if (get(P_MUTE, t))
        return 0;
    for (i = 0; i < NT; i++)
        if (get(P_SOLO, i))
            return i == t;
    return 1;
}
static int32_t act_height(uint32_t t)
{
    return act_heard(t) ? (int32_t)(act.lev[t] * (float)get(P_VOL, t) * (float)ACT_H / 127.0f + 0.5f) : 0;
}

static uint32_t act_run(uint32_t now)    /* the decay; 1: time for a new image */
{
    uint32_t t, dt = now - act.t;
    if (dt < ACT_MS)
        return 0;
    act.t = now;
    if (dt > 500u)
        dt = 500u;
    for (t = 0; t < NT; t++) {
        const uint32_t *h = act.held[t];
        float half = 60.0f + 4.0f * (float)get(P_DEC, t);           /* half-life, ms: the track's Decay */
        if (act_holds(t))
            half = h[0] | h[1] | h[2] | h[3] ? 2500.0f : 120.0f;    /* held: hardly falls; released: quickly */
        act.lev[t] *= fm_exp2f(-(float)dt / half);
        if (act.lev[t] < 0.004f)
            act.lev[t] = 0;
    }
    return 1;
}
