/* SPDX-License-Identifier: MPL-2.0 */
/* The user sounds, measured with tools/user_probe.py and tools/user_types.py. Drums, synths and DX share 2048 places, numbered from USER0:
 * bank 63, LSB 32 to 47. Nothing lists them. A place that is empty is ignored, though its number is sent back like any other: so each one is
 * called, then the number of the sound loaded is asked for (01 1p 33). Not that place: the next one is tried.
 * A drum track takes a synth's sound, and a synth a drum's; DX takes only its own. 31 0p 66 says what the sound was made for: a track
 * offers only those of its type. The sounds called in vain are replaced by the one of before.
 * What was learned is kept until the SEQTRAK is gone or has another number of user sounds (01 10 09, the free places). Not for kits nor
 * the SAMPLER: their user sounds have other banks. */
#define US_WAIT 120u                     /* PRESETS has stopped: send */
#define US_ASK 90u                       /* between two questions; the SEQTRAK has changed over after some 20 ms */
#define US_TRIES 6u
#define US_SAME 2u                       /* answers that agree before it is believed */
#define US_ECHO 1500u                    /* a number sent comes back within this time */
#define AD_KIND(t) (0x310066u + ((t) << 8))
#define US_HOLE 12u                      /* this many places without a sound after the last one: the end */
static uint32_t us_any[NUSER / 32u];     /* a sound is there */
static uint32_t us_no[3][NUSER / 32u];   /* not for a track of that type: drum, synth, DX */
static struct {
    uint8_t on, t, sent, tries, heard;   /* a place being called, on track t. sent: 1 called, 2 loaded, what was it made for? */
    uint8_t kind, moved;                 /* the last answer to that; moved: another sound than `from` was loaded meanwhile */
    int8_t dir, fam;                     /* which way to go on; fam: from the families, which way if there is no user sound */
    uint16_t from;                       /* the sound to stay on if there is none */
    uint32_t k, at;
    int32_t cnt;                         /* how many there are, -1: not known */
    uint32_t num_at;                     /* the number of the sound loaded is asked for, when it is not known */
    uint8_t num_n, num_t;
    uint16_t num[NT];                    /* the last number the SEQTRAK gave, plus 1 (0: none) */
    uint8_t ask_kind, ask_t;             /* a sound chosen on the SEQTRAK: what was it made for? */
    uint32_t kind_at;
} us = {.cnt = -1};

