#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# The whole firmware in fm1-base's simulator: ./build.sh --host first
cd "$(dirname "$0")/.."
H=app/build/host/sidecar_host
[ -x $H ] || ./build.sh --host || exit 1
F=0
if python3 tests/check_registers.py; then echo "ok    registers"; else echo "FAIL  registers"; F=1; fi
for s in boot basic activity family home mute_leds copy master host_usb sampler_snap sample keys dx deep algorithms theme screens screens_dark; do
    mkdir -p app/build/tests/$s
    if FM1B_FLASH= $H tests/$s.txt app/build/tests/$s > app/build/tests/$s.log 2>&1; then echo "ok    $s"; else echo "FAIL  $s"; grep -i fail app/build/tests/$s.log | head -20; F=1; fi
done
# a SEQTRAK that answers (app/fake.c), with and without losses
for l in 0 10 25; do
    mkdir -p app/build/tests/lossy$l
    if SIDECAR_FAKE=$l SIDECAR_FAKE_SCRIPT=panel FM1B_FLASH= $H tests/lossy.txt app/build/tests/lossy$l > app/build/tests/lossy$l.log 2>&1; then echo "ok    lossy $l %"; else echo "FAIL  lossy $l %"; grep -i fail app/build/tests/lossy$l.log | head -20; F=1; fi
done
exit $F
