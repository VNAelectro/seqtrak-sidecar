/* SPDX-License-Identifier: MPL-2.0 */
/* What EDIT edits one at a time, chosen with the keys: SAMPLER's samples and DX's operators.
 *
 * SAMPLER holds seven samples, each with its own settings. EDIT edits one of them: set.pad, 1 to 7, chosen with the keys C,
 * C#, D, D#, E, F, F# while EDIT is open on SAMPLER: those that play them on Play, at octave 0. Every F_PAD parameter, and PRESETS, are about that sample.
 *
 * DX has four operators: dx_op, 1 to 4, on the pages about one of them. The other keys go on playing notes. */
#define SMP_TRK 10u
#define KEY_NOTE 53u                     /* the lowest key, an F, at octave 0 */
#define SMP_KEY (SMP_NOTE - KEY_NOTE)    /* sample 1: the first C */
static uint32_t smp_keys(void) { return ui.page == B_EDIT && ui.trk == SMP_TRK; }

#define DX_TRK 9u
static uint32_t op_keys(void)
{
    uint32_t n;
    return ui.page == B_EDIT && ui.trk == DX_TRK && (PRM[page_now(&n)->k[0]].fl & F_OP) != 0;
}
/* another one: nothing of the one before stays, not its values, not its echoes */
static void part_forget(uint32_t t, uint32_t flag)
{
    uint32_t p;
    for (p = 1; p < NP; p++)
        if (PRM[p].fl & flag) {
            known[t][p] = dirty[t][p] = 0;
            sent_at[t][p] = 0;
            val[t][p] = PRM[p].def;
            ask(p, t);
        }
    redraw();
}
static void op_choose(uint32_t n)
{
    if (n == dx_op)
        return;
    sx_burst = 1;
    seq_flush(NT * NP);                  /* what was just turned belongs to the operator being left */
    sx_burst = 0;
    dx_op = (uint8_t)n;
    part_forget(DX_TRK, F_OP);
}

static void settings_save_soon(void);
static void smp_choose(uint32_t n)
{
    if (n == set.pad)
        return;
    sx_burst = 1;
    seq_flush(NT * NP);                  /* what was just turned belongs to the sample being left */
    sx_burst = 0;
    if (ui.snd_t && ui.trk == SMP_TRK) {
        ui.snd_t = 0;
        sound_send(SMP_TRK);
    }
    smp_snd[set.pad - 1u] = set.snd[SMP_TRK] + 1u;
    if (smp_snd[n - 1u])
        set.snd[SMP_TRK] = (uint16_t)(smp_snd[n - 1u] - 1u);
    set.pad = (uint8_t)n;
    smp_len = 0;
    smp_empty = 0;
    part_forget(SMP_TRK, F_PAD);
    settings_save_soon();
}