static int is_user(uint32_t n) { return n >= USER0 && n < USER0 + NUSER; }
static int user_trk(uint32_t t) { return TRK[t].type != T_SMP && type_of(t) != 3u; }
static uint32_t us_kind(uint32_t t) { return ttype(t) == T_DX ? 2u : ttype(t) == T_SYNTH ? 1u : 0u; }
static uint32_t *us_type(uint32_t t) { return us_no[us_kind(t)]; }
static int us_bit(const uint32_t *m, uint32_t k) { return (int)(m[k >> 5] >> (k & 31u) & 1u); }
static uint32_t us_count(uint32_t below, const uint32_t *no)           /* the sounds found so far, up to a place; no: only a type's */
{
    uint32_t k, n = 0;
    for (k = 0; k < below; k++)
        n += (uint32_t)(us_bit(us_any, k) && !(no && us_bit(no, k)));
    return n;
}
static void us_learn(uint32_t k, uint32_t kind)        /* there is a sound at that place, made for that type */
{
    uint32_t i, m = 1u << (k & 31u);
    us_any[k >> 5] |= m;
    for (i = 0; i < 3u; i++)
        us_no[i][k >> 5] = i == kind ? us_no[i][k >> 5] & ~m : us_no[i][k >> 5] | m;
}
static int us_known(uint32_t k)          /* its type too */
{
    return us_bit(us_any, k) && us_bit(us_no[0], k) + us_bit(us_no[1], k) + us_bit(us_no[2], k) == 2;
}
static int32_t us_top(void)              /* the last one found, or -1 */
{
    int32_t k = (int32_t)NUSER - 1;
    while (k >= 0 && !us_bit(us_any, (uint32_t)k))
        k--;
    return k;
}
static int32_t us_next(uint32_t t, int32_t k, int32_t dir)             /* the place to try, from k on; -1: none before, -2: none after */
{
    const uint32_t *no = us_type(t);
    int32_t top = us_top(), end = us.cnt >= 0 && us_count(NUSER, 0) >= (uint32_t)us.cnt ? top : top + (int32_t)US_HOLE;
    for (; k >= 0; k += dir) {
        if (k >= (int32_t)NUSER || (dir > 0 && k > end))
            return -2;
        if (!us_bit(no, (uint32_t)k))
            return k;
    }
    return -1;
}
static int user_some(uint32_t t) { return us.cnt > 0 && user_trk(t) && us_next(t, 0, 1) >= 0; }      /* maybe one for this track */
static void us_forget(void)
{
    uint32_t i;
    for (i = 0; i < NUSER / 32u; i++)
        us_any[i] = us_no[0][i] = us_no[1][i] = us_no[2][i] = 0;
}
static void user_link(void)              /* another SEQTRAK, perhaps */
{
    uint32_t t;
    us_forget();
    us.on = us.ask_kind = 0;
    us.cnt = -1;
    for (t = 0; t < NT; t++)
        us.num[t] = 0;
}
static void user_unsure(void)            /* the sounds loaded are not known any more */
{
    uint32_t t;
    us.on = us.ask_kind = 0;
    for (t = 0; t < NT; t++)
        us.num[t] = 0;
    us.num_n = 0;
    us.num_at = plat_ms() + 1200u;
}
static void us_from(uint32_t t)          /* a search starts: what to come back to */
{
    if (us.on && us.t == t)
        return;
    us.from = !oc.sure[t] && us.num[t] ? (uint16_t)(us.num[t] - 1u) : set.snd[t];
    us.moved = 0;
}
static void us_loaded(uint32_t t)        /* its settings and its name are to be read */
{
    ui.name[t][0] = 0;
    forget_sound(t);
    ask_track(t);
    rd_loading(1u << t, 50);
    settings_save_soon();
    redraw();
}
static void us_call(uint32_t t, uint32_t k, int32_t dir, uint32_t wait)
{
    us.on = 1;
    us.t = (uint8_t)t;
    us.k = k;
    us.dir = (int8_t)dir;
    us.sent = us.tries = us.heard = 0;
    us.at = plat_ms() + wait;
    set.snd[t] = (uint16_t)(USER0 + k);
    oc.sure[t] = 1;
    ui.name[t][0] = 0;
    redraw();
}
static void us_stay(uint32_t t)          /* no other one: the sound of before */
{
    us.on = 0;
    set.snd[t] = us.from;
    if (us.moved && user_trk(t)) {
        bank_pc(t, 63, us.from);
        us_loaded(t);
    }
    us.moved = 0;
    ask(R_NAME, t);
    redraw();
}
static void us_go(uint32_t t, int32_t k, int32_t dir, uint32_t wait)
{
    if ((k = us_next(t, k, dir)) >= 0) {
        us_call(t, (uint32_t)k, dir, wait);
        return;
    }
    us_stay(t);
    if (t != ui.trk)
        return;
    if (k == -1) {                       /* before the first one: the last of Yamaha's */
        snd_choose(snd_hi(t), wait);
    } else if (us.fam) {                 /* none at all: the family after or before */
        fam_choose(us.fam > 0 ? 0u : NFAM - 1u, wait);
    } else if (!is_user(us.from)) {
        app_say("USER SOUNDS", "NONE");
    }
}
/* PRESETS, one by one: past the last sound of Yamaha's, or already among the user sounds. 1: it was that */
static int user_turn(int32_t e)
{
    uint32_t t = ui.trk, n = set.snd[t];
    int32_t d = e > 0 ? 1 : -1;
    if (!user_trk(t) || (!is_user(n) && (n < snd_hi(t) || e < 0)))
        return 0;
    if (us.on && us.t == t) {
        if (!us_known(us.k)) {           /* still looking: the other way, enough */
            if (d != us.dir)
                us_stay(t);
            return 1;
        }
    } else {
        us_from(t);
    }
    if (ui.snd_t) {
        ui.snd_t = 0;
        sound_send(t);
    }
    us.fam = 0;
    us_go(t, is_user(n) ? (int32_t)(n - USER0) + d : 0, d, US_WAIT);
    return 1;
}
static void user_way(int32_t way) { us.fam = (int8_t)way; }
static void user_family(int32_t way)     /* the family of the user sounds: its first one */
{
    us_from(ui.trk);
    if (ui.snd_t) {
        ui.snd_t = 0;
        sound_send(ui.trk);
    }
    us.fam = (int8_t)way;
    us_go(ui.trk, 0, 1, US_WAIT);
}
static void user_off(uint32_t t)         /* another sound was chosen */
{
    if (us.t == t)
        us.on = 0;
}
static void us_see(uint32_t t, uint32_t n)             /* a user sound is loaded; its type is asked for if it is not known */
{
    us_any[(n - USER0) >> 5] |= 1u << (n & 31u);
    if (us_known(n - USER0))
        return;
    us.ask_kind = US_TRIES;
    us.ask_t = (uint8_t)t;
    us.kind = 0xFF;
    us.kind_at = plat_ms() + 2u * US_ASK;
}
static int snd_echo(uint32_t t, uint32_t n)            /* the SEQTRAK sends back every number, even one that loads nothing: not news */
{
    return pc_at[t] && pc_n[t] == n && plat_ms() - pc_at[t] < US_ECHO;
}
static void user_heard(uint32_t t, uint32_t n)         /* chosen on the SEQTRAK */
{
    user_off(t);
    set.snd[t] = (uint16_t)n;
    oc.sure[t] = 1;
    us_see(t, n);
    us_loaded(t);
}
static void us_got(uint32_t t)           /* the place called has a sound of the track's type */
{
    us.on = 0;
    us_loaded(t);
}
static int user_sysex(uint32_t a, const uint8_t *d, uint32_t n)
{
    uint32_t t = a >> 8 & 15u, x;
    int32_t c;
    if ((a & 0xFFF0FFu) == AD_KIND(0) && n && t < NT) {
        if (d[0] > 2u)
            return 1;
        if (us.on && us.t == t && us.sent == 2u) {
            us.heard = us.kind == d[0] ? us.heard + 1u : 1u;
            us.kind = d[0];
            if (us.heard < US_SAME)
                return 1;
            us_learn(us.k, d[0]);
            if (d[0] == us_kind(t))
                us_got(t);
            else
                us_go(t, (int32_t)us.k + us.dir, us.dir, 0);
        } else if (!us.on && us.ask_kind && us.ask_t == t && is_user(set.snd[t])) {
            if (us.kind == d[0]) {
                us_learn(set.snd[t] - USER0, d[0]);
                us.ask_kind = 0;
            }
            us.kind = d[0];
        }
        return 1;
    }
    if (n < 2u)
        return 0;
    x = (uint32_t)d[0] << 7 | d[1];
    if (a == AD_FREE) {
        c = x <= NUSER ? (int32_t)(NUSER - x) : -1;
        if (c != us.cnt) {               /* one more or one less, by the app or the SEQTRAK */
            if (us.cnt >= 0 && !us.on)
                us_forget();
            us.cnt = c;
        }
        return 1;
    }
    if ((a & 0xFFF0FFu) != AD_NUM(0) || t >= NT)
        return 0;
    if (us.on && us.t == t) {
        if (us.sent != 1u)
            return 1;
        us.heard++;
        if (x == USER0 + us.k) {
            us.moved = x != us.from;
            us_any[us.k >> 5] |= 1u << (us.k & 31u);
            if (us_known(us.k)) {
                us_got(t);
            } else {
                us.sent = 2;
                us.tries = us.heard = 0;
                us.kind = 0xFF;
                us.at = plat_ms() + US_ASK / 2u;
            }
        } else if (us.heard >= US_SAME) {              /* another sound is still there: that place is empty, or not for this track */
            us_type(t)[us.k >> 5] |= 1u << (us.k & 31u);
            us_go(t, (int32_t)us.k + us.dir, us.dir, 0);
        }
        return 1;
    }
    us.num[t] = (uint16_t)(x + 1u);
    if (!oc.sure[t] && !ui.snd_t && user_trk(t) && (is_user(x) || (x && x >= snd_lo(t) && x <= snd_hi(t)))) {
        if (is_user(x))                  /* 0 is also what it says when it does not know */
            us_see(t, x);
        set.snd[t] = (uint16_t)x;
        oc.sure[t] = 1;
        redraw_soon();
    }
    return 1;
}
static void user_run(uint32_t now)
{
    uint32_t t = us.t, n;
    if (us.on && !linked()) {
        us_stay(t);
    } else if (us.on && (int32_t)(now - us.at) >= 0) {
        if (!us.sent) {
            if (!user_trk(t)) {
                us_stay(t);
                return;
            }
            n = USER0 + us.k;
            bank_pc(t, 63, n);
            us.sent = 1;
            us.at = now + US_ASK;
        } else if (us.tries < US_TRIES) {
            if (!sx_ask(us.sent == 2u ? AD_KIND(t) : AD_NUM(t)))
                us.tries++;
            us.at = now + US_ASK;
        } else {
            us_stay(t);                  /* no answer: nothing learned */
        }
    }
    if (!us.on && us.ask_kind && linked() && (int32_t)(now - us.kind_at) >= 0 && !sx_ask(AD_KIND((uint32_t)us.ask_t))) {
        us.ask_kind--;
        us.kind_at = now + US_ASK;
    }
    t = ui.trk;                          /* which sound is on the active track? */
    if (us.num_t != t) {
        us.num_t = (uint8_t)t;
        us.num_n = 0;
    }
    if (rd.started && link_seen && !us.on && !oc.sure[t] && user_trk(t) && us.num_n < 5u && (int32_t)(now - us.num_at) >= 0 && !sx_ask(AD_NUM(t))) {
        us.num_n++;
        us.num_at = now + 1000u;
    }
}
