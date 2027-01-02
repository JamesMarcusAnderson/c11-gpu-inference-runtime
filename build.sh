#!/bin/sh



set -e
CC=${CC:-$(command -v clang || command -v gcc || command -v cc)}
OS=$(uname -s 2>/dev/null || echo unknown)
echo "Building with $CC on $OS"
make CC="$CC"
./verum-slice --backends || true
echo "Build OK: ./verum-slice"
