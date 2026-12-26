#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Once: gets fm1-base, at the commit Sidecar is written against. In a folder that is not a git repository yet, creates it.
set -e
cd "$(dirname "$0")"
BASE=d5d27c66a29020ba902832b9a3f64f1d0cccf3d5
if git ls-files --error-unmatch base >/dev/null 2>&1 && [ "$(git rev-parse --show-toplevel)" = "$(pwd -P)" ]; then
    git submodule update --init --recursive          # a clone
else
    [ -d .git ] || { git init -q && git symbolic-ref HEAD refs/heads/main; }
    git submodule add https://github.com/charlesvestal/fm1-base base
    git -C base checkout -q "$BASE"
    git add base                                     # before the update, which would go back to the commit recorded
    git submodule update --init --recursive
    git add -A
    git commit -q -m "SEQTRAK Sidecar 0.11.2: the FM-1 as a controller for the SEQTRAK"
fi
echo "Ready. The simulator: ./build.sh --host, then sh tests/run_tests.sh. The firmware: docs/BUILDING.md"
