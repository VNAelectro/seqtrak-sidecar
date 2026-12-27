/* SPDX-License-Identifier: MPL-2.0 */
/* A drum track turned into a kit: seven sounds on one track. Each is a layer of the track's sound (xl, deep.c), 0 to 6. EDIT chooses one
 * with the keys C, C#, D, D#, E, F, F#, as the SAMPLER's; PRESETS and the families are about that one.
 *
 *   change it     Bank Select MSB 32 + track, LSB and Program Change: the drum sound's number (Yamaha's Data List)
 *   which one     the MIDI channel, 1 to 7, as for the samples (bank 62). Not said by Yamaha, tried on a SEQTRAK
 *   its name      not found: 01 1p 46 goes on giving another sound's, whatever the kit holds
 *
 * The SEQTRAK does not say which numbers a kit holds. Known: those chosen here or turned there, and the seven a new kit starts with. */
#define NKIT 7u
static uint16_t kit_snd[7][NKIT];        /* by track: the number plus 1, 0: not known */
static const uint8_t KIT_FAM[NKIT] = {0, 1, 3, 5, 6, 10, 7};     /* a new kit: kick, snare, clap, closed and open hat, tom, shaker */

static uint32_t is_kit(uint32_t t) { return type_of(t) == 3u; }
static uint32_t kit_keys(void) { return ui.page == B_EDIT && is_kit(ui.trk); }
static void kit_load(void)               /* the one chosen becomes the sound PRESETS turns; its own settings are read */
{
    uint32_t t = ui.trk, n = kit_snd[t][xl], p;
    for (p = 1; p < NP; p++)
        if (kit_addr(p, t)) {
            known[t][p] = dirty[t][p] = 0;
            sent_at[t][p] = 0;
            ask(p, t);
        }
    set.snd[t] = n ? (uint16_t)(n - 1u) : FAM[T_DRUM][KIT_FAM[xl]].first;
    oc.sure[t] = n != 0;
    oc.heard[t] = 0;
    redraw();
}
static void kit_enter(void)              /* the active track is a kit: just chosen, or just learned */
{
    if (!is_kit(ui.trk))
        return;
    if (xl >= NKIT)
        layer_choose(0);
    kit_load();
}
static void kit_forget(uint32_t t, uint32_t fresh)       /* fresh: turned into a kit just now */
{
    uint32_t i;
    for (i = 0; i < NKIT; i++)
        kit_snd[t][i] = fresh ? (uint16_t)(FAM[T_DRUM][KIT_FAM[i]].first + 1u) : 0u;
}
static void kit_leave(void)              /* what was just turned belongs to the sound being left */
{
    if (!is_kit(ui.trk))
        return;
    sx_burst = 1;
    seq_flush(NT * NP);
    sx_burst = 0;
}
static void kit_choose(uint32_t e)
{
    if (e == xl)
        return;
    if (ui.snd_t) {                      /* just turned: it belongs to the one being left */
        ui.snd_t = 0;
        sound_send(ui.trk);
    }
    kit_leave();
    layer_choose(e);
    kit_load();
}
static void kit_send(uint32_t t)         /* sound_send, on a kit */
{
    kit_snd[t][xl] = (uint16_t)(set.snd[t] + 1u);
    bank_pc(xl, 32u + t, set.snd[t]);
}
static void kit_heard(uint32_t t, uint32_t e, uint32_t n)      /* one turned on the SEQTRAK */
{
    if (t >= 7u || e >= NKIT || !is_kit(t) || n > TRK[0].snd1)
        return;
    kit_snd[t][e] = (uint16_t)(n + 1u);
    if (t == ui.trk && e == xl && !ui.snd_t) {
        deep_forget();
        kit_load();
    }
}
static int kit_name(uint32_t e, char *b)               /* added to b, "Clap 5": its place in its family; 0: not known */
{
    uint32_t t = ui.trk, n, f = NFAM - 1u;
    char x[12];
    n = e == xl ? (oc.sure[t] ? set.snd[t] + 1u : 0u) : kit_snd[t][e];
    if (!n--)
        return 0;
    while (f && FAM[T_DRUM][f].first > n)
        f--;
    text_cat(b, FAM[T_DRUM][f].name);
    text_cat(b, " ");
    int_text((int32_t)(n - FAM[T_DRUM][f].first) + 1, x);
    text_cat(b, x);
    return 1;
}
static void kit_text(char *b)            /* "3: Clap 5" */
{
    int_text((int32_t)xl + 1, b);
    text_cat(b, ": ");
    if (!kit_name(xl, b))
        text_cat(b, "sound not known");
}

/* PRESETS and the families, on a kit or on the SAMPLER: which of the seven sounds is chosen on EDIT, with the keys. So on another page
 * they only open EDIT; 1: that is what this turn was for. The rest of the same turn changes nothing either */
static void page_open(uint32_t b);
static int parts_open(void)
{
    static uint32_t t;                   /* 0: no turn to swallow */
    uint32_t now = plat_ms();
    if (!is_kit(ui.trk) && ui.trk != SMP_TRK)
        return 0;
    if (ui.page == B_EDIT) {
        if (!t || now - t >= 400u) {
            t = 0;
            return 0;
        }
    } else {
        page_open(B_EDIT);
        app_say("CHOOSE IT:", "C TO F#");
        if (oc.t) {                      /* OCT held: the families go too, until it is let go */
            oc.used = oc.both = 1;
            oc.list = 0;
        }
    }
    t = now | 1u;
    return 1;
}
