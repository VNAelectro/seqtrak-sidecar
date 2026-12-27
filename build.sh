#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
#   ./build.sh           app/build/sidecar.fwsc (JieLi tools and AC79 SDK: see README)
#   ./build.sh --host    the simulator: app/build/host/sidecar_host SCRIPT FOLDER
set -e
cd "$(dirname "$0")"
# one change to the USB driver under fm1-base, once (patches/usb-address.patch says why)
grep -q "SIDECAR: the address" base/bsp/chip/usb.c || patch -s -p1 -d base/bsp < patches/usb-address.patch
exec "${PYTHON:-python3}" base/tools/build.py app --no-ble "$@"
