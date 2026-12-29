/* SPDX-License-Identifier: MPL-2.0 */
/* The screens, 240 x 240: the track (colour band), the sound, the page and its dots, a drawing, the four knobs.
 * Three bands sent one after the other: 0..75, 76..175, 176..239. */
/* Two themes, chosen on GLO's Display page (THEMES). One accent, orange, for what is active or being set; the rest is greys. */
typedef struct {
    uint16_t bg, bg2, bar, tx, tx2, mark, rule, groove, kw, kb;
} theme_t;
static const theme_t THEMES[2] = {
    /* the background, the knobs' strip, the top bar, text, small text, curves and handles, rules, grooves, the piano's keys */
    {RGB(206, 210, 214), RGB(188, 193, 198), RGB(38, 41, 45), RGB(38, 41, 45), RGB(74, 80, 87), RGB(38, 41, 45), RGB(166, 172, 178),
     RGB(165, 174, 181), RGB(242, 244, 246), RGB(38, 41, 45)},
    {RGB(0, 0, 0), RGB(24, 27, 30), RGB(34, 38, 42), RGB(242, 244, 246), RGB(172, 180, 188), RGB(206, 212, 218), RGB(66, 73, 80),
     RGB(50, 56, 62), RGB(206, 212, 218), RGB(34, 38, 42)},
};
#define TH (&THEMES[set.theme])
#define BG (TH->bg)
#define BG2 (TH->bg2)
#define BAR (TH->bar)
#define TX (TH->tx)
#define TX2 (TH->tx2)
#define MARK (TH->mark)
#define RULE (TH->rule)
#define GROOVE (TH->groove)
#define ORANGE RGB(240, 104, 56)
#define INK RGB(11, 12, 14)              /* text on orange */
#define ONBAR RGB(242, 244, 246)         /* text on the top bar */
#define GX 8                             /* the drawing: 224 x 88 from (8, 4) in its band */
#define GY 4

static void thick(int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint16_t c)
{
    cv_line(x0, y0, x1, y1, c);
    cv_line(x0, y0 + 1, x1, y1 + 1, c);
    cv_line(x0 + 1, y0, x1 + 1, y1, c);
}
static void pill(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t c)      /* a bar with its corners taken off */
{
    if (h < 3) {
        cv_rect(x + 1, y, w - 2, h, c);
        return;
    }
    cv_rect(x + 1, y, w - 2, 1, c);
    cv_rect(x, y + 1, w, h - 2, c);
    cv_rect(x + 1, y + h - 1, w - 2, 1, c);
}
static void dot(int32_t x, int32_t y)    /* what a knob moves on a curve */
{
    pill(x - 3, y - 3, 8, 8, ORANGE);
}
static void text_mid(int32_t x, int32_t y, int32_t w, const felucca_font_t *f, const char *s, uint16_t c)
{
    cv_text(x + (w - text_w(f, s)) / 2, y, f, s, c);
}
static uint32_t fx_count(uint32_t p)     /* how many effects go there */
{
    uint32_t i, n = 0;
    for (i = 2; i < NFX; i++)
        n += (FXL[i].slots & fx_bit(p)) != 0;
    return n;
}
static float unit(uint32_t p, uint32_t t)              /* where a value sits, 0..1 */
{
    int32_t lo = p_min(p, t), w = p_max(p, t) - lo;
    if (p == P_TYPE)                     /* Drum, Kit, Synth */
        return type_of(t) == 3u ? 0.5f : type_of(t) == 2u ? 1.0f : 0.0f;
    if (is_fx(p) && !fx_nth(p)) {        /* a type: its place among those that go there */
        lo = 0;
        w = (int32_t)fx_count(p);
        return fx_bypassed(p) ? 0.0f : (float)fx_place(p, t) / (float)w;
    }
    return w > 0 ? (float)(get(p, t) - lo) / (float)w : 0.0f;
}
static uint32_t noise8(uint32_t i)
{
    i = i * 2654435761u + 12345u;
    i ^= i >> 13;
    i *= 1274126177u;
    return i >> 24;
}

/* a low-pass (or high-pass) filter: x0..x0+w */
static void g_filter(int32_t x0, int32_t w, int32_t y, int32_t h, float c, float q, int hp)
{
    int32_t i, py = 0;
    for (i = 0; i <= w; i += 2) {
        float x = ((float)i / (float)w - c) * (hp ? -9.0f : 9.0f), v;
        int32_t yy;
        v = 0.36f - fm_exp2f(-x * x * 2.3f) * q * 0.32f + (x > 0 ? fm_minf(0.6f, x * x * 0.06f) : 0.0f);
        yy = y + (int32_t)(v * (float)h);
        if (i)
            thick(x0 + i - 2, py, x0 + i, yy, MARK);
        py = yy;
    }
    dot(x0 + (int32_t)(c * (float)w), y + (int32_t)((0.36f - q * 0.32f) * (float)h));     /* the cutoff */
}
static void g_env(uint32_t t, int32_t reso)
{
    int32_t x1 = GX + 4 + get(P_ATT, t) * 40 / 127, x2 = x1 + 10 + get(P_DEC, t) * 50 / 127;
    thick(GX + 4, GY + 82, x1, GY + 10, MARK);
    thick(x1, GY + 10, x2, GY + 82, MARK);
    dot(x1, GY + 10);
    dot(x2, GY + 82);
    cv_rect(GX, GY + 86, 106, 1, RULE);
    cv_rect(GX + 118, GY + 86, 106, 1, RULE);
    g_filter(GX + 120, 102, GY, 86, 0.1f + unit(P_CUT, t) * 0.85f, (float)reso / 127.0f, 0);
}

static void g_eq(uint32_t t)
{
    int32_t i, py = 0;
    cv_rect(GX, GY + 44, 224, 1, RULE);
    for (i = 0; i <= 224; i += 4) {
        float u = (float)i / 224.0f;
        float y = 44.0f - (float)(get(P_EQL, t) - 64) * 1.5f / (1.0f + fm_exp2f((u - 0.28f) * 32.0f)) -
                  (float)(get(P_EQH, t) - 64) * 1.5f / (1.0f + fm_exp2f((0.72f - u) * 32.0f));
        if (i)
            thick(GX + i - 4, GY + py, GX + i, GY + (int32_t)y, MARK);
        py = (int32_t)y;
        if (i == 24 || i == 200)
            dot(GX + i, GY + py);
    }
}

static void g_lfo(uint32_t t)
{
    int32_t i, py = 0;
    float len = LFO_BEATS[get(P_LSPEED, t)], amp = 5.0f + 34.0f * (float)get(P_LDEPTH, t) / 100.0f;
    static const uint8_t CYC[] = {1, 1, 2, 2, 3, 4, 6};
    cv_rect(GX, GY + 44, 224, 1, RULE);
    for (i = 0; i <= 224; i += 2) {
        int32_t y = 44 - (int32_t)(lfo_wave((uint32_t)get(P_LWAVE, t), (float)i / 224.0f * len * (float)CYC[get(P_LSPEED, t)], len) * amp);
        if (i)
            thick(GX + i - 2, GY + py, GX + i, GY + y, MARK);
        py = y;
    }
}

static void g_dlfo(uint32_t t)           /* the DX's own LFO; its speed on screen is indicative */
{
    int32_t i, py = 0;
    float amp = 5.0f + 34.0f * (float)get(P_DLP, t) / 127.0f, cyc = 1.0f + (float)get(P_DLS, t) / 21.0f;
    int32_t x0 = get(P_DLD, t) * 90 / 127;
    uint32_t w = (uint32_t)get(P_DLW, t);
    cv_rect(GX, GY + 44, 224, 1, RULE);
    for (i = 0; i <= 224; i += 2) {
        float a = i < x0 ? (float)i / (float)x0 : 1.0f, b = (float)i / 224.0f * cyc, ph = b - fm_floorf(b), s;
        uint32_t c = (uint32_t)b;
        switch (w) {
        case 0: s = fm_sinf(ph * 6.2831853f); break;
        case 1: s = 1.0f - 4.0f * fm_fabsf(ph - 0.5f); break;
        case 2: s = 2.0f * ph - 1.0f; break;
        case 3: s = 1.0f - 2.0f * ph; break;
        case 4: s = ph < 0.5f ? 1.0f : -1.0f; break;
        case 5: s = (float)noise8(((uint32_t)(b * 8.0f) & 7u) + 3u) / 127.5f - 1.0f; break;     /* eight steps, repeated */
        default: s = (float)noise8(c * 8u + (uint32_t)(ph * 8.0f)) / 127.5f - 1.0f; break;
        }
        s *= amp * a;
        if (i)
            thick(GX + i - 2, GY + py, GX + i, GY + 44 - (int32_t)s, MARK);
        py = 44 - (int32_t)s;
    }
    if (x0 > 4)
        dot(GX + x0, GY + 44);
}
/* four rates and four levels: from level 4 to 1, 2 and 3, held there, then back to 4 when the key is let go */
static void g_eg4(uint32_t t, uint32_t r, uint32_t l)
{
    int32_t i, x = GX + 4, y, px, py, mid = PRM[l].min != 0, top = GY + 6, h = 74;
#define EG_Y(k) (top + h - (int32_t)(unit(l + (k), t) * (float)h))
    if (mid)
        cv_rect(GX, top + h / 2, 224, 1, RULE);
    else
        cv_rect(GX, GY + 86, 224, 1, RULE);
    px = x;
    py = EG_Y(3);
    for (i = 0; i < 4; i++) {
        if (i == 3) {                    /* the key is held */
            thick(px, py, px + 26, py, MARK);
            px += 26;
        }
        x = px + 3 + (127 - get(r + (uint32_t)i, t)) * 42 / 127;
        y = EG_Y((uint32_t)i);
        thick(px, py, x, y, MARK);
        dot(x, y);
        px = x;
        py = y;
    }
#undef EG_Y
}

