#!/usr/bin/env bash
# Restores the binary files for the Flex-only cleanup (branch flex-only-cleanup).
#
# The GitHub connector used for this repo pushes text files only, so the
# binaries ride in this branch as base64 text. This script decodes them,
# removes the old USB-array sources, and swaps the vendor/respeaker-xvf3800
# submodule to the reSpeaker Flex repo. Run once, from the repo root:
#
#     bash decode-files.sh
#
# Then review `git status --short`, commit, and push to this branch.
# The PR is squash-merged, so this script and the .base64 files never
# reach main's history.
set -euo pipefail
cd "$(dirname "$0")"

# base64 decode flag: GNU coreutils uses -d, BSD/macOS uses -D.
case "$(uname -s)" in
  Darwin*) B64D="-D" ;;
  *)        B64D="-d" ;;
esac

# SHA-256 command: sha256sum (Linux / Git Bash) or shasum -a 256 (macOS).
if command -v sha256sum >/dev/null 2>&1; then
  file_sha256() { sha256sum "$1" | awk '{print $1}'; }
else
  file_sha256() { shasum -a 256 "$1" | awk '{print $1}'; }
fi

decode() {  # decode <base64-file> <output-file> <expected-sha256>
  echo "decoding $2 ..."
  base64 "$B64D" "$1" > "$2"
  actual="$(file_sha256 "$2")"
  if [ "$actual" != "$3" ]; then
    echo "SHA-256 MISMATCH for $2: got $actual, expected $3" >&2
    exit 1
  fi
}

decode docs/images/header_pinout.jpg.base64 docs/images/header_pinout.jpg bae72902c31d0d458742805a9cc48e3e31cefa8e4851dfc3b3e78edc2cac73a2
decode docs/images/pinheader_1.png.base64 docs/images/pinheader_1.png e47e253ae17e6cb757e92ab21e395f602c1c51ceb32b9649f5088b3a9fc6597e
decode docs/images/pinheader_2.jpg.base64 docs/images/pinheader_2.jpg b03e83f41299393e14914aadbbf673a7cfd6f2dae65ea56303520a2c7dc090ae
# The TPA datasheet base64 is split into 3 parts (the connector's request
# size limit) — reassemble it, decode, then remove the reassembled file.
cat sources/datasheets/tpa3139d2.pdf.base64.part-00 sources/datasheets/tpa3139d2.pdf.base64.part-01 sources/datasheets/tpa3139d2.pdf.base64.part-02 > sources/datasheets/tpa3139d2.pdf.base64
decode sources/datasheets/tpa3139d2.pdf.base64 sources/datasheets/tpa3139d2.pdf 7232ca25d128b53e0e5b7294c1635bd034547cff8afe8a824222101ba5161a67
rm -f sources/datasheets/tpa3139d2.pdf.base64
echo "All binaries decoded and SHA-256 verified."

# Remove the old USB-array sources (tracked files).
git rm -r -q --ignore-unmatch sources/seeed-xvf3800 \
  sources/datasheets/lm48511-datasheet.pdf \
  docs/images/xvf3800-pinout.jpg docs/images/xvf3800-gpio-sk.png

# Swap the XVF3800 submodule to the reSpeaker Flex repo (SSH URL).
# Works whether the old submodule was checked out or not.
git submodule deinit -f -q vendor/respeaker-xvf3800 2>/dev/null || true
git rm -f -q vendor/respeaker-xvf3800
rm -rf .git/modules/vendor/respeaker-xvf3800
git submodule add -q git@github.com:respeaker/reSpeaker_Flex.git vendor/respeaker-xvf3800
git -C vendor/respeaker-xvf3800 checkout -q 99a5047129c158beb655daf5f38b325ebef0974a
git add vendor/respeaker-xvf3800 .gitmodules

# Remove the scaffolding: the .base64 files and this script.
git rm -q --ignore-unmatch \
  docs/images/header_pinout.jpg.base64 \
  docs/images/pinheader_1.png.base64 \
  docs/images/pinheader_2.jpg.base64 \
  sources/datasheets/tpa3139d2.pdf.base64.part-00 \
  sources/datasheets/tpa3139d2.pdf.base64.part-01 \
  sources/datasheets/tpa3139d2.pdf.base64.part-02
git add -A

echo
echo "Done. Review with: git status --short"
echo "Then: git commit -m \"Decode Flex binaries; remove USB-array sources; swap submodule to reSpeaker_Flex\""
echo "And:  git push"
git rm -f -q --ignore-unmatch decode-files.sh
