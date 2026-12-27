/* SPDX-License-Identifier: MPL-2.0 */
/* USB as a device, when the SEQTRAK does not show up: what the bus has done since power-on, for GLO's Connection page, and a new try.
 * fm1-base has no call for either: this reads its driver's own counters (bsp/chip/usb.c, built with the app), and leaves the bus
 * the way that driver does itself (usb_cdc_switch): its usb_retry comes back within a second. */
#define UB_QUIET 10000u                  /* nothing at all for this long: unplug and plug again, by software */
static struct { uint32_t resets, asked, tries, seen, at, row; } ub;           /* row: tries since anything happened */

static void ub_run(uint32_t now)
{
    int idle = !linked();                /* set up once, then the cable out: the driver only says that the bus went quiet */
#ifdef PLAT_HOST
    ub.resets = getenv("SIDECAR_USB_RESETS") ? (uint32_t)atoi(getenv("SIDECAR_USB_RESETS")) : 0u;
    ub.asked = getenv("SIDECAR_USB_ASKED") ? (uint32_t)atoi(getenv("SIDECAR_USB_ASKED")) : 0u;
#else
    ub.resets = usb.resets;
    ub.asked = usb.setups;
    idle |= usb.suspended;
#endif
    if (ub.resets + ub.asked != ub.seen || !idle || set.usb_host) {
        if (ub.resets + ub.asked != ub.seen && ui.page == B_GLO)
            redraw_soon();
        ub.seen = ub.resets + ub.asked;
        ub.at = now;
        ub.row = 0;
        return;
    }
    if (now - ub.at < (ub.row < 6u ? UB_QUIET : 6u * UB_QUIET))        /* a minute apart after the sixth */
        return;
    ub.at = now;
    ub.row++;
#ifndef PLAT_HOST
    if (!usb.up || usb.detached)
        return;
    usb.up = 0;                          /* its interrupt stops first */
    RING_PUBLISH();
    fm1_usb_off();
    usb.config = 0;
#endif
    ub.tries++;
    if (ui.page == B_GLO)
        redraw_soon();
}
/* the last request: "address" with its number, and whether the FM-1 has taken it yet; "read" with the kind of descriptor */
static void ub_last(char *b)
{
    char x[12];
    uint32_t rq = 0, v = 0, wait = 0;
#ifdef PLAT_HOST
    rq = 5u, v = 12u, wait = 1u;
#else
    rq = usb.last_setup[1];
    v = rq == 6u ? usb.last_setup[3] : usb.last_setup[2];
    wait = usb.has_pend_addr;
#endif
    b[0] = 0;
    text_cat(b, "Last: ");
    if (!ub.asked) {
        text_cat(b, "none");
        return;
    }
    text_cat(b, rq == 5u ? "address " : rq == 6u ? "read " : "");
    if (rq != 5u && rq != 6u) {
        int_text((int32_t)rq, x);
        text_cat(b, x);
        text_cat(b, ", ");
    }
    int_text((int32_t)v, x);
    text_cat(b, x);
    if (rq == 5u)
        text_cat(b, wait ? " wait" : " ok");
}
static void ub_text(uint32_t i, char *b)
{
    static const char *const L[3] = {"Bus resets: ", "Requests: ", "New tries: "};
    char x[12];
    if (i == 3u) {
        ub_last(b);
        return;
    }
    b[0] = 0;
    text_cat(b, L[i]);
    int_text((int32_t)(i == 0u ? ub.resets : i == 1u ? ub.asked : ub.tries), x);
    text_cat(b, x);
}
