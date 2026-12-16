#!/bin/bash
# Build auh_tick.dll (32-bit, loaded by the mod's own frontend Lua) with mingw-w64.
# With the toolchain named in BUILD.md the output is byte-identical to the shipped DLL (SHA-256 in BUILD.md).
set -e
cd "$(dirname "$0")"
CC=${CC:-i686-w64-mingw32-gcc}
$CC -O2 -Wall -shared -nostdlib -fno-builtin -fno-stack-protector -fno-tree-loop-distribute-patterns \
  -o auh_tick.dll -msse2 -mfpmath=sse diag.c battle.c xg.c tdb.c xv.c mmw_logic.c mmwheel.c stubs.S migrate.c relaunch.c tick_patch.c \
  -Wl,--no-insert-timestamp -Wl,--enable-stdcall-fixup -Wl,--kill-at -Wl,-e,_DllMain@12 -lkernel32 -luser32 -lgcc
shasum -a 256 auh_tick.dll 2>/dev/null || sha256sum auh_tick.dll
