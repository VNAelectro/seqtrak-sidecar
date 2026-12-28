/* SPDX-License-Identifier: MPL-2.0 */
/* REC: pattern copy. Black key = track, white key 1..6 = pattern. Without REC held, keys choose the source; with REC held,
 * they choose where to paste. The screen says what to press at every step.
 *
 * The SEQTRAK's own clipboard does the work: 77 01 20 (copy) and 77 01 21 (paste), data = track, pattern. These two are
 * not in Yamaha's Data List: they come from github.com/jaeggerr/seqtrak-docs (docs/04), which marks them "from the
 * official app, untested". The guards below follow the User Guide 5.5.1 (which track types may be mixed) and the same
 * reference (patterns 4-6 silently fall back on 3 while Pattern Select Mode is 0). */
#define AD_COPY SX_AD(0x77, 0x01, 0x20)
#define AD_PASTE SX_AD(0x77, 0x01, 0x21)
#define AD_MODE SX_AD(0x30, 0x40, 0x79)  /* Pattern Select Mode: 0 = 3 patterns a track, 1 = 6 */
#define AD_PLAY SX_AD(0x01, 0x10, 0x20)  /* sequencer status */
#define AD_TYPE SX_AD(0x01, 0x10, 0x3C)  /* + track << 8: 1 drum, 2 synth, 3 drum kit, 4 DX, 5 sampler */
#define AD_LEN SX_AD(0x30, 0x50, 0x16)   /* + track << 8, + 2 x pattern: length in steps */
#define NQ 8u
enum { CP_IDLE, CP_COPIED, CP_PASTED, CP_CHECK };
static struct {
    uint32_t back;                       /* the page to go back to */
    uint8_t rec, used;                   /* REC is down; a key was used during this hold */
    uint8_t have, st, sp;                /* a source is chosen: track, pattern */
    uint8_t pick, dt;                    /* the track the next white key applies to: source, target */
    int8_t mode;                         /* -1: not read yet */
    uint8_t type[NT];                    /* 0: not read yet */
    uint8_t done[NT];                    /* bits: patterns pasted since the source was chosen */
    uint8_t q[NQ][2], qn;                /* the pastes to do */
    uint8_t step, tries, lt, lp;         /* where the current paste is; the last target */
    uint32_t at, ask_at;
    int16_t len[2];                      /* source's and target's length, -1: no answer yet */
    char say[2][34];                     /* a result or a refusal, in place of the instructions */
    uint32_t say_until;
    uint32_t confirm;                    /* "turn off patterns 4-6?" waits for REC until then (0: no question) */
    uint32_t recheck;                    /* read the mode again at this time: a refused change is silent */
    uint32_t pastes;                     /* sent since power-on (the tests read it) */
} cp;

static void copy_say(const char *a, const char *b)
{
    cp.say[0][0] = cp.say[1][0] = 0;
    text_cat(cp.say[0], a);
    text_cat(cp.say[1], b);
    cp.say_until = plat_ms() + 2200u;
    redraw();
    if (ann_on()) {
        char m[72];
        m[0] = 0;
        text_cat(m, a);
        text_cat(m, ". ");
        text_cat(m, b);
        ann_say(m, 0, ANN_NOW);
    }
}
static void copy_name(char *d, uint32_t t, uint32_t p) /* "KICK 2" */
{
    char n[4];
    text_cat(d, TRK[t].name);
    text_cat(d, " / ");
    int_text((int32_t)p + 1, n);
    text_cat(d, n);
}
/* which kinds may be mixed: synth and DX together, every other kind only with itself */
static uint32_t copy_kind(uint32_t t)
{
    uint32_t y = cp.type[t] ? cp.type[t] : type_of(t) ? type_of(t) : 1u;
    return y == 4u ? 2u : y;
}
static uint32_t copy_fits(uint32_t t) { return !cp.have || copy_kind(t) == copy_kind(cp.st); }
static uint32_t copy_npat(void) { return cp.mode == 1 ? 6u : 3u; }     /* unknown: only the three that always exist */

static void copy_open(void)
{
    uint32_t t;
    cp.back = ui.page == B_REC ? B_HOME : ui.page;
    cp.have = cp.qn = cp.step = 0;
    cp.pick = cp.dt = (uint8_t)ui.trk;
    cp.mode = -1;                        /* read again: the project may have changed */
    cp.say_until = 0;
    cp.ask_at = 0;
    for (t = 0; t < NT; t++)
        cp.type[t] = cp.done[t] = 0;
    ui.page = B_REC;
    redraw();
}
/* 3 or 6 patterns a track (GLO > Project, and KNOB1 on this page). 6: at once. 3: only after REC, since nobody says what
 * becomes of patterns 4 to 6 */
