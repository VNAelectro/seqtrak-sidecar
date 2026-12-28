/* SPDX-License-Identifier: MPL-2.0 */
/* How the SEQTRAK is reached: the USB-C cable or Bluetooth, with nothing to choose. Both are watched all the time.
 * The cable wins once a SEQTRAK has answered on it: a computer or a charger on the port does not count. Bluetooth is then switched off, and the
 * SEQTRAK is free for another central. Without such a cable, the FM-1 looks for a SEQTRAK by its name and connects.
 * Over Bluetooth the SEQTRAK is a BLE MIDI peripheral. fm1-base's own stack (fm1.toml ble_stack = "own") passes SysEx both ways, as
 * USB-MIDI packets. */
#define BL_GIVE_UP 12000u                /* connecting, or looking for its MIDI, for this long: start again */
#define BL_AGAIN 700u                    /* between two searches */
#define BL_CRASH 10000u                  /* fm1-base leaves Bluetooth off after a crash: started again after this long without a cable */
#define BL_BURST 8                       /* control changes at once, then one every BL_CC ms: the radio takes a few every 11 ms */
#define BL_CC 3u
#define UL_QUIET 500u                    /* the bus silent for this long: the cable is out, or the SEQTRAK off */
#define UL_ASK 1000u                     /* while on Bluetooth, is it a SEQTRAK on the cable? asked this often */
#define AD_PROJ SX_AD(0x01, 0x10, 0x15)
#define POP_MS 2200u
enum { L_USB, L_BT };
static void redraw_soon(void);
static uint32_t lk;                      /* the link in use, L_* */
static struct { uint32_t live, ok, ask; } ul;          /* the cable: last seen alive; the session on which a SEQTRAK answered */
static struct {
    uint8_t st, off;                     /* BLE_DEV_* last seen; switched off here, for the cable */
    uint32_t at, n;                      /* since when in this state; connections so far */
    uint32_t idle;                       /* since when there is no cable */
    int32_t tok;
    uint32_t tok_t;
} bl;
static struct { uint32_t until, up; } pop;             /* "Connected"; up: the link last announced, 1 + L_*, 0 none */

static int rd_blind(void);
static int cable(void)
{
    return plat_usb_session() && plat_ms() - ul.live < UL_QUIET;
}
static int cable_ok(void) { return cable() && ul.ok == plat_usb_session(); }
static int bt_ready(void) { return plat_ble_device() == BLE_DEV_READY; }
static int linked(void) { return lk == L_BT ? bt_ready() : cable(); }
static int link_up(void)                 /* a SEQTRAK for sure */
{
    return linked() && (lk == L_BT || cable_ok() || rd_blind());
}
static uint32_t link_no(void)            /* another number for each connection, 0: none */
{
    return !linked() ? 0u : lk == L_BT ? 0x40000000u | bl.n : plat_usb_session();
}
static uint32_t link_to(void) { return lk == L_BT ? TO_BLE_DEV : TO_USB; }
static int cc_room(void)                 /* may one more control change go now? */
{
    uint32_t now = plat_ms(), k;
    if (plat_midi_out_room(link_to()) < 8u)
        return 0;
    if (lk != L_BT)
        return 1;
    k = (now - bl.tok_t) / BL_CC;
    if (k) {
        bl.tok = k > BL_BURST || bl.tok + (int32_t)k > BL_BURST ? BL_BURST : bl.tok + (int32_t)k;
        bl.tok_t += k * BL_CC;
    }
    if (bl.tok <= 0)
        return 0;
    bl.tok--;
    return 1;
}
static const char *link_name(void) { return lk == L_BT ? "Bluetooth" : "USB-C cable"; }

