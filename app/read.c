/* SPDX-License-Identifier: MPL-2.0 */
/* Reading the SEQTRAK. A question or its answer is lost now and then (about 1 in 10 was measured by seqtrak-docs), so every value is
 * asked for until it comes, RD_TRIES times at most, with never more than RD_SLOTS questions waiting for an answer.
 * When all is read, the FM-1 goes on asking, slowly: what is on screen, then the rest in turn. A value changed on the SEQTRAK itself,
 * a change that got lost, another project: the screen follows.
 *
 * What can be asked: 0 the sound's name; 1 to NP - 1 the settings of map.h, for any track; then, for the active track only,
 * the settings of deep.h, whether each layer is on, the letters of a sample's name; the project's number; the MIDI switches; its battery. */
enum { R_NAME = 0, R_ON = NALL, R_CHAR = NALL + 8, R_PROJ = R_CHAR + SNAME, R_GATE, R_BATT, R_USER, NR };
#define RD_SLOTS 3u
#define RD_TRIES 8u
#define RD_WAIT (lk == L_BT ? 300u : 150u)                     /* ms without an answer: ask again */
#define RD_GAP 4u                        /* ms between two questions */
#define RD_POLL 60u                      /* the same when all is read */
#define AD_GATE (lk == L_BT ? 0x000013u : 0x00000Fu)           /* CC, Bank Select, Program Change: over Bluetooth, over USB */
#define NCHK 24u
static uint8_t rq[NT][NP], rqx[NR - NP]; /* how many times it may still be asked */
static struct {
    struct { uint32_t a, at; uint16_t p; uint8_t t, on; } s[RD_SLOTS];
    struct { uint16_t p; uint8_t t, on; } chk[NCHK];   /* changes sent, to be read back */
    uint32_t next, hold, hello, gate_n;
    uint32_t sent, ans, lost, ms;        /* since the connection; ms: the last answers' delay, x 16 */
    uint32_t turn, k_page, k_trk, k_mix, k_miss;
    int32_t proj;                        /* the project the SEQTRAK is on, -1: not read */
    uint32_t proj_hold, soft;
    uint32_t again, again_t;             /* the tracks to read a second time, and when */
    const page_t *sec_pg;
    uint8_t started, deep_new;
} rd;

static int rd_blind(void)                /* the simulator's scripts: no SEQTRAK answers, ask all the same */
{
#ifdef PLAT_HOST
    return !fk_on();
#else
    return 0;
#endif
}