static void g_voice(uint32_t t)
{
    static const uint8_t N[3][6][3] = {{{0, 60, 70}, {74, 40, 66}, {144, 22, 76}},
                                       {{0, 60, 120}, {40, 40, 130}, {90, 22, 132}},
                                       {{0, 60, 100}, {0, 40, 100}, {0, 20, 100}, {116, 52, 104}, {116, 32, 104}, {116, 12, 104}}};
    uint32_t i, m = (uint32_t)get(P_MODE, t);
    for (i = 0; i < 6u; i++)
        if (N[m][i][2])
            cv_rect(GX + N[m][i][0], GY + N[m][i][1], N[m][i][2], 12, ORANGE);
    if (m == 0 && get(P_GLIDE, t)) {
        thick(GX + 60, GY + 66, GX + 82, GY + 46, TX);
        thick(GX + 130, GY + 46, GX + 152, GY + 28, TX);
    }
}

/* HOME, Track setup: the five types, this track's lit, those a drum track can take framed; then the voice */
static void g_setup(uint32_t t)
{
    static const uint8_t *const ORD = TY_ORD, W[5] = {42, 34, 46, 34, 58};
    static const uint8_t N[3][3][3] = {{{8, 30, 18}, {27, 18, 18}, {46, 24, 18}},
                                       {{8, 30, 36}, {20, 20, 38}, {34, 10, 30}},
                                       {{12, 30, 48}, {12, 20, 48}, {12, 10, 48}}};
    uint32_t i, k, y = type_of(t), m = (uint32_t)get(P_MODE, t);
    int32_t x = 5;
    for (i = 0; i < 5u; x += W[i++] + 4) {
        int on = ORD[i] == y;
        if (ty.pick && ty.trk == t && ORD[i] == ty.pick) {     /* proposed: dark */
            pill(x, 5, W[i], 18, TX);
            text_mid(x, 6, W[i], &FONT_XS, N_TYPE[ORD[i] - 1u], BG);
            continue;
        }
        if (on || (TRK[t].type == T_DRUM && i < 3u))
            pill(x, 5, W[i], 18, on ? ORANGE : GROOVE);
        text_mid(x, 6, W[i], &FONT_XS, N_TYPE[ORD[i] - 1u], on ? INK : TRK[t].type == T_DRUM && i < 3u ? TX : TX2);
    }
    for (i = 0; i < 3u; i++) {
        int on = is_known(P_MODE, t) && i == m;
        x = 5 + (int32_t)i * 78;
        if (on)
            cv_rect(x, 31, 74, 66, BG2);
        for (k = 0; k < 3u; k++)
            cv_rect(x + N[i][k][0], 31 + N[i][k][1], N[i][k][2], 7, on ? ORANGE : GROOVE);
        text_mid(x, 78, 74, &FONT_XS, N_MODE[i], on ? TX : TX2);
    }
}

/* the twelve DX algorithms, as the SEQTRAK app shows them. Per operator: its column (0: heard), its height in the drawing, and the
 * operators it modulates (one bit each) */
static const uint8_t ALG[12][4][3] = {
    {{0, 44, 0}, {1, 44, 1}, {2, 44, 2}, {3, 44, 4}},          /* 4 > 3 > 2 > 1 */
    {{0, 44, 0}, {1, 44, 1}, {2, 60, 2}, {2, 28, 2}},          /* 3 + 4 > 2 > 1 */
    {{0, 44, 0}, {1, 28, 1}, {2, 28, 2}, {1, 60, 1}},          /* 3 > 2 > 1, 4 > 1 */
    {{0, 44, 0}, {1, 28, 1}, {1, 60, 1}, {2, 44, 6}},          /* 4 > 2 and 3 > 1 */
    {{0, 44, 0}, {1, 14, 1}, {1, 44, 1}, {1, 74, 1}},          /* 2 + 3 + 4 > 1 */
    {{0, 28, 0}, {0, 60, 0}, {1, 60, 2}, {2, 60, 4}},          /* 1, 4 > 3 > 2 */
    {{0, 28, 0}, {0, 60, 0}, {1, 44, 3}, {2, 44, 4}},          /* 4 > 3 > 1 and 2 */
    {{0, 28, 0}, {1, 28, 1}, {0, 60, 0}, {1, 60, 4}},          /* 2 > 1, 4 > 3 */
    {{0, 14, 0}, {0, 44, 0}, {0, 74, 0}, {1, 44, 7}},          /* 4 > 1, 2 and 3 */
    {{0, 14, 0}, {0, 44, 0}, {0, 74, 0}, {1, 59, 6}},          /* 1, 4 > 2 and 3 */
    {{0, 14, 0}, {0, 44, 0}, {0, 74, 0}, {1, 74, 4}},          /* 1, 2, 4 > 3 */
    {{0, 11, 0}, {0, 33, 0}, {0, 55, 0}, {0, 77, 0}},          /* 1, 2, 3, 4 */
};
static void disc(int32_t x, int32_t y, uint16_t c)             /* 20 across */
{
    static const uint8_t W[10] = {3, 5, 6, 7, 8, 9, 9, 10, 10, 10};
    int32_t i;
    for (i = 0; i < 10; i++) {
        cv_rect(x + 10 - W[i], y + i, 2 * W[i], 1, c);
        cv_rect(x + 10 - W[i], y + 19 - i, 2 * W[i], 1, c);
    }
}
/* squares are heard, discs modulate what is on their left. sel: the operator being edited in orange, 0: all of them */
static void g_algo(uint32_t t, uint32_t sel)
{
    const uint8_t (*a)[3] = ALG[get(P_ALGO, t)];
    int32_t i, j, last = 0, x0;
    char b[4];
    if (!is_known(P_ALGO, t)) {
        cv_text(GX, GY + 36, &FONT_XS, "Algorithm not read", TX2);
        return;
    }
    for (i = 0; i < 4; i++)
        if (a[i][0] > last)
            last = a[i][0];
    x0 = GX + (3 - last) * 17;
    for (i = 0; i < 4; i++)              /* the lines first */
        for (j = 0; j < 4; j++)
            if (a[i][2] >> j & 1u) {
                int32_t xa = x0 + a[j][0] * 34 + 20, xb = x0 + a[i][0] * 34, xm = xb - 7, ya = GY + a[j][1], yb = GY + a[i][1];
                cv_rect(xa, ya, xm - xa + 1, 1, MARK);
                cv_rect(xm, ya < yb ? ya : yb, 1, (ya < yb ? yb - ya : ya - yb) + 1, MARK);
                cv_rect(xm, yb, xb - xm, 1, MARK);
            }
    for (i = 0; i < 4; i++) {
        int32_t x = x0 + a[i][0] * 34, y = GY + a[i][1] - 10, on = !sel || (int32_t)sel == i + 1;
        if (a[i][0])
            disc(x, y, on ? ORANGE : MARK);
        else
            pill(x, y, 20, 20, on ? ORANGE : MARK);
        int_text(i + 1, b);
        text_mid(x, y + 2, 20, &FONT_S, b, on ? INK : BG);
    }
}
#define WX (GX + 140)                    /* beside it, a wave these settings give (indicative), 84 across */
static void g_fm(uint32_t t)
{
    int32_t i, py = 0, r = 1 + get(P_MODF, t) * 6 / 127;
    float m = (float)get(P_MODL, t) / 42.0f, fb = (float)get(P_FB, t) / 127.0f;
    g_algo(t, 0);
    for (i = 0; i <= 84; i += 2) {
        float x = (float)i / 84.0f * 6.2832f, s = fm_sinf(x * (float)r);
        int32_t y = 44 - (int32_t)(34.0f * fm_sinf(x + m * fm_sinf(x * (float)r + fb * 2.0f * s)));
        if (i)
            thick(WX + i - 2, GY + py, WX + i, GY + y, MARK);
        py = y;
    }
}
static void g_op(uint32_t t)             /* one operator: where it is, and its own wave: output, feedback, coarse and fine */
{
    int32_t i, py = 0;
    float amp = 2.0f + 34.0f * (float)get(P_OLV, t) / 127.0f, fb = (float)get(P_OFB, t) / 127.0f * 1.2f;
    float cyc = get(P_OFM, t) ? 2.0f : fm_minf((get(P_OFC, t) ? (float)get(P_OFC, t) : 0.5f) + (float)get(P_OFF, t) * 0.01f, 12.0f);
    g_algo(t, dx_op);
    cv_rect(WX, GY + 44, 84, 1, RULE);
    for (i = 0; i <= 84; i++) {
        float x = (float)i / 84.0f * 6.2832f * cyc;
        int32_t y = 44 - (int32_t)(amp * fm_sinf(x + fb * fm_sinf(get(P_OFT, t) ? 2.0f * x : x)));
        if (i)
            thick(WX + i - 1, GY + py, WX + i, GY + y, MARK);
        py = y;
    }
}

