#!/usr/bin/env bash
# Build a keyboard from this repository against a local QMK checkout.
#
# Usage:
#   ./scripts/build.sh                       # charybdis46_lscroll/vial, QMK_HOME=../vial-qmk
#   KB=charybdis46_lscroll KM=vial QMK_HOME=~/qmk ./scripts/build.sh
#
# The keyboard is copied into the QMK tree, built, and the temporary copy is
# removed again. Set KEEP_COPY=1 to keep it.

set -euo pipefail

KB="${KB:-charybdis46_lscroll}"
KM="${KM:-vial}"
QMK_HOME="${QMK_HOME:-$(cd "$(dirname "$0")/.." && pwd)/../vial-qmk}"
KEEP_COPY="${KEEP_COPY:-0}"

REPO_ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SRC="$REPO_ROOT/keyboards/$KB"
DST="$QMK_HOME/keyboards/$KB"
DIST="$REPO_ROOT/dist"

if [ ! -d "$SRC" ]; then
    echo "keyboard not found in this repository: $SRC" >&2
    exit 1
fi
if [ ! -d "$QMK_HOME" ]; then
    echo "QMK checkout not found: $QMK_HOME" >&2
    exit 1
fi
if [ -e "$DST" ]; then
    echo "refusing to overwrite an existing keyboard in the QMK tree: $DST" >&2
    exit 1
fi

cleanup() {
    if [ "$KEEP_COPY" != "1" ] && [ -d "$DST" ]; then
        rm -rf "$DST"
        echo "removed the temporary copy"
    fi
}
trap cleanup EXIT

echo "keyboard : $KB"
echo "keymap   : $KM"
echo "qmk home : $QMK_HOME"
echo

cp -r "$SRC" "$DST"
(cd "$QMK_HOME" && qmk compile -kb "$KB" -km "$KM")

NAME="${KB//\//_}_$KM"
mkdir -p "$DIST"
cp "$QMK_HOME/.build/$NAME.uf2" "$DIST/"

echo
echo "OK  ->  $DIST/$NAME.uf2"
sha256sum "$DIST/$NAME.uf2" 2>/dev/null || shasum -a 256 "$DIST/$NAME.uf2"