static uint8_t *rq_of(uint32_t p, uint32_t t) { return p >= NP ? &rqx[p - NP] : &rq[slot(p, t)][p]; }
static uint32_t rd_addr(uint32_t p, uint32_t t)
{
    if (p == R_NAME)
        return SX_AD(0x01, 0x10 + t, 0x35);
    if (p >= R_ON && p < R_ON + 8u)
        return ON_BASE | (p - R_ON) << 12 | t << 8;
    if (p >= R_CHAR && p < R_CHAR + SNAME)             /* 50 eA 00, a byte an address, in groups of 8, the first without a letter */
        return 0x500A00u + ((set.pad - 1u) << 12) + (p - R_CHAR) / 7u * 8u + 1u + (p - R_CHAR) % 7u;
    return p == R_PROJ ? AD_PROJ : p == R_GATE ? AD_GATE : p == R_BATT ? AD_BATT : p == R_USER ? AD_FREE : prm_addr(p, t, PRM[p].rb);
}
static uint32_t rd_trk(uint32_t p, uint32_t t) { return p >= R_PROJ && p < NR ? 0u : p >= NP ? ui.trk : p ? slot(p, t) : t; }
static int rd_flying(uint32_t p, uint32_t t)           /* asked, no answer yet: its slot, or -1 */
{
    uint32_t i;
    for (i = 0; i < RD_SLOTS; i++)
        if (rd.s[i].on && rd.s[i].p == p && rd.s[i].t == rd_trk(p, t))
            return (int)i;
    return -1;
}
static void rd_want(uint32_t p, uint32_t t, uint32_t tries)
{
    int i = rd_flying(p, t);
    if (i >= 0)
        rd.s[i].on = 0;                  /* that answer may be older than the reason to ask again */
    *rq_of(p, t) = (uint8_t)tries;
}
static void ask(uint32_t p, uint32_t t)
{
    if (p >= NP || readable(p, t))
        rd_want(p, t, RD_TRIES);
}
static void smp_want(void)               /* the name of the sample being edited */
{
    uint32_t i;
    for (i = 0; i < SNAME && ui.trk == 10u; i++)
        rd_want(R_CHAR + i, 10, RD_TRIES);
}
static void ask_track(uint32_t t)
{
    uint32_t p;
    rd_want(R_NAME, t, RD_TRIES);
    for (p = 1; p < NP; p++)
        if (!(PRM[p].fl & F_GLOB))
            ask(p, t);
    if (t == 10u && !smp_name[set.pad - 1u][0])
        smp_want();
}
static void ask_all(void)
{
    uint32_t t, p;
    for (t = 0; t < NT; t++)
        ask_track(t);
    for (p = 1; p < NP; p++)
        if (PRM[p].fl & F_GLOB)
            ask(p, 0);
    rd_want(R_PROJ, 0, RD_TRIES);
    rd.deep_new = 1;
}
static void rd_leave(void)               /* another track: the questions about the one before are dropped */
{
    uint32_t i;
    for (i = 0; i < R_PROJ - NP; i++)
        rqx[i] = 0;
    for (i = 0; i < RD_SLOTS; i++)
        if (rd.s[i].p >= NP && rd.s[i].p < R_PROJ)
            rd.s[i].on = 0;
    rd.deep_new = 1;
}
static void rd_hold(uint32_t ms)         /* a sound or a project is loading */
{
    uint32_t i, at = plat_ms() + ms;
    for (i = 0; i < RD_SLOTS; i++)
        if (rd.s[i].on) {                /* asked before the change: ask again after it */
            *rq_of(rd.s[i].p, rd.s[i].t) = RD_TRIES;
            rd.s[i].on = 0;
        }
    if ((int32_t)(at - rd.hold) > 0)
        rd.hold = at;
}
static void rd_loading(uint32_t trks, uint32_t ms)     /* a sound or a project is loading (bits: tracks): read it after ms, and once more
                                                        * later, since nothing says when it is done */
{
    rd_hold(ms);
    rd.again_t |= trks;
    rd.again = (plat_ms() + ms + 900u) | 1u;
}
static void rd_twice(uint32_t now)
{
    uint32_t t, p;
    if (!rd.again || (int32_t)(now - rd.again) < 0)
        return;
    for (t = 0; t < NT; t++)
        if (rd.again_t >> t & 1u)
            ask_track(t);
    for (p = NP; p < NALL && (rd.again_t >> ui.trk & 1u); p++)
        if (xknown[p - NP])
            rd_want(p, ui.trk, RD_TRIES);
    rd.again = rd.again_t = 0;
}
static void rd_check(uint32_t p, uint32_t t)           /* a change went out: read it back once the knob rests */
{
    uint32_t i, k = NCHK;
    if ((p < NP && !readable(p, t)))
        return;
    for (i = 0; i < NCHK; i++) {
        if (rd.chk[i].on && rd.chk[i].p == p && rd.chk[i].t == t)
            return;
        if (!rd.chk[i].on)
            k = i;
    }
    if (k < NCHK) {
        rd.chk[k].p = (uint16_t)p;
        rd.chk[k].t = (uint8_t)t;
        rd.chk[k].on = 1;
    }
}
static void rd_checks(uint32_t now)
{
    uint32_t i;
    for (i = 0; i < NCHK; i++) {
        uint32_t p = rd.chk[i].p, t = rd.chk[i].t;
        if (!rd.chk[i].on || now - (p >= NP ? xsent[p - NP] : sent_at[t][p]) < 450u || (p >= NP ? xdirty[p - NP] : dirty[t][p]))
            continue;
        rd.chk[i].on = 0;
        if (p < NP || t == ui.trk)
            rd_want(p, t, RD_TRIES);
    }
}
static void rq_name_done(uint32_t t) { rq[t][R_NAME] = 0; }
static void redraw_soon(void)            /* values pouring in: draw at most ten times a second, or drawing slows the reading */
{
    if (!rd.soft)
        rd.soft = (plat_ms() + 100u) | 1u;
}
static uint32_t rd_left(void)            /* questions still to be answered */
{
    uint32_t t, p, n = 0;
    for (t = 0; t < NT; t++)
        for (p = 0; p < NP; p++)
            n += rq[t][p] != 0;
    for (p = 0; p < NR - NP; p++)
        n += rqx[p] != 0;
    return n;
}