static void g_smp(uint32_t t)
{
    int32_t i, s = get(P_START, t), e = get(P_END, t), l = get(P_LLEN, t);
    if (e < s) {
        i = s;
        s = e;
        e = i;
    }
    if (!smp_len) {
        cv_text(GX, GY + 30, &FONT_S, smp_empty ? "No sample here" : "Reading the sample...", TX2);
        return;
    }
    for (i = 0; i < 56; i++) {           /* a drawing, not the real waveform: the SEQTRAK does not send it */
        int32_t h = 8 + (int32_t)(noise8((uint32_t)i) * (uint32_t)(28 - i % 28) / 110u), u = i * 100 / 56;
        cv_rect(GX + i * 4, GY + 44 - h / 2, 3, h, u >= s && u <= e ? ORANGE : GROOVE);
    }
    cv_rect(GX + s * 222 / 100, GY, 2, 88, TX);
    cv_rect(GX + e * 222 / 100, GY, 2, 88, TX);
    if (get(P_LOOP, t))
        cv_rect(GX + (e > l ? (e - l) * 222 / 100 : 0), GY + 84, (e > l ? l : e) * 222 / 100, 3, TX2);
}

static void g_peg(uint32_t t)
{
    int32_t x = GX + 10 + get(P_PAT, t) * 80 / 127, x2 = x + 40 + get(P_PDT, t) * 80 / 127;
    cv_rect(GX, GY + 44, 224, 1, RULE);
    thick(GX + 2, GY + 44 - get(P_PAL, t) * 40 / 128, x, GY + 44, MARK);
    thick(x, GY + 44, x + 30, GY + 44, MARK);
    thick(x + 30, GY + 44, x2, GY + 44 - get(P_PDL, t) * 40 / 128, MARK);
    dot(GX + 4, GY + 44 - get(P_PAL, t) * 40 / 128);
    dot(x, GY + 44);
    dot(x2, GY + 44 - get(P_PDL, t) * 40 / 128);
}

static void slider(int32_t x, int32_t y, int32_t w, uint32_t p, uint32_t t)  /* 4 high, its handle 8 */
{
    pill(x, y, w, 4, GROOVE);
    if (is_known(p, t)) {
        int32_t v = (int32_t)(unit(p, t) * (float)(w - 6));
        cv_rect(x, y, v, 4, ORANGE);
        pill(x + v, y - 2, 6, 8, ORANGE);
    }
}
static void g_bars(const page_t *pg, uint32_t t)
{
    uint32_t i;
    for (i = 0; i < 4u; i++) {
        uint32_t p = pg->k[i];
        char v[24];
        if (p == P_NIL)
            continue;
        int32_t y = GY + (int32_t)i * 23;
        value_text(p, t, v, 1);
        cv_text(GX, y, &FONT_XS, PRM[p].lab, TX2);
        cv_text(GX + 224 - text_w(&FONT_XS, v), y, &FONT_XS, v, TX);
        slider(GX, y + 16, 224, p, t);
    }
}

static void g_fx(uint32_t p, uint32_t t)
{
    const fx_t *f = fx_of(p, t);
    int32_t i, a = fx_get7(p + 1u, t), b = fx_get7(p + 2u, t), c = fx_get7(p + 3u, t), y0 = GY + 88, py = 0;
    if (!is_known(p, t)) {
        cv_text(GX, GY + 14, &FONT_M, "Not read yet", TX);
        return;
    }
    if (get(p, t) > 1)
        cv_text(GX, GY, &FONT_XS, N_CAT[f->cat], TX2);
    if (fx_bypassed(p)) {
        cv_text(GX + 224 - text_w(&FONT_XS, "SWITCHED OFF"), GY, &FONT_XS, "SWITCHED OFF", TX2);
        cv_text(GX, GY + 14, &FONT_M, f->name, TX2);
        cv_text(GX, GY + 50, &FONT_XS, "Turn KNOB1 right to switch it on", TX2);
        return;
    }
    cv_text(GX, GY + 14, &FONT_M, f->name, TX);
    if (get(p, t) <= 1)
        return;
    switch (f->cat) {
    case C_FLT: g_filter(GX, 222, GY + 40, 50, 0.08f + (float)a / 150.0f, (float)b / 127.0f, f->p[2].fmt == FF_FILT && is_known(p + 3u, t) && get(p + 3u, t) == 3); break;
    case C_REV: case C_SRV:
        for (i = 0; i < 44; i++) {
            int32_t h = 2 + (int32_t)(36.0f * fm_exp2f(-(float)i / (5.0f + (float)(f->cat == C_SRV ? a : b) / 5.0f)) *
                                      (0.5f + (float)noise8((uint32_t)i) / 512.0f));
            cv_rect(GX + i * 5, y0 - h, 3, h, MARK);
        }
        break;
    case C_DLY: case C_SDL: {
        int32_t tm = f->cat == C_SDL ? a : b, fb = f->cat == C_SDL ? b : c, step = 12 + tm * 28 / 127;
        float h = 36.0f;
        for (i = 0; i * step < 212 && h > 1.5f; i++, h *= 0.35f + (float)fb / 220.0f)
            cv_rect(GX + i * step, y0 - (int32_t)h, 8, (int32_t)h, i ? MARK : ORANGE);
        break;
    }
    case C_CMP: {
        int32_t x = 60 + b * 80 / 127, y1 = y0 - (x - 50) * 2 / 5;
        cv_line(GX + 50, y0, GX + 170, y0 - 48, RULE);
        thick(GX + 50, y0, GX + x, y1, MARK);
        thick(GX + x, y1, GX + 170, y1 - (170 - x) * (150 - a) / 375, MARK);
        dot(GX + x, y1);
        break;
    }
    case C_DST: case C_MOD:
        for (i = 0; i <= 224; i += 2) {
            float s = f->cat == C_DST ? (1.0f + (float)b / 32.0f) * fm_sinf((float)i * 0.084f)
                                      : (float)a / 127.0f * fm_sinf((float)i * 0.028f * (1.0f + (float)b / 21.0f));
            int32_t y = y0 - 20 - (int32_t)(18.0f * fm_clampf(s, -1.0f, 1.0f));
            if (i)
                thick(GX + i - 2, py, GX + i, y, MARK);
            py = y;
        }
        break;
    default:
        for (i = 0; i < 16; i++) {
            int32_t h = 36 - (i % 4) * 6;
            cv_rect(GX + i * 14, y0 - h, 4 + b * 7 / 127, h, i % 4 <= a * 3 / 127 ? ORANGE : GROOVE);
        }
        break;
    }
}

static void g_arp(uint32_t t)
{
    /* the steps, four notes 0..3 (0..7 over two octaves), 9: all together */
    static const char *const S[] = {"", "0123", "01234567", "3210", "76543210", "2031133", "6147033", "012321", "01234567654321",
                                    "01233210", "0123456776543210", "020301", "9", "9 9 ", "9  9  9 ", "1302"};
    uint32_t ty = (uint32_t)get(P_ARP, t), n = 0, i, j;
    int32_t gate = 3 + get(P_AGATE, t) * 9 / 127;
    char b[12] = "ARP ";
    if (!is_known(P_ARP, t)) {
        cv_text(GX, GY + 14, &FONT_M, "Unknown type", TX);
        return;
    }
    int_text((int32_t)ty, b + 4);
    cv_text(GX, GY, &FONT_XS, b, TX2);
    cv_text(GX, GY + 14, &FONT_M, N_ARP[ty], TX);
    while (S[ty][n])
        n++;
    for (i = 0; n && i < 16u; i++) {
        char c = S[ty][i % n];
        int two = n >= 7u && ty != 9u;
        for (j = 0; j < 8u; j++)
            if (c != ' ' && (c == '9' ? j < 4u : j == (uint32_t)(c - '0')))
                cv_rect(GX + 2 + (int32_t)i * 14, GY + 82 - (int32_t)j * (two ? 5 : 11), gate, two ? 4 : 7, ORANGE);
    }
}

static void g_pat(uint32_t t)
{
    int32_t i, p = get(P_PATT, t), n = get(P_BARS, t);
    char b[8];
    for (i = 0; i < 6; i++) {
        cv_rect(GX + i * 38, GY, 34, 40, i == p ? ORANGE : GROOVE);
        int_text(i + 1, b);
        text_mid(GX + i * 38, GY + 8, 34, &FONT_M, b, i == p ? INK : TX);
    }
    for (i = 0; i < 16; i++)             /* the length: one step per box, or eight steps per box above 16 */
        cv_rect(GX + 2 + i * 14, GY + 58, 10, 22, i < (n > 16 ? (n + 7) / 8 : n) ? ORANGE : GROOVE);
}