static int bl_ours(const char *n)
{
    static const char *const W = "SEQTRAK";
    uint32_t i;
#ifdef PLAT_HOST
    if (!strcmp(n, "BLE MIDI") && getenv("SIDECAR_BT"))                /* the simulator's one device */
        return 1;
#endif
    for (i = 0; W[i]; i++)
        if ((n[i] & ~0x20) != W[i])
            return 0;
    return 1;
}
static void bl_run(uint32_t now)         /* finds the SEQTRAK, and finds it again */
{
    char n[21];
    uint32_t st, i;
    if (cable())
        bl.idle = now;
    if (cable_ok()) {                    /* no need of it: frees the SEQTRAK for the app, a computer */
        if (plat_ble_state() == BLE_READY) {
            plat_ble_disconnect();
            plat_ble_enable(0);
            bl.off = 1;
        }
        bl.st = BLE_DEV_OFF;
        return;
    }
    if (plat_ble_state() == BLE_OFF && (bl.off || now - bl.idle > BL_CRASH)) {
        bl.off = 0;
        bl.idle = now;
        plat_ble_enable(1);
    }
    if (plat_ble_state() != BLE_READY)
        return;
    st = (uint32_t)plat_ble_device();
    if (st != bl.st) {
        if (st == BLE_DEV_READY)
            bl.n++;
        bl.st = (uint8_t)st;
        bl.at = now;
    }
    if (st == BLE_DEV_OFF && now - bl.at >= BL_AGAIN) {
        bl.at = now;
        plat_ble_scan(1);
    } else if (st == BLE_DEV_SCANNING) {
        for (i = 0; i < 8u && plat_ble_found((int)i, n, 0); i++)
            if (bl_ours(n)) {
                if (plat_ble_connect((int)i))
                    plat_ble_scan(0);    /* refused: a new search */
                return;
            }
    } else if ((st == BLE_DEV_CONNECTING || st == BLE_DEV_SEARCHING) && now - bl.at >= BL_GIVE_UP) {
        plat_ble_disconnect();
        bl.at = now;
    }
}
static void ul_ask(uint32_t now)         /* on Bluetooth, with something on the USB: a SEQTRAK would say which project it is on */
{
    static const uint8_t ON[] = {0xF0, 0x43, 0x10, 0x7F, 0x1C, 0x0C, 0x00, 0x00, 0x10, 0x01, 0xF7};
    static const uint8_t ASK[] = {0xF0, 0x43, 0x30, 0x7F, 0x1C, 0x0C, AD_PROJ >> 16, AD_PROJ >> 8 & 0x7F, AD_PROJ & 0x7F, 0xF7};
    if (now - ul.ask < UL_ASK || plat_sysex_room() < sizeof ON + sizeof ASK + 6u)
        return;
    ul.ask = now;
    (void)plat_sysex_send(ON, sizeof ON);
    (void)plat_sysex_send(ASK, sizeof ASK);
#ifdef PLAT_HOST
    if (getenv("SIDECAR_BT_CABLE")) {    /* the simulated one, on the cable too */
        static const uint8_t R[] = {0x43, 0x10, 0x7F, 0x1C, 0x0C, AD_PROJ >> 16, AD_PROJ >> 8 & 0x7F, AD_PROJ & 0x7F, 0};
        (void)app_sysex(R, sizeof R);
    }
#endif
}
static void lk_run(uint32_t now)
{
    uint32_t was = lk, up;
#ifdef PLAT_HOST
    int quiet = !plat_usb_session();
#else
    int quiet = !usb.config || usb.suspended;          /* the cable out: its driver only says that the bus went quiet */
#endif
    if (!quiet)
        ul.live = now;
    else if (!cable())
        ul.live = now - UL_QUIET;
    if (!cable())
        ul.ok = 0;                       /* back, it has to answer again */
    bl_run(now);
    lk = cable_ok() ? L_USB : bt_ready() ? L_BT : L_USB;
    if (lk == L_BT && cable())
        ul_ask(now);
    if (lk != was)
        redraw();
    up = link_up() ? 1u + lk : 0u;
    if (up != pop.up) {
        pop.up = up;
        pop.until = up ? now + POP_MS : 0u;
        redraw();
    }
    if (pop.until && (int32_t)(now - pop.until) >= 0) {
        pop.until = 0;
        redraw();
    }
}
