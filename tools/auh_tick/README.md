# auh_tick.dll — 天下大同「勾選即玩」引擎補丁源碼 / All Under Heaven tick-to-play engine patch

**繁體中文**

天下大同的東亞大地圖超出《阿提拉》原版引擎的幾個上限（尋路位圖寬度、戰場地形對照、地區數等）。從 1.0.5E B12 起，Windows 版不再需要啟動補丁或 bat：

- 補丁就是工坊條目根目錄的 `auh_tick.dll`。玩家在官方啟動器勾選「天下大同」時，模組自己的主選單 Lua（`lua/fe_loader.lua`，放在原版 `lua_scripts\fe_script_header.lua` 的末尾）用 `package.loadlib` 從工坊資料夾載入它。**取消勾選就不會載入**，遊戲資料夾裡不寫任何檔案。
- 遊戲已經在跑時才打補丁：先暫停其他執行緒，確認沒有任何執行緒停在、或將要返回到補丁範圍內，才寫入；一處都不安全就整批不寫。DLL 會把自己釘住，Lua 關閉時不會被卸載。
- 打之前核對遊戲 DLL（`empire.retail.dll`）版本和 57 個補丁點的原始位元組，**任何一處不符就全部不打**，並把原因寫進 `%LOCALAPPDATA%\xiyu\patch.log`。
- 只改記憶體，不改硬碟上的遊戲檔；不碰 DRM、steam_api 或防篡改；沒有網路、鍵盤或滑鼠監聽。`diag.c` 只在遊戲崩潰或退出時記下位置，方便回報問題。
- `migrate.c`：偵測舊版 bat 安裝（遊戲根目錄有舊的 winmm.dll 代理，或 data 裡有舊包），玩家退出遊戲後跳出對話框，經同意才清理。
- `relaunch.c`：備用機制。若玩家沒勾到條目裡全部的 Mod 型包，就補進 `used_mods.txt` 後重開一次（B12 只有一個 Mod 型包，這段平常不會觸發）。
- `lua/fe_version_label.lua`：把主選單的版本號改成模組版本（例如「AUH 1.0.5E B12」），遊戲本體版本移到滑鼠提示。

**English**

The East Asia map of All Under Heaven exceeds several limits of the vanilla ATTILA engine (pathfinding bitmap width, battle-terrain lookup, region counts). From 1.0.5E B12 the Windows release needs no launcher patch or .bat file:

- The patch is `auh_tick.dll` at the root of the Steam Workshop item. When the player ticks the mod in the official launcher, the mod's own main-menu Lua (`lua/fe_loader.lua`, appended to the vanilla `lua_scripts\fe_script_header.lua`) loads it from the Workshop folder with `package.loadlib`. **Unticked means never loaded**; nothing is written into the game folder.
- It patches the running game: other threads are suspended, and nothing is written unless no thread is executing in, or about to return into, a patched range. The module pins itself so closing the Lua state cannot unload it.
- Before writing it checks the version of `empire.retail.dll` and the original bytes of all 57 patch sites; **if any site differs, nothing is patched** and the reason is logged to `%LOCALAPPDATA%\xiyu\patch.log`.
- Memory only: no game file on disk is changed; no DRM, steam_api or anti-tamper code is touched; no network, keyboard or mouse monitoring. `diag.c` only records where the game crashed or exited, for bug reports.
- `migrate.c` detects an old .bat install (our old winmm.dll proxy in the game folder or old packs in `data\`) and, after the game exits, asks the player before cleaning it up.
- `relaunch.c` is a fallback: if not all Mod-type packs of the item are ticked, it adds them to `used_mods.txt` and restarts the game once (B12 has a single Mod pack, so this normally does nothing).
- `lua/fe_version_label.lua` shows the mod version (e.g. "AUH 1.0.5E B12") in the main-menu version label and moves the game build into the tooltip.

Build and reproducibility: see [BUILD.md](BUILD.md). The earlier [`../winmm_proxy`](../winmm_proxy) (launcher-patch era, up to 1.0.5E B11) is kept for history.

## Files

| File | Purpose |
|---|---|
| `tick_patch.c` | Lua entry `luaopen_auh_tick`, version/byte checks, thread-safe all-or-nothing patch and rollback |
| `sites.h` | patch sites: offsets, expected bytes, replacements |
| `stubs.S` | the detour stubs |
| `battle.c`, `battle_table.h`, `bt_port.h` | campaign-hex → battle-terrain lookup for the larger map |
| `xg.c`, `xv.c`, `tdb.c`, `xt_*.h` | town / siege placement, reload guards, tile lookup cache |
| `mmwheel.c`, `mmw_logic.*` | minimap mouse-wheel zoom |
| `migrate.c`, `relaunch.c` | old-install cleanup helper, relaunch fallback |
| `diag.c` | crash and exit logging |
| `lua/` | the frontend Lua snippets shipped in the mod pack |

Licence: same as this repository (see `LICENSE`).
