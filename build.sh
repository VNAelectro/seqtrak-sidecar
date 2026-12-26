#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
#   ./build.sh           app/build/sidecar.fwsc (JieLi tools and AC79 SDK: see README)
#   ./build.sh --host    the simulator: app/build/host/sidecar_host SCRIPT FOLDER
set -e
cd "$(dirname "$0")"
exec "${PYTHON:-python3}" base/tools/build.py app --no-ble "$@"