static void g_key(void)
{
    static const uint8_t W[7] = {0, 2, 4, 5, 7, 9, 11}, B[5][2] = {{1, 0}, {3, 1}, {6, 3}, {8, 4}, {10, 5}};
    int32_t i, k = get(P_KEY, 0);
    for (i = 0; i < 7; i++)
        cv_rect(GX + 8 + i * 30, GY + 2, 27, 84, W[i] == k ? ORANGE : TH->kw);
    for (i = 0; i < 5; i++) {
        cv_rect(GX + 25 + B[i][1] * 30, GY + 2, 23, 52, BG);
        cv_rect(GX + 27 + B[i][1] * 30, GY + 2, 19, 50, B[i][0] == k ? ORANGE : TH->kb);
    }
}

static void g_bpm(void)                  /* the project, a folder with its number, and its tempo */
{
    int32_t x = GX + 2, y = GY + 1;
    char b[16];
    cv_rect(x, y, 34, 3, MARK);
    thick(x + 33, y, x + 42, y + 10, MARK);
    thick(x + 32, y + 1, x + 41, y + 11, MARK);
    cv_rect(x + 41, y + 10, 41, 3, MARK);
    cv_rect(x + 79, y + 10, 3, 49, MARK);
    cv_rect(x, y + 57, 82, 3, MARK);
    cv_rect(x, y, 3, 60, MARK);
    value_text(P_PROJ, 0, b, 1);
    text_mid(x, y + 19, 82, &FONT_L, b, TX);
    value_text(P_TEMPO, 0, b, 1);
    text_cat(b, " BPM");
    cv_text(GX + 102, y + 19, &FONT_L, b, TX);
    cv_text(GX, GY + 74, &FONT_XS, "Hold GLO: load the chosen project", TX2);
}

static void g_snap(void)
{
    int32_t i, m = get(P_MEM, 0);
    uint32_t t, k;
    for (i = 0; i < 4; i++) {
        uint32_t full = 0;
        for (t = 0; t < NT; t++)
            for (k = 0; k < NSNAP; k++)
                full |= set.snap[i][t][k] != SNAP_NONE;
        cv_rect(GX + i * 57, GY, 53, 40, i == m ? ORANGE : GROOVE);
        text_mid(GX + i * 57, GY + 2, 53, &FONT_B, N_MEM[i], i == m ? INK : TX);
        text_mid(GX + i * 57, GY + 21, 53, &FONT_XS, full ? "full" : "empty", i == m ? INK : TX);
    }
    cv_text(GX, GY + 46, &FONT_XS, "Hold SAVE: store here", TX2);
    slider(GX, GY + 72, 224, P_MORPH, 0);
}

static void sound_text(uint32_t t, char *b)            /* the second line: the sound's name */
{
    char x[12];
    b[0] = 0;
    if (!linked()) {
        text_cat(b, "SEQTRAK not connected");
    } else if (t == SMP_TRK) {           /* SAMPLER: the sample being edited, and its name */
        int_text(set.pad, x);
        text_cat(b, smp_name[set.pad - 1u][0] ? "" : "Sample ");
        text_cat(b, x);
        text_cat(b, smp_name[set.pad - 1u][0] ? ": " : "");
        text_cat(b, smp_name[set.pad - 1u]);
    } else if (is_kit(t) && t == ui.trk) {             /* a kit: the one being edited */
        kit_text(b);
    } else if (ui.name[t][0]) {
        text_cat(b, ui.name[t]);
    } else if (is_user(set.snd[t])) {    /* being called: it may be empty */
        if (us.on && us.t == t && !us_known(us.k)) {
            text_cat(b, "Looking for user sounds");
        } else {
            text_cat(b, "User ");
            int_text((int32_t)us_count(set.snd[t] - USER0 + 1u, us_type(t)), x);
            text_cat(b, x);
        }
    } else {                             /* no name: the sound's number, if it was chosen here */
        text_cat(b, "Sound ");
        int_text(set.snd[t] - (int32_t)snd_lo(t) + 1, x);
        text_cat(b, x);
    }
}

/* ---- HOME, Play and Mute & FX: eleven columns. Each has a groove with the track's volume (the handle) and its activity
 * (the bar), its state on top (M mute, S solo) and its name below. */
#define HX 5                             /* the first column, and the step */
#define HW 21
#define HG 16                            /* the groove's top in its band */

static const char HTAG[NT][3] = {"KI", "SN", "CL", "H1", "H2", "P1", "P2", "S1", "S2", "DX", "SA"};

static uint16_t home_bg(uint32_t t) { return get(P_MUTE, t) ? BG2 : BG; }
static void home_groove(uint32_t t, int32_t x, int32_t y)     /* 17 x ACT_H + 4, the only part that moves */
{
    int32_t h = act_height(t), v = get(P_VOL, t) * ACT_H / 127;
    uint16_t c = t == ui.trk ? ORANGE : MARK;
    pill(x + 4, y, 9, ACT_H + 4, GROOVE);
    if (h)
        pill(x + 4, y + ACT_H + 4 - h, 9, h, c);
    if (is_known(P_VOL, t)) {
        cv_rect(x + 1, y + ACT_H - 1 - v, 15, 6, home_bg(t));
        pill(x + 2, y + ACT_H - v, 13, 4, get(P_MUTE, t) ? RULE : c);
    }
    act.shown[t] = (uint8_t)h;
}
static void act_draw(void)               /* only the bars that changed */
{
    uint32_t t;
    for (t = 0; t < NT; t++)
        if (act_height(t) != act.shown[t]) {
            cv_begin(17, ACT_H + 6, home_bg(t));
            home_groove(t, 0, 1);
            cv_blit((uint32_t)(HX + 2 + (int32_t)t * HW), 76 + HG - 1);
        }
}
static void g_tracks(uint32_t t)
{
    uint32_t i;
    for (i = 0; i < NT; i++) {
        int32_t x0 = HX + (int32_t)i * HW, m = get(P_MUTE, i), s = get(P_SOLO, i);
        if (m)
            cv_rect(x0, 0, HW, 100, BG2);
        if (i)
            cv_rect(x0, 2, 1, 96, RULE);
        if (m || s)
            text_mid(x0, 0, HW + 1, &FONT_XS, m ? "M" : "S", m ? TX2 : TX);
        home_groove(i, x0 + 2, HG);
        if (i == t)
            pill(x0 + 1, 85, HW - 1, 15, ORANGE);
        text_mid(x0, 85, HW + 1, &FONT_XS, HTAG[i], i == t ? INK : m ? TX2 : TX);
    }
}

static void g_mix(uint32_t t)            /* SEL: HOME's columns: the pan on top, the volume, the name */
{
    uint32_t i;
    for (i = 0; i < NT; i++) {
        int32_t x0 = HX + (int32_t)i * HW, m = get(P_MUTE, i), v = get(P_VOL, i) * 58 / 127;
        uint16_t c = i == t ? ORANGE : m ? RULE : MARK;
        if (m)
            cv_rect(x0, 0, HW, 100, BG2);
        if (i)
            cv_rect(x0, 2, 1, 96, RULE);
        /* the pan: from the middle to its side, and a handle */
        cv_rect(x0 + 2, 7, 18, 4, GROOVE);
        if (is_known(P_PAN, i)) {
            int32_t p = (get(P_PAN, i) - 64) * 7 / 63;
            cv_rect(x0 + 11 + (p < 0 ? p : 0), 7, p < 0 ? -p : p, 4, c);
            pill(x0 + 9 + p, 3, 4, 12, c);
        }
        cv_rect(x0 + 10, 16, 2, 2, TX2);               /* the middle */
        pill(x0 + 6, 22, 10, 60, GROOVE);
        if (is_known(P_VOL, i))
            pill(x0 + 6, 80 - v, 10, v + 2, c);
        if (i == t)
            pill(x0 + 1, 85, HW - 1, 15, ORANGE);
        text_mid(x0, 85, HW + 1, &FONT_XS, HTAG[i], i == t ? INK : m ? TX2 : TX);
    }
}

