# Building auh_tick.dll / 編譯 auh_tick.dll

## Toolchain used for the shipped build

| Item | Version |
|---|---|
| Compiler | `i686-w64-mingw32-gcc (GCC) 16.2.0` (Homebrew `mingw-w64` 14.0.0, 32-bit target) |
| Linker | `GNU ld (GNU Binutils) 2.47.20260726` |
| Host | macOS on Apple Silicon (any host with the same cross toolchain should do) |

```bash
cd tools/auh_tick
./build.sh            # or: CC=/path/to/i686-w64-mingw32-gcc ./build.sh
```

Expected output for **All Under Heaven 1.0.5E B12** (Steam Workshop item 3854234806, file `auh_tick.dll` at the item root):

```
9c9f303fcbe8bc974505623305909e1c9b7e8a165bca064ac3d8b3930ad4407f  auh_tick.dll
```

Verified on 2026-12-16: a clean checkout of this folder rebuilt to exactly that hash. The link uses `--no-insert-timestamp`, so the result depends only on the sources and the toolchain; a different GCC or binutils version may produce a different (functionally equivalent) file.

The DLL imports only `KERNEL32.dll` and `USER32.dll` and exports three functions: `luaopen_auh_tick` (the Lua entry), `AuhMigrateW` and `AuhRelaunchW` (helpers started through `rundll32`).

## Generated files

`sites.h`, `battle_table.h`, `bt_port.h`, `xt_table.h` and `xt_place.h` are generated from the mod's map build (patch sites with their original bytes, battle-terrain and town/siege tables) and are checked in as used for the release.
