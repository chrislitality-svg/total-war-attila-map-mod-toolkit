> **Superseded / 已被取代**: from All Under Heaven 1.0.5E B12 the patch ships as [`tools/auh_tick`](../auh_tick) (loaded by the mod itself, no launcher patch). This folder documents the winmm.dll launcher-patch era (up to B11). / 自 1.0.5E B12 起改用 [`tools/auh_tick`](../auh_tick)（由模組自己載入，不需啟動補丁），本資料夾保留作為 B11 以前的紀錄。

# winmm.dll proxy — 天下大同 Windows 啟動補丁源碼 / All Under Heaven Windows engine patch

**繁體中文**

天下大同的東亞大地圖超出了《阿提拉》原版引擎的幾個上限（尋路位圖寬度、戰場地形對照等）。Windows 版靠這個 `winmm.dll` 代理在**記憶體裡**打補丁：

- 放在遊戲根目錄即生效；**刪掉這一個檔案就恢復原版**。硬碟上的任何遊戲檔都不修改。
- 遊戲引擎在 `empire.retail.dll`（`Attila.exe` 只是啟動器）。1.0.5E 版共 55 個補丁點，另有 41 處只讀核對點；每處都在 `sites.h` 裡列明偏移、原始位元組與替換內容。
- 打之前核對遊戲 DLL 版本與每處原始位元組；**任何一處不符就全部不打**並寫日誌到 `%LOCALAPPDATA%\xiyu\patch.log`。
- 不碰 DRM、steam_api 或防篡改；沒有網路、鍵盤或滑鼠監聽。`diag.c` 只在遊戲崩潰或自行退出時記錄位置，方便排錯。
- 其餘 194 個 winmm 匯出全部轉給系統的 winmm.dll。

**English**

All Under Heaven's East Asia map exceeds several limits of the vanilla ATTILA engine (pathfinding bitmap width, battle-terrain lookup, etc.). On Windows this `winmm.dll` proxy patches them **in memory only**:

- Drop it into the game folder; **delete this one file to return to vanilla**. No game file on disk is modified.
- The engine lives in `empire.retail.dll` (`Attila.exe` is only a launcher). The 1.0.5E build has 55 patch sites plus 41 read-only check sites; each is listed in `sites.h` with its offset, expected bytes and replacement.
- Before writing it checks the game DLL version and the original bytes of every site; **if any site differs, nothing is patched** and a log is written to `%LOCALAPPDATA%\xiyu\patch.log`.
- It does not touch DRM, steam_api or anti-tamper code, and has no network, keyboard or mouse monitoring. `diag.c` only logs where the game crashed or exited, for bug reports.
- The other 194 winmm exports are forwarded to the system winmm.dll.

## Build

```bash
./build.sh   # needs i686-w64-mingw32-gcc
```

Expected output (1.0.5E B07, byte-identical reproducible build):

```
249bc0d999cf35c2cce1b85406c9a34cddd586760906f55b0ffbd4c2bf70f64d  winmm.dll
```

`sites.h`, `battle_table.h`, `xt_table.h`, `xt_place.h` and `fwd.S` are generated from the mod's map build and are checked in as-is.

## Files

| File | Purpose |
|---|---|
| `xiyu_patch.c` | DllMain, version/byte checks, all-or-nothing patch and rollback |
| `sites.h` | patch sites: offsets, expected bytes, replacement bytes |
| `battle.c`, `battle_table.h`, `bt_port.h` | campaign-hex → battle-terrain lookup for the larger map |
| `xg.c`, `xv.c`, `tdb.c`, `xt_*.h` | town / siege placement tables for the larger map |
| `diag.c` | crash and exit logging |
| `stubs.S`, `fwd.S`, `winmm.def`, `gen_fwd.py` | export forwarding to the system winmm.dll |

Licence: same as this repository (see `LICENSE`).
