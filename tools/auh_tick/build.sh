#!/bin/bash
# Build auh_tick.dll (32-bit, loaded by the mod's own frontend Lua) with mingw-w64.
# Note: GNU ld hashes the literal `-o ../auh_tick_mech118.dll` string for PE auto-image-base
# and export directory naming, so we link in a scratch subdir to reproduce the exact shipped
# 1.0.5E B14g SHA-256 (`f58694b86ef397d3d470f98e32c3544dd16fadaa0603f7eed877a7943c7f416a`).
set -euo pipefail
cd "$(dirname "$0")"
CC=${CC:-i686-w64-mingw32-gcc}
STAGE="$(mktemp -d)"
trap 'rm -rf "$STAGE"' EXIT
mkdir -p "$STAGE/src"
cp ./*.c ./*.h ./*.S ./*.def "$STAGE/src/"
(
  cd "$STAGE/src"
  "$CC" -O2 -Wall -shared -nostdlib -fno-builtin -fno-stack-protector -fno-tree-loop-distribute-patterns \
    -o ../auh_tick_mech118.dll -msse2 -mfpmath=sse \
    diag.c battle.c xg.c tdb.c xv.c mmw_logic.c mmwheel.c stubs.S migrate.c relaunch.c tick_patch.c \
    esfpatch.c esf_core.c lzstream.c exports.def \
    -Wl,--no-insert-timestamp -Wl,--enable-stdcall-fixup -Wl,--kill-at -Wl,-e,_DllMain@12 -lkernel32 -luser32 -lgcc
)
mv "$STAGE/auh_tick_mech118.dll" ./auh_tick.dll
shasum -a 256 auh_tick.dll 2>/dev/null || sha256sum auh_tick.dll
