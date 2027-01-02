#!/bin/sh











set -e

fail() { echo "$*" >&2; exit 1; }

[ $# -ge 2 ] || { echo "usage: $0 <binary> <profile.json> [output-binary]" >&2; exit 64; }
BIN="$1"
PROFILE="$2"
OUT="${3:-$BIN.tuned}"

[ -f "$BIN" ] || fail "no such binary: $BIN"
[ -f "$PROFILE" ] || fail "no such profile: $PROFILE"
command -v objcopy >/dev/null 2>&1 || fail "objcopy not found (binutils)"
grep -q '"format": "vbs-tune-profile-v1"' "$PROFILE" ||
    fail "not a vbs tune profile: $PROFILE"

cp "$BIN" "$OUT"

objcopy --remove-section .vbs_tune "$OUT" 2>/dev/null || true
objcopy --add-section .vbs_tune="$PROFILE" \
        --set-section-flags .vbs_tune=readonly,data \
        "$OUT"
chmod +x "$OUT"
echo "embedded $PROFILE into $OUT (.vbs_tune section)"
echo "verify: $OUT --tune-show"
