/* SPDX-License-Identifier: MPL-2.0 */
/* The two batteries: the top bar of every page, and GLO's Batteries page.
 * SEQTRAK: a percentage it gives over SysEx (read.c asks, every BAT_POLL). It says nothing about charging or the time left: both are
 * worked out here from the way the percentage moves.
 * FM-1: its divider's reading, in three bars. Not a percentage: it is a voltage, and it reads higher while USB powers it.
 * Whether it charges is not shown: fm1-base's plat_battery_charging said nothing useful on a real FM-1, and its own LED tells. */
#define BAT_POLL 20000u
#define BAT_STEP 3                       /* percent lost before a time left is given */
#define BAT_SPAN 15                      /* it is worked out over the last ones, at most */
#define AD_BATT SX_AD(0x01, 0x10, 0x02)

static struct {
    int8_t sq, dir, ext;                 /* the SEQTRAK's percentage (-1: not read); 1 rising, -1 falling, 0 not known; the furthest it went */
    int8_t top;                          /* the first percentage whose time is in at[], -1: none */
    int8_t fm;                           /* FM-1: 0 to 3 bars, -1 not read */
    uint8_t sq_said, fm_said;            /* the alert was given */
    uint32_t at[101];                    /* when it fell to each percentage */
    uint32_t next, t;
} bat = {.sq = -1, .top = -1, .fm = -1};

static void bat_forget(void)             /* unplugged */
{
    bat.sq = bat.top = -1;
    bat.dir = 0;
    bat.next = 0;
}
static void bat_seq(int32_t v, uint32_t now)           /* the SEQTRAK is at v % */
{
    int32_t i;
    v = clamp(v, 0, 100);
    if (bat.sq < 0) {
        bat.ext = (int8_t)v;
    } else if (bat.dir > 0 ? v > bat.ext : v < bat.ext) {              /* further the same way (falling, until it is known) */
        if (bat.dir <= 0) {
            bat.dir = -1;
            if (bat.top < 0) {
                bat.top = (int8_t)v;
                bat.at[v] = now;
            }
            for (i = v; i < bat.ext && i < bat.top; i++)                /* those it skipped too */
                bat.at[i] = now;
        }
        bat.ext = (int8_t)v;
    } else if (bat.dir > 0 ? v <= bat.ext - 2 : v >= bat.ext + 2) {    /* 2 % the other way: the charger came or went; 1 % is only noise */
        bat.dir = bat.dir > 0 ? -1 : 1;
        bat.ext = (int8_t)v;
        bat.top = (int8_t)(bat.dir < 0 ? v : -1);
        bat.at[v] = now;
    }
    if (v != bat.sq)
        redraw();
    bat.sq = (int8_t)v;
}
static int32_t bat_left(uint32_t now)    /* minutes the SEQTRAK should still last, -1: not known yet */
{
    int32_t a, v = bat.ext, m, gone;
    if (bat.sq < 0 || bat.dir >= 0 || bat.top < v + BAT_STEP)
        return -1;
    a = bat.top < v + BAT_SPAN ? bat.top : v + BAT_SPAN;
    m = (int32_t)((bat.at[v] - bat.at[a]) / 1000u) * v / (a - v) / 60;
    gone = (int32_t)((now - bat.at[v]) / 60000u);
    return m > gone ? m - gone : 0;
}
static int32_t bat_bars(void)            /* fm1-base's thresholds, also while USB powers the FM-1 (plat_battery then gives none) */
{
    static const int16_t AT[3] = {531, 561, 591};
    int32_t raw = plat_battery_raw(), n = bat.fm;
#ifdef PLAT_HOST
    if (getenv("SIDECAR_FM_BATT"))
        raw = atoi(getenv("SIDECAR_FM_BATT"));
#endif
    if (raw <= 0)
        return -1;
    if (n < 0)
        return (raw >= AT[0]) + (raw >= AT[1]) + (raw >= AT[2]);
    while (n < 3 && raw >= AT[n] + 4)
        n++;
    while (n > 0 && raw < AT[n - 1] - 4)
        n--;
    return n;
}
static int bat_sq_low(void) { return set.alert && bat.sq >= 0 && bat.sq <= (int32_t)set.alert && bat.dir <= 0; }
static int bat_fm_low(void) { return bat.fm >= 0 && bat.fm <= 1; }

static void bat_run(uint32_t now)
{
    int32_t n;
    if (now - bat.t < 500u)
        return;
    bat.t = now;
    n = bat_bars();
    if (n != bat.fm) {
        bat.fm = (int8_t)n;
        redraw();
    }
    if (ui.msg_until || bt_on())         /* one message at a time */
        return;
    if (!bat_sq_low()) {
        if (bat.sq > (int32_t)set.alert + 3 || bat.dir > 0)
            bat.sq_said = 0;             /* well above it: ready for the next time */
    } else if (!bat.sq_said) {
        char b[8];
        bat.sq_said = 1;
        int_text(bat.sq, b);
        text_cat(b, "%");
        app_say("SEQTRAK BATTERY", b);
        ui.msg_until = now + 3000u;
        return;
    }
    if (!bat_fm_low() || !set.alert) {
        if (bat.fm > 1)
            bat.fm_said = 0;
    } else if (!bat.fm_said) {
        bat.fm_said = 1;
        app_say("FM-1 BATTERY", "LOW");
        ui.msg_until = now + 3000u;
    }
}
/* for the Batteries page */
static void bat_left_text(char *b)
{
    int32_t m;
    char x[12];
    b[0] = 0;
    if (!linked() || bat.sq < 0) {
        text_cat(b, !linked() ? "Not connected" : "Not read yet");
        return;
    }
    if (bat.dir > 0) {
        text_cat(b, bat.sq >= 100 ? "Full" : "Charging");
        return;
    }
    m = bat_left(plat_ms());
    if (m < 0) {
        text_cat(b, "Measuring the time left");
        return;
    }
    m = m >= 60 ? (m + 5) / 10 * 10 : (m + 2) / 5 * 5;                 /* it is only an estimate */
    if (m < 5) {
        text_cat(b, "Nearly empty");
        return;
    }
    text_cat(b, "About ");
    if (m >= 60) {
        int_text(m / 60, x);
        text_cat(b, x);
        text_cat(b, " h ");
        m %= 60;
    }
    if (m) {
        int_text(m, x);
        text_cat(b, x);
        text_cat(b, " min ");
    }
    text_cat(b, "left");
}
static const char *bat_head(void) { return !link_up() ? "SEQTRAK not connected" : lk == L_BT ? "Connected by Bluetooth" : "Connected by USB-C cable"; }
