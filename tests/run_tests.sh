#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# The whole firmware in fm1-base's simulator: ./build.sh --host first
cd "$(dirname "$0")/.."
H=app/build/host/sidecar_host
[ -x $H ] || ./build.sh --host || exit 1
F=0
if python3 tests/check_registers.py; then echo "ok    registers"; else echo "FAIL  registers"; F=1; fi
if ${CC:-cc} -std=c11 -O1 -w -D_GNU_SOURCE -Ibase/bsp/chip tests/usb_address_test.c -o app/build/usb_address_test -lm && app/build/usb_address_test > app/build/usb_address_test.log; then echo "ok    usb_address"; else echo "FAIL  usb_address"; F=1; fi
if ${CC:-cc} -std=c11 -O1 -w -Ibase/bt/ble tests/ble_sysex_test.c -o app/build/ble_sysex_test && app/build/ble_sysex_test > app/build/ble_sysex_test.log; then echo "ok    ble_sysex"; else echo "FAIL  ble_sysex"; F=1; fi
for s in boot basic activity family home home_pages type_name sampler_keys edit_squares mute_leds copy master usb sampler_snap sample keys dx deep algorithms theme screens screens_dark; do
    mkdir -p app/build/tests/$s
    if FM1B_FLASH= $H tests/$s.txt app/build/tests/$s > app/build/tests/$s.log 2>&1; then echo "ok    $s"; else echo "FAIL  $s"; grep -i fail app/build/tests/$s.log | head -20; F=1; fi
done
# a SEQTRAK that answers (app/fake.c), with and without losses
for l in 0 10 25; do
    mkdir -p app/build/tests/lossy$l
    if SIDECAR_FAKE_SEED=15838 SIDECAR_FAKE=$l SIDECAR_FAKE_SCRIPT=panel FM1B_FLASH= $H tests/lossy.txt app/build/tests/lossy$l > app/build/tests/lossy$l.log 2>&1; then echo "ok    lossy $l %"; else echo "FAIL  lossy $l %"; grep -i fail app/build/tests/lossy$l.log | head -20; F=1; fi
done
# the batteries: the SEQTRAK's percentage and speed, the FM-1's reading (app/battery.c)
bat() {
    mkdir -p app/build/tests/$1
    if env SIDECAR_FAKE_BATT=$2 SIDECAR_FM_BATT=$3 $4 FM1B_FLASH= $H tests/$1.txt app/build/tests/$1 > app/build/tests/$1.log 2>&1; then echo "ok    $1"; else echo "FAIL  $1"; grep -i fail app/build/tests/$1.log | head -20; F=1; fi
}
bat battery 24,60 580 SIDECAR_FAKE=10
bat battery_charge 60,-60 540 SIDECAR_FAKE=0
bat battery_low 0 520 SIDECAR_NONE=1
# With losses, the outcome depends on which messages go: a change of type is sent once. SIDECAR_FAKE_SEED picks a draw where it gets through
ty() {
    mkdir -p app/build/tests/$1
    if env SIDECAR_FAKE=$2 SIDECAR_FAKE_DEMO=1 SIDECAR_FAKE_RETYPE=$3 SIDECAR_FAKE_SEED=${4:-7} FM1B_FLASH= $H tests/$1.txt app/build/tests/$1 > app/build/tests/$1.log 2>&1; then echo "ok    $1, $2 % lost"; else echo "FAIL  $1"; grep -i fail app/build/tests/$1.log | head -20; F=1; fi
}
ty type 0 0
ty kit 0 0
ty kit 5 0
ty type 10 0 15838
ty type_refused 0 2
ty type_silent 0 -1
for s in fx filter; do
    mkdir -p app/build/tests/$s
    if SIDECAR_FAKE=0 SIDECAR_FAKE_DEMO=1 FM1B_FLASH= $H tests/$s.txt app/build/tests/$s > app/build/tests/$s.log 2>&1; then echo "ok    $s"; else echo "FAIL  $s"; grep -i fail app/build/tests/$s.log | head -20; F=1; fi
done
# the user sounds (app/user.c)
us() {
    mkdir -p app/build/tests/$1
    if env SIDECAR_FAKE=$3 SIDECAR_FAKE_USERS=$2 FM1B_FLASH= $H tests/$1.txt app/build/tests/$1 > app/build/tests/$1.log 2>&1; then echo "ok    $1 $3"; else echo "FAIL  $1 $3"; grep -i fail app/build/tests/$1.log | head -20; F=1; fi
}
us user ss-dsx 0
us user ss-dsx 5
us user_other ss 0
us user_none "" 0
# the cable or Bluetooth, by itself (app/link.c)
bt() {
    mkdir -p app/build/tests/$1
    if env SIDECAR_BT=1 $2 $3 FM1B_FLASH= $H tests/$1.txt app/build/tests/$1 > app/build/tests/$1.log 2>&1; then echo "ok    $1"; else echo "FAIL  $1"; grep -i fail app/build/tests/$1.log | head -20; F=1; fi
}
bt bluetooth SIDECAR_FAKE=0
bt bluetooth_out A=0
bt bluetooth_computer SIDECAR_FAKE=0
bt bluetooth_cable SIDECAR_FAKE=0 SIDECAR_BT_CABLE=1
exit $F
