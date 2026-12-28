/* SPDX-License-Identifier: MPL-2.0 */
/* fm1-base's own BLE MIDI codec with what Sidecar and the SEQTRAK say to each other: SysEx of every length over packets of 20 bytes, out as
 * USB-MIDI packets (seqtrak.c sysex_out), back in as such (midi_raw) */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define BLE_API static
#include "ble_midi.c"
static uint8_t got[256];
static uint32_t gn, others;
static void sink(void *c, uint32_t p, uint16_t ts)
{
    static const uint8_t L[8] = {0, 0, 0, 0, 3, 1, 2, 3};
    uint32_t i, cin = p & 15u;
    (void)c, (void)ts;
    if (cin < 4u || cin > 7u) {
        others++;
        return;
    }
    for (i = 0; i < L[cin]; i++)
        got[gn++] = (uint8_t)(p >> (8u + 8u * i));
}
int main(void)
{
    struct ble_midi_enc e = {0};
    struct ble_midi_dec d = {0};
    uint8_t f[80] = {0xF0, 0x43, 0x10, 0x7F, 0x1C, 0x0C}, b[20];
    uint32_t n, i, t, bad = 0;
    for (n = 10; n < 80; n++)
        for (t = 120; t < 136; t++) {    /* across a wrap of the timestamp */
            for (i = 6; i < n - 1u; i++)
                f[i] = (uint8_t)(i * 7u & 0x7Fu);
            f[n - 1u] = 0xF7;
            gn = others = 0;
            ble_midi_enc_begin(&e, b, 20);
            for (i = 0; i <= n; i += 3u) {
                uint32_t left = n - i, p;
                if (i >= n)
                    break;
                p = (left > 3u ? 4u : 4u + left) | (uint32_t)f[i] << 8 | (left > 1u ? (uint32_t)f[i + 1u] << 16 : 0u) | (left > 2u ? (uint32_t)f[i + 2u] << 24 : 0u);
                if (ble_midi_enc_add(&e, p, t) != 1) {
                    ble_midi_dec(&d, b, ble_midi_enc_len(&e), sink, 0);
                    ble_midi_enc_begin(&e, b, 20);
                    if (ble_midi_enc_add(&e, p, t) != 1)
                        bad++;
                }
            }
            if (ble_midi_enc_add(&e, 0xBu | 0xB7u << 8 | 0x4Au << 16 | 0x21u << 24, t) != 1) {
                ble_midi_dec(&d, b, ble_midi_enc_len(&e), sink, 0);
                ble_midi_enc_begin(&e, b, 20);
                (void)ble_midi_enc_add(&e, 0xBu | 0xB7u << 8 | 0x4Au << 16 | 0x21u << 24, t);
            }
            ble_midi_dec(&d, b, ble_midi_enc_len(&e), sink, 0);
            if (gn != n || memcmp(got, f, n) || others != 1u)
                bad++;
        }
    printf("%u wrong\n", (unsigned)bad);
    return bad != 0;
}
