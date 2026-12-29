/* SPDX-License-Identifier: MPL-2.0 */
/* The type of the seven drum tracks: Drum, Kit or Synth (SEQTRAK OS 2.00). seqtrak-docs, docs/13:
 *   change it     01 33 00, data: track, type       (1 drum, 2 synth, 3 kit)
 *   the answer    01 33 01, data: track, result     (0: done)
 *   the state     01 1p 3C                           (P_TYPE; also said by the SEQTRAK when it changes)
 * It erases the track's patterns and replaces its sound, so turning the knob only proposes a type: HOME held for two seconds sends it.
 * It is never sent twice by itself. */
#define AD_RETYPE SX_AD(0x01, 0x33, 0x00)
#define AD_RETYPED SX_AD(0x01, 0x33, 0x01)
#define TY_ASK 5000u                     /* ms: a proposal nobody confirms goes away */
#define TY_HOLD 2000u
#define TY_WAIT 4000u                    /* without an answer */
static struct {
    uint8_t pick, trk, sent, asked;      /* pick: the type proposed or sent, 0: none */
    uint32_t t, hold, step;              /* since when: proposed or sent; HOME held (0: no); the bar on screen */
} ty;
static const uint8_t TY_ORD[5] = {1, 3, 2, 4, 5};      /* on screen: Drum, Kit, Synth, as on the SEQTRAK's own keys */

