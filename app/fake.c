/* SPDX-License-Identifier: MPL-2.0 */
/* The simulator only: a SEQTRAK that answers, slowly and with losses, to test the reading. SIDECAR_FAKE=LOSS in the environment
 * (0 to 90, in percent, of the questions, the answers and the changes) turns it on. Its values are arbitrary. */
#include <stdio.h>
#include <strings.h>
#include <stdlib.h>
#define FK_N 4096u
static struct {
    int on, loss, init;
    uint32_t rnd, n, w, r, gate, proj, salt[NT], load_at[NT], drop, asked, retypes, num[NT], want[NT], echo[NT];
    struct { uint32_t a; int32_t v; } st[FK_N];        /* what was written */
    struct { uint32_t due; uint8_t n, d[40]; } q[64];
} fk;
/* its battery: SIDECAR_FAKE_BATT=START,SECONDS: from START %, one less every SECONDS (one more if SECONDS is negative) */
static int fk_batt(void)
{
    const char *e = getenv("SIDECAR_FAKE_BATT");
    int v = e ? atoi(e) : 78, s = e && strchr(e, ',') ? atoi(strchr(e, ',') + 1) : 0;
    if (s)
        v -= (int)(plat_ms() / 1000u) / s;
    return v < 0 ? 0 : v > 100 ? 100 : v;
}
/* its user sounds. SIDECAR_FAKE_USERS=TYPES, a letter a place: s a synth's, d a drum's, x a DX's, - nothing */
static const char *fk_list(void) { const char *e = getenv("SIDECAR_FAKE_USERS"); return e ? e : ""; }
static uint32_t fk_users(void)
{
    const char *e = fk_list();
    uint32_t n = 0;
    for (; *e; e++)
        n += *e != '-';
    return n;
}
static int fk_takes(uint32_t t, uint32_t n)            /* as measured: DX takes only its own, a drum takes a synth's and the reverse */
{
    const char *e = fk_list();
    if (n < 4096u)
        return 1;
    return n - 4096u < strlen(e) && e[n - 4096u] != '-' && (e[n - 4096u] == 'x') == (TRK[t].type == T_DX);
}
static int fk_lost(void)
{
    fk.rnd = fk.rnd * 1103515245u + 12345u;
    return (int)(fk.rnd >> 16 & 1023u) * 100 / 1024 < fk.loss;
}
static int fk_on(void)
{
    if (!fk.init) {
        const char *e = getenv("SIDECAR_FAKE");
        fk.init = 1;
        fk.on = e && *e;
        fk.loss = fk.on ? atoi(e) : 0;
        fk.rnd = getenv("SIDECAR_FAKE_SEED") ? (uint32_t)atoi(getenv("SIDECAR_FAKE_SEED")) : 7;
    }
    return fk.on;
}
static int fk_demo(void) { return getenv("SIDECAR_FAKE_DEMO") != 0; }
static int fk_keep(uint32_t p)           /* demo: these make no sense at random */
{
    return (p >= X_NLO && p <= X_VHI) || (p >= X_LB1 && p <= X_LB4) || (p >= X_FB1 && p <= X_FB4) || p == X_LHLD || p == X_WNUM ||
           p == P_SPIT || p == P_SWING || p == P_ASWING;
}
static int32_t fk_value(uint32_t p, uint32_t t, uint32_t a)   /* what the SEQTRAK has at address a */
{
    uint32_t i, h = a * 2654435761u + fk.salt[t] * 977u + fk.proj * 7919u;
    for (i = 0; i < fk.n; i++)
        if (fk.st[i].a == a)
            return is_fx(p) ? clamp(fk.st[i].v, p_min(p, t), p_max(p, t)) : fk.st[i].v;
    h ^= h >> 15;
    if (is_fx(p) && !fx_nth(p)) {        /* an effect: one that this block takes */
        static const char *const D[6] = {"Spx Chorus", "Tempo Cross Delay", "R3 Hall", "SPX Hall", "Filter", "Beat Repeat"};
        if (!fk_demo())
            for (i = 2u + h % (NFX - 2u); !(FXL[i].slots & fx_bit(p)); i = i + 1u < NFX ? i + 1u : 2u) {}
        else
            for (i = 2; i < NFX - 1u && !((FXL[i].slots & fx_bit(p)) && !strcasecmp(FXL[i].name, D[fx_slot(p)])); i++) {}
        return (int32_t)i;
    }
    if (fk_demo()) {                     /* the documentation's pictures (tools/gen_docs.py): a plausible project */
        static const uint8_t VOL[NT] = {118, 100, 88, 78, 70, 90, 66, 110, 86, 98, 104}, PAN[NT] = {64, 64, 50, 78, 80, 34, 100, 64, 46, 78, 64};
        int32_t lo = p_min(p, t), w = p_max(p, t) - lo;
        switch (p) {
        case P_VOL: return VOL[t];
        case P_PAN: return PAN[t];
        case P_TYPE: return 1;
        case P_MUTE: return t == 2u || t == 5u;
        case P_PATT: return (int32_t)(t % 3u);
        case P_BARS: return t == 7u ? 32 : 16;
        case P_MS1: case P_MS2: case P_MS3: return 1;
        case P_M23: return 3;            /* a high-pass filter */
        case P_M31: return 1;
        case P_ARP: return t == 7u ? 2 : 0;
        case P_TEMPO: return 120;
        case P_PVOL: return 110;
        case P_ALGO: return 7;
        case P_PMODE: case X_ON: return 1;
        case P_START: return 0;
        case P_CUT: return 338;          /* its own units: 84 and 70 on screen */
        case P_RES: return 27;
        case P_EQL: return 74;
        case P_EQH: return 57;
        default: break;
        }
        return w >= 90 && !fk_keep(p) ? lo + w / 5 + (int32_t)(h % (uint32_t)(w * 3 / 5)) : is_fx(p) ? lo + w * 2 / 5 : PRM[p].def;
    }
    if (p == P_CUT)
        return (int32_t)(h % 513u);
    if (p == P_TYPE)
        return t == 5u ? 2 : t == 6u ? 3 : 1;          /* PERC 1 made a synth, PERC 2 a kit */
    return p_min(p, t) + (int32_t)(h % (uint32_t)(p_max(p, t) - p_min(p, t) + 1));
}
static void fk_store(uint32_t a, int32_t v)
{
    uint32_t i;
    for (i = 0; i < fk.n && fk.st[i].a != a; i++) {}
    if (i == fk.n && fk.n < FK_N)
        fk.n++;
    fk.st[i].a = a;
    fk.st[i].v = v;
}
static void fk_clear(uint32_t t, uint32_t all)         /* another sound, another project */
{
    uint32_t i, k = 0;
    for (i = 0; i < fk.n; i++)
        if (!all && !((fk.st[i].a >> 8 & 15u) == t && ((fk.st[i].a >> 16) == 0x31u || (fk.st[i].a >> 17) == 0x20u)))
            fk.st[k++] = fk.st[i];
    fk.n = k;
}
static void fk_reply(uint32_t a, const uint8_t *d, uint32_t n)
{
    uint32_t i = fk.w % 64u;
    if (fk_lost() || fk.w - fk.r >= 64u) {
        fk.drop++;
        return;
    }
    fk.q[i].d[0] = 0x43; fk.q[i].d[1] = 0x10; fk.q[i].d[2] = 0x7F; fk.q[i].d[3] = 0x1C; fk.q[i].d[4] = 0x0C;
    fk.q[i].d[5] = (uint8_t)(a >> 16); fk.q[i].d[6] = (uint8_t)(a >> 8 & 127u); fk.q[i].d[7] = (uint8_t)(a & 127u);
    memcpy(fk.q[i].d + 8, d, n);
    fk.q[i].n = (uint8_t)(n + 8u);
    fk.q[i].due = plat_ms() + 4u;
    fk.w++;
}
static uint32_t fk_find(uint32_t a, uint32_t *t)       /* the setting at that address */
{
    uint32_t p;
    for (*t = 0; *t < NT; (*t)++)
        for (p = 1; p < NALL; p++)
            if (PRM[p].rb && (p < NP ? applies(p, *t) : *t == ui.trk && deep_trk(*t)) && (!(PRM[p].fl & F_GLOB) || !*t) && prm_addr(p, *t, PRM[p].rb) == a)
                return p;
    return 0;
}
static void fk_sysex(const uint8_t *f, uint32_t n)     /* F0 .. F7 from the FM-1 */
{
    uint32_t a = (uint32_t)f[6] << 16 | (uint32_t)f[7] << 8 | f[8], t, p, i;
    int32_t v;
    uint8_t d[24] = {0};
    if (fk_lost()) {
        fk.drop++;
        return;
    }
    if (f[2] == 0x10) {                  /* a change */
        if (a == (lk == L_BT ? 0x000014u : 0x000010u))
            fk.gate = f[9];
        if (a == SX_AD(0x01, 0x33, 0x00)) {            /* another type. SIDECAR_FAKE_RETYPE: the result to give, -1: no answer */
            const char *r = getenv("SIDECAR_FAKE_RETYPE");
            int res = r ? atoi(r) : 0;
            t = f[9];
            fk.retypes++;
            if (!res) {
                fk.salt[t]++;
                fk_clear(t, 0);
                fk_store(SX_AD(0x01, 0x10, 0x3C) + (t << 8), f[10]);
                d[0] = f[10];
                fk_reply(SX_AD(0x01, 0x10, 0x3C) + (t << 8), d, 1);
            }
            d[0] = (uint8_t)t;
            d[1] = (uint8_t)res;
            if (res >= 0)
                fk_reply(SX_AD(0x01, 0x33, 0x01), d, 2);
            return;
        }
        if ((p = fk_find(a, &t)) != 0 && is_fx(p) && !fx_nth(p)) {       /* another effect, its settings as it has them */
            uint32_t j, k = 0, x = fx_find(p, (uint32_t)f[9] << 7 | f[10]);
            for (j = 0; j < fk.n; j++)
                if ((fk.st[j].a ^ a) > 0x3Fu)
                    fk.st[k++] = fk.st[j];
            fk.n = k;
            fk_store(a, (int32_t)x);
        } else if (p)
            fk_store(a, (n >= 12u && (PRM[p].fl & F_SIZE2) ? (p == X_DETU ? f[9] << 4 | f[10] : f[9] << 7 | f[10]) : f[9]) - PRM[p].bias);
        else if (n >= 12u && ((a >> 8) & 0x7Fu) >= 0x20u && (a & 0x7Fu) < 0x40u)
            fk_store(a, f[9] << 7 | f[10]);              /* an effect's setting that no page shows */
        return;
    }
    if (!fk.gate)
        return;
    fk.asked++;
    if (a == SX_AD(0x01, 0x10, 0x15)) {
        d[0] = (uint8_t)fk.proj;
        fk_reply(a, d, 1);
        return;
    }
    if (a == AD_BATT) {
        d[0] = (uint8_t)fk_batt();
        fk_reply(a, d, 1);
        return;
    }
    if (a == AD_GATE) {
        d[0] = 0x70;
        fk_reply(a, d, 1);
        return;
    }
    if (a == AD_FREE || (a & 0xFFF0FFu) == AD_NUM(0)) {    /* how many places for user sounds; the loaded sound's number */
        i = a == AD_FREE ? NUSER - fk_users() : fk.num[a >> 8 & 15u];
        d[0] = (uint8_t)(i >> 7);
        d[1] = (uint8_t)(i & 127u);
        fk_reply(a, d, 2);
        return;
    }
    if ((a & 0xFFF0FFu) == 0x310066u) {                /* what the loaded sound was made for */
        i = a >> 8 & 15u;
        d[0] = is_user(fk.num[i]) ? (fk_list()[fk.num[i] - USER0] == 's' ? 1 : fk_list()[fk.num[i] - USER0] == 'x' ? 2 : 0) : TRK[i].type == T_DX ? 2 : TRK[i].type == T_SYNTH;
        fk_reply(a, d, 1);
        return;
    }
    if ((a & 0xFFF0FFu) == SX_AD(0x01, 0x10, 0x35) && is_user(fk.num[a >> 8 & 15u])) {
        snprintf((char *)d, sizeof d, "%cUser%02u", 0, (unsigned)(fk.num[a >> 8 & 15u] - USER0));
        fk_reply(a, d, 8);
        return;
    }
    if ((a & 0xFFF0FFu) == SX_AD(0x01, 0x10, 0x35)) {  /* a sound's name */
        i = a >> 8 & 15u;
        if (fk_demo()) {                 /* invented names, a zero before every seven letters */
            static const char *const NM[NT] = {"Deep Kick", "Dry Snare", "Soft Clap", "Tight Hat", "Open Hat", "Shaker", "Conga",
                                               "Warm Pad", "Round Bass", "Glass Bell", "Vocals"};
            uint32_t k;
            for (k = 0; NM[i][k]; k++)
                d[k / 7u * 8u + 1u + k % 7u] = (uint8_t)NM[i][k];
            fk_reply(a, d, 24);
            return;
        }
        snprintf((char *)d, sizeof d, "%cSnd%03u", 0, (unsigned)(fk.salt[i] % 1000u));
        fk_reply(a, d, 8);
        return;
    }
    if ((a & 0xFF80FFu) == 0x410000u) {
        d[0] = (a >> 12 & 7u) < 3u;
        fk_reply(a, d, 1);
        return;
    }
    if ((p = fk_find(a, &t)) == 0)
        return;
    v = fk_value(p, t, a) + PRM[p].bias;
    if (is_fx(p) && !fx_nth(p))
        v = (int32_t)fx_code((uint32_t)v);
    if (PRM[p].fl & F_POINT) {
        d[1] = (uint8_t)(p == P_END ? 9 : p == P_LLEN ? 4 : 1);
        fk_reply(a, d, 4);
    } else if (PRM[p].fl & F_SIZE2) {
        d[0] = (uint8_t)(p == X_DETU ? v >> 4 : v >> 7);
        d[1] = (uint8_t)(p == X_DETU ? v & 15 : v & 127);
        fk_reply(a, d, 2);
    } else {
        d[0] = (uint8_t)v;
        fk_reply(a, d, 1);
    }
}
static void fk_midi(uint32_t st, uint32_t d1, uint32_t d2)
{
    static uint32_t msb[16], lsb[16];
    uint32_t p, t = st & 15u;
    if ((st & 0xF0u) == 0xB0u && d1 == 0u)
        msb[t] = d2;
    if ((st & 0xF0u) == 0xB0u && d1 == 32u)
        lsb[t] = d2;
    if ((st & 0xF0u) == 0xB0u && t < NT)
        for (p = 1; p < NP; p++)
            if (PRM[p].kind == K_CC && PRM[p].a == d1 && PRM[p].rb && applies(p, t))
                fk_store(prm_addr(p, t, PRM[p].rb), p == P_MUTE ? d2 >= 64u : p == P_CUT ? (int32_t)(d2 * 512u / 127u) : (int32_t)d2);
                /* the filter: on purpose not the way seqtrak.c supposes, since the real one is not known */
    if ((st & 0xF0u) == 0xC0u && msb[t] == 64u) {
        fk.proj = d1;
        fk_clear(0, 1);
    } else if ((st & 0xF0u) == 0xC0u && t < NT && msb[t] == 63u) {
        fk.echo[t] = (lsb[t] << 7 | d1) + 1u;          /* sent back, whatever it is */
        if (!fk_takes(t, lsb[t] << 7 | d1))
            return;
        fk.want[t] = lsb[t] << 7 | d1;
        fk.num[t] = fk.want[t];          /* said at once; its settings take a while */
        fk.load_at[t] = plat_ms() + 250u;
    } else if ((st & 0xF0u) == 0xC0u && t < NT)        /* bank 32 to 38: a kit's, the channel is the sound */
        fk.load_at[msb[t] >= 32u && msb[t] <= 38u ? msb[t] - 32u : t] = plat_ms() + 250u;              /* the sound takes a while to load */
}
static void fk_run(void)                 /* one answer per pass, as fm1-base gives them */
{
    uint32_t t;
    const char *e = getenv("SIDECAR_FAKE_SCRIPT");     /* "panel": at 36 s, someone uses the SEQTRAK's own panel */
    static int done;
    for (t = 0; t < NT; t++)
        if (fk.echo[t]) {
            uint32_t n = fk.echo[t] - 1u;
            fk.echo[t] = 0;
            midi_msg(0xBu | (0xB0u | t) << 8 | 63u << 24);
            midi_msg(0xBu | (0xB0u | t) << 8 | 32u << 16 | (n >> 7) << 24);
            midi_msg(0xCu | (0xC0u | t) << 8 | (n & 127u) << 16);
        }
    for (t = 0; t < NT; t++)
        if (fk.load_at[t] && (int32_t)(plat_ms() - fk.load_at[t]) >= 0) {
            fk.load_at[t] = 0;
            fk.salt[t]++;
            fk.num[t] = fk.want[t];
            fk_clear(t, 0);
        }
    if (e && !done && plat_ms() > 36000u) {
        done = 1;
        fk.proj = 4;                     /* another project, without a word */
        fk_clear(0, 1);
    }
    if (fk.r != fk.w && (int32_t)(plat_ms() - fk.q[fk.r % 64u].due) >= 0) {
        uint32_t i = fk.r++ % 64u;
        uint32_t k, n = fk.q[i].n + 2u;
        uint8_t f[160] = {0xF0};
        if (lk != L_BT) {
            if (linked())
                (void)app_sysex(fk.q[i].d, fk.q[i].n);
            return;
        }
        memcpy(f + 1, fk.q[i].d, n - 2u);              /* over Bluetooth it comes in packets */
        f[n - 1u] = 0xF7;
        for (k = 0; k < n; k += 3u)
            midi_raw((n - k > 3u ? 4u : 4u + n - k) | (uint32_t)f[k] << 8 | (uint32_t)f[k + 1u] << 16 | (uint32_t)f[k + 2u] << 24);
    }
}
static int fk_count(int wrong)           /* settings not read (0), or not what the SEQTRAK has (1) */
{
    uint32_t t, p;
    int n = 0;
    for (t = 0; t < NT; t++)
        for (p = 1; p < NP; p++) {
            int32_t v;
            if (!PRM[p].rb || !applies(p, t) || ((PRM[p].fl & F_GLOB) && t) || (TRK[t].type == T_SMP && (p == P_EQL || p == P_EQH)))
                continue;
            if (!is_known(p, t)) {
                n += !wrong;
                if (!wrong && getenv("SIDECAR_FAKE_LOG"))
                    printf("  unread: %s %s, asks left %u\n", TRK[t].name, PRM[p].lab, rq[t][p]);
                continue;
            }
            if (!wrong || (PRM[p].fl & F_POINT) || is_filt(p))
                continue;
            v = fk_value(p, t, prm_addr(p, t, PRM[p].rb));
            if (v != get(p, t)) {
                n++;
                if (getenv("SIDECAR_FAKE_LOG"))
                    printf("  wrong: %s %s has %d, shown %d\n", TRK[t].name, PRM[p].lab, (int)v, (int)get(p, t));
            }
        }
    if (deep_sec())                      /* EDIT: the group on screen */
        for (p = NP; p < NALL; p++) {
            uint32_t q, i, s = deep_sec(), here = 0;
            const page_t *pg = page_now(&q) - ui.sub;
            for (i = 0; i < q * 4u; i++)
                here |= SEC_OF(&pg[i / 4u]) == s && pg[i / 4u].k[i % 4u] == p;
            if (here && !is_known(p, ui.trk))
                n += !wrong;
            else if (here && wrong && clamp(fk_value(p, ui.trk, prm_addr(p, ui.trk, PRM[p].rb)), PRM[p].min, PRM[p].max) != get(p, 0) && p != X_ON)
                n++;
        }
    return n;
}
