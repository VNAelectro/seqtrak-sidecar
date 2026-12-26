/* SPDX-License-Identifier: MPL-2.0 */
/* The boot animation, about three seconds, in the theme chosen on GLO's Display and keys page: SEQTRAK, then the FM-1 docks under it and
 * SIDECAR lights up on it, then HOME's activity bars start, with the author and the version. The FM-1 already works
 * meanwhile, and touching anything ends it. */
#include "logo.h"
#define BOOT_SEQ 200                     /* ms: SEQTRAK is written from here */
#define BOOT_DOCK 750                    /* the panel slides in */
#define BOOT_CAR 1200                    /* SIDECAR is written */
#define BOOT_BARS 1800                   /* the bars rise */
#define BOOT_OUT 3150                    /* the page closes */
#define BOOT_END 3350                    /* then HOME */
#define SEQ_Y 7                          /* where things are */
#define PAN_Y 49
#define BAR_Y 160
#define BAR_H 24
static struct { uint32_t t0, bars_t; uint8_t on, foot, step; } bt;

/* a 4-bit mask, h rows, in a colour at x, y; only left of an edge (sweep, in the logo's pixels) */
static void boot_mask(const uint8_t *m, int32_t h, int32_t x, int32_t y, uint32_t c, int32_t sweep)
{
    int32_t i, j;
    uint32_t r = c >> 11, g = c >> 5 & 63u, b = c & 31u;
    for (j = 0; j < h; j++) {
        int32_t end = sweep;
        if (end > LOGO_W)
            end = LOGO_W;
        for (i = 0; i < end; i++) {
            uint32_t a = m[(j * LOGO_W + i) >> 1] >> ((i & 1) * 4) & 15u, d;
            uint16_t *p;
            if (!a || x + i < 0 || x + i >= (int32_t)cv_w || y + j >= (int32_t)cv_h)
                continue;
            p = &cv_px[(uint32_t)(y + j) * cv_w + (uint32_t)(x + i)];
            d = swap16(*p);
            *p = swap16(((d >> 11) * (15u - a) + r * a + 7u) / 15u << 11 | ((d >> 5 & 63u) * (15u - a) + g * a + 7u) / 15u << 5 |
                        ((d & 31u) * (15u - a) + b * a + 7u) / 15u);
        }
    }
}

static void boot_start(void)
{
    bt.t0 = plat_ms();
    bt.on = 1;
    bt.foot = 0;
    bt.step = 0;
    bt.bars_t = 0;
}

static void boot_draw(void)
{
    static const uint8_t TOP[NT] = {24, 16, 13, 18, 11, 8, 14, 21, 17, 12, 19};
    uint32_t now = plat_ms();
    int32_t t = (int32_t)(now - bt.t0), i, x, foot;
    if (t >= BOOT_END) {
        bt.on = 0;
        redraw();
        return;
    }
    if (t < BOOT_SEQ) {                  /* the page opens from the middle of the black splash */
        i = clamp(t * 124 / BOOT_SEQ, 1, 120);
        lcd_fill(0, (uint32_t)(120 - i), 240, (uint32_t)(2 * i), BG);
        return;
    }
    if (!bt.step) {
        bt.step = 1;
        lcd_fill(0, 0, 240, 240, BG);
    }
    if (t >= BOOT_OUT) {                 /* and closes on HOME */
        i = clamp((t - BOOT_OUT) * 124 / (BOOT_END - BOOT_OUT), 1, 120);
        lcd_fill(0, 0, 240, (uint32_t)i, BAR);
        lcd_fill(0, (uint32_t)(240 - i), 240, (uint32_t)i, BAR);
        return;
    }
    if (t < BOOT_DOCK || bt.step == 1) { /* 1. SEQTRAK, from left to right */
        cv_begin(240, SEQ_H, BG);
        boot_mask(LOGO_SEQ, SEQ_H, 8, 0, TX, (t - BOOT_SEQ) / 2);
        cv_blit(0, SEQ_Y);
        if (t >= BOOT_DOCK)
            bt.step = 2;
    }
    if (t >= BOOT_DOCK && bt.step < 3) { /* 2. the panel slides in from the right and docks, then SIDECAR lights up on it */
        uint16_t c = set.theme ? GROOVE : BAR;
        i = clamp(BOOT_DOCK + 400 - t, 0, 400);
        x = 8 + i * i / 640;             /* 250 px away, slowing down */
        cv_begin(240, LOGO_H, BG);
        boot_mask(LOGO_PANEL, LOGO_H, x, 0, c, LOGO_W);
        if (t > BOOT_CAR) {
            boot_mask(LOGO_EDGE, LOGO_H, x, 0, c, (t - BOOT_CAR) * 2 / 5);
            boot_mask(LOGO_WORD, LOGO_H, x, 0, ORANGE, (t - BOOT_CAR) * 2 / 5);
        }
        cv_blit(0, PAN_Y);
        if (t >= BOOT_BARS)
            bt.step = 3;
    }
    if (t >= BOOT_BARS && now - bt.bars_t >= ACT_MS) {       /* 3. the bars of HOME, the active track's in orange */
        bt.bars_t = now;
        cv_begin(240, BAR_H, BG);
        for (i = 0; i < NT; i++) {
            float u = fm_clampf((float)(t - BOOT_BARS - i * 45) / 260.0f, 0.0f, 1.0f);
            int32_t h = (int32_t)((float)TOP[i] * u * (2.0f - u) * (0.78f + 0.22f * fm_sinf((float)t * 0.011f + (float)(i * i))));
            x = HX + i * HW + 6;
            pill(x, 0, 9, BAR_H, GROOVE);
            if (h > 0)
                pill(x, BAR_H - h, 9, h, i == (int32_t)ui.trk ? ORANGE : MARK);
        }
        cv_blit(0, BAR_Y);
    }
    foot = (t >= BOOT_BARS + 150) + (t >= BOOT_BARS + 350);  /* 4. the author, then the version */
    if (foot != bt.foot) {
        bt.foot = (uint8_t)foot;
        cv_begin(240, 48, BG);
        text_mid(0, 0, 240, &FONT_B, "by VNA", TX);
        if (foot > 1)
            text_mid(0, 23, 240, &FONT_S, "v" SIDECAR_VERSION, TX2);
        cv_blit(0, 191);
    }
}
void app_splash(void) { lcd_fill(0, 0, 240, 240, 0); }       /* black: the theme is not read yet when the FM-1 shows this */