static int type_open(void)               /* a type is proposed: HOME confirms it */
{
    return ty.pick && !ty.sent;
}
static void type_drop(void)
{
    if (type_open()) {
        ty.pick = 0;
        ty.hold = 0;
        redraw();
    }
}
static void type_turn(uint32_t t, int32_t e)
{
    uint32_t y = type_of(t), i;
    if (TRK[t].type != T_DRUM || ty.sent)
        return;
    if (!linked())
        return;
    if (!y) {
        app_say("TYPE", "NOT READ");
        return;
    }
    if (ui.playing) {                    /* the SEQTRAK refuses while it plays */
        app_say("STOP", "PLAYBACK FIRST");
        (void)sx_ask(AD_PLAY);           /* in case the FM-1 is wrong about it */
        return;
    }
    if (ty.pick)
        y = ty.pick;
    else
        (void)sx_ask(AD_PLAY);
    for (i = 0; TY_ORD[i] != y; i++) {}
    y = TY_ORD[clamp((int32_t)i + (e < 0 ? -1 : 1), 0, 2)];
    ty.pick = (uint8_t)(y == type_of(t) ? 0u : y);     /* back to what it is: nothing to confirm */
    ty.trk = (uint8_t)t;
    ty.t = plat_ms();
    ty.hold = 0;
    redraw();
}
static int type_home(void)               /* HOME pressed; 1: it was to confirm */
{
    if (!type_open())
        return 0;
    ty.hold = plat_ms() | 1u;
    ty.step = 0;
    redraw();
    return 1;
}
static void type_say(void)
{
    char b[16] = "";
    text_cat(b, TRK[ty.trk].name);
    text_cat(b, ":");
    app_say(b, N_TYPE[ty.pick - 1u]);
}
static void type_send(void)
{
    uint8_t d[2] = {ty.trk, ty.pick};
    ty.hold = 0;
    if (ui.playing || !linked()) {
        ty.pick = 0;
        app_say("NOT CHANGED", "");
        return;
    }
    if (sx_write(AD_RETYPE, d, 2)) {     /* no room now: nothing went out */
        ty.pick = 0;
        app_say("NOT SENT:", "TRY AGAIN");
        return;
    }
    act_release(ty.trk);
    ty.sent = 1;
    ty.asked = 0;
    ty.t = plat_ms();
    redraw();
}
static void type_run(uint32_t now, uint32_t btn)
{
    if (!ty.pick)
        return;
    if (ty.sent) {
        if (type_of(ty.trk) == ty.pick) {
            type_say();
            ty.pick = ty.sent = 0;
        } else if (now - ty.t >= TY_WAIT || !linked()) {
            ty.pick = ty.sent = 0;
            app_say("NO ANSWER:", "CHECK IT");
        } else if (!ty.asked && now - ty.t >= 1000u) {
            ty.asked = 1;                /* its word may have got lost */
            ask(P_TYPE, ty.trk);
        }
        return;
    }
    if (ui.playing || !linked() || ui.trk != ty.trk || page_now(&(uint32_t){0})->g != G_SETUP) {
        if (ui.playing)
            app_say("STOP", "PLAYBACK FIRST");
        type_drop();
        return;
    }
    if (ty.hold && !(btn >> B_HOME & 1u)) {            /* let go too soon */
        ty.hold = 0;
        ty.t = now;
        redraw();
    } else if (ty.hold) {
        if ((int32_t)(now - ty.hold) >= (int32_t)TY_HOLD)
            type_send();
        else if ((now - ty.hold) / 100u != ty.step) {
            ty.step = (now - ty.hold) / 100u;
            redraw();
        }
    } else if (now - ty.t >= TY_ASK) {
        type_drop();
    }
}
static int type_sysex(uint32_t a, const uint8_t *d, uint32_t n)
{
    if (a != AD_RETYPED)
        return 0;
    if (n >= 2u && d[0] < NT)
        ask(P_TYPE, d[0]);               /* asked again, whatever the result says */
    if (n >= 2u && ty.sent && d[0] == ty.trk && d[1] > 1u) {   /* 1: nothing to do */
        ty.pick = ty.sent = 0;
        app_say(d[1] == 2u ? "STOP" : d[1] == 4u ? "REFUSED:" : "NOT CHANGED", d[1] == 2u ? "PLAYBACK FIRST" : d[1] == 4u ? "SONG MODE" : "");
    }
    return 1;
}
static void kit_enter(void);
/* the SEQTRAK's word on a track's type: what depends on it. was: the one before, 0: none known */
static void type_learned(uint32_t t, uint32_t was)
{
    uint32_t p, lo = snd_lo(t), hi = snd_hi(t);
    if (was) {                           /* changed: another sound, empty patterns */
        if (t == ui.trk)
            ui.snd_t = 0;
        forget_sound(t);
        for (p = P_ARP; p <= P_AQS; p++)
            known[t][p] = dirty[t][p] = 0;
        ui.name[t][0] = 0;
        oc.sure[t] = oc.heard[t] = 0;
        act_release(t);
    } else {
        known[t][P_ATT] = known[t][P_DEC] = 0;         /* their addresses depend on it */
    }
    if (was)
        user_off(t);
    if ((set.snd[t] < lo || set.snd[t] > hi) && (was || !is_user(set.snd[t]))) {
        set.snd[t] = ttype(t) == TRK[t].type ? TRK[t].snd : (uint16_t)lo;
        oc.sure[t] = 0;
        settings_save_soon();
    }
    if (was) {
        if (was == 3u && type_of(t) == 1u)
            set.snd[t] = TRK[t].snd;     /* it was one of the kit's */
        kit_forget(t, type_of(t) == 3u);
    }
    if (t == ui.trk && (was || ttype(t) != TRK[t].type) && (ui.page == B_EDIT || ui.page == B_ARP)) {
        ui.sub = 0;                      /* other pages */
        deep_forget();
    }
    for (p = 1; p < NP; p++)
        if (!(PRM[p].fl & F_GLOB) && p != P_TYPE && readable(p, t) && (was || !is_known(p, t)))
            ask(p, t);
    if (t == ui.trk)
        kit_enter();                     /* kit.c */
    if (was) {
        rd_want(R_NAME, t, RD_TRIES);
        rd_loading(1u << t, 300);
    }
    redraw();
}
/* may PRESETS and the families choose a sound now? */
static int snd_ok(void)
{
    uint32_t t = ui.trk, y = type_of(t);
    if (!y && linked() && (*rq_of(P_TYPE, t) || rd_flying(P_TYPE, t) >= 0)) {
        app_say("READING", "WAIT");      /* a drum's sound or a synth's? */
        return 0;
    }
    return 1;
}
