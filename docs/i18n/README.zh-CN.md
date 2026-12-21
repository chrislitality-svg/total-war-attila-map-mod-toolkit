<p align="center">
  <img src="../images/hero.jpg" alt="带淡淡六角网格的东亚水墨战役地图" width="100%">
</p>

<h1 align="center">Total War: ATTILA 地图 Mod 工具链</h1>

<p align="center">
  <b>像做软件一样做全面战争 Mod。</b><br>
  一本实战工程手册、可复用的 CLI 与工具库、下一代大地图架构规范，以及一份双端实装案例：<br>
  可复现的构建、离线闸门、相互隔离的脚本，一切都以原版为标尺。
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <b>简体中文</b> ·
  <a href="README.zh-TW.md">繁體中文</a> ·
  <a href="README.ja.md">日本語</a> ·
  <a href="README.ko.md">한국어</a> ·
  <a href="README.ru.md">Русский</a>
</p>

<p align="center">
  <a href="https://github.com/chrislitality-svg/total-war-attila-map-mod-toolkit/actions/workflows/ci.yml"><img alt="CI" src="https://github.com/chrislitality-svg/total-war-attila-map-mod-toolkit/actions/workflows/ci.yml/badge.svg"></a>
  <a href="https://github.com/chrislitality-svg/total-war-attila-map-mod-toolkit/releases"><img alt="Release" src="https://img.shields.io/github/v/release/chrislitality-svg/total-war-attila-map-mod-toolkit?label=release"></a>
  <a href="https://github.com/chrislitality-svg/all-under-heaven-release/releases"><img alt="All Under Heaven Mod" src="https://img.shields.io/badge/All%20Under%20Heaven-Play%20Mod%20(macOS)-b8860b"></a>
  <img alt="Python" src="https://img.shields.io/badge/python-3.10%20%7C%203.12-3776ab">
  <img alt="Lua" src="https://img.shields.io/badge/Lua-5.1%20%2F%20LuaJIT-2c2d72">
  <img alt="Game data" src="https://img.shields.io/badge/game%20data-not%20included-8a2b1d">
  <a href="../../LICENSE"><img alt="License" src="https://img.shields.io/badge/license-NC%20Share--Alike-4c1"></a>
</p>

<p align="center">
  <b>体验《天下大同》正式版：</b>
  <a href="https://steamcommunity.com/sharedfiles/filedetails/?id=3854234806">Steam 创意工坊（Windows 勾选即玩）</a> ·
  <a href="https://github.com/chrislitality-svg/all-under-heaven-release/releases">macOS 独立版</a> ·
  <a href="https://www.huyicun.cloud/theword/">官网与计划</a> ·
  <a href="https://discord.gg/A76Hmd9Fz">Discord 社群</a>
</p>

---

## 这是什么

小型全面战争 Mod 靠手工就能做：打开一个 pack，改几行，启动游戏，看一眼。大型 Mod 很快就超出这种做法。一旦有了扩幅战役地图、复杂脚本机制、二进制 UI 布局、成百上千个单位、多语言文本，以及多人（或并行 AI 代理）同时推进，同样的三件事会反复出问题：

- **没人说得清构建里有什么。** 某个 pack 被就地改过。修好一处的那次改动弄坏了另一处，却没人知道是哪次改动。
- **游戏是唯一的测试。** 每次检查都要启动一次、过一次加载画面、再有人盯着看，结果问题都由玩家发现。
- **修复留不住。** 同一个坑每隔几周就回来，每次又被另一个人撞上。