/* ---- EDIT on drums and synths (deep.c) */
static void g_unread(void) { cv_text(GX, GY + 36, &FONT_XS, "Not read from the SEQTRAK", TX2); }
static float xu(uint32_t p) { return unit(p, ui.trk); }
/* an envelope of the whole sound: these settings only shift the layers' own, so the drawing starts from a middle one */
static void g_adsr(uint32_t a, uint32_t d, uint32_t s, uint32_t r)
{
    int32_t x1 = GX + 6 + (int32_t)(xu(a) * 50.0f), x2 = x1 + 8 + (int32_t)(xu(d) * 50.0f), x3 = x2 + 44, x4 = x3 + 8 + (int32_t)(xu(r) * 50.0f);
    int32_t y = s ? GY + 80 - (int32_t)(xu(s) * 66.0f) : GY + 47;
    cv_rect(GX, GY + 86, 224, 1, RULE);
    thick(GX + 4, GY + 82, x1, GY + 8, MARK);
    thick(x1, GY + 8, x2, y, MARK);
    thick(x2, y, x3, y, MARK);
    thick(x3, y, x4, GY + 82, MARK);
    dot(x1, GY + 8);
    dot(x2, y);
    dot(x4, GY + 82);
}
/* an envelope of one layer: five times and five levels. hold: 0 for the amplifier, which has no hold and ends at zero */
static void g_eg5(uint32_t hold, uint32_t t1, uint32_t rel, uint32_t l1, uint32_t lrel)
{
    int32_t i, x = GX + 4, y, px, py, mid = PRM[l1].min < 0;
#define LV(p) (GY + 82 - (int32_t)(xu(p) * 76.0f))
    cv_rect(GX, mid ? GY + 44 : GY + 86, 224, 1, RULE);
    px = x;
    py = LV(l1);
    if (hold) {
        x += (int32_t)(xu(hold) * 30.0f);
        thick(px, py, x, py, MARK);
        px = x;
    }
    dot(px, py);
    for (i = 0; i < 3; i++) {
        x = px + 3 + (int32_t)(xu(t1 + (uint32_t)i) * 34.0f);
        y = LV(l1 + 1u + (uint32_t)i);
        thick(px, py, x, y, MARK);
        dot(x, y);
        px = x;
        py = y;
    }
    thick(px, py, px + 24, py, MARK);    /* the key is held */
    x = px + 27 + (int32_t)(xu(rel) * 34.0f);
    y = lrel ? LV(lrel) : GY + 82;
    thick(px + 24, py, x, y, MARK);
    dot(x, y);
#undef LV
}
static void g_scale(uint32_t b, uint32_t o)            /* four key points and how much each adds; flat outside */
{
    int32_t i, px = GX, py = 0;
    cv_rect(GX, GY + 44, 224, 1, RULE);
    for (i = 0; i <= 10; i++)
        cv_rect(GX + i * 12 * 223 / 127, GY + 82, 1, 5, RULE);          /* every C */
    for (i = 0; i < 4; i++) {
        int32_t x = GX + get(b + (uint32_t)i, 0) * 223 / 127, y = GY + 44 - get(o + (uint32_t)i, 0) * 38 / 128;
        thick(px, i ? py : y, x, y, MARK);
        px = x;
        py = y;
    }
    thick(px, py, GX + 222, py, MARK);
    for (i = 0; i < 4; i++)
        dot(GX + get(b + (uint32_t)i, 0) * 223 / 127, GY + 44 - get(o + (uint32_t)i, 0) * 38 / 128);
}
static float xwave(int32_t w, float ph, uint32_t n)    /* the sound LFO's thirteen waves, -1 to 1 */
{
    static const uint8_t DUTY[5] = {64, 85, 128, 171, 192}, CNT[7] = {2, 3, 4, 6, 8, 12, 16};
    if (w >= 4 && w <= 8)
        return ph * 256.0f < (float)DUTY[w - 4] ? 1.0f : -1.0f;
    switch (w) {
    case 0: return 1.0f - 4.0f * fm_fabsf(ph - 0.5f);
    case 1: return 1.0f - 2.0f * fm_fabsf(ph - 0.5f);
    case 2: return 2.0f * ph - 1.0f;
    case 3: return 1.0f - 2.0f * ph;
    case 9: return fm_clampf(2.0f - 8.0f * fm_fabsf(ph - 0.5f), -1.0f, 1.0f);
    case 10: case 11: return (float)noise8(n * 8u + (uint32_t)w * 40u + (uint32_t)(ph * (w == 10 ? 2.0f : 4.0f))) / 127.5f - 1.0f;
    default: return (float)(get(X_U1 + (uint32_t)(ph * (float)CNT[get(X_LSTP, 0)]), 0) - 64) / 64.0f;
    }
}
static void g_xlfo(int layer)            /* speed and times on screen are indicative */
{
    int32_t i, py = 0, w = get(layer ? X_EW : X_LW, 0);
    float cyc = 1.0f + (float)get(layer ? X_ESPD : X_LSPD, 0) / 9.0f, a, x0, x1, x2, x3;
    if (!layer && get(X_LSYN, 0))
        cyc = 8.0f - (float)get(X_LTMP, 0) * 0.29f;
    x0 = (float)get(layer ? X_EDEL : X_LDEL, 0) * 0.5f;
    x1 = x0 + 1.0f + (float)get(layer ? X_EFIN : X_LFIN, 0) * 0.5f;
    x2 = layer || get(X_LHLD, 0) == 127 ? 999.0f : x1 + 20.0f + (float)get(X_LHLD, 0) * 0.5f;
    x3 = layer ? 1000.0f : x2 + 1.0f + (float)get(X_LFOU, 0) * 0.5f;
    cv_rect(GX, GY + 44, 224, 1, RULE);
    for (i = 0; i <= 224; i += 2) {
        float x = (float)i, b = (x < x0 ? 0.0f : x - x0) / 224.0f * cyc, ph, s;
        if (!layer)
            b += (float)(get(X_LPHA, 0) < 2 ? get(X_LPHA, 0) * 90 : 60 + get(X_LPHA, 0) * 30 + (get(X_LPHA, 0) > 2 ? 30 : 0) + (get(X_LPHA, 0) > 3 ? 30 : 0)) / 360.0f;
        ph = b - fm_floorf(b);
        a = x < x0 ? 0.0f : x < x1 ? (x - x0) / (x1 - x0) : x < x2 ? 1.0f : x < x3 ? 1.0f - (x - x2) / (x3 - x2) : 0.0f;
        s = layer ? (w == 0 ? 2.0f * ph - 1.0f : w == 1 ? 1.0f - 4.0f * fm_fabsf(ph - 0.5f) : ph < 0.5f ? 1.0f : -1.0f)
                  : (get(X_LPLY, 0) && x - x0 >= 224.0f / cyc) ? 0.0f : xwave(w, ph, (uint32_t)b);
        s = 36.0f * a * s;
        if (i)
            thick(GX + i - 2, GY + py, GX + i, GY + 44 - (int32_t)s, MARK);
        py = 44 - (int32_t)s;
    }
}
static void g_xuser(const page_t *pg)    /* the sixteen steps, the four being set in orange */
{
    static const uint8_t CNT[7] = {2, 3, 4, 6, 8, 12, 16};
    int32_t i, n = CNT[get(X_LSTP, 0)];
    for (i = 0; i < 16; i++) {
        uint32_t p = X_U1 + (uint32_t)i;
        int32_t h = (get(p, 0) - 64) * 40 / 64;
        cv_rect(GX + i * 14, GY + 44 - (h > 0 ? h : 0), 11, (h < 0 ? -h : h) + 2,
                p >= pg->k[0] && p <= pg->k[3] ? ORANGE : i < n ? MARK : GROOVE);
    }
}
static void g_kit(void)                  /* the seven sounds of a kit */
{
    static const char KN[NKIT][3] = {"C", "C#", "D", "D#", "E", "F", "F#"};
    uint32_t i;
    for (i = 0; i < NKIT; i++) {
        int32_t x = i < 4u ? 5 : 122, y = (int32_t)(i % 4u) * 24 + 2, on = i == xl;
        char b[24] = "";
        pill(x, y, 113, 22, on ? ORANGE : GROOVE);
        text_mid(x + 2, y + 3, 20, &FONT_XS, KN[i], on ? INK : TX2);
        cv_text(x + 26, y + 3, &FONT_XS, kit_name(i, b) ? b : "?", on ? INK : TX);
    }
    text_mid(122, 77, 113, &FONT_XS, "PRESETS: change it", TX2);
}
static void g_xlayer(void)               /* the eight layers, as the white keys */
{
    int32_t i;
    char b[4];
    for (i = 0; i < 8; i++) {
        int32_t x = GX + i * 28, on = i == (int32_t)xl;
        pill(x, GY, 26, 44, on ? ORANGE : xon[i] == 2u ? GROOVE : BG2);
        int_text(i + 1, b);
        text_mid(x, GY + 5, 26, &FONT_B, b, on ? INK : xon[i] == 2u ? TX : TX2);
        text_mid(x, GY + 26, 26, &FONT_XS, xon[i] ? N_ONOFF[xon[i] - 1u] : "?", on ? INK : xon[i] == 2u ? TX : TX2);
    }
    cv_text(GX, GY + 54, &FONT_XS, "White keys 1-8: choose the layer", TX2);
    cv_text(GX, GY + 70, &FONT_XS, "Loading a sound undoes these changes", TX2);
}
static void g_xzone(void)                /* the keys across, how hard they are played upwards */
{
    int32_t i, a = get(X_NLO, 0), b = get(X_NHI, 0), c = get(X_VLO, 0), d = get(X_VHI, 0);
    pill(GX, GY, 224, 74, GROOVE);
    if (a <= b && c <= d)
        cv_rect(GX + a * 222 / 127, GY + 74 - d * 74 / 127, (b - a) * 222 / 127 + 2, (d - c) * 72 / 127 + 2, ORANGE);
    for (i = 0; i < 75; i++)             /* the white keys, C-2 to G8 */
        cv_rect(GX + i * 3, GY + 78, 2, i % 7 ? 6 : 10, i % 7 ? RULE : MARK);
}
static void g_xlfilt(void)
{
    static const uint8_t KIND[22] = {0, 0, 0, 0, 0, 0, 1, 1, 2, 2, 2, 2, 3, 3, 0, 1, 2, 3, 3, 0, 0, 4};    /* low, high, band, notch, thru */
    int32_t i, py = 0, k = KIND[get(X_FTYP, 0)];
    float c = 0.08f + xu(X_FCUT) * 0.84f, q = xu(X_FRES);
    if (k < 2) {
        g_filter(GX, 222, GY, 86, c, q, k);
        cv_rect(GX, GY + 86, 224, 1, RULE);
        return;
    }
    cv_rect(GX, GY + 86, 224, 1, RULE);
    for (i = 0; i <= 224; i += 2) {
        float x = ((float)i / 224.0f - c) * (6.0f + 10.0f * q), g = fm_exp2f(-x * x);
        int32_t y = k == 4 ? 30 : k == 2 ? 80 - (int32_t)(66.0f * g) : 18 + (int32_t)(60.0f * g);
        if (i)
            thick(GX + i - 2, GY + py, GX + i, GY + y, MARK);
        py = y;
    }
    if (k != 4)
        dot(GX + (int32_t)(c * 224.0f), GY + (k == 2 ? 14 : 78));
}
static void g_deep(const page_t *pg, uint32_t t)
{
    uint32_t k, seen = 0;
    for (k = 0; k < 4u; k++)
        seen |= pg->k[k] != P_NIL && is_known(pg->k[k], t);
    if (!seen && pg->g != G_XLAYER) {
        g_unread();
        return;
    }
    switch (pg->g) {
    case G_XADSR: g_adsr(P_ATT, X_DEC, X_SUS, X_REL); break;
    case G_XAR: g_adsr(P_ATT, P_DEC, 0, X_REL); break;
    case G_XFADSR: g_adsr(X_FATT, X_FDEC, X_FSUS, X_FREL); break;
    case G_XFILT: g_filter(GX, 222, GY, 86, 0.1f + unit(P_CUT, t) * 0.85f, unit(P_RES, t), 0); cv_rect(GX, GY + 86, 224, 1, RULE); break;
    case G_XLFO: g_xlfo(0); break;
    case G_XLLFO: g_xlfo(1); break;
    case G_XUSER: g_xuser(pg); break;
    case G_XLAYER: if (is_kit(t)) g_kit(); else g_xlayer(); break;
    case G_XZONE: g_xzone(); break;
    case G_XAEG: g_eg5(0, X_AT1, X_AT4, X_AL1, 0); break;
    case G_XPEG: g_eg5(X_PT1, X_PT2, X_PT5, X_PL1, X_PL5); break;
    case G_XFEG: g_eg5(X_FT1, X_FT2, X_FT5, X_FL1, X_FL5); break;
    case G_XASCL: g_scale(X_LB1, X_LO1); break;
    case G_XFSCL: g_scale(X_FB1, X_FO1); break;
    default: g_xlfilt(); break;
    }
}

