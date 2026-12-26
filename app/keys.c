/* SPDX-License-Identifier: MPL-2.0 */
/* How hard the FM-1's keys play. Fixed: every note at the level chosen on GLO's Display and keys page. Touch: from fm1-base's
 * lib/touch, which guesses the force from the contact under the key. That guess is rough, so three things steady it: soft notes
 * never go under VEL_MIN, each key learns its own light and firm presses (lib/sense.c, sense_learn), and that is saved. */
#define VEL_MIN 45u

static uint32_t keys_t;                  /* the learning was last saved at this time */

static void keys_cal_get(void)           /* before every save of the settings */
{
    if (!touch_is_on())
        return;
    sense_cal_get(set.cal_firm, set.cal_light, set.cal_n);
    sn_cal_changed = 0;
    set.cal_ok = 1;
    keys_t = plat_ms();
}
static void keys_run(uint32_t now)       /* Fixed leaves the reading off: all 27 keys then answer alike, and sooner */
{
    if (touch_is_on() != set.vel_touch && !ui.keys && !plat_keys()) {       /* the keys change hands only when all are up */
        touch_on(set.vel_touch);
        if (set.vel_touch) {
            sn_cfg.learn = 1;
            if (set.cal_ok)
                sense_cal_set(set.cal_firm, set.cal_light, set.cal_n);
            sn_cal_changed = 0;
            keys_t = now;
        }
    }
    if (touch_is_on() && sn_cal_changed && !ui.save_t && now - keys_t > 300000u)       /* every five minutes at most */
        settings_save_soon();
}
static uint32_t key_vel(uint32_t k)
{
    uint32_t v;
    if (!touch_is_on())
        return set.vel_fix;
    v = touch_vel(k);
    return VEL_MIN + v * (127u - VEL_MIN) / 127u;
}