这个仓库记录了我们在制作与双端发布《*[天下大同](#案例研究天下大同)*》（在公元 395 年阿提拉战役中加入东亚与中亚的免费大型 Mod，已上线 Windows 创意工坊与 macOS）时如何走出这个困境。仓库分四层：

| 层 | 内容 | 适合谁 |
|---|---|---|
| **[手册](../handbook/README.md) 与 [下一代架构](../NEXT_GEN_ARCHITECTURE.md)** | 十一章、约 220 个实战排雷条目（症状、根因、修复、验证、适用范围），外加下一代大地图架构规范（单城行省 + 虚拟化文化治权、宏区 `ΔZ` 治理、`< 3 ms` Turn Bus 商路走廊、Warscape 攻城矩阵）。 | 所有制作与架构全面战争 Mod 的人 |
| **[`twkit/`](../../twkit/README.md) (`v0.4.0`)** | 可安装 CLI 与复用库：PFH4/PFH5 包读写、二进制 UI 布局解析/无损重排/克隆/静态检查（`twkit uic`）、创意工坊安全 VDF 生成、单调基线锁与四路读回验收（`twkit workshop`）、史料/禁词审查、突破 64 KB 的 Lua 存档、隔离打包与静态检查（含 `char_class_pattern`）、DB 增量闸门、多包冲突检测、`SHA256SUMS` 与 PS 5.1 发布闸门。 | 有脚本、UI、数据与工坊发布需求的作者 |
| **[模板](../../templates/README.md) 与 [Skill](../../skills/total-war-mod-engineering/SKILL.md)** | 覆盖可行性、史料、蓝图、派工单、交付报告、发布检查表、[单写者 Map-Reduce 集群四棒接力规范](../../templates/08-swarm-baton-spec.md)的即用模板与可移植 AI 代理技能。 | 团队与 AI 协同流水线 |
| **战役地图与引擎补丁流水线** | 全套战役地图二进制编译器、确定性地形流水线、九个以原版标定的地图检测器（`mapcheck`），以及 Windows 创意工坊“勾选即玩”内存扩展补丁与无损 ESF 迁都/国姓工作器源码（[`tools/auh_tick/`](../../tools/auh_tick)，`1.0.5E B14g`，58 处补丁位点）。 | 地图作者与底层工具开发者 |

> **不含任何游戏文件，以后也不会包含。** 所有工具都读取*你自己的*安装目录。pack、解包素材、`.dll`/`.esf` 二进制和构建产物由 `.gitignore`、CI 卫生测试和密钥扫描严格拦截。

## 生命周期

大型 Mod 是一条完整的六阶段工程流水线：先调研可行性与审核史料，再切分四条并行生产管线，由单写者总控串行合包，最后执行分层测试与工坊线上四路读回验收。

```mermaid
flowchart LR
    P1[1. 可行性调研<br/><i>ch.00 · pack</i>] --> P2[2. 史料收集与审核<br/><i>ch.05 · source-gate</i>]
    P2 --> P3[3. 蓝图与数值设计<br/><i>势力 · 数值 · 地图规划</i>]
    P3 --> P4[4. 四条并行管线<br/><i>地图 · 2D/UI · 3D · 数据/Lua</i>]
    P4 --> P5[5. 审核、合包与锁定<br/><i>step/uic/pins/workshop</i>]
    P5 --> P6[6. L0–L6 测试与发布<br/><i>ch.07 · ch.08 · readback</i>]
    P6 -. 经验固化为离线闸门 .-> P1
```

| 阶段 | 进入下一阶段前的闸门 | 本仓库工具与模板 |
|---|---|---|
| 1. 可行性调研 | 探明引擎硬限；零售格式（PFH4、ESF、UIC `Version077..097`）字节级无损往返；实测原版基线 | [`twkit.pack`](../../twkit/pack.py), [`twkit.ui`](../../twkit/ui/README.md), [`01-feasibility-study.md`](../../templates/01-feasibility-study.md) |
| 2. 史料收集与审核 | 有效行逐行带出处、零谥号/年代错乱词、存疑条目显式标 `to_verify` | [`twkit.design.source_gate`](../../twkit/design/source_gate.py), [`02-historical-audit.md`](../../templates/02-historical-audit.md) |
| 3. 蓝图与数值设计 | 势力、兵种数值、机制规格、美术清单、路网与水系图全部带原版对标基准；划定四棒接力边界 | [`03-design-spec.md`](../../templates/03-design-spec.md), [`04-work-order-brief.md`](../../templates/04-work-order-brief.md), [`08-swarm-baton-spec.md`](../../templates/08-swarm-baton-spec.md) |
| 4A–C. 地图、2D/UI 与 3D | 逻辑与原版对照区零偏差（`mapcheck`）；二进制 UI 通过 `twkit uic lint`；1× 图标与 3D 兵模并排对标原版 | [`tools/mapcheck/`](../../tools/mapcheck), [`twkit.ui.uic`](../../twkit/ui/uic.py), [`pytools/`](../../pytools), [`ref/esf_v2.py`](../../ref/esf_v2.py) |
| 4D. 数据、Lua 与文本 | 带 tag 增量表、Lua 静态检查零报错（含 `char_class_pattern`）、`loadstring+pcall` 隔离、`svchunk`、`.cuf` 字形齐备 | [`twkit.lua`](../../twkit/lua/README.md), [`twkit.db.step_gate`](../../twkit/db/step_gate.py) |
| 5. 审核、合包与锁定 | 单写者总控合包、单调 `SHA256SUMS` 与 DLL 哈希锁、零内嵌引号 VDF、PS 5.1/Batch 脚本过检 | [`twkit.release`](../../twkit/release/README.md), [`tools/pack_type_gate.py`](../../tools/pack_type_gate.py) |
| 6. L0–L6 测试与发布 | L0–L3 离线全绿、L4–L5 实机截图 + 32 位 `< 3,100 MB` 重载压测、L6 审片、工坊四路 `verify-readback` | [`tests/`](../../tests), [`tools/watchdog/`](../../tools/watchdog), [`07-release-checklist.md`](../../templates/07-release-checklist.md) |

这一切背后的七条工程原则见[第 01 章](../handbook/01-lifecycle.md)，超大规模战役架构演进方案见 [docs/NEXT_GEN_ARCHITECTURE.md](../NEXT_GEN_ARCHITECTURE.md)。

## 大型 Mod 都会遇到的五个问题

### 1. 长战役会忘记自己的状态

`cm:set_saved_value()` 把所有值放进**一个字符串**，存档用 16 位保存它的长度。Mod 的状态一旦超过 65,535 字节，读档就会重置所有脚本机制，而且没有任何报错。玩家只会反馈说：Mod 在第 70 回合后就不工作了。

[`twkit/lua/savestate/svchunk.lua`](../../twkit/lua/savestate) 把这个字符串拆成每块最多 30 KB 的数据块来保存，读档时再拼回去。旧存档仍可读取。某一块损坏时，已经解析成功的内容都会保留。[`svprune.lua`](../../twkit/lua/savestate/svprune.lua) 则防止角色死后，按角色生成的 key 不断堆积。

```lua
local svchunk = require("svchunk")
svchunk.install(cm, { prefix = "mymod_sv_", log = out })
```

CI 测试先用一个模拟的 campaign manager **复现这个 bug**，它像 16 位字段那样让长度回绕；然后演示 110 KB 的状态经过一次存档和读档后完好无损。

### 2. 一个脚本错误拖垮所有机制

所有战役脚本共用一个 Lua 状态，所以加载时的一个错误就可能让整个文件停摆。[`twkit/lua/bundle.py`](../../twkit/lua/bundle.py) 把每个机制包进各自的 `loadstring` + `pcall`。坏掉的模块只记一行日志，其余照常运行。功能开关关闭时，输出**字节一致**，所以只要翻转一个环境变量，就能二分定位回归。

```bash
python -m twkit.lua.bundle mechanics.json -o campaign/mymod_mechanics.lua
# BUNDLE_DONE 3f9a1c2e campaign/mymod_mechanics.lua (48210 bytes)
```

### 3. 静默失效的引擎调用与二进制 UI 暗伤

`pcall` 返回 true 说明不了什么：引擎可能直接忽略了调用，或者阿提拉内置 Lua 在处理 `%w`、`%d`、`[...]` 等字符类模式时发生行为偏移。二进制 UI 布局（`ui/...`）同样会静默出事：克隆节点残留重复 `uid`、悬空 `image_use` 引用，或把九宫格方形边角直接横向拉伸成巨型宽条。[`twkit/lua/lint.py`](../../twkit/lua/lint.py) 与 [`twkit/ui/uic.py`](../../twkit/ui/uic.py) 能在启动游戏前离线揪出这些静态隐患；运行时探针与视觉标准见[第 03 章](../handbook/03-campaign-scripting.md)与[第 09 章](../handbook/09-units-ui-art.md)。

### 4. 悄悄回退基线的构建步骤与工坊热修

当两个步骤改同一张表，或紧急热修基于旧目录打包时，先前修好的内容会悄无声息地蒸发。[`twkit/db/step_gate.py`](../../twkit/db/step_gate.py) 强制每一步遵守“只增不删改、逐行验外键与字形”的包进包出契约；[`twkit/release/workshop.py`](../../twkit/release/workshop.py) 则负责拦截脏文件、锁定基线与核心 DLL 哈希（`--base-sums` / `--lock-hash`）、生成零引号截断风险的四字段 VDF，并在 SteamCMD 上传后执行四路线上读回校验。

```bash
twkit step-gate base.pack out.pack --tag zz_mymod_int_factions --key-prefix mymod_fact_ --ref-pack "<game>/data/data.pack"
twkit workshop preflight dist/Tick_item --sums dist/SHA256SUMS --base-sums prev/SHA256SUMS --lock-hash auh_tick.dll=f58694b86ef397d3
twkit workshop verify-readback --before before.json --after after.json --local-bytes 1534298112 --changenote note.txt --changelog-html cl.html --anon-html anon.html
```

### 5. 音画与逻辑脱节，或撑爆 32 位虚拟内存的大地图

战役地图由底层逻辑文件（区域、高度、通行、寻路）与上层美术地形组成，且全部运行在 32 位 Windows 进程内（安全虚拟内存峰值红线 `< 3,100 MB`）。一旦美术与逻辑脱节，或重排了 `terrain.tile_list` 字符串表索引、漏清了 `lf_sea_height_map.dds` 的 mipmap，就会引发走上绝壁、AI 卡死河岸或多次读档闪退。下面的地图流水线通过九个以原版西半边标定的检测器，严保美术、逻辑与内存预算同步过关。

## 案例研究：天下大同

《天下大同（All Under Heaven）》是《**全面战争：阿提拉**》的免费大型历史战役 Mod，在公元 395 年的欧亚版图上完整扩展了从中亚河中、塔里木盆地到朝鲜半岛与日本的东亚世界，包含全新行省、水系、山脉、关隘、长城、无损 ESF 动态迁都与国姓机制，以及 141 首历史配乐。

> **立即体验模组：**
> - **Steam 创意工坊（Windows 勾选即玩 `1.0.5E B14g`）**：[主模组 (`3854234806`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3854234806) · [历史音乐包 (`3857589706`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3857589706) · [英文语言包 (`3857095570`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3857095570) · [双倍人数包 (`3858940794`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3858940794)
> - **macOS 独立发布版**：[all-under-heaven-release](https://github.com/chrislitality-svg/all-under-heaven-release/releases)
> - **路线图与玩家社区**：[huyicun.cloud/theword](https://www.huyicun.cloud/theword/) · [Discord 社区](https://discord.gg/A76Hmd9Fz)

| 部分 | 做什么 | 位置 |
|---|---|---|
| **格式编译器** | 读写并重新生成战役地图二进制文件：`map.hex`、`map_data.esf`、`pathfinding.ppd`、`hlp_data.esf`、`borders.pbd`、`trade_routes.ptd`、lookup TGA、`dynamic_resources.esf`。与零售版文件逐字节回环一致。 | [`pytools/`](../../pytools), [`s0/tools/maphex.py`](../../s0/tools/maphex.py), [`ref/esf_v2.py`](../../ref/esf_v2.py) |
| **Pack 与 UI 工具** | PFH4/PFH5 `.pack` 读写器、二进制 UIC 布局解析/克隆/静态检查、包类型闸门、RPFM 服务桥接。 | [`twkit/ui/`](../../twkit/ui), [`tools/pack.py`](../../tools/pack.py), [`tools/rpfm_mcp.py`](../../tools/rpfm_mcp.py) |
| **地形流水线 v2** | 高度 → 派生层 → 水 → 道路与河流 → 森林、地表、积雪与海色 → 统一做一次逻辑重建。每一步确定性包进、包出。 | [`out/codex_tasks/terrain_v2/`](../../out/codex_tasks/terrain_v2) |
| **mapcheck** | 九个地图缺陷检测器（D1–D9），每个都以同一张图未改动的原版西半边零分标定。 | [`tools/mapcheck/`](../../tools/mapcheck) |
| **海岸与湖泊辅助工具** | 海岸线、弯曲湖泊图块、alpha 湖泊（限制 layer-7 块尺寸 `<= 26×22`）、零泄漏海洋 mipmap、pack 收尾。 | [`tools/map11lib/`](../../tools/map11lib) |
| **引擎补丁与 ESF 工作器 (Windows)** | `auh_tick.dll`（`1.0.5E B14g` / `1.0-cg-tdb7d`，**58 处补丁位点 / 44 处校验位点**）：由前端 Lua 从工坊目录直接加载的“勾选即玩”大地图内存补丁、空指针防崩护栏（`CW1`/`CW2`/`ARC`），以及 `auh_esf_run` 无损 Win32 ESF 迁都与皇室国姓写入器。逐字节可复现构建（`f58694b8...`）。 | [`tools/auh_tick/`](../../tools/auh_tick), [`tools/winmm_proxy/`](../../tools/winmm_proxy) |

<p align="center"><img src="../diagrams/pipeline.svg" alt="流水线总览：输入、逻辑层、地形 v2 各步骤、闸门、发布路径" width="100%"></p>

### 地图流水线如何运作

#### 1. 原版就是标尺

我们地图的西半边与发行版游戏**字节一致**。每个地图检测器的调校目标，都是让这一半得零分。一个检测器若把原版那半边标成有问题，就是检测器错了，运行会以 `WEST_FAIL` 失败，而不是交出一个虚假的通过。生成出来的东半边，得分必须和原版西半边一样。像*每 1000 个陆地图块的树木数*、*随纬度变化的雪线*、*山体贴花间距*、*海色随离岸距离的变化*这类数值，都是**在原版上测出来的**，然后再复现出来，没有一个是猜的。

<p align="center"><img src="../images/ruler.jpg" alt="一把尺子和圆规，在量一张分成原版半边与新增半边的地图" width="80%"></p>

#### 2. 包进、包出，保持确定

```text
heights_derive_step.py BASE.pack HEIGHTS.npy OUT.pack
  Deterministic: no clock, no unseeded randomness; same inputs -> byte-identical OUT (run twice, compare sha).
  Members written: lf_height_map.dds, lf_height_map_lq.dds, lf_normal.dds, terrain.tile_list ...
  (everything else is copied byte for byte, member order and timestamps kept)
```

每一步都列出自己可以改动的成员。一道闸门（`G1 MEMBERS`）证明没有别的东西被动过。输入用 `SHA256SUMS_*` 清单固定，`terrain.tile_list` 字符串表严格保持 `append-only`（只追加不重排索引）。出现 bug 时，你可以**二分定位**：任何一步都能关掉，关掉之后的输出与没有这一步的运行字节一致。

#### 3. 先有山谷，山脉夹在其间

高度场从一个**山谷骨架**长出来。先布置河流和道路，再在它们之间抬起山脉。每条河都严格向下游切出，剖面采用在原版上测得的山谷剖面。城镇地基和奇观地基被精确冻结。逻辑与美术保持同步：不可通行的六角格看起来像山，可通行的则不像（检测器 D6，*误导性地形*）。

```mermaid
flowchart LR
    A[设计表<br/>河流 · 道路 · 关隘] --> B[山谷骨架]
    B --> C[山谷之间的山脉<br/>平滑取大的山脚, 柔和山脊]
    C --> D[河流向下游切出<br/>原版山谷剖面]
    D --> E[冻结城镇, 奇观,<br/>湖盆]
    E --> F[推导法线, LQ, CHMF,<br/>在新山脊上放山体贴花]
    F --> G{mapcheck D1–D9<br/>对比原版西半边}
    G -- NOT_WORSE --> H[下一个槽位]
    G -- WORSE --> X[回退此步并报告]
```

#### 4. 逻辑只重建一次，而不是十次

水、浅滩、道路和山脊都会改动逻辑六角格。这些步骤都只写**掩码**。最后由唯一的 `logic_regen_step.py` 把 `pathfinding.ppd`、`map_data.esf` 和 AI 的高层寻路器一次性重建。此前每个步骤各自重建逻辑、互相覆盖，造成了一连串崩溃和过期的寻路数据，这个做法终结了它们。

#### 5. 道路是图问题

`road_logic.py` 读取道路边掩码，只保留成对的边。它修剪断头的支线、去掉重复连接，然后对每块陆地上的每个城镇群，用多源 Dijkstra 把它们连起来。代价是坡度，再加上靠近已有道路时的惩罚（不要并行重复）和靠近外势力城镇时的惩罚。大河按海处理，道路只能在浅滩处过河。`plan_rivers.py` 把小河建成**由原版 2×2 河流块组成的下坡树**：每个逻辑六角格一块，端口朝向六角格的方向。

#### 6. 先过闸门，再用眼睛看

<p align="center"><img src="../images/gates.jpg" alt="城门前，守卫在检查地图卷轴" width="80%"></p>

| 检测器 | 抓什么 | 原版标定 |
|---|---|---|
| D1 | 沙漠或亚热带地面上的雪 | 西半边沙漠：0 个雪簇 |
| D2 | 锯齿状、阶梯状的海岸线 | 西半边海岸剖面 |
| D3 | 山地和河岸之外的陡坡 | 西半边 > 56° 的簇 |
| D4 | 碎片：孤立的小丘、小岛、水洼 | 西半边数量 |
| D5 | 悬空或埋入地下的摆件、游离的城墙块 | 西半边占地余量 |
| D6 | 不可通行却平坦、可通行却高山 | 按逻辑类别统计的西半边地势 |
| D7 | 生硬可见的边缘（一切都必须羽化） | 西半边边缘锐度 |
| D8 | 画出的水与逻辑水不一致的湖盆 | 西半边湖泊 |
| D9 | 水与贴花的 z-fighting、黑色河带 | 西半边重叠 |

之后 `compare.py` 用 23 个数字把候选版本与其基线做比较。结论是 `MAPCHECK_VS_BASE NOT_WORSE` 或 `WORSE`。这些数字只负责过滤。最终的裁判是人：在玩家的镜头视角下，拿游戏与原版并排对照着看。

#### 7. 单写者 Map-Reduce AI 集群流水线

<p align="center"><img src="../images/collab.jpg" alt="一位制图大师指挥机械书吏在地图桌前工作" width="80%"></p>

只要有两个代理同时并发修改 `.pack`、`.esf` 或 `.dds` 二进制文件，多代理协作就必定翻车。我们的工程流把**并行只读勘探（Map）**与**单写者四棒串行合包（Reduce）**严格拆开（完整协议见 [`templates/08-swarm-baton-spec.md`](../../templates/08-swarm-baton-spec.md) 与[第 10 章](../handbook/10-working-with-ai-agents.md)）：

```mermaid
sequenceDiagram
    participant H as 开发者
    participant P as 架构规划与审计总控
    participant S as 并行只读勘探集群
    participant W as 单写者集成管线（Baton 1–4）
    H->>P: 目标 + 审美标尺（看齐原版质感，严守零崩溃底线）
    P->>S: 并发只读排查（原版基线实测、坐标提取、史料核验、UI/DB 差异扫描）
    S-->>P: 结构化 JSON/CSV 清单 + 固定的 SHA-256 基线
    P->>W: 四棒规格书：白名单成员、32 位内存预算、熔断回滚红线
    W->>W: Baton 1 (地形/逻辑) -> Baton 2 (摆件/植被) -> Baton 3 (基线锁定) -> Baton 4 (压测验收)
    W-->>P: mapcheck + twkit 全套闸门 + REPORT + 单调 SHA256SUMS
    P->>H: 复核 diff 与实机同机位画面；签发上线或整步干净回滚
```

仓库中 `out/codex_tasks/` 目录名源自早期历史派工单；由于固定哈希清单与 Python 导入路径直接引用该路径，予以原样保留。

## 开源精神、谦逊创作与 Submod 自由

> *“傲慢是创作的原罪。我们深知一家之言难尽完美，始终虚心接受每一条意见与批评。相比闭门造车，更希望阿提拉 Mod 社区百花齐放，让每位玩家都能玩到真正喜欢的 Mod。”*

- **把工具与踩坑经验留在阳光下**：无论是二进制格式解析器、UI 静态检查、工坊发布校验，还是每一次 32 位引擎崩溃的复盘，只要能拆成通用工具和手册条目，我们都开源在这里，让后来的作者不必在同样的引擎暗坑里再熬几个通宵。
- **制作 Submod 无需任何前置授权**：欢迎任何作者基于《天下大同》制作数值改动、剧本扩展、兵模美化、多语言翻译或新机制 Submod，**无需事先申请许可，只需在简介中注明基于本模组即可**。无冲突扩展规范（带前缀 DB 碎片、Turn Bus 事件监听与二进制覆盖红线）详见 [docs/NEXT_GEN_ARCHITECTURE.md](../NEXT_GEN_ARCHITECTURE.md)。

## 快速开始

```bash
git clone https://github.com/chrislitality-svg/total-war-attila-map-mod-toolkit.git
cd total-war-attila-map-mod-toolkit
python3 -m venv .venv && . .venv/bin/activate
pip install -r requirements-dev.txt
pip install --no-deps -e .               # 安装 `twkit` 命令行 (v0.4.0)
pytest                                   # 386 项合成夹具测试，无需安装游戏本体
luajit tests/lua/test_savestate.lua      # Lua 存档状态测试（任意 Lua 5.1 均可）
```

用 `twkit` 运行全流程各阶段工程闸门：

```bash
twkit pack info "<path to>/data.pack"
twkit source-gate design/ --required-cols id,name,source --id-col id --ban-list design/ban.txt
twkit lua-lint path/to/campaign/scripts
twkit lua-bundle mechanics.json -o campaign/mymod_mechanics.lua
twkit uic tree path/to/mod.pack --member "ui/campaign ui/settlement_panel" --depth 3
twkit uic lint path/to/mod.pack --fail-on warning
twkit step-gate before.pack after.pack --tag zz_mymod_int_units
twkit pack-check dist/ --require-type movie
twkit pins create dist/ -o dist/SHA256SUMS --base-dir dist && twkit pins verify dist/SHA256SUMS --strict-extra dist
twkit ps-gate dist/installers/
twkit workshop preflight dist/Tick_item --sums dist/SHA256SUMS --base-sums prev/SHA256SUMS
twkit workshop vdf --appid 325610 --item-id 3854234806 --content-dir dist/Tick_item --changenote-file note.txt -o item.vdf
twkit workshop verify-readback --before before.json --after after.json --local-bytes 1534298112 --changenote note.txt
```

对你构建的战役地图 pack 运行地图闸门：

```bash
python3 tools/mapcheck/mapcheck.py --x my_map.pack --out runs/mine
python3 tools/mapcheck/compare.py runs/mine/mapcheck.json runs/base/mapcheck.json
```

完整的地形流水线需要从你自己的游戏中提取的输入（原版地形、基础地图 pack），放在 `SHA256SUMS_*` 清单期望的位置。脚本会自己找到仓库根目录。要指向别处，请设置 `AUH_ROOT`；如果你的 `data.pack` 不在默认的 Steam 位置，请设置 `ATTILA_DATA_PACK`。

## 用于其他全面战争作品

| 部分 | 可移植性 |
|---|---|
| 手册原则（第 00、01、05–10 章）、`docs/NEXT_GEN_ARCHITECTURE.md` 与 `templates/` | 任何游戏 Mod |
| `twkit pack`、`twkit pack-check`、`twkit step-gate` | 任意未加密 PFH4/PFH5 pack（`--font` 使用阿提拉 `.cuf` 布局） |
| `twkit uic`（`tree`、`roundtrip`、`lint`） | Warscape 二进制 UI 布局文件（`Version077..097`，阿提拉与罗马 II 世代） |
| `twkit workshop`（`vdf`、`preflight`、`verify-readback`） | 任何通过 SteamCMD 上传维护的 Steam 创意工坊 Mod |
| `twkit source-gate`、`twkit pins`、`twkit ps-gate` | 任意 Mod（CSV/TSV/`.loc`/文本审查、`SHA256SUMS`、Windows PS 5.1/批处理） |
| `twkit lua-bundle` | 任何有战役 Lua 的作品（`loadstring` + `pcall` 是标准 Lua 5.1） |
| `twkit lua-lint` | 任何作品（`missing_api` 与 `char_class_pattern` 针对阿提拉标定，可按作品自定义） |
| `twkit/lua/savestate` | campaign manager 把 `cm.saved_values` 存在一个字符串里的作品。请先在你的作品上运行测试 |
| 战役地图编译器、地形流水线与 `tools/auh_tick/` | 阿提拉（`auh_tick.dll` 面向 32 位 Windows Steam 版 `Attila.exe` `v1.6.0 build 9772.1675986`） |

## 仓库结构

```text
docs/handbook/    全面战争 Mod 工程手册（11 章，约 220 个排雷条目）
docs/             ARCHITECTURE.md、DESIGN_PRINCIPLES.md、NEXT_GEN_ARCHITECTURE.md、示意图与多语译本
twkit/            可安装 CLI 与复用库 (v0.4.0)：pack、ui/uic、design/、lua/、db/、release/workshop
templates/        第 1–6 阶段即用模板与 08-swarm-baton-spec.md 四棒接力规范
skills/           可移植 Agent Skill（total-war-mod-engineering）
AGENTS.md         AI 编程助手协作守则与本地验证命令
tools/auh_tick/   1.0.5E B14g Windows 勾选即玩引擎补丁源码（58 处位点）与无损 ESF 工作器
tools/            pack I/O、mapcheck 闸门（D1–D9）、map11lib 海岸工具、RPFM 桥接、watchdog/
pytools/          T1–T4 格式编译器、hexbuild、HLP、动态资源、build_mod 编排
s0/tools/         map.hex 读写器
ref/              ESF 解析器（CA 的 LEB128 变体与节点树）
out/codex_tasks/  terrain v2 步骤与库（历史工作单路径，名称被清单引用）
out/build/        步骤引用的共享库（瓦片、法线、树木、地标、几何）
tests/            386 项合成数据 pytest 测试套件与 tests/lua/ LuaJIT 测试
```

<p align="center"><img src="../diagrams/grids.svg" alt="同一张战役地图的四套坐标网格" width="100%"></p>

更多细节：[docs/ARCHITECTURE.md](../ARCHITECTURE.md) · [docs/NEXT_GEN_ARCHITECTURE.md](../NEXT_GEN_ARCHITECTURE.md) · [docs/DESIGN_PRINCIPLES.md](../DESIGN_PRINCIPLES.md) · [CHANGELOG.md](../../CHANGELOG.md)

## 局限，请务必阅读

- **`twkit/` 与 `tools/auh_tick/` 是整洁、独立可复现的部分。** `twkit` 文档齐备并由 386 项合成单元测试覆盖；`tools/auh_tick/` 使用 `i686-w64-mingw32-gcc` 可逐字节复现线上二进制。Python 地图流水线（`out/codex_tasks/`）则是高强度迭代下产出的研究代码，部分注释为中文，模块带有清单锁定的轮次后缀（`_r4`、`_d10`）。
- **地图常数属于我们自己的地图。** 地图大小是 `2040×880` 个六角格，东亚与中亚新增区从六角格第 `940` 列开始。方法是通用的，数字不是。
- **已在阿提拉双端（Windows 与 macOS）实装验证。** 《天下大同》目前在 32 位 Windows Steam 版（创意工坊勾选即玩 `1.0.5E B14g`）与 Feral macOS 版上同步正式运行。手册的每个条目都写明适用范围；对“其他作品里大概也一样”的说法，请一律当作待验证的假设。
- 没有从你本地正版游戏中提取的输入，地形流水线无法端到端运行，而这些输入我们绝不分发。
- 模组自身的史实数据表、美术资产和叙事文本不在这里。`twkit` 只收录改写后的通用工程组件，以便服务任何 Mod。

## 参与贡献

欢迎提交 Pull Request，也欢迎按同样格式（症状、原因、修复、验证、适用范围）补充手册条目。请阅读 [CONTRIBUTING.md](../../CONTRIBUTING.md)。简单说：每个 PR 只改一件事，测试通过，地图步骤保持确定性并附上闸门输出，绝不含游戏数据。

## 致谢

- [CampaignMapToolkit / CAIME](https://github.com/TW-Campaign-Map-Modding-Team/CampaignMapToolkit)，我们的 T2–T4 工具是把它的导出器移植到 Python 的结果。参见 [NOTICE](../../NOTICE)。
- [RPFM](https://github.com/Frodo45127/rpfm)（MIT），用于 pack 和数据库工作，并用来交叉核对 HLP 布局。
- [etwng](https://github.com/taw/etwng)（MIT，Tomasz Wegrzanowski；UI 格式逆向归功于 taw、alpaca 与 Cpecific），其 `ui2xml`/`xml2ui` 规范启发了 `twkit/ui/uic.py`。参见 [NOTICE](../../NOTICE)。
- Creative Assembly 与 Feral Interactive，感谢《全面战争：阿提拉》。这是非官方的玩家社区开源项目，与官方无关联，亦未获官方背书。

## 许可证

见 [LICENSE](../../LICENSE) / [NOTICE](../../NOTICE)。

## 联系方式

维护者：**harrypotermac@gmail.com**。安全问题请发邮件，不要公开提 issue（见 [SECURITY.md](../../SECURITY.md)）。