static int rd_ask(uint32_t p, uint32_t t, uint32_t now)
{
    uint32_t i;
    for (i = 0; i < RD_SLOTS && rd.s[i].on; i++) {}
    if (i == RD_SLOTS || sx_ask(rd_addr(p, t)))
        return 0;
    if (*rq_of(p, t))
        --*rq_of(p, t);
    rd.s[i].a = rd_addr(p, t);
    rd.s[i].at = now;
    rd.s[i].p = (uint16_t)p;
    rd.s[i].t = (uint8_t)rd_trk(p, t);
    rd.s[i].on = !rd_blind();
    if (rd_blind())
        *rq_of(p, t) = 0;
    rd.sent++;
    rd.next = now + RD_GAP;
    return 1;
}
static int rd_try(uint32_t p, uint32_t t, uint32_t now) { return *rq_of(p, t) && rd_flying(p, t) < 0 && rd_ask(p, t, now); }

/* EDIT shows another group of settings: read those that are not known */
static void rd_deep(void)
{
    uint32_t n, i, k, s = deep_sec();
    const page_t *pg = page_now(&n) - ui.sub;
    static uint32_t was;
    if (!s || !deep_trk(ui.trk) || (s == was && !rd.deep_new)) {
        was = s;
        return;
    }
    was = s;
    rd.deep_new = 0;
    for (i = 0; i < n; i++)
        for (k = 0; k < 4u && SEC_OF(&pg[i]) == s; k++)
            if (is_deep(pg[i].k[k]) && !xknown[pg[i].k[k] - NP] && !*rq_of(pg[i].k[k], 0))
                rd_want(pg[i].k[k], ui.trk, RD_TRIES);
    for (i = 0; i < 8u && s >= SEC_LAYER; i++)
        if (!xon[i])
            rd_want(R_ON + i, ui.trk, RD_TRIES);
}
static int rd_busy(uint32_t p, uint32_t t, uint32_t now)              /* being turned: leave it alone */
{
    uint32_t at = p >= NP ? xsent[p - NP] : sent_at[slot(p, t)][p];
    return p >= NP ? xdirty[p - NP] || (at && now - at < 600u) : dirty[slot(p, t)][p] || (at && now - at < 600u);
}
/* all is read: one question now and then. Two in four about the page on screen, the others about the project, the rest of the track
 * and the mix */