static void pmode_set(int32_t v)
{
    uint32_t now = plat_ms();
    put(P_PMODE, 0, v);
    cp.confirm = 0;
    cp.mode = -1;                        /* until the SEQTRAK says it */
    cp.recheck = (now + 300u) | 1u;
    cp.ask_at = now + 300u;
    if (!v && cp.have && cp.sp > 2u)
        cp.have = 0;
    if (ui.page == B_REC)
        copy_say(v ? "6 patterns a track" : "3 patterns a track", "");
    else
        app_say(v ? "6 PATTERNS" : "3 PATTERNS", "");
}
static void pmode_turn(int32_t e)
{
    uint32_t now = plat_ms();
    if (e > 0) {
        if (cp.confirm) {                /* turned back: no */
            cp.confirm = cp.say_until = ui.msg_until = 0;
            redraw();
        }
        if (!is_known(P_PMODE, 0) || !get(P_PMODE, 0))
            pmode_set(1);
    } else if (!cp.confirm && (!is_known(P_PMODE, 0) || get(P_PMODE, 0))) {
        if (ui.page == B_REC) {
            copy_say("Turn off patterns 4-6?", "Press REC to confirm");
            cp.say_until = now + 4000u;
        } else {
            app_say("Turn off 4-6?", "Press REC");
            ui.msg_until = now + 4000u;
        }
        cp.confirm = (now + 4000u) | 1u;
    }
}
static void copy_rec(int down)
{
    if (down && cp.confirm) {            /* the answer to the question, not a copy */
        pmode_set(0);
        return;
    }
    if (down) {
        cp.rec = 1;
        cp.used = 0;
        if (ui.page != B_REC) {
            copy_open();
            cp.used = 1;                 /* this press opened the page: its release does not close it */
        }
        cp.dt = cp.have ? cp.dt : cp.pick;
    } else {
        cp.rec = 0;
        if (ui.page == B_REC && !cp.used)
            ui.page = cp.back;           /* a tap: leave */
    }
    redraw();
}

static void copy_key(int white, uint32_t i)
{
    char b[34];
    cp.used = 1;
    cp.say_until = 0;
    redraw();
    if (!white) {                        /* a track */
        if (!cp.rec) {
            cp.pick = (uint8_t)i;
        } else if (!cp.have) {
            copy_say("No source yet", "Release REC, choose one first");
        } else if (!copy_fits(i)) {
            b[0] = 0;
            text_cat(b, TRK[cp.st].name);
            text_cat(b, " does not fit ");
            text_cat(b, TRK[i].name);
            copy_say(b, "The track types are different");
        } else {
            cp.dt = (uint8_t)i;
        }
        return;
    }
    if (i >= 6u)
        return;
    if (cp.rec && !cp.have) {
        copy_say("No source yet", "Release REC, choose one first");
        return;
    }
    if (i >= copy_npat()) {
        copy_say(cp.mode < 0 ? "Still reading the SEQTRAK" : "Only patterns 1 to 3 are on",
                 cp.mode < 0 ? "Only patterns 1 to 3 for now" : "Turn KNOB1 right for 6 patterns");
        return;
    }
    if (!cp.rec) {                       /* the source */
        uint32_t t;
        if (cp.qn || cp.step == CP_COPIED) {            /* the pastes under way still need the old one */
            copy_say("Still pasting", "Try again in a moment");
            return;
        }
        cp.have = 1;
        cp.st = cp.dt = cp.pick;
        cp.sp = (uint8_t)i;
        for (t = 0; t < NT; t++)
            cp.done[t] = 0;
        return;
    }
    if (cp.dt == cp.st && cp.sp == i)
        copy_say("That is the source", "Choose another pattern");
    else if (!linked())
        copy_say("SEQTRAK not connected", "Nothing was pasted");
    else if (ui.playing)
        copy_say("The SEQTRAK is playing", "Press PLAY to stop, then paste");
    else if (cp.qn < NQ) {
        cp.q[cp.qn][0] = cp.dt;
        cp.q[cp.qn++][1] = (uint8_t)i;
    }
}

