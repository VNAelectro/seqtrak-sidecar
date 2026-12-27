/* SPDX-License-Identifier: MPL-2.0 */
/* The USB address (patches/usb-address.patch), in fm1-base's driver and against a model with a clock, after its ncm_test.c: the
 * host ends SET_ADDRESS, then asks the new address GAP us later, three times 60 us apart, and gives up. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma GCC diagnostic push                        /* (as tests/uac_test.c: the register header casts the chip's 32-bit */
#pragma GCC diagnostic ignored "-Wint-to-pointer-cast"   /* addresses to pointers, which a 64-bit host warns about; */
#include "fm1_usb.h"                       /* the model below replaces every access, none is made) */
#pragma GCC diagnostic pop

#ifndef TEST_FB
#define TEST_FB 0
#endif
#ifndef TEST_CDC
#define TEST_CDC 0
#endif
#define TEST_AUDIO (!TEST_CDC)                          /* (a console build has no audio: Optimist's) */

/* ------------------------------------------------------- the SIE model --- */
static uint8_t regs[5][32], common[16], index_reg, last_read;
static uint8_t in3[64], in2[64];                        /* the packet queued on EP3 IN, EP2 IN */
static uint32_t in3_len, in2_len;
static uint8_t e0_in[256];                              /* what EP0 sent back for the last request */
static uint32_t e0_in_len;

static void step(uint32_t us);
static uint32_t dataend;
static void mock_write(uint32_t r, uint32_t v)
{
    step(3);
    if (index_reg == 0 && r == 17 && v == 0x48u) dataend = 1;
    if (r == 14)
        index_reg = (uint8_t)(v & 7u);
    else if (r < 16)
        common[r] = (uint8_t)v;
    else if (index_reg == 0 && r == 17)
        regs[0][17] = 0;                                /* EP0: each request handled at once */
    else if ((index_reg == 3 || index_reg == 4) && r == 20)
        regs[index_reg][20] = (uint8_t)(v & 0x10u ? 0u : v);   /* the OUT packet taken (ServicedRxPktRdy / flush) */
    else
        regs[index_reg][r] = (uint8_t)v;
}
static void mock_rd(uint32_t r) { last_read = (uint8_t)r; }
static uint32_t mock_dt(void) { step(3); if (last_read == 2) { uint32_t v = common[2]; common[2] = 0; return v; } return last_read < 16 ? common[last_read] : regs[index_reg][last_read]; }
static void mock_buf(uint32_t ep, void *p) { (void)ep, (void)p; }
static void mock_ep4_buf(void *p) { (void)p; }
static void mock_send(uint32_t ep, void *p, uint32_t n)
{
    assert(n <= 64u);
    if (ep == 3u) {
        memcpy(in3, p, n);
        in3_len = n;
    } else if (ep == 2u) {
        memcpy(in2, p, n);
        in2_len = n;
    }
}
static void mock_ep4_send(void *p, uint32_t n) { (void)p, (void)n; }
static void mock_ep0_send(void *p, uint32_t n)
{
    assert(e0_in_len + n <= sizeof e0_in);
    memcpy(e0_in + e0_in_len, p, n);
    e0_in_len += n;
}
static void mock_ep0_buf(void *p) { (void)p; }
static void mock_attach(void *p) { (void)p; }
static void mock_nop(void) {}
static void mock_enable(uint32_t m) { (void)m; }
static uint32_t mock_one(void) { return 1; }
static uint32_t mock_zero(void) { return 0; }
static uint32_t mock_line(void) { return 0; }
static uint32_t off_calls;
static void mock_off(void) { off_calls++; }
static void fm1_delay_ms(uint32_t ms) { (void)ms; }
static void fm1_delay_us(uint32_t us) { step(us); }

#define fm1_usb_ep_enable mock_enable
#define fm1_usb_ep_txbuf mock_buf
#define fm1_usb_ep_rxbuf mock_buf
#define fm1_usb_ep_send mock_send
#define fm1_usb_ep0_send mock_ep0_send
#define fm1_usb_ep0_buf mock_ep0_buf
#define fm1_usb_ep4_txbuf mock_ep4_buf
#define fm1_usb_ep4_rxbuf mock_ep4_buf
#define fm1_usb_ep4_send mock_ep4_send
#define fm1_usb_rx_sync mock_nop
#define fm1_usb_sie_on mock_one
#define fm1_usb_sie_done mock_one
#define fm1_usb_sie_wr_start mock_write
#define fm1_usb_sie_rd_start mock_rd
#define fm1_usb_sie_data mock_dt
#define fm1_usb_reset mock_nop
#define fm1_usb_off mock_off
#define fm1_usb_attach mock_attach
#define fm1_usb_host_attach mock_attach
#define fm1_usb_line mock_line
#define fm1_usb_sof_take mock_zero
#define RING_PUBLISH() ((void)0)
#define FELUCCA_NCM 1
#define FELUCCA_UAC TEST_AUDIO
#define FELUCCA_UAC_OUT TEST_AUDIO
#define FELUCCA_UAC_SPLIT TEST_AUDIO
#define FELUCCA_UAC_OUT_FEEDBACK TEST_FB
#define FELUCCA_UAC_48K 0
#define FELUCCA_CDC TEST_CDC
#define FELUCCA_OTA 0
#define FELUCCA_USB_HOST 0
#define HALF_FRAMES 256u
static uint32_t uac_test_clock(void) { static uint32_t t; return t += 24000u; }
#define FELUCCA_UAC_CLOCK() uac_test_clock()
#include "usb.c"


static uint32_t now, gap, status_at, ask_at, asks, answered;
static const uint8_t GET[8] = {0x80, 6, 0, 1, 0, 0, 18, 0};
static void step(uint32_t us)
{
    now += us;
    if (dataend && !status_at) status_at = now + 40;                    /* the host's status stage */
    if (status_at && now >= status_at && !ask_at) { common[2] |= 1; ask_at = status_at + gap; }
    if (ask_at && !answered && asks < 3 && now >= ask_at + asks * 60) {
        asks++;
        if (common[0] == 12) { answered = 1; memcpy(ep0buf, GET, 8); regs[0][17] |= 1; common[2] |= 1; }
    }
}
int main(void)
{
    static const uint32_t GAPS[] = {50, 100, 200, 400, 1000, 2000};
    static const uint8_t SET[8] = {0, 5, 12, 0, 0, 0, 0, 0};
    uint32_t g, phase, i, bad = 0;
    for (g = 0; g < 6; g++) {
        uint32_t ok = 0;
        for (phase = 0; phase < 10; phase++) {
            memset(regs, 0, sizeof regs); memset(common, 0, sizeof common); memset(&usb, 0, sizeof usb);
            usb.up = 1; now = phase * 50; gap = GAPS[g]; dataend = status_at = ask_at = asks = answered = 0; e0_in_len = 0;
            memcpy(ep0buf, SET, 8); regs[0][17] = 1; common[2] = 1;
            for (i = 0; i < 20; i++) { uint32_t t = (now / 500 + 1) * 500; usb_poll(); while (now < t) step(1); }
            ok += answered && e0_in_len == 18;
        }
        printf("asked %4u us after: %u of 10\n", (unsigned)gap, (unsigned)ok);
        bad |= ok != 10;
    }
    return (int)bad;
}