static void rd_poll(uint32_t now)
{
    static const uint8_t MIX[] = {P_VOL, P_PAN, P_MUTE, P_PATT};
    uint32_t n, i, p = 0, t = ui.trk, turn = rd.turn++ % 4u;
    const page_t *pg = page_now(&n);
    if (turn == 0u || turn == 2u) {
        p = pg->k[rd.k_page++ % 4u];
        if (p == P_GLS)
            p = rd.k_page & 4u ? P_GLIDE : P_GLT;
        if (p == P_NIL || (p < NP && !readable(p, t)))
            p = NR;
    } else if (turn == 1u) {
        p = rd.k_page & 8u ? (uint32_t)R_NAME : (uint32_t)R_PROJ;
    } else if (++rd.k_trk % 2u) {
        for (i = 0; i < NP; i++) {
            p = 1u + (rd.k_mix = (rd.k_mix + 1u) % (NP - 1u));
            if (readable(p, t))
                break;
        }
    } else {
        for (i = 0; i < NT * NP; i++) {  /* one that never answered, if there is any */
            rd.k_miss = (rd.k_miss + 1u) % (NT * NP);
            p = rd.k_miss % NP;
            t = rd.k_miss / NP;
            if (p && readable(p, t) && !(t && (PRM[p].fl & F_GLOB)) && !is_known(p, t))
                break;
        }
        if (i == NT * NP) {
            t = rd.k_trk / 2u % NT;
            p = MIX[rd.k_trk / 2u / NT % 4u];
        }
    }
    if (p < NR && !(p && p < NALL && rd_busy(p, t, now)))
        (void)rd_ask(p, t, now);
    rd.next = now + RD_POLL;
}
static void read_run(uint32_t now)
{
    uint32_t i, t, p, n, k;
    const page_t *pg;
    for (i = 0; i < RD_SLOTS; i++)
        if (rd.s[i].on && now - rd.s[i].at >= RD_WAIT) {
            rd.s[i].on = 0;
            rd.lost++;
        }
    rd_checks(now);
    rd_twice(now);
    rd_deep();
    if ((int32_t)(now - rd.next) < 0 || (int32_t)(now - rd.hold) < 0)
        return;
    pg = page_now(&n);
    for (k = 0; k < 4u; k++)             /* what is on screen first */
        if (pg->k[k] != P_NIL && rd_try(pg->k[k], ui.trk, now))
            return;
    if (rd_try(R_NAME, ui.trk, now))
        return;
    for (p = NP; p < NR; p++)
        if (rd_try(p, ui.trk, now))
            return;
    for (i = 0; i < NT; i++) {           /* the active track, then the others */
        t = (ui.trk + i) % NT;
        for (p = 0; p < NP; p++)
            if (!(p && (PRM[p].fl & F_GLOB) && t) && rd_try(p, t, now))
                return;
        if (!i)
            for (p = 1; p < NP; p++)
                if ((PRM[p].fl & F_GLOB) && rd_try(p, 0, now))
                    return;
    }
    for (i = 0; i < RD_SLOTS; i++)
        if (rd.s[i].on)
            return;
    rd_poll(now);
}
static void rd_answer(uint32_t a)        /* from address a */
{
    uint32_t i;
    for (i = 0; i < RD_SLOTS; i++)
        if (rd.s[i].on && rd.s[i].a == a) {
            uint32_t ms = plat_ms() - rd.s[i].at;
            rd.s[i].on = 0;
            *rq_of(rd.s[i].p, rd.s[i].t) = 0;
            rd.ms = rd.ans ? rd.ms - rd.ms / 16u + ms : ms * 16u;
            rd.ans++;
            return;
        }
}
static void rd_reset(void)               /* plugged or unplugged */
{
    uint32_t t, p;
    for (t = 0; t < NT; t++)
        for (p = 0; p < NP; p++)
            rq[t][p] = 0;
    for (p = 0; p < NR - NP; p++)
        rqx[p] = 0;
    for (p = 0; p < RD_SLOTS; p++)
        rd.s[p].on = 0;
    for (p = 0; p < NCHK; p++)
        rd.chk[p].on = 0;
    rd.sent = rd.ans = rd.lost = rd.ms = 0;
    rd.started = 0;
    rd.again = rd.again_t = 0;
    rd.gate_n = 0;
    rd.proj = -1;
    bat_forget();
}
static void state_forget(void)           /* another project: nothing known holds */
{
    uint32_t t, p;
    for (t = 0; t < NT; t++) {
        for (p = 0; p < NP; p++)
            if (PRM[p].kind != K_LOC)
                known[t][p] = dirty[t][p] = 0;
        val[t][P_SOLO] = 0;
        ui.name[t][0] = 0;
    }
    smp_len = 0;
    for (t = 0; t < NSMP; t++) {
        smp_forget(t);
        smp_snd[t] = 0;
    }
    fam_forget();
    deep_forget();
}
/* the project the SEQTRAK is on, the MIDI switches; 1: it was that */
static int read_sysex(uint32_t a, const uint8_t *d, uint32_t n)
{
    uint8_t all = 0x70;
    if (!n)
        return 0;
    if (a == AD_GATE) {                  /* does it send CC, Bank Select and Program Change? */
        if ((d[0] & 0x70u) != 0x70u && rd.gate_n++ < 5u) {
            (void)sx_write(AD_GATE, &all, 1);
            rd_want(R_GATE, 0, RD_TRIES);
        }
        return 1;
    }
    if (a == AD_BATT) {
        bat_seq(d[0], plat_ms());
        return 1;
    }
    if (a != AD_PROJ)
        return 0;
    if ((int32_t)(plat_ms() - rd.proj_hold) < 0 || rd.proj == (int32_t)d[0])
        return 1;
    if (rd.proj >= 0) {                  /* changed on the SEQTRAK itself */
        state_forget();
        rd_loading((1u << NT) - 1u, 300);
        ask_all();
    }
    rd.proj = d[0];
    val[0][P_PROJ] = (int16_t)clamp(d[0], 0, 7);
    redraw();
    return 1;
}

