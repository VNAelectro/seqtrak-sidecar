#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Publishes the version of app/app.h, once ./build.sh has been run and the firmware tried on an FM-1:
#   sh tools/release.sh
# It puts the .fwsc in firmware/ in place of the older one, commits, tags and pushes, then opens the GitHub release.
set -e
cd "$(dirname "$0")/.."
V=$(sed -n 's/^#define SIDECAR_VERSION "\([^"]*\)".*/\1/p' app/app.h)
SRC=app/build/sidecar.fwsc
NEW=firmware/sidecar-$V.fwsc
REPO=$(git remote get-url origin | sed 's/\.git$//; s#^git@github.com:#https://github.com/#')
[ -f "$SRC" ] || { echo "No $SRC: run ./build.sh first."; exit 1; }
[ -z "$(find app -maxdepth 1 -type f -newer "$SRC")" ] || { echo "The code is newer than $SRC: run ./build.sh again."; exit 1; }
if git rev-parse -q --verify "refs/tags/v$V" > /dev/null; then echo "The tag v$V already exists."; exit 1; fi

mkdir -p app/build
NOTES=app/build/release-notes.md
awk -v h="## $V" '$0 == h {on = 1; next} /^## / {on = 0} !on {next} /^  / {sub(/^ +/, " "); printf "%s", $0; next} {printf "\n%s", $0}' CHANGELOG.md > "$NOTES"
printf '\n\nInstall it with M-Flasher, after m-bootloader: [the steps](%s#download-and-install). At your own risk.\n' "$REPO" >> "$NOTES"

echo "Sidecar $V, to $REPO"
git status --short
printf 'Commit all this, tag it v%s and push it? [y/N] ' "$V"
read -r A
[ "$A" = y ] || [ "$A" = Y ] || { echo "Nothing done."; exit 1; }

for f in firmware/sidecar-*.fwsc; do
    [ -e "$f" ] && [ "$f" != "$NEW" ] && git rm -q --ignore-unmatch "$f" && rm -f "$f"
done
cp "$SRC" "$NEW"
git add -A
git diff --cached --quiet || git commit -q -m "SEQTRAK Sidecar $V"
git tag "v$V"
git push -q origin HEAD "v$V"
echo "Pushed."

if command -v gh > /dev/null && gh auth status > /dev/null 2>&1; then
    gh release create "v$V" "$NEW" --title "SEQTRAK Sidecar $V" --notes-file "$NOTES" --latest
else
    U=$(python3 -c 'import sys, urllib.parse as u; print(sys.argv[1] + "/releases/new?" + u.urlencode({"tag": "v" + sys.argv[2], "title": "SEQTRAK Sidecar " + sys.argv[2], "body": open(sys.argv[3]).read()}))' "$REPO" "$V" "$NOTES")
    echo "Last step, in the browser: drop $NEW into the release, keep \"Set as the latest release\", and publish."
    if command -v open > /dev/null; then open "$U"; open -R "$NEW"; else echo "$U"; fi
fi