static int copy_send(uint32_t addr, uint32_t t, uint32_t p)
{
    uint8_t d[2] = {(uint8_t)t, (uint8_t)p};
    return sx_write(addr, d, 2) == 0;
}
/* every pass: read what the guards need, and move the pastes along */
static void copy_run(uint32_t now)
{
    uint32_t t, i;
    char b[34];
    if (cp.confirm && (int32_t)(now - cp.confirm) >= 0)
        cp.confirm = 0;
    if (cp.recheck && (int32_t)(now - cp.recheck) >= 0 && !dirty[0][P_PMODE]) {
        cp.recheck = 0;
        if (linked())
            (void)sx_ask(AD_MODE);
    }
    if (ui.page == B_REC && linked() && (int32_t)(now - cp.ask_at) >= 0) {
        cp.ask_at = now + 40u;           /* one question every 40 ms, until all are answered */
        if (cp.mode < 0) {
            (void)sx_ask(AD_PLAY);
            (void)sx_ask(AD_MODE);
        } else {
            for (t = 0; t < NT && cp.type[t]; t++) {}
            if (t < NT)
                (void)sx_ask(AD_TYPE + (t << 8));
        }
    }
    if (cp.step != CP_IDLE && (int32_t)(now - cp.at) < 0)
        return;
    switch (cp.step) {
    case CP_IDLE:                        /* copy again before each paste: the clipboard is then sure to be this source */
        if (cp.qn && linked() && copy_send(AD_COPY, cp.st, cp.sp)) {
            cp.step = CP_COPIED;
            cp.at = now + 60u;
            redraw();
        }
        break;
    case CP_COPIED:
        cp.lt = cp.q[0][0];
        cp.lp = cp.q[0][1];
        if (!copy_send(AD_PASTE, cp.lt, cp.lp))
            break;
        for (i = 1; i < cp.qn; i++) {
            cp.q[i - 1u][0] = cp.q[i][0];
            cp.q[i - 1u][1] = cp.q[i][1];
        }
        cp.qn--;
        cp.pastes++;
        cp.done[cp.lt] |= (uint8_t)(1u << cp.lp);
        cp.step = CP_PASTED;
        cp.at = now + 200u;
        cp.tries = 0;
        cp.len[0] = cp.len[1] = -1;
        redraw();
        break;
    case CP_PASTED:                      /* does the target now have the source's length? */
        if (cp.qn) {
            cp.step = CP_IDLE;
            break;
        }
        if ((cp.len[0] < 0 || cp.len[1] < 0) && cp.tries++ < 4u) {
            if (cp.len[0] < 0)
                (void)sx_ask(AD_LEN + ((uint32_t)cp.st << 8) + 2u * cp.sp);
            if (cp.len[1] < 0)
                (void)sx_ask(AD_LEN + ((uint32_t)cp.lt << 8) + 2u * cp.lp);
            cp.at = now + 80u;
            break;
        }
        b[0] = 0;
        copy_name(b, cp.lt, cp.lp);
        if (cp.len[0] < 0 || cp.len[1] < 0)
            copy_say(b, "Sent, but no answer: check it");
        else if (cp.len[0] != cp.len[1])
            copy_say(b, "Length differs: check the paste");
        else
            copy_say(b, "Pasted");
        ask(P_BARS, cp.lt);
        cp.step = CP_IDLE;
        break;
    default:
        cp.step = CP_IDLE;
        break;
    }
}
/* an answer from the SEQTRAK; 1: it was ours alone */
static int copy_sysex(uint32_t a, const uint8_t *d, uint32_t n)
{
    uint32_t t = a >> 8 & 0x0Fu;
    if (!n)
        return 0;
    if (a == AD_PLAY) {
        ui.playing = d[0] != 0;
        redraw();
        return 1;
    }
    if (a == AD_MODE) {
        if (dirty[0][P_PMODE] || cp.recheck)
            return 1;                    /* older than the change under way */
        cp.mode = d[0] != 0;
        val[0][P_PMODE] = cp.mode;
        known[0][P_PMODE] = 1;
        redraw();
        return 1;
    }
    if ((a & 0xFFF0FFu) == AD_TYPE && t < NT) {
        cp.type[t] = d[0];
        redraw();
        return 0;                        /* P_TYPE too: app_sysex */
    }
    if (cp.step == CP_PASTED && n >= 2u) {
        if (a == AD_LEN + ((uint32_t)cp.st << 8) + 2u * cp.sp)
            cp.len[0] = (int16_t)(d[0] << 7 | d[1]);
        if (a == AD_LEN + ((uint32_t)cp.lt << 8) + 2u * cp.lp)
            cp.len[1] = (int16_t)(d[0] << 7 | d[1]);
    }
    return 0;
}

static void copy_lights(uint32_t *k, uint32_t *dim, const uint8_t *wk, const uint8_t *bk)
{
    uint32_t i, t = cp.rec && cp.have ? cp.dt : cp.pick;
    for (i = 0; i < NT; i++)             /* lit: the track chosen; glowing: the ones you may choose */
        if (i == t)
            *k |= 1u << bk[i];
        else if (!cp.rec || copy_fits(i))
            *dim |= 1u << bk[i];
    for (i = 0; i < copy_npat(); i++)
        if (cp.have && ((t == cp.st && i == cp.sp) || (cp.done[t] >> i & 1u)))
            *k |= 1u << wk[i];
        else
            *dim |= 1u << wk[i];
}
