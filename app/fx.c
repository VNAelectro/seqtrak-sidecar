/* SPDX-License-Identifier: MPL-2.0 */
/* The effects: the track's own, the two sends, the three master ones. Each is a block of the SEQTRAK's memory: its type (two bytes), a
 * preset number, then its settings, two bytes each. The type says what the settings are, so it is read first.
 * The preset number alone does not tell the effect: read as if it did (until 0.12), it named a filter where there was a reverb. */
static uint32_t fx_at;                   /* a type just chosen goes out at this time: not every one passed on the way */

static int is_fx(uint32_t p) { return p >= P_FXT && p < P_MS1; }
static uint32_t fx_slot(uint32_t p) { return (p - P_FXT) / 4u; }         /* 0 track, 1 delay, 2 reverb, 3 to 5 master */
static uint32_t fx_nth(uint32_t p) { return (p - P_FXT) % 4u; }          /* 0 the type, 1 to 3 its settings */
static uint32_t fx_type(uint32_t p) { return p - fx_nth(p); }
static uint32_t fx_bit(uint32_t p)
{
    static const uint8_t B[6] = {S_TRK, S_DLY, S_REV, S_M1, S_M23, S_M23};
    return B[fx_slot(p)];
}
static const fx_t *fx_of(uint32_t p, uint32_t t)       /* the effect loaded; the first of the list: not known */
{
    p = fx_type(p);
    return &FXL[is_known(p, t) ? (uint32_t)get(p, t) : 0u];
}
static const fxp_t *fx_set(uint32_t p, uint32_t t) { return &fx_of(p, t)->p[fx_nth(p) - 1u]; }
static uint32_t fx_base(uint32_t p, uint32_t t)
{
    switch (fx_slot(p)) {
    case 0: return 0x312000u + (t << 8);
    case 1: return 0x304200u;
    case 2: return 0x304100u;
    default: return 0x304000u + (fx_slot(p) << 8);
    }
}
static uint32_t fx_addr(uint32_t p, uint32_t t, uint32_t n) { return fx_base(p, t) + (n ? 1u + 2u * n : 0u); }
static uint32_t fx_find(uint32_t p, uint32_t x)        /* a type's two bytes: its place in the list, 0: not there */
{
    uint32_t i;
    for (i = 1; i < NFX; i++)
        if (((uint32_t)FXL[i].msb << 7 | FXL[i].lsb) == x && (FXL[i].slots & fx_bit(p)))
            return i;
    return 0;
}
static uint32_t fx_code(uint32_t i) { return (uint32_t)FXL[i].msb << 7 | FXL[i].lsb; }
static uint32_t fx_off(uint32_t p) { return fx_slot(p) >= 3u ? P_MS1 + fx_slot(p) - 3u : 0u; }         /* a master effect's switch */
static int fx_bypassed(uint32_t p) { return fx_off(p) && is_known(fx_off(p), 0) && !get(fx_off(p), 0); }
static uint32_t fx_place(uint32_t p, uint32_t t)       /* its place among those this block takes, from 1; "No effect" is 0 */
{
    uint32_t i, n = 0, v = (uint32_t)get(fx_type(p), t);
    for (i = 2; i <= v; i++)
        n += (FXL[i].slots & fx_bit(p)) != 0;
    return n;
}
static int32_t p_min(uint32_t p, uint32_t t) { return is_fx(p) ? fx_nth(p) ? fx_set(p, t)->lo : 0 : PRM[p].min; }
static int32_t p_max(uint32_t p, uint32_t t) { return is_fx(p) ? fx_nth(p) ? fx_set(p, t)->hi : (int32_t)NFX - 1 : PRM[p].max; }
/* a setting as 0 to 127, whatever its range: the drawings, the snapshots */
static int32_t fx_get7(uint32_t p, uint32_t t)
{
    int32_t lo = p_min(p, t), w = p_max(p, t) - lo;
    return w > 0 && is_known(p, t) ? ((get(p, t) - lo) * 127 + w / 2) / w : 64;
}
static int32_t fx_from7(uint32_t p, uint32_t t, int32_t v)
{
    int32_t lo = p_min(p, t);
    return lo + (v * (p_max(p, t) - lo) + 63) / 127;
}
static void fx_forget(uint32_t p, uint32_t t)          /* another type: its settings are others */
{
    uint32_t i, s = slot(p, t);
    for (i = 1; i < 4u; i++)
        known[s][fx_type(p) + i] = dirty[s][fx_type(p) + i] = 0;
}
static void fx_ask(uint32_t p, uint32_t t)
{
    uint32_t i;
    for (i = 1; i < 4u; i++)
        ask(fx_type(p) + i, t);
}
/* KNOB1: the next effect this block takes. A master effect has a switch instead of "No effect": left of the first one, off */
static void fx_turn(uint32_t p, uint32_t t, int32_t e)
{
    int32_t i = get(p, t), d = e > 0 ? 1 : -1;
    uint32_t sw = fx_off(p);
    if (sw && fx_bypassed(p)) {
        if (d > 0)
            put(sw, 0, 1);               /* on again, as it was */
        return;
    }
    do
        i += d;
    while (i > 0 && i < (int32_t)NFX && !(FXL[i].slots & fx_bit(p)));
    if (i <= 0 && sw)
        put(sw, 0, 0);
    if (i <= 0 || i >= (int32_t)NFX)
        return;
    fx_forget(p, t);
    put(p, t, i);
    fx_at = (plat_ms() + 300u) | 1u;
}
static void fx_text(uint32_t p, uint32_t t, char *b)   /* a setting's value */
{
    static const char *const ROT[] = {"Slow", "Fast"}, *const VOW[] = {"a", "i", "u", "e", "o"},
        *const FLT[] = {"LP 12", "LP 18", "LP 24", "HP", "BP"}, *const BRK[] = {"Fast", "Mid", "Slow", "Stop", "Off"};
    const fxp_t *q = fx_set(p, t);
    int32_t v = get(p, t);
    uint32_t dec = 0, k = 0;
    switch (q->fmt) {
    case FF_OFS:
        if (q->off && q->lo != 64)
            sign_text(v + q->off, b);
        else
            int_text(v + q->off, b);
        return;
    case FF_HALF: sign_text(v / 2 + q->off, b); return;
    case FF_PCT: case FF_WET:
        int_text((v - q->lo) * 100 / (q->hi - q->lo), b);
        text_cat(b, "%");
        return;
    case FF_HZ: v = FX_HZ[v]; k = 1; break;
    case FF_SEC: v = FX_SEC[v]; dec = 1; break;
    case FF_SEC2: v = FX_SEC2[v]; dec = 1; break;
    case FF_LFO: v = FX_LFO[v]; dec = v < 1000 ? 2 : 1; v = v < 1000 ? v : v / 10; break;
    case FF_BEAT: text_cat(b, FX_BEAT[v]); return;
    case FF_MS10: v /= 10; break;
    case FF_ONOFF: text_cat(b, N_ONOFF[v]); return;
    case FF_ROT: text_cat(b, ROT[v]); return;
    case FF_VOWEL: text_cat(b, VOW[v]); return;
    case FF_FILT: text_cat(b, FLT[v]); return;
    default: text_cat(b, BRK[v]); return;
    }
    if (k && v >= 1000) {
        dec = v < 10000;                 /* 1.4k, 12k */
        v /= dec ? 100 : 1000;
    } else {
        k = 0;
    }
    int_text(dec == 2u ? v / 100 : dec ? v / 10 : v, b);
    if (dec) {
        text_cat(b, ".");
        while (*b)
            b++;
        if (dec == 2u)
            *b++ = (char)('0' + v / 10 % 10);
        *b++ = (char)('0' + v % 10);
        *b = 0;
    }
    if (k)
        text_cat(b, "k");
}
