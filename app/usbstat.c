/* SPDX-License-Identifier: MPL-2.0 */
/* USB as a device, when the SEQTRAK does not show up: a new try after ten quiet seconds.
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
#endif
    if (ub.resets + ub.asked != ub.seen || !idle) {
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
}
