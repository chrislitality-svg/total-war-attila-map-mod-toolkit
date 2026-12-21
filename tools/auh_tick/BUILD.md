# Building auh_tick.dll / 编译 auh_tick.dll

## Toolchain used for the shipped build

| Item | Version |
|---|---|
| Compiler | `i686-w64-mingw32-gcc (GCC) 16.2.0` (Homebrew `mingw-w64` 14.0.0, 32-bit target) |
| Linker | `GNU ld (GNU Binutils) 2.47.20260726` |
| Host | macOS on Apple Silicon (any host with the same cross toolchain should do) |

```bash
cd tools/auh_tick
./build.sh            # or: CC=i686-w64-mingw32-gcc ./build.sh
```

Expected output for **All Under Heaven 1.0.5E B14g** (`1.0-cg-tdb7d`, 58 patch sites / 44 check sites; Steam Workshop item `3854234806`, shipped identically as `auh_tick.dll` and `auh_tick_mech118.dll` at the item root):

```text
f58694b86ef397d3d470f98e32c3544dd16fadaa0603f7eed877a7943c7f416a  auh_tick.dll
```

Verified on 2026-12-21: a clean build of this folder produces that exact SHA-256 digest. The link uses `--no-insert-timestamp`, so the result depends only on the sources and the toolchain; a different GCC or binutils version may produce a different (functionally equivalent) binary.

The DLL imports only `KERNEL32.dll` and `USER32.dll` and exports four functions (`exports.def`): `luaopen_auh_tick` (the frontend Lua entry), `auh_esf_run` (worker-thread save-game ESF capital-move and royal-surname patcher), `AuhMigrateW`, and `AuhRelaunchW` (helpers started through `rundll32`).

## Release history

- **1.0.5E B14g** (`2026-12-21`, `1.0-cg-tdb7d`, 58 patch sites / 44 check sites): `f58694b86ef397d3d470f98e32c3544dd16fadaa0603f7eed877a7943c7f416a` — adds `CW1`/`CW2` settlement and horde civil-war null-pointer crash guards (`0x955c7a` / `0x731edb`), `ARC` agent-recruit encyclopedia null-pointer guard, and `auh_esf_run` lossless ESF capital relocation (`FLOAT_ZERO` + `COMMERCE_RAIDS` trade-route rerouting) and royal-surname fixes.
- **1.0.5E B12** (`2026-12-16`, 55 patch sites / 41 check sites): `9c9f303fcbe8bc974505623305909e1c9b7e8a165bca064ac3d8b3930ad4407f` — initial Workshop tick-to-play release.

## Generated files

`sites.h`, `battle_table.h`, `bt_port.h`, `xt_table.h` and `xt_place.h` are generated from the mod's map build (patch sites with their original bytes, battle-terrain and town/siege tables) and are checked in as used for the release.
