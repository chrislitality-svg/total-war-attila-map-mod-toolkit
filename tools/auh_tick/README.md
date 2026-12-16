# auh_tick.dll — 天下大同「勾选即玩」引擎补丁源码 / All Under Heaven tick-to-play engine patch

**简体中文**

天下大同的东亚大地图超出《阿提拉》原版引擎的几个上限（寻路位图宽度、战场地形对照、地区数等）。从 1.0.5E B12 起，Windows 版不再需要启动补丁或 bat：

- 补丁就是创意工坊条目根目录的 `auh_tick.dll`。玩家在官方启动器勾选「天下大同」时，模组自己的主菜单 Lua（`lua/fe_loader.lua`，附在原版 `lua_scripts\fe_script_header.lua` 末尾）用 `package.loadlib` 从工坊文件夹载入它。**取消勾选就不会载入**，游戏文件夹里不写任何文件。
- 游戏已经在运行时才打补丁：先暂停其他线程，确认没有任何线程停在、或将要返回到补丁范围内，才写入；只要有一处不安全就整批不写。DLL 会把自己固定住，Lua 关闭时不会被卸载。
- 打之前核对游戏 DLL（`empire.retail.dll`）版本、55 个补丁点和 41 处只读核对点的原始字节，**任何一处不符就全部不打**，并把原因写进 `%LOCALAPPDATA%\xiyu\patch.log`。
- 只改内存，不改硬盘上的游戏文件；不碰 DRM、steam_api 或防篡改；没有网络、键盘或鼠标监听。`diag.c` 只在游戏崩溃或退出时记下位置，方便回报问题。
- `migrate.c`：检测旧版 bat 安装（游戏根目录有旧的 winmm.dll 代理，或 data 里有旧包），玩家退出游戏后弹出对话框，经同意才清理。
- `relaunch.c`：备用机制。如果玩家没勾到条目里全部的 Mod 型包，就补进 `used_mods.txt` 后重开一次（B12 只有一个 Mod 型包，这段平常不会触发）。
- `lua/fe_version_label.lua`：把主菜单的版本号改成模组版本（例如「AUH 1.0.5E B12」），游戏本体版本移到鼠标提示。

**English**

The East Asia map of All Under Heaven exceeds several limits of the vanilla ATTILA engine (pathfinding bitmap width, battle-terrain lookup, region counts). From 1.0.5E B12 the Windows release needs no launcher patch or .bat file:

- The patch is `auh_tick.dll` at the root of the Steam Workshop item. When the player ticks the mod in the official launcher, the mod's own main-menu Lua (`lua/fe_loader.lua`, appended to the vanilla `lua_scripts\fe_script_header.lua`) loads it from the Workshop folder with `package.loadlib`. **Unticked means never loaded**; nothing is written into the game folder.
- It patches the running game: other threads are suspended, and nothing is written unless no thread is executing in, or about to return into, a patched range. The module pins itself so closing the Lua state cannot unload it.
- Before writing it checks the version of `empire.retail.dll` and the original bytes of all 55 patch sites and 41 read-only check sites; **if any site differs, nothing is patched** and the reason is logged to `%LOCALAPPDATA%\xiyu\patch.log`.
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