static void g_theme(void)                /* the two themes, each in its own colours */
{
    uint32_t i, k;
    for (i = 0; i < 2u; i++) {
        const theme_t *h = &THEMES[i];
        int32_t x = GX + (int32_t)i * 116, on = i == set.theme;
        pill(x, GY, 108, 88, on ? ORANGE : RULE);
        cv_rect(x + 3, GY + 3, 102, 82, h->bg);
        cv_rect(x + 3, GY + 3, 102, 12, h->bar);
        cv_rect(x + 8, GY + 7, 30, 4, ORANGE);
        text_mid(x + 3, GY + 19, 102, &FONT_B, N_THEME[i], h->tx);
        for (k = 0; k < 7u; k++) {
            static const uint8_t H[7] = {22, 12, 17, 8, 25, 14, 19};
            cv_rect(x + 12 + (int32_t)k * 13, GY + 43, 6, 26, h->groove);
            cv_rect(x + 12 + (int32_t)k * 13, GY + 69 - H[k], 6, H[k], k == 4u ? ORANGE : h->mark);
        }
        cv_rect(x + 3, GY + 74, 102, 11, h->bg2);
    }
}

static void bolt(int32_t x, int32_t y, int32_t k, uint16_t c)          /* 9 x 12, k times larger */
{
    static const uint8_t B[12][2] = {{4, 3}, {3, 3}, {2, 3}, {1, 4}, {0, 4}, {0, 7}, {1, 9}, {5, 4}, {4, 4}, {4, 3}, {3, 3}, {3, 2}};
    int32_t i;
    for (i = 0; i < 12; i++)
        cv_rect(x + B[i][0] * k, y + i * k, B[i][1] * k, k, c);
}

static void g_vel(void)                  /* three presses, light to firm: the contact under the key, and the note's level */
{
    static const uint8_t V[3] = {VEL_MIN, 85, 127}, W[3] = {8, 16, 26};
    static const char *const T[2][4] = {{"Every note plays at", "the level KNOB2 sets,", "however hard you", "press the key."},
                                        {"A firm press flattens", "the contact under the", "key: more contact,", "a louder note."}};
    int32_t i, on = set.vel_touch, last = ui.last_vel;
    char b[24], x[8];
    for (i = 0; i < 3; i++) {
        int32_t x0 = GX + i * 33, h = (on ? V[i] : set.vel_fix) * 56 / 127;
        pill(x0 + 5, GY, 18, 58, GROOVE);
        pill(x0 + 5, GY + 58 - h, 18, h, MARK);
        pill(x0, GY + 65, 28, 6, RULE);                /* the key */
        pill(x0 + 14 - W[i] / 2, GY + 71, W[i], 4, ORANGE);            /* its contact */
        cv_rect(x0, GY + 75, 28, 1, TX2);
    }
    cv_text(GX, GY + 77, &FONT_XS, "light", TX2);
    cv_text(GX + 94 - text_w(&FONT_XS, "firm"), GY + 77, &FONT_XS, "firm", TX2);
    for (i = 0; i < 4; i++)
        cv_text(GX + 106, GY - 2 + i * 16, &FONT_XS, T[on][i], TX);
    b[0] = 0;
    if (last) {
        cv_rect(GX, GY + 57 - last * 56 / 127, 94, 2, ORANGE);
        cv_rect(GX + 106, GY + 83, 8, 2, ORANGE);
        text_cat(b, "Last note: ");
        int_text(last, x);
        text_cat(b, x);
    } else {
        text_cat(b, "Play a key");
    }
    cv_text(GX + 118, GY + 76, &FONT_XS, b, TX);
}

static void big_batt(int32_t y, int32_t bars, int32_t pct, int low, int chg)     /* 56 x 32: bars, or a percentage; -1: not that */
{
    uint16_t c = low ? ORANGE : MARK;
    int32_t i;
    cv_rect(GX + 52, y + 10, 4, 12, c);
    pill(GX, y, 52, 32, c);
    cv_rect(GX + 2, y + 2, 48, 28, BG);
    for (i = 0; i < 3 && bars >= 0; i++)
        cv_rect(GX + 4 + i * 15, y + 4, 14, 24, i < bars ? c : GROOVE);
    if (pct >= 0) {
        cv_rect(GX + 4, y + 4, 44, 24, GROOVE);
        cv_rect(GX + 4, y + 4, 44 * pct / 100, 24, c);
    }
    if (chg) {
        cv_rect(GX + 15, y + 4, 22, 24, BG);
        bolt(GX + 17, y + 4, 2, ORANGE);
    }
}
static void g_batt(void)
{
    static const char *const W[4] = {"Very low", "Low", "Medium", "Good"};
    int32_t q = linked() ? bat.sq : -1;
    const char *w = bat.fm < 0 ? "--" : W[bat.fm];
    char b[32];
    big_batt(GY, bat.fm, -1, bat_fm_low(), 0);
    cv_text(GX + 66, GY - 3, &FONT_B, "FM-1", TX);
    cv_text(GX + 224 - text_w(&FONT_B, w), GY - 3, &FONT_B, w, TX);
    cv_text(GX + 66, GY + 17, &FONT_XS, "Reads high on USB power", TX2);
    cv_rect(GX, GY + 41, 224, 1, RULE);
    big_batt(GY + 51, -1, q, q >= 0 && bat_sq_low(), q >= 0 && bat.dir > 0 && q < 100);
    cv_text(GX + 66, GY + 48, &FONT_B, "SEQTRAK", TX);
    b[0] = 0;
    if (q >= 0)
        int_text(q, b);
    text_cat(b, q >= 0 ? " %" : "--");
    cv_text(GX + 224 - text_w(&FONT_B, b), GY + 48, &FONT_B, b, TX);
    bat_left_text(b);
    cv_text(GX + 66, GY + 68, &FONT_XS, b, TX2);
}

