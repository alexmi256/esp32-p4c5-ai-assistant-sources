#!/bin/bash
# Swap the ESPHome submodule from the frozen
# formatBCE/Respeaker-XVF3800-ESPHome-integration to the maintained
# formatBCE/Respeaker-ESPHome-integration, pinned at 5b4e8a6.
# Run from the repo root after switching to this branch:
#   git fetch origin && git switch esphome-new-repo && bash swap-esphome.sh
# Then: git status --short && git commit -m "Swap ESPHome submodule to Respeaker-ESPHome-integration" && git push origin esphome-new-repo
set -euo pipefail
cd "$(dirname "$0")"

NEW_URL="git@github.com:formatBCE/Respeaker-ESPHome-integration.git"
NEW_SHA="5b4e8a6bd95ce9c17ca13182e6b2a1bdb7766acd"
PATH_="vendor/respeaker-xvf3800-esphome"

echo "== Removing old submodule (formatBCE/Respeaker-XVF3800-ESPHome-integration @1840fd2) =="
git submodule deinit -f -q "$PATH_" || true
git rm -f -q "$PATH_"
rm -rf ".git/modules/$PATH_"

echo "== Adding new submodule ($NEW_URL @ $NEW_SHA) =="
git submodule add -q "$NEW_URL" "$PATH_"
git -C "$PATH_" checkout -q "$NEW_SHA"

echo "== Staging =="
git add "$PATH_" .gitmodules

echo "== Verifying =="
LINK_SHA="$(git ls-files -s "$PATH_" | awk '{print $2}')"
[ "$LINK_SHA" = "$NEW_SHA" ] || { echo "FAIL: gitlink is $LINK_SHA, expected $NEW_SHA"; exit 1; }
URL="$(git config -f .gitmodules --get "submodule.$PATH_.url")"
[ "$URL" = "$NEW_URL" ] || { echo "FAIL: .gitmodules URL is $URL"; exit 1; }
[ -f "$PATH_/esphome/components/aic3104/audio_dac.py" ] || { echo "FAIL: aic3104 component missing"; exit 1; }
grep -q "0x18" "$PATH_/esphome/components/aic3104/audio_dac.py" || { echo "FAIL: 0x18 not in audio_dac.py"; exit 1; }
[ -f "$PATH_/respeaker_xvf3800_i2s_master_v1.1.0_48k.bin" ] || { echo "FAIL: v1.1.0 firmware missing"; exit 1; }
echo "OK: gitlink $LINK_SHA, URL $URL, aic3104 @0x18, v1.1.0 firmware present"

echo "== Next steps =="
echo "  git status --short"
echo "  git commit -m \"Swap ESPHome submodule to Respeaker-ESPHome-integration\""
echo "  git push origin esphome-new-repo"
echo "Then merge the PR."
git rm -f -q --ignore-unmatch swap-esphome.sh
