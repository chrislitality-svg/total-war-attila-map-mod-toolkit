# auh_tick.dll — 天下大同「勾选即玩」引擎补丁源码 / All Under Heaven tick-to-play engine patch

**简体中文**

《天下大同》的东亚与中亚扩展战役地图超出《阿提拉》原版引擎的多项硬上限（寻路位图宽度、战场地形对照、地区数等），同时在大型剧本中需要规避原版 C++ 空指针隐患并支持无损迁都与宗室姓名写入。从 1.0.5E B12 起（当前为 **1.0.5E B14g**，`1.0-cg-tdb7d`），Windows 版彻底告别启动补丁或 `.bat` 脚本：

- 补丁位于创意工坊条目根目录（`auh_tick.dll` / `auh_tick_mech118.dll`，两者逐字节相同）。玩家在官方启动器勾选「天下大同」时，模组自身的主菜单 Lua（`lua/fe_loader.lua`，附在原版 `lua_scripts\fe_script_header.lua` 末尾）通过 `package.loadlib` 从工坊文件夹载入它。**取消勾选即完全不载入**，绝不向游戏安装目录写入任何文件。
- 游戏运行后在内存中原子打补丁：先挂起其他线程，确认没有任何线程停在或将要返回到补丁范围内才写入；只要有一处不安全就整批放弃。DLL 会将自身固定在进程内存中，Lua 虚拟机切换或关闭时不会被卸载。
- 写入前逐字节核对 `Empire.Retail.dll` 版本、**58 个补丁位点**与 **44 处只读核对点**的原始机器码；**任何一处不符即全部不打**，并将详细诊断写入 `%LOCALAPPDATA%\xiyu\patch.log`。
- B14g 新增能力：
  - **`CW1` / `CW2` 内战刷兵空指针守卫**（`0x955c7a` / `0x731edb`）：防止无原版内战配置表的东方/西域势力在民心跌至 `-100` 触发城池或游牧内战检查时因 `[faction + 0x288] == NULL` 空指针闪退；
  - **`ARC` 事务官招募卡百科空指针守卫**：修复右键点击事务官招募卡查看百科时的空指针闪退；
  - **`auh_esf_run` 无损存档热修器**（`esfpatch.c` / `esf_core.c` / `lzstream.c`）：在独立后台线程对已关闭的 `.save` 执行严格校验的 CAAB/LZMA1 解码、真迁都与国际商路重路由（兼容 `FLOAT_ZERO` 海路与 `COMMERCE_RAIDS` 劫掠记录）、宗室姓氏无损补写、备份落盘（含 `天下大同_迁都存档.save` 恢复档）与写回二次读回校验，且在 32 位连续空闲虚拟内存低于安全阈值时主动拒绝以防崩溃。
- 纯内存补丁：不修改磁盘上的任何游戏本体文件；不触碰 DRM、`steam_api` 或防篡改；无任何网络、键盘或鼠标全局监听。`diag.c` 仅在游戏异常崩溃或退出时记录指令偏移与堆栈摘要，供玩家排查反馈。

**English**

The expanded Eurasia map of *All Under Heaven* exceeds several hard limits of the vanilla ATTILA engine (pathfinding bitmap width, battle-terrain lookup, region counts) while requiring targeted C++ null-pointer guards and lossless ESF save patching. Since 1.0.5E B12 (currently **1.0.5E B14g**, `1.0-cg-tdb7d`), the Windows Steam Workshop build needs no launcher patch or `.bat` script:

- The patch ships at the root of the Steam Workshop item (`auh_tick.dll` / `auh_tick_mech118.dll`, byte-identical). When the player ticks the mod in the official launcher, the mod's own main-menu Lua (`lua/fe_loader.lua`) loads it from the Workshop directory via `package.loadlib`. **Unticked means never loaded**; nothing is ever written into the game installation folder.
- Thread-safe all-or-nothing in-memory patching: other threads are suspended, and nothing is written unless no thread is executing in or returning into a patched range. The module pins itself so Lua VM resets never unload it.
- Before writing, it verifies the `Empire.Retail.dll` build and the original bytes of all **58 patch sites** and **44 read-only check sites**; **if a single byte differs, nothing is patched** and the exact reason is logged to `%LOCALAPPDATA%\xiyu\patch.log`.
- New in 1.0.5E B14g:
  - **`CW1` / `CW2` civil-war spawner null-pointer guards** (`0x955c7a` / `0x731edb`): safely handles factions without rows in `faction_civil_war_setups_tables` (`[faction + 0x288] == NULL`) when public order hits `-100` in settlements or hordes;
  - **`ARC` agent recruitment card encyclopedia guard**: prevents null character/faction pointer crashes on right-click encyclopedia lookup;
  - **`auh_esf_run` lossless save-game ESF worker** (`esfpatch.c` / `esf_core.c` / `lzstream.c`): runs in an isolated Win32 worker thread (zero Lua or engine object touches) with an original narrow LZMA1 codec and bounded CAAB parser to commit true capital relocation (rerouting `INTERNATIONAL_TRADE_ROUTE` graphs including `FLOAT_ZERO` tag-29 sea routes and `COMMERCE_RAIDS`) and royal family-name slots, complete with free-address-space guards, atomic `.auh_tmp` + `.auh_bak` + recovery saves, and full post-write readback verification.
- Memory-only on the engine: no game file on disk is altered; no DRM, `steam_api`, or anti-tamper code is touched; no network, keyboard, or mouse monitoring. `diag.c` records crash offsets and stack summaries solely for bug reports.

Build and byte-for-byte reproducibility: see [BUILD.md](BUILD.md). The earlier [`../winmm_proxy`](../winmm_proxy) (launcher-patch era up to 1.0.5E B11) is kept for historical reference.

## Files

| File | Purpose |
|---|---|
| `tick_patch.c`, `exports.def` | Lua entry `luaopen_auh_tick`, version/byte checks (58 sites / 44 checks), thread-safe all-or-nothing patch |
| `sites.h`, `stubs.S` | Patch site offsets, expected retail bytes, replacements, and assembly detour stubs (`CW1`, `CW2`, `ARC`, map & reload sites) |
| `esfpatch.c`, `esf_core.c`, `esf_core.h`, `lzstream.c` | Isolated Win32 ESF save-game patcher (`auh_esf_run`) + narrow LZMA1 codec for true capital relocation & royal surnames |
| `battle.c`, `battle_table.h`, `bt_port.h` | Campaign-hex → battle-terrain lookup for the expanded 2040×880 map |
| `xg.c`, `xv.c`, `tdb.c`, `xt_*.h` | Town / siege placement, reload guards, tile lookup cache |
| `mmwheel.c`, `mmw_logic.*` | Minimap mouse-wheel zoom routing |
| `migrate.c`, `relaunch.c` | Legacy `.bat` install cleanup prompt and multi-pack relaunch fallback |
| `diag.c` | Crash / access-violation offset and exit logging (`%LOCALAPPDATA%\xiyu\patch.log`) |
| `lua/` | Frontend Lua loader and main-menu version label snippets |
| `tests/` | Host-runnable C unit tests for CAAB surname patching, request parsing, and recovery-save timestamps |

Licence: same as this repository (see `LICENSE`).