/* the SEQTRAK's MIDI switches, for the link in use. Off, the last one also stops its answers: said again until it answers, since a message can get lost */
static void link_hello(uint32_t now)
{
    uint8_t cc = 0x70, sx = 1;
    rd.hello = now + 1000u;
    (void)sx_write(lk == L_BT ? 0x000014u : 0x000010u, &sx, 1);   /* send SysEx */
    (void)sx_write(lk == L_BT ? 0x000012u : 0x00000Eu, &sx, 1);   /* send notes (on out of the box; the activity bars need them) */
    (void)sx_write(AD_GATE, &cc, 1);     /* send CC, Bank Select and Program Change */
    rd_want(R_PROJ, 0, RD_TRIES);
    rd_want(R_GATE, 0, RD_TRIES);
}
static void read_start(void)             /* on connection */
{
    rd_reset();
    hello_t = (plat_ms() + 700u) | 1u;
}
static void link_run(uint32_t now)
{
    uint32_t id = link_no(), t, p;
    if (id != link_id) {                 /* plugged or unplugged */
        user_link();
        link_id = id;
        link_seen = 0;
        act_stop();
        fam_forget();
        deep_forget();
        for (t = 0; t < NSMP; t++) {
            smp_forget(t);
            smp_snd[t] = 0;
        }
        for (t = 0; t < NT; t++)
            for (p = 0; p < NP; p++)
                dirty[t][p] = 0;         /* nothing stale goes out on connection */
        read_start();
        redraw();
    }
    if (!id || (hello_t && (int32_t)(now - hello_t) < 0))
        return;
    if (hello_t || (!link_seen && (int32_t)(now - rd.hello) >= 0 && !rd_blind())) {
        hello_t = 0;
        link_hello(now);
    }
    if (!rd.started && (link_seen || rd_blind())) {
        rd.started = 1;                  /* it answers: read everything */
        ask_all();
        rd_want(R_USER, 0, RD_TRIES);
        redraw();
    }
    if (rd.started && !rd_blind() && (int32_t)(now - bat.next) >= 0) {
        bat.next = now + BAT_POLL;
        rd_want(R_BATT, 0, RD_TRIES);
    }
    read_run(now);
}
static void project_load(void)
{
    char n[8];
    bank_pc(0, 64, (uint32_t)get(P_PROJ, 0));
    state_forget();
    rd.proj = get(P_PROJ, 0);
    rd.proj_hold = plat_ms() + 1500u;    /* until then the answers may be about the one before */
    rd_loading((1u << NT) - 1u, 800);
    ask_all();
    int_text(get(P_PROJ, 0) + 1, n);
    app_say("PROJECT LOADED", n);
}

/* another layer of the sound (deep.c) */
static void layer_choose(uint32_t e)
{
    uint32_t i;
    if (e == xl)
        return;
    sx_burst = 1;
    (void)deep_flush();                  /* what was just turned belongs to the layer being left */
    sx_burst = 0;
    xl = (uint8_t)e;
    for (i = 0; i < NX; i++)
        if (PRM[NP + i].fl & F_ELM)
            deep_forget_one(i);
    for (i = NP; i < NALL; i++)
        if (PRM[i].fl & F_ELM)
            rd_want(i, ui.trk, 0);
    rd.deep_new = 1;
    redraw();
}