/* ---- what every page shares: the top bar with two lines under it, and the knobs' strip */
/* note: a few words at the right of the second line, before the pages' dots */
#define BATC RGB(118, 124, 130)           /* the batteries' outline, and their level, on the top bar */
#define BATL RGB(84, 90, 96)
static int head_tight;                   /* the simulator's tests: a name and the text at its right that touch */
static void bar_batt(int32_t x, int32_t w, int low)    /* 18 high, its tip included in w + 2 */
{
    cv_rect(x + w, 10, 2, 6, low ? ORANGE : BATC);
    pill(x, 4, w, 18, low ? ORANGE : BATC);
}
static int32_t bar_batts(void)           /* the FM-1's bars, then the SEQTRAK's percentage, always at the far right; returns their left */
{
    int32_t x = 202, q = linked() ? bat.sq : -1, low = q >= 0 && bat_sq_low(), i;
    char t[8];
    bar_batt(x, 30, low);
    if (!low) {
        cv_rect(x + 2, 6, 26, 14, BAR);
        cv_rect(x + 2, 6, q > 0 ? 26 * q / 100 : 0, 14, BATL);
    }
    t[0] = 0;
    if (q >= 0)
        int_text(q, t);
    text_mid(x, 6, 30, &FONT_XS, q >= 0 ? t : "--", low ? INK : ONBAR);
    x = 171;
    low = bat_fm_low();
    bar_batt(x, 24, low);
    cv_rect(x + 2, 6, 20, 14, BAR);
    for (i = 0; i < bat.fm; i++)
        cv_rect(x + 3 + i * 6, 7, 5, 12, low ? ORANGE : ONBAR);
    return x;
}
/* after a drum track's name in the top bar, when it is no longer a drum */
static const char *type_tag(uint32_t t)
{
    uint32_t y = TRK[t].type == T_DRUM ? type_of(t) : 1u;
    return y == 2u ? "(SYNTH)" : y == 3u ? "(KIT)" : "";
}
static int32_t name_w(uint32_t t)        /* both, in pixels */
{
    const char *g = type_tag(t);
    return text_w(&FONT_B, TRK[t].name) + (g[0] ? 4 + text_w(&FONT_XS, g) : 0);
}
static void sec_text(char *d, uint32_t t, uint32_t s)            /* EDIT's group, at the right: "L1 filter" beside a long name */
{
    char b[24] = "";
    title_cat(b, SEC[s]);
    d[0] = 0;
    text_cat(d, s >= SEC_LAYER && type_tag(t)[0] ? "L" : "");
    text_cat(d, s >= SEC_LAYER && type_tag(t)[0] ? b + 6 : b);     /* 6: "Layer " */
}
/* no SEQTRAK: the two ways to connect it, in turn, in black on an orange band in place of the second line, on every page. Before each text,
 * the band is gone for a moment */
#define BAN_SAY 2600u                    /* ms for each text, nothing for the first BAN_OFF */
#define BAN_OFF 500u
static uint32_t ban_t0, ban_was = 9;
static uint32_t ban_now(void)            /* bit 0: shown; bit 1: the second text */
{
    uint32_t e = (plat_ms() - ban_t0) % (2u * BAN_SAY);
    return (e % BAN_SAY >= BAN_OFF) | (e >= BAN_SAY) << 1;
}
static void ban_band(int32_t y, uint32_t w)
{
    static const char *const T[2] = {"Enable SEQTRAK BT (ALL + SWING)", "or plug in the USB-C cable"};
    if (!(w & 1u))
        return;                          /* the band and its text go together */
    cv_rect(0, y, 240, 23, ORANGE);
    cv_text(120 - text_w(&FONT_S, T[w >> 1]) / 2, y + 2, &FONT_S, T[w >> 1], INK);
}
static void ban_run(uint32_t now)
{
    uint32_t w = ban_now();
    if (link_up()) {
        ban_t0 = now - BAN_OFF;          /* the next time, it starts orange */
        return;
    }
    if (w == ban_was)
        return;
    ban_was = w;
    cv_begin(240, 23, BG);
    ban_band(0, w);
    cv_blit(0, 27);
}
static void pop_draw(void)               /* a SEQTRAK is there: by which way */
{
    cv_begin(240, 100, BG);
    pill(20, 12, 200, 76, ORANGE);
    cv_text(120 - text_w(&FONT_M, "Connected") / 2, 22, &FONT_M, "Connected", INK);
    cv_text(120 - text_w(&FONT_B, link_name()) / 2, 58, &FONT_B, link_name(), INK);
    cv_blit(0, 76);
}
static void head(const char *name, const char *right, const char *l1, const char *l2, const char *note, uint32_t sub, uint32_t n)
{
    uint32_t i;
    int32_t x, w = text_w(&FONT_B, name);
    char b[48];
    if (name == TRK[ui.trk].name)
        w = name_w(ui.trk);
    cv_begin(240, 76, BG);
    cv_rect(0, 0, 240, 26, BAR);
    x = bar_batts();
    if (ui.msg_until) {
        b[0] = 0;
        text_cat(b, ui.msg[0]);
        text_cat(b, " ");
        text_cat(b, ui.msg[1]);
        if (8 + text_w(&FONT_B, b) > x - 6)            /* a long one takes the batteries' place */
            cv_rect(0, 0, 240, 26, BAR);
        cv_text(8, 4, &FONT_B, b, ONBAR);
    } else {
        cv_text(8, 4, &FONT_B, name, ORANGE);
        if (name == TRK[ui.trk].name)
            cv_text(8 + text_w(&FONT_B, name) + 4, 6, &FONT_XS, type_tag(ui.trk), ORANGE);
        if (right[0]) {
            cv_rect(x - 8, 6, 1, 14, BATC);
            x -= 15 + text_w(&FONT_XS, right);
            cv_text(x, 6, &FONT_XS, right, ONBAR);
            if (x < 8 + w + 5)
                head_tight++;
        }
    }
    if (link_up())
        cv_text(8, 30, &FONT_S, l1, TX);
    else
        ban_band(27, ban_was = ban_now());
    cv_text(8, 52, &FONT_S, l2, TX2);
    cv_text((n > 1u ? 226 - (int32_t)n * 11 : 232) - text_w(&FONT_XS, note), 53, &FONT_XS, note, TX);
    for (i = 0; n > 1u && i < n; i++)
        cv_rect(232 - (int32_t)(n - i) * 11, 58, 7, 7, i == sub ? ORANGE : GROOVE);
    cv_blit(0, 0);
}
static void foot_text(const char *l1, const char *l2, const char *l3)
{
    cv_begin(240, 64, BG2);
    cv_rect(0, 0, 240, 1, RULE);
    cv_text(8, 4, &FONT_B, l1, TX);
    cv_text(8, 24, &FONT_S, l2, TX);
    cv_text(8, 45, &FONT_XS, l3, TX2);
    cv_blit(0, 176);
}

/* ---- OCT held: the sound families (family.c) */
static void fam_draw(void)
{
    uint32_t i, t = ui.trk, f = fam_of(t);
    int32_t n = f < NFAM ? (int32_t)set.snd[t] - FAM[ttype(t)][f].first : (int32_t)us_count(set.snd[t] - USER0 + 1u, us_type(t)) - 1;
    int32_t size = f < NFAM ? (int32_t)fam_size(t, f) : (int32_t)us_count(NUSER, us_type(t)), rows = fam_n(t) > NFAM ? 6 : 5, h = 100 / rows;
    char b[48], x[12], r[12];
    b[0] = 0;
    if (!linked()) {
        text_cat(b, "SEQTRAK not connected");
    } else {
        if (n >= 0 && n < size && (oc.sure[t] || !oc.heard[t])) {
            text_cat(b, "Sound ");
            int_text(n + 1, x);
            text_cat(b, x);
            text_cat(b, "/");
            int_text(size, x);
            text_cat(b, x);
        }
        if (t == SMP_TRK) {
            text_cat(b, "  for sample ");
            int_text(set.pad, x);
            text_cat(b, x);
        } else if (is_kit(t)) {
            text_cat(b, b[0] ? "  for sound " : "For sound ");
            int_text((int32_t)xl + 1, x);
            text_cat(b, x);
        } else if (ui.name[t][0]) {
            text_cat(b, b[0] ? "  " : "");
            text_cat(b, ui.name[t]);
        }
    }
    r[0] = 0;
    int_text((int32_t)f + 1, r);
    text_cat(r, fam_n(t) > NFAM ? "/16" : "/15");
    head(TRK[t].name, r, fam_name(t, f), b, "", 0, 1);
    cv_begin(240, 100, BG);
    for (i = 0; i < fam_n(t); i++) {     /* in the order of the white keys, rows of three */
        int32_t x0 = 5 + (int32_t)(i % 3u) * 77, y = (int32_t)(i / 3u) * h;
        cv_rect(x0, y, 76, h - (rows > 5 ? 1 : 2), i == f ? ORANGE : BG2);
        int_text((int32_t)i + 1, x);
        cv_text(x0 + 16 - text_w(&FONT_XS, x), y + (rows > 5 ? 0 : 1), &FONT_XS, x, i == f ? INK : TX2);
        cv_text(x0 + 20, y + (rows > 5 ? 0 : 1), &FONT_XS, fam_name(t, i), i == f ? INK : TX);
    }
    cv_blit(0, 76);
    foot_text("Keep OCT held, then:", "turn PRESETS: next family", "or press a white key: choose it");
}

static void type_ask_draw(void)          /* Track setup: another type is proposed, or on its way */
{
    char a[24] = "";
    text_cat(a, ty.sent ? "Changing to " : "Change to ");
    text_cat(a, N_TYPE[ty.pick - 1u]);
    text_cat(a, ty.sent ? "..." : "?");
    cv_begin(240, 64, BG2);
    cv_rect(0, 0, 240, 1, RULE);
    cv_text(8, 4, &FONT_B, a, TX);
    cv_text(8, 25, &FONT_XS, "Erases its patterns, replaces its sound", TX);
    if (!ty.sent && !ty.hold)
        cv_text(8, 43, &FONT_S, "Hold HOME 2 s to confirm", ORANGE);
    else {
        pill(8, 48, 224, 8, GROOVE);
        pill(8, 48, ty.sent ? 224 : 8 + (int32_t)ty.step * 216 / 20, 8, ORANGE);
    }
    cv_blit(0, 176);
}

