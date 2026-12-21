<p align="center">
  <img src="../images/hero.jpg" alt="帶淡淡六角網格的東亞水墨戰役地圖" width="100%">
</p>

<h1 align="center">Total War: ATTILA 地圖 Mod 工具鏈</h1>

<p align="center">
  <b>像做軟體一樣做全面戰爭 Mod。</b><br>
  一本實戰工程手冊、可重複使用的 CLI 與工具庫、下一代大地圖架構規範，以及一份雙端實裝案例：<br>
  可重現的建置、離線閘門、彼此隔離的腳本，一切都以原版為標尺。
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.zh-CN.md">简体中文</a> ·
  <b>繁體中文</b> ·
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
  <b>體驗《天下大同》正式版：</b>
  <a href="https://steamcommunity.com/sharedfiles/filedetails/?id=3854234806">Steam 工作坊（Windows 勾選即玩）</a> ·
  <a href="https://github.com/chrislitality-svg/all-under-heaven-release/releases">macOS 獨立版</a> ·
  <a href="https://www.huyicun.cloud/theword/">官網與計畫</a> ·
  <a href="https://discord.gg/A76Hmd9Fz">Discord 社群</a>
</p>

---

## 這是什麼

小型全面戰爭 Mod 靠手工就能做：打開一個 pack，改幾列資料，啟動遊戲，看一眼。大型 Mod 很快就超出這種做法。一旦有了擴幅戰役地圖、複雜腳本機制、二進位 UI 版面、成百上千個單位、多語言文字，以及多人（或並行 AI 代理）同時推進，同樣的三件事會反覆出問題：

- **沒人說得清建置裡有什麼。** 某個 pack 被就地修改過。修好一處的那次修改弄壞了另一處，卻沒人知道是哪次修改。
- **遊戲是唯一的測試。** 每次檢查都要啟動一次、跑一次載入畫面、再有人盯著看，結果問題都由玩家發現。
- **修正留不住。** 同一個坑每隔幾週就回來，每次又被另一個人踩到。

