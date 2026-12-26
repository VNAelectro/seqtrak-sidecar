/* SPDX-License-Identifier: MPL-2.0 */
/* MASTER: the SEQTRAK's own master volume, the one its VOL buttons set. It has two, speaker and headphones: the knob sets
 * the one in use. The knob has end stops, so it never makes the volume jump: it takes over when it passes the volume the
 * SEQTRAK is at ("turn MASTER to 41"). The project's volume is another setting: GLO > Project, KNOB3. */
#define AD_SPK SX_AD(0x00, 0x00, 0x00)
#define AD_PHN SX_AD(0x00, 0x00, 0x01)
#define AD_PLUG SX_AD(0x01, 0x10, 0x07)  /* headphones plugged in */
static struct {
    int32_t pot, v;                      /* the knob: raw at the last move, and as 0..127 */
    int16_t cur[2];                      /* speaker, headphones: -1 not read */
    int8_t plug;                         /* -1: not read since the knob started to move */
    uint8_t live, wait;                  /* the knob has taken over; a move waits for the answers */
    int16_t want;                        /* to be sent, -1: nothing */
    uint32_t moved, ask_at, since, sent;
} mv = {-1, 0, {-1, -1}, -1, 0, 0, -1, 0, 0, 0, 0};

static void master_say(uint32_t o)
{
    char b[8];
    int_text(mv.live ? mv.v : mv.cur[o], b);
    app_say(!mv.live ? "TURN MASTER TO" : o ? "HEADPHONES" : "SPEAKER", b);
}
static void master_run(uint32_t now)
{
    int32_t m = (int32_t)plat_master(), v0 = mv.v, c;
    uint32_t o;
    uint8_t d;
    if (mv.pot < 0) {                    /* power-on: only note where it is */
        mv.pot = m;
        mv.v = clamp((m * 127 + 2048) / 4096, 0, 127);
        return;
    }
    if (m - mv.pot > 40 || mv.pot - m > 40) {
        if (!mv.moved || now - mv.moved > 2000u) {      /* a new move: the headphones may have come or gone */
            mv.plug = -1;
            mv.cur[0] = mv.cur[1] = -1;
            mv.live = 0;
            mv.since = mv.ask_at = now;
        }
        mv.moved = now | 1u;
        mv.pot = m;
        mv.v = clamp((m * 127 + 2048) / 4096, 0, 127);
        mv.wait = 1;
    }
    if (mv.want >= 0 && linked()) {
        d = (uint8_t)mv.want;
        if (sx_write(mv.plug == 1 ? AD_PHN : AD_SPK, &d, 1) == 0) {
            mv.want = -1;
            mv.sent = now;
        }
    }
    if (!mv.wait)
        return;
    if (!linked()) {
        mv.wait = 0;
        return;
    }
    if (mv.plug < 0 || mv.cur[mv.plug] < 0) {
        if (now - mv.since > 1500u) {
            mv.wait = 0;
            app_say("MASTER", "NO ANSWER");
        } else if ((int32_t)(now - mv.ask_at) >= 0) {
            mv.ask_at = now + 100u;
            (void)sx_ask(AD_PLUG);
            (void)sx_ask(AD_SPK);
            (void)sx_ask(AD_PHN);
        }
        return;
    }
    mv.wait = 0;
    o = (uint32_t)mv.plug;
    c = mv.cur[o];
    if (!mv.live)
        mv.live = (mv.v - c <= 2 && c - mv.v <= 2) || (v0 < c) != (mv.v < c);
    if (mv.live && mv.v != c) {
        mv.cur[o] = (int16_t)mv.v;
        mv.want = (int16_t)mv.v;
    }
    master_say(o);
}
static int master_sysex(uint32_t a, const uint8_t *d, uint32_t n)
{
    if (n != 1u || (a != AD_SPK && a != AD_PHN && a != AD_PLUG))
        return 0;
    if (a == AD_PLUG) {
        if (mv.plug >= 0 && mv.plug != (d[0] != 0))
            mv.live = 0;
        mv.plug = d[0] != 0;
    } else if (mv.want < 0 && (!mv.sent || plat_ms() - mv.sent > 400u) && mv.cur[a] != d[0]) {
        mv.cur[a] = d[0];                /* changed with the VOL buttons: take over again */
        mv.live = 0;
    }
    return 1;
}