static void copy_draw(void);
static void draw(void)
{
    static const char *const SAY[3][3] = {{"At this level, the icon turns", "orange and a message shows", "once, on any page."},
                                          {"The FM-1 learns your presses.", "The 7 keys at the right are", "less precise than the others."},
                                          {"No battery message, and the", "SEQTRAK's icon never turns", "orange."}};
    uint32_t n, i, t = ui.trk;
    const page_t *pg = page_now(&n);
    char b[48], r[12], e[48], x[24], g[24];
    if (oc.list) {
        fam_draw();
        return;
    }
    if (pg->g == G_COPY) {
        copy_draw();
        return;
    }
    /* 1. the track, its sound, the page */
    r[0] = 0;
    text_cat(r, "CH ");
    int_text((int32_t)t + 1, x);
    text_cat(r, x);
    if (ui.page == B_GLO || ui.page == B_SAVE)          /* the track's MIDI channel, on the pages about the track */
        r[0] = 0;
    sound_text(t, b);
    e[0] = 0;
    title_cat(e, pg->title);
    if (pg->g == G_VEL || pg->g == G_BATT) {
        b[0] = 0;
        text_cat(b, pg->g == G_BATT ? bat_head() : set.vel_touch ? "Touch: firmer is louder" : "Fixed: all notes alike");
    }
    if (SEC_OF(pg)) {                    /* EDIT on drums and synths: the squares are the groups, one press of EDIT each */
        g[0] = 0;
        sec_text(g, t, SEC_OF(pg));
        head(TRK[t].name, g, b, e, "", SEC_OF(pg) - 1u, NSEC);
    } else if (pg->g == G_FXT && pg != &PG_FX[0]) {    /* not about the track: say so */
        head("GLOBAL FX", "", "Shared by all the tracks", e, "", ui.sub, n);
    } else {
        head(TRK[t].name, r, b, e, pg->g != G_TRACKS || pg->k[1] != P_FX1 ? "" : is_known(P_FXT, t) ? fx_of(P_FXT, t)->name : "FX ?", ui.sub, n);   /* Mute & FX: KNOB2's effect */
    }
    /* 2. the drawing */
    cv_begin(240, 100, BG);
    switch (pg->g) {
    case G_TRACKS: g_tracks(t); break;
    case G_SETUP: g_setup(t); break;
    case G_MIX: g_mix(t); break;
    case G_EQ: g_eq(t); break;
    case G_ENV: g_env(t, get(P_RES, t)); break;
    case G_DRUM: g_env(t, 30); break;
    case G_LFO: g_lfo(t); break;
    case G_VOICE: g_voice(t); break;
    case G_FM: g_fm(t); break;
    case G_SMP: g_smp(t); break;
    case G_PEG: g_peg(t); break;
    case G_BARS: g_bars(pg, t); break;
    case G_FXT: g_fx(pg->k[0], t); break;
    case G_ARP: g_arp(t); break;
    case G_PAT: g_pat(t); break;
    case G_KEY: g_key(); break;
    case G_BPM: g_bpm(); break;
    case G_SNAP: g_snap(); break;
    case G_THEME: g_theme(); break;
    case G_VEL: g_vel(); break;
    case G_BATT: g_batt(); break;
    case G_DLFO: g_dlfo(t); break;
    case G_OP: g_op(t); break;
    case G_PENV: g_eg4(t, P_PR1, P_PL1); break;
    case G_OPEG: g_eg4(t, P_ER1, P_EL1); break;
    case G_XADSR: case G_XAR: case G_XFADSR: case G_XFILT: case G_XLFO: case G_XUSER: case G_XLAYER: case G_XZONE: case G_XAEG:
    case G_XASCL: case G_XPEG: case G_XLFILT: case G_XFEG: case G_XFSCL: case G_XLLFO: g_deep(pg, t); break;
    default:
        cv_text(GX, GY + 14, &FONT_M, "No arpeggio here", TX);
        cv_text(GX, GY + 46, &FONT_S, "SYNTH 1, SYNTH 2 and DX only", TX2);
        break;
    }
    if (pop.until)
        pop_draw();
    else
        cv_blit(0, 76);
    /* 3. the four knobs, or the question about the type */
    if (pg->g == G_SETUP && ty.pick && ty.trk == t) {
        type_ask_draw();
        return;
    }
    cv_begin(240, 64, BG2);
    cv_rect(0, 0, 240, 1, RULE);
    n = pg->g == G_BATT ? 0u : pg->g == G_VEL && set.vel_touch ? 1u : 2u;          /* one knob, and a few words beside it */
    for (i = 0; n < 2u && i < 3u; i++)
        cv_text(66, 6 + (int32_t)i * 16, &FONT_XS, SAY[n ? 1 : set.alert ? 0 : 2][i], TX2);
    if (n < 2u)
        cv_rect(60, 6, 1, 52, RULE);
    for (i = 0; i < (n < 2u ? 1u : 4u); i++) {
        uint32_t p = pg->k[i];
        int32_t x0 = 6 + (int32_t)i * 60, w;
        const char *lab = PRM[p].lab;
        if (i)
            cv_rect(x0 - 6, 6, 1, 52, RULE);
        if (p == P_NIL)
            continue;
        if (pg->g == G_FXT) {            /* this effect's own names */
            if (i && is_known(pg->k[0], t)) {
                if (!fx_set(p, t)->n)
                    continue;
                lab = fx_set(p, t)->lab;
            }
        } else if (p == P_FX1) {
            lab = "Effect";
        }
        value_text(p, t, x, 0);
        cv_text(x0, 6, &FONT_XS, lab, TX2);
        w = text_w(&FONT_M, x);
        cv_text(x0, w <= 53 ? 21 : 26, w <= 53 ? &FONT_M : &FONT_B, x, is_fixed(p, t) ? TX2 : TX);
        if (!is_fixed(p, t))
            slider(x0, 53, 48, p, t);    /* nothing to turn: no slider */
    }
    cv_blit(0, 176);
}

/* ---- the pattern copy page: eleven tracks across, six patterns down, and what to press */
static void copy_draw(void)
{
    uint32_t t, p, cur = cp.rec && cp.have ? cp.dt : cp.pick;
    char b[48], to[48];
    const char *l1, *l2, *l3;
    l1 = cp.mode < 0 ? "-- PAT" : cp.mode ? "6 PAT" : "3 PAT";
    b[0] = 0;
    text_cat(b, "From: ");
    if (cp.have)
        copy_name(b, cp.st, cp.sp);
    else {
        text_cat(b, TRK[cp.pick].name);
        text_cat(b, " / ?");
    }
    to[0] = 0;
    text_cat(to, "To: ");
    if (cp.have && cp.rec) {
        text_cat(to, TRK[cp.dt].name);
        text_cat(to, " / ?");
    } else {
        text_cat(to, cp.have ? "hold REC" : "-");
    }
    head("PATTERN COPY", l1, b, to, "", 0, 1);

    cv_begin(240, 100, BG);
    for (t = 0; t < NT; t++) {           /* the columns and names of HOME */
        int32_t x = HX + (int32_t)t * HW;
        uint32_t ok = !cp.rec || copy_fits(t);
        if (t == cur)
            cv_rect(x, 0, HW, 100, BG2);
        if (t)
            cv_rect(x, 2, 1, 96, RULE);
        for (p = 0; p < 6u; p++) {
            int32_t y = 3 + (int32_t)p * 13;
            uint32_t src = cp.have && t == cp.st && p == cp.sp, dn = cp.done[t] >> p & 1u;
            if (p >= copy_npat() || !ok)  /* off on the SEQTRAK, or a track that cannot take the source */
                cv_rect(x + 8, y + 4, 6, 2, ok ? MARK : RULE);
            else
                pill(x + 3, y, 16, 11, src ? TX : dn ? ORANGE : GROOVE);
            if (src)
                cv_rect(x + 5, y + 2, 12, 7, ORANGE);
        }
        if (t == cur)
            pill(x + 1, 85, HW - 1, 15, ORANGE);
        text_mid(x, 85, HW + 1, &FONT_XS, HTAG[t], t == cur ? INK : ok ? TX : TX2);
    }
    cv_blit(0, 76);

    if (cp.say_until) {
        l1 = cp.say[0];
        l2 = cp.say[1];
        l3 = "";
    } else if (cp.step != CP_IDLE || cp.qn) {
        l1 = "Pasting...";
        l2 = l3 = "";
    } else if (!cp.have) {
        l1 = cp.rec ? "Release REC, then:" : "Black key: source track";
        l2 = cp.rec ? "black key track, white key pattern" : "White key 1-6: pattern to copy";
        l3 = cp.rec ? "" : "KNOB1: 3 or 6 patterns.  Tap REC: leave";
    } else if (cp.rec) {
        l1 = "Black key: target track";
        l2 = "White key 1-6: paste there";
        l3 = "Keep REC held to paste again";
    } else {
        l1 = "Hold REC, then:";
        l2 = "black key track, white key paste";
        l3 = "Or press keys for a new source";
    }
    foot_text(l1, l2, l3);
}