這個儲存庫記錄了我們在製作與雙端發布《*[天下大同](#案例研究天下大同)*》（在公元 395 年阿提拉戰役中加入東亞與中亞的免費大型 Mod，已上線 Windows 工作坊與 macOS）時如何走出這個困境。儲存庫分四層：

| 層 | 內容 | 適合誰 |
|---|---|---|
| **[手冊](../handbook/README.md) 與 [下一代架構](../NEXT_GEN_ARCHITECTURE.md)** | 十一章、約 220 個實戰排雷條目（症狀、根因、修復、驗證、適用範圍），外加下一代大地圖架構規範（單城行省 + 虛擬化文化治權、宏區 `ΔZ` 治理、`< 3 ms` Turn Bus 商路走廊、Warscape 攻城矩陣）。 | 所有製作與架構全面戰爭 Mod 的人 |
| **[`twkit/`](../../twkit/README.md) (`v0.4.0`)** | 可安裝 CLI 與重複使用庫：PFH4/PFH5 包讀寫、二進位 UI 版面解析/無損重排/複製/靜態檢查（`twkit uic`）、工作坊安全 VDF 生成、單調基線鎖與四路讀回驗收（`twkit workshop`）、史料/禁詞審查、突破 64 KB 的 Lua 存檔、隔離打包與靜態檢查（含 `char_class_pattern`）、DB 增量閘門、多包衝突檢測、`SHA256SUMS` 與 PS 5.1 發布閘門。 | 有腳本、UI、資料與工作坊發布需求的作者 |
| **[模板](../../templates/README.md) 與 [Skill](../../skills/total-war-mod-engineering/SKILL.md)** | 覆蓋可行性、史料、藍圖、派工單、交付報告、發布檢查表、[單寫者 Map-Reduce 叢集四棒接力規範](../../templates/08-swarm-baton-spec.md)的即用模板與可移植 AI 代理技能。 | 團隊與 AI 協同流水線 |
| **戰役地圖與引擎修補流水線** | 全套戰役地圖二進位編譯器、確定性地形流水線、九個以原版校準的地圖偵測器（`mapcheck`），以及 Windows 工作坊「勾選即玩」記憶體擴展修補與無損 ESF 遷都/國姓工作器原始碼（[`tools/auh_tick/`](../../tools/auh_tick)，`1.0.5E B14g`，58 處修補位點）。 | 地圖作者與底層工具開發者 |

> **不含任何遊戲檔案，以後也不會包含。** 所有工具都讀取*你自己的*安裝目錄。pack、解出的素材、`.dll`/`.esf` 二進位和建置產物由 `.gitignore`、CI 衛生測試和金鑰掃描嚴格攔截。

## 生命週期

大型 Mod 是一條完整的六階段工程流水線：先調研可行性與稽核史料，再切分四條並行生產管線，由單寫者總控依序合包，最後執行分層測試與工作坊線上四路讀回驗收。

```mermaid
flowchart LR
    P1[1. 可行性調研<br/><i>ch.00 · pack</i>] --> P2[2. 史料收集與稽核<br/><i>ch.05 · source-gate</i>]
    P2 --> P3[3. 藍圖與數值設計<br/><i>勢力 · 數值 · 地圖規劃</i>]
    P3 --> P4[4. 四條並行管線<br/><i>地圖 · 2D/UI · 3D · 資料/Lua</i>]
    P4 --> P5[5. 稽核、合包與鎖定<br/><i>step/uic/pins/workshop</i>]
    P5 --> P6[6. L0–L6 測試與發布<br/><i>ch.07 · ch.08 · readback</i>]
    P6 -. 經驗固化為離線閘門 .-> P1
```

| 階段 | 進入下一階段前的閘門 | 本倉庫工具與模板 |
|---|---|---|
| 1. 可行性調研 | 探明引擎硬限；零售格式（PFH4、ESF、UIC `Version077..097`）位元組級無損往返；實測原版基線 | [`twkit.pack`](../../twkit/pack.py), [`twkit.ui`](../../twkit/ui/README.md), [`01-feasibility-study.md`](../../templates/01-feasibility-study.md) |
| 2. 史料收集與稽核 | 有效行逐行帶出處、零諡號/年代錯亂詞、存疑條目顯式標 `to_verify` | [`twkit.design.source_gate`](../../twkit/design/source_gate.py), [`02-historical-audit.md`](../../templates/02-historical-audit.md) |
| 3. 藍圖與數值設計 | 勢力、兵種數值、機制規格、美術清單、路網與水系圖全部帶原版對標基準；劃定四棒接力邊界 | [`03-design-spec.md`](../../templates/03-design-spec.md), [`04-work-order-brief.md`](../../templates/04-work-order-brief.md), [`08-swarm-baton-spec.md`](../../templates/08-swarm-baton-spec.md) |
| 4A–C. 地圖、2D/UI 與 3D | 邏輯與原版對照區零偏差（`mapcheck`）；二進位 UI 通過 `twkit uic lint`；1× 圖示與 3D 兵模並排對標原版 | [`tools/mapcheck/`](../../tools/mapcheck), [`twkit.ui.uic`](../../twkit/ui/uic.py), [`pytools/`](../../pytools), [`ref/esf_v2.py`](../../ref/esf_v2.py) |
| 4D. 資料、Lua 與文字 | 帶 tag 增量表、Lua 靜態檢查零報錯（含 `char_class_pattern`）、`loadstring+pcall` 隔離、`svchunk`、`.cuf` 字形齊備 | [`twkit.lua`](../../twkit/lua/README.md), [`twkit.db.step_gate`](../../twkit/db/step_gate.py) |
| 5. 稽核、合包與鎖定 | 單寫者總控合包、單調 `SHA256SUMS` 與 DLL 雜湊鎖、零內嵌引號 VDF、PS 5.1/Batch 腳本過檢 | [`twkit.release`](../../twkit/release/README.md), [`tools/pack_type_gate.py`](../../tools/pack_type_gate.py) |
| 6. L0–L6 測試與發布 | L0–L3 離線全綠、L4–L5 實機截圖 + 32 位元 `< 3,100 MB` 重載壓測、L6 審片、工作坊四路 `verify-readback` | [`tests/`](../../tests), [`tools/watchdog/`](../../tools/watchdog), [`07-release-checklist.md`](../../templates/07-release-checklist.md) |

這一切背後的七條工程原則見[第 01 章](../handbook/01-lifecycle.md)，超大規模戰役架構演進方案見 [docs/NEXT_GEN_ARCHITECTURE.md](../NEXT_GEN_ARCHITECTURE.md)。

## 大型 Mod 都會遇到的五個問題

### 1. 長戰役會忘記自己的狀態

`cm:set_saved_value()` 把所有值放進**一個字串**，存檔用 16 位元記錄它的長度。Mod 的狀態一旦超過 65,535 位元組，讀檔就會重置所有腳本機制，而且沒有任何錯誤訊息。玩家只會回報說：Mod 在第 70 回合之後就不運作了。

[`twkit/lua/savestate/svchunk.lua`](../../twkit/lua/savestate) 把這個字串拆成每塊最多 30 KB 的資料塊來儲存，讀檔時再拼回去。舊存檔仍可讀取。某一塊損毀時，已經解析成功的內容都會保留。[`svprune.lua`](../../twkit/lua/savestate/svprune.lua) 則防止角色死亡後，依角色產生的 key 不斷堆積。

```lua
local svchunk = require("svchunk")
svchunk.install(cm, { prefix = "mymod_sv_", log = out })
```

CI 測試先用一個模擬的 campaign manager **重現這個 bug**，它像 16 位元欄位那樣讓長度繞回；然後示範 110 KB 的狀態經過一次存檔和讀檔後完好無損。

### 2. 一個腳本錯誤拖垮所有機制

所有戰役腳本共用一個 Lua 狀態，所以載入時的一個錯誤就可能讓整個檔案停擺。[`twkit/lua/bundle.py`](../../twkit/lua/bundle.py) 把每個機制包進各自的 `loadstring` + `pcall`。壞掉的模組只記錄一行日誌，其餘照常執行。功能開關關閉時，輸出**位元組一致**，所以只要切換一個環境變數，就能二分定位迴歸。

```bash
python -m twkit.lua.bundle mechanics.json -o campaign/mymod_mechanics.lua
# BUNDLE_DONE 3f9a1c2e campaign/mymod_mechanics.lua (48210 bytes)
```

### 3. 靜默失效的引擎呼叫與二進位 UI 暗傷

`pcall` 回傳 true 說明不了什麼：引擎可能直接忽略了呼叫，或者阿提拉內建 Lua 在處理 `%w`、`%d`、`[...]` 等字元類別模式時發生行為偏移。二進位 UI 版面（`ui/...`）同樣會靜默出事：複製節點殘留重複 `uid`、懸空 `image_use` 參照，或把九宮格方形邊角直接橫向拉伸成巨型寬條。[`twkit/lua/lint.py`](../../twkit/lua/lint.py) 與 [`twkit/ui/uic.py`](../../twkit/ui/uic.py) 能在啟動遊戲前離線揪出這些靜態隱患；執行期探針與視覺標準見[第 03 章](../handbook/03-campaign-scripting.md)與[第 09 章](../handbook/09-units-ui-art.md)。

### 4. 悄悄回退基線的建置步驟與工作坊熱修

當兩個步驟修改同一張表，或緊急熱修基於舊目錄打包時，先前修好的內容會悄無聲息地蒸發。[`twkit/db/step_gate.py`](../../twkit/db/step_gate.py) 強制每一步遵守「只增不刪改、逐列驗外鍵與字形」的 pack 進 pack 出契約；[`twkit/release/workshop.py`](../../twkit/release/workshop.py) 則負責攔截髒檔案、鎖定基線與核心 DLL 雜湊（`--base-sums` / `--lock-hash`）、生成零引號截斷風險的四欄位 VDF，並在 SteamCMD 上傳後執行四路線上讀回校驗。

```bash
twkit step-gate base.pack out.pack --tag zz_mymod_int_factions --key-prefix mymod_fact_ --ref-pack "<game>/data/data.pack"
twkit workshop preflight dist/Tick_item --sums dist/SHA256SUMS --base-sums prev/SHA256SUMS --lock-hash auh_tick.dll=f58694b86ef397d3
twkit workshop verify-readback --before before.json --after after.json --local-bytes 1534298112 --changenote note.txt --changelog-html cl.html --anon-html anon.html
```

### 5. 音畫與邏輯脫節，或撐爆 32 位元虛擬記憶體的大地圖

戰役地圖由底層邏輯檔（區域、高度、通行、尋路）與上層美術地形組成，且全部執行在 32 位元 Windows 行程內（安全虛擬記憶體峰值紅線 `< 3,100 MB`）。一旦美術與邏輯脫節，或重排了 `terrain.tile_list` 字串表索引、漏清了 `lf_sea_height_map.dds` 的 mipmap，就會引發走上絕壁、AI 卡死河岸或多次讀檔當機。下面的地圖流水線透過九個以原版西半邊校準的偵測器，嚴保美術、邏輯與記憶體預算同步過關。

## 案例研究：天下大同

《天下大同（All Under Heaven）》是《**全面戰爭：阿提拉**》的免費大型歷史戰役 Mod，在公元 395 年的歐亞版圖上完整擴展了從中亞河中、塔里木盆地到朝鮮半島與日本的東亞世界，包含全新行省、水系、山脈、關隘、長城、無損 ESF 動態遷都與國姓機制，以及 141 首歷史配樂。

> **立即體驗模組：**
> - **Steam 工作坊（Windows 勾選即玩 `1.0.5E B14g`）**：[主模組 (`3854234806`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3854234806) · [歷史音樂包 (`3857589706`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3857589706) · [英文語言包 (`3857095570`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3857095570) · [雙倍人數包 (`3858940794`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3858940794)
> - **macOS 獨立發布版**：[all-under-heaven-release](https://github.com/chrislitality-svg/all-under-heaven-release/releases)
> - **路線圖與玩家社群**：[huyicun.cloud/theword](https://www.huyicun.cloud/theword/) · [Discord 社群](https://discord.gg/A76Hmd9Fz)

| 部分 | 做什麼 | 位置 |
|---|---|---|
| **格式編譯器** | 讀寫並重新生成戰役地圖二進位檔：`map.hex`、`map_data.esf`、`pathfinding.ppd`、`hlp_data.esf`、`borders.pbd`、`trade_routes.ptd`、lookup TGA、`dynamic_resources.esf`。與零售版檔案逐位元組往返一致。 | [`pytools/`](../../pytools), [`s0/tools/maphex.py`](../../s0/tools/maphex.py), [`ref/esf_v2.py`](../../ref/esf_v2.py) |
| **Pack 與 UI 工具** | PFH4/PFH5 `.pack` 讀寫器、二進位 UIC 版面解析/複製/靜態檢查、pack 類型閘門、RPFM 伺服器橋接。 | [`twkit/ui/`](../../twkit/ui), [`tools/pack.py`](../../tools/pack.py), [`tools/rpfm_mcp.py`](../../tools/rpfm_mcp.py) |
| **地形流水線 v2** | 高度 → 衍生圖層 → 水 → 道路與河流 → 森林、地表、積雪與海色 → 統一做一次邏輯重建。每一步確定性 pack 進、pack 出。 | [`out/codex_tasks/terrain_v2/`](../../out/codex_tasks/terrain_v2) |
| **mapcheck** | 九個地圖缺陷偵測器（D1–D9），每個都以同一張圖未改動的原版西半邊零分校準。 | [`tools/mapcheck/`](../../tools/mapcheck) |
| **海岸與湖泊輔助工具** | 海岸線、彎曲湖泊圖塊、alpha 湖泊（限制 layer-7 塊尺寸 `<= 26×22`）、零洩漏海洋 mipmap、pack 收尾。 | [`tools/map11lib/`](../../tools/map11lib) |
| **引擎修補與 ESF 工作器 (Windows)** | `auh_tick.dll`（`1.0.5E B14g` / `1.0-cg-tdb7d`，**58 處修補位點 / 44 處校驗位點**）：由前端 Lua 從工作坊目錄直接載入的「勾選即玩」大地圖記憶體修補、空指標防崩護欄（`CW1`/`CW2`/`ARC`），以及 `auh_esf_run` 無損 Win32 ESF 遷都與皇室國姓寫入器。逐位元組可重現建置（`f58694b8...`）。 | [`tools/auh_tick/`](../../tools/auh_tick), [`tools/winmm_proxy/`](../../tools/winmm_proxy) |

<p align="center"><img src="../diagrams/pipeline.svg" alt="流水線總覽：輸入、邏輯層、地形 v2 各步驟、閘門、發布路徑" width="100%"></p>

### 地圖流水線如何運作

#### 1. 原版就是標尺

我們地圖的西半邊與發行版遊戲**位元組一致**。每個地圖偵測器的調校目標，都是讓這一半得零分。一個偵測器若把原版那半邊標成有問題，就是偵測器錯了，執行會以 `WEST_FAIL` 失敗，而不是交出一個虛假的通過。生成出來的東半邊，分數必須和原版西半邊一樣。像*每 1000 個陸地圖塊的樹木數*、*隨緯度變化的雪線*、*山體貼花間距*、*海色隨離岸距離的變化*這類數值，都是**在原版上量出來的**，然後再重現出來，沒有一個是猜的。

<p align="center"><img src="../images/ruler.jpg" alt="一把尺和圓規，正在量一張分成原版半邊與新增半邊的地圖" width="80%"></p>

#### 2. pack 進、pack 出，保持確定

```text
heights_derive_step.py BASE.pack HEIGHTS.npy OUT.pack
  Deterministic: no clock, no unseeded randomness; same inputs -> byte-identical OUT (run twice, compare sha).
  Members written: lf_height_map.dds, lf_height_map_lq.dds, lf_normal.dds, terrain.tile_list ...
  (everything else is copied byte for byte, member order and timestamps kept)
```

每一步都列出自己可以改動的成員。一道閘門（`G1 MEMBERS`）證明沒有別的東西被動過。輸入用 `SHA256SUMS_*` 清單固定，`terrain.tile_list` 字串表嚴格保持 `append-only`（只追加不重排索引）。出現 bug 時，你可以**二分定位**：任何一步都能關掉，關掉之後的輸出與沒有這一步的執行位元組一致。

#### 3. 先有山谷，山脈夾在其間

高度場從一個**山谷骨架**長出來。先佈置河流和道路，再在它們之間抬起山脈。每條河都嚴格向下游切出，剖面採用在原版上量得的山谷剖面。城鎮地基和奇觀地基被精確凍結。邏輯與美術保持同步：不可通行的六角格看起來像山，可通行的則不像（偵測器 D6，*誤導性地形*）。

```mermaid
flowchart LR
    A[設計表<br/>河流 · 道路 · 關隘] --> B[山谷骨架]
    B --> C[山谷之間的山脈<br/>平滑取大的山腳, 柔和山脊]
    C --> D[河流向下游切出<br/>原版山谷剖面]
    D --> E[凍結城鎮, 奇觀,<br/>湖盆]
    E --> F[推導法線, LQ, CHMF,<br/>在新山脊上放山體貼花]
    F --> G{mapcheck D1–D9<br/>對照原版西半邊}
    G -- NOT_WORSE --> H[下一個槽位]
    G -- WORSE --> X[退回此步並回報]
```

#### 4. 邏輯只重建一次，而不是十次

水、淺灘、道路和山脊都會改動邏輯六角格。這些步驟都只寫**遮罩**。最後由唯一的 `logic_regen_step.py` 把 `pathfinding.ppd`、`map_data.esf` 和 AI 的高階尋路器一次性重建。此前每個步驟各自重建邏輯、互相覆蓋，造成了一連串當機和過期的尋路資料，這個做法終結了它們。

#### 5. 道路是圖論問題

`road_logic.py` 讀取道路邊遮罩，只保留成對的邊。它修剪斷頭的支線、去掉重複連線，然後對每塊陸地上的每個城鎮群，用多源 Dijkstra 把它們連起來。代價是坡度，再加上靠近既有道路時的懲罰（不要平行重複）和靠近外勢力城鎮時的懲罰。大河視同海洋，道路只能在淺灘處過河。`plan_rivers.py` 把小河建成**由原版 2×2 河流塊組成的下坡樹**：每個邏輯六角格一塊，埠口朝向六角格的方向。

#### 6. 先過閘門，再用眼睛看

<p align="center"><img src="../images/gates.jpg" alt="城門前，守衛正在檢查地圖卷軸" width="80%"></p>

| 偵測器 | 抓什麼 | 原版校準 |
|---|---|---|
| D1 | 沙漠或亞熱帶地面上的雪 | 西半邊沙漠：0 個雪簇 |
| D2 | 鋸齒狀、階梯狀的海岸線 | 西半邊海岸剖面 |
| D3 | 山地和河岸之外的陡坡 | 西半邊 > 56° 的簇 |
| D4 | 碎片：孤立的小丘、小島、水窪 | 西半邊數量 |
| D5 | 懸空或埋入地下的擺件、游離的城牆塊 | 西半邊佔地餘量 |
| D6 | 不可通行卻平坦、可通行卻高山 | 依邏輯類別統計的西半邊地勢 |
| D7 | 生硬可見的邊緣（一切都必須羽化） | 西半邊邊緣銳度 |
| D8 | 畫出的水與邏輯水不一致的湖盆 | 西半邊湖泊 |
| D9 | 水與貼花的 z-fighting、黑色河帶 | 西半邊重疊 |

之後 `compare.py` 用 23 個數字把候選版本與其基線做比較。結論是 `MAPCHECK_VS_BASE NOT_WORSE` 或 `WORSE`。這些數字只負責過濾。最終的裁判是人：在玩家的鏡頭視角下，拿遊戲與原版並排對照著看。

#### 7. 單寫者 Map-Reduce AI 叢集流水線

<p align="center"><img src="../images/collab.jpg" alt="一位製圖大師指揮機械書吏在地圖桌前工作" width="80%"></p>

只要有兩個代理同時並行修改 `.pack`、`.esf` 或 `.dds` 二進位檔，多代理協作就必定翻車。我們的工程流把**並行唯讀勘探（Map）**與**單寫者四棒依序合包（Reduce）**嚴格拆開（完整協定見 [`templates/08-swarm-baton-spec.md`](../../templates/08-swarm-baton-spec.md) 與[第 10 章](../handbook/10-working-with-ai-agents.md)）：

```mermaid
sequenceDiagram
    participant H as 開發者
    participant P as 架構規劃與稽核總控
    participant S as 並行唯讀勘探叢集
    participant W as 單寫者整合管線（Baton 1–4）
    H->>P: 目標 + 審美標尺（看齊原版質感，嚴守零當機底線）
    P->>S: 並行唯讀排查（原版基線實測、座標擷取、史料核驗、UI/DB 差異掃描）
    S-->>P: 結構化 JSON/CSV 清單 + 固定的 SHA-256 基線
    P->>W: 四棒規格書：白名單成員、32 位元記憶體預算、熔斷回滾紅線
    W->>W: Baton 1 (地形/邏輯) -> Baton 2 (擺件/植被) -> Baton 3 (基線鎖定) -> Baton 4 (壓測驗收)
    W-->>P: mapcheck + twkit 全套閘門 + REPORT + 單調 SHA256SUMS
    P->>H: 複核 diff 與實機同機位畫面；簽發上線或整步乾淨回滾
```

儲存庫中 `out/codex_tasks/` 目錄名源自早期歷史派工單；由於固定雜湊清單與 Python 匯入路徑直接參照該路徑，予以原樣保留。

## 開源精神、謙遜創作與 Submod 自由

> *「傲慢是創作的原罪。我們深知一家之言難盡完美，始終虛心接受每一條意見與批評。相比閉門造車，更希望阿提拉 Mod 社群百花齊放，讓每位玩家都能玩到真正喜歡的 Mod。」*

- **把工具與踩坑經驗留在陽光下**：無論是二進位格式解析器、UI 靜態檢查、工作坊發布校驗，還是每一次 32 位元引擎當機的複盤，只要能拆成通用工具和手冊條目，我們都開源在這裡，讓後來的作者不必在同樣的引擎暗坑裡再熬幾個通宵。
- **製作 Submod 無需任何前置授權**：歡迎任何作者基於《天下大同》製作數值改動、劇本擴展、兵模美化、多語言翻譯或新機制 Submod，**無需事先申請許可，只需在簡介中註明基於本模組即可**。無衝突擴展規範（帶前綴 DB 碎片、Turn Bus 事件監聽與二進位覆蓋紅線）詳見 [docs/NEXT_GEN_ARCHITECTURE.md](../NEXT_GEN_ARCHITECTURE.md)。

## 快速開始

```bash
git clone https://github.com/chrislitality-svg/total-war-attila-map-mod-toolkit.git
cd total-war-attila-map-mod-toolkit
python3 -m venv .venv && . .venv/bin/activate
pip install -r requirements-dev.txt
pip install --no-deps -e .               # 安裝 `twkit` 命令列 (v0.4.0)
pytest                                   # 386 項合成夾具測試，無需安裝遊戲本體
luajit tests/lua/test_savestate.lua      # Lua 存檔狀態測試（任意 Lua 5.1 均可）
```

用 `twkit` 執行全流程各階段工程閘門：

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

對你建置的戰役地圖 pack 執行地圖閘門：

```bash
python3 tools/mapcheck/mapcheck.py --x my_map.pack --out runs/mine
python3 tools/mapcheck/compare.py runs/mine/mapcheck.json runs/base/mapcheck.json
```

完整的地形流水線需要從你自己的遊戲中擷取的輸入（原版地形、基礎地圖 pack），放在 `SHA256SUMS_*` 清單期望的位置。腳本會自己找到儲存庫根目錄。要指向別處，請設定 `AUH_ROOT`；如果你的 `data.pack` 不在預設的 Steam 位置，請設定 `ATTILA_DATA_PACK`。

## 用於其他全面戰爭作品

| 部分 | 可移植性 |
|---|---|
| 手冊原則（第 00、01、05–10 章）、`docs/NEXT_GEN_ARCHITECTURE.md` 與 `templates/` | 任何遊戲 Mod |
| `twkit pack`、`twkit pack-check`、`twkit step-gate` | 任意未加密 PFH4/PFH5 pack（`--font` 使用阿提拉 `.cuf` 佈局） |
| `twkit uic`（`tree`、`roundtrip`、`lint`） | Warscape 二進位 UI 版面檔（`Version077..097`，阿提拉與羅馬 II 世代） |
| `twkit workshop`（`vdf`、`preflight`、`verify-readback`） | 任何透過 SteamCMD 上傳維護的 Steam 工作坊 Mod |
| `twkit source-gate`、`twkit pins`、`twkit ps-gate` | 任意 Mod（CSV/TSV/`.loc`/文字審查、`SHA256SUMS`、Windows PS 5.1/批處理） |
| `twkit lua-bundle` | 任何有戰役 Lua 的作品（`loadstring` + `pcall` 是標準 Lua 5.1） |
| `twkit lua-lint` | 任何作品（`missing_api` 與 `char_class_pattern` 針對阿提拉校準，可按作品自訂） |
| `twkit/lua/savestate` | campaign manager 把 `cm.saved_values` 存在一個字串裡的作品。請先在你的作品上執行測試 |
| 戰役地圖編譯器、地形流水線與 `tools/auh_tick/` | 阿提拉（`auh_tick.dll` 面向 32 位元 Windows Steam 版 `Attila.exe` `v1.6.0 build 9772.1675986`） |

## 儲存庫結構

```text
docs/handbook/    全面戰爭 Mod 工程手冊（11 章，約 220 個排雷條目）
docs/             ARCHITECTURE.md、DESIGN_PRINCIPLES.md、NEXT_GEN_ARCHITECTURE.md、示意圖與多語譯本
twkit/            可安裝 CLI 與複用庫 (v0.4.0)：pack、ui/uic、design/、lua/、db/、release/workshop
templates/        第 1–6 階段即用模板與 08-swarm-baton-spec.md 四棒接力規範
skills/           可移植 Agent Skill（total-war-mod-engineering）
AGENTS.md         AI 程式設計助手協作守則與本地驗證命令
tools/auh_tick/   1.0.5E B14g Windows 勾選即玩引擎修補原始碼（58 處位點）與無損 ESF 工作器
tools/            pack I/O、mapcheck 閘門（D1–D9）、map11lib 海岸工具、RPFM 橋接、watchdog/
pytools/          T1–T4 格式編譯器、hexbuild、HLP、動態資源、build_mod 編排
s0/tools/         map.hex 讀寫器
ref/              ESF 解析器（CA 的 LEB128 變體與節點樹）
out/codex_tasks/  terrain v2 步驟與庫（歷史工作單路徑，名稱被清單參照）
out/build/        步驟引用的共享庫（瓦片、法線、樹木、地標、幾何）
tests/            386 項合成資料 pytest 測試套件與 tests/lua/ LuaJIT 測試
```

<p align="center"><img src="../diagrams/grids.svg" alt="同一張戰役地圖的四套座標網格" width="100%"></p>

更多細節：[docs/ARCHITECTURE.md](../ARCHITECTURE.md) · [docs/NEXT_GEN_ARCHITECTURE.md](../NEXT_GEN_ARCHITECTURE.md) · [docs/DESIGN_PRINCIPLES.md](../DESIGN_PRINCIPLES.md) · [CHANGELOG.md](../../CHANGELOG.md)

## 侷限，請務必閱讀

- **`twkit/` 與 `tools/auh_tick/` 是整潔、獨立可重現的部分。** `twkit` 文件齊備並由 386 項合成單元測試覆蓋；`tools/auh_tick/` 使用 `i686-w64-mingw32-gcc` 可逐位元組重現線上二進位。Python 地圖流水線（`out/codex_tasks/`）則是高強度迭代下產出的研究程式碼，部分註解為中文，模組帶有清單鎖定的輪次後綴（`_r4`、`_d10`）。
- **地圖常數屬於我們自己的地圖。** 地圖大小是 `2040×880` 個六角格，東亞與中亞新增區從六角格第 `940` 欄開始。方法是通用的，數字不是。
- **已在阿提拉雙端（Windows 與 macOS）實裝驗證。** 《天下大同》目前在 32 位元 Windows Steam 版（工作坊勾選即玩 `1.0.5E B14g`）與 Feral macOS 版上同步正式運作。手冊的每個條目都寫明適用範圍；對「其他作品裡大概也一樣」的說法，請一律當作待驗證的假設。
- 沒有從你本地正版遊戲中擷取的輸入，地形流水線無法端到端執行，而這些輸入我們絕不分發。
- 模組自身的史實資料表、美術資產和敘事文字不在這裡。`twkit` 只收錄改寫後的通用工程元件，以便服務任何 Mod。

## 參與貢獻

歡迎提交 Pull Request，也歡迎依同樣格式（症狀、原因、修正、驗證、適用範圍）補充手冊條目。請閱讀 [CONTRIBUTING.md](../../CONTRIBUTING.md)。簡單說：每個 PR 只改一件事，測試通過，地圖步驟保持確定性並附上閘門輸出，絕不含遊戲資料。

## 致謝

- [CampaignMapToolkit / CAIME](https://github.com/TW-Campaign-Map-Modding-Team/CampaignMapToolkit)，我們的 T2–T4 工具是把它的匯出器移植到 Python 的成果。參見 [NOTICE](../../NOTICE)。
- [RPFM](https://github.com/Frodo45127/rpfm)（MIT），用於 pack 和資料庫工作，並用來交叉核對 HLP 版面。
- [etwng](https://github.com/taw/etwng)（MIT，Tomasz Wegrzanowski；UI 格式逆向歸功於 taw、alpaca 與 Cpecific），其 `ui2xml`/`xml2ui` 規範啟發了 `twkit/ui/uic.py`。參見 [NOTICE](../../NOTICE)。
- Creative Assembly 與 Feral Interactive，感謝《全面戰爭：阿提拉》。這是非官方的玩家社群開源專案，與官方無關聯，亦未獲官方背書。

## 授權

見 [LICENSE](../../LICENSE) / [NOTICE](../../NOTICE)。

## 聯絡方式

維護者：**harrypotermac@gmail.com**。資安問題請寄電子郵件，不要公開提 issue（見 [SECURITY.md](../../SECURITY.md)）。
