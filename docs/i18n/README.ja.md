<p align="center">
  <img src="../images/hero.jpg" alt="うっすらと六角グリッドが重なる東アジアの水墨キャンペーンマップ" width="100%">
</p>

<h1 align="center">Total War: ATTILA マップ MOD ツールキット</h1>

<p align="center">
  <b>Total War の MOD を、ソフトウェアのように作る。</b><br>
  実践ハンドブック、再利用できる CLI・ライブラリ、次世代アーキテクチャ仕様、そして完全な実運用ケーススタディ：<br>
  再現できるビルド、オフラインのゲート、隔離されたスクリプト、すべてをバニラを物差しに測ります。
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.zh-CN.md">简体中文</a> ·
  <a href="README.zh-TW.md">繁體中文</a> ·
  <b>日本語</b> ·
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
  <b><i>天下大同 (All Under Heaven)</i> を遊ぶ：</b>
  <a href="https://steamcommunity.com/sharedfiles/filedetails/?id=3854234806">Steam ワークショップ（Windows チェックのみで起動）</a> ·
  <a href="https://github.com/chrislitality-svg/all-under-heaven-release/releases">macOS 版</a> ·
  <a href="https://www.huyicun.cloud/theword/">ロードマップ</a> ·
  <a href="https://discord.gg/A76Hmd9Fz">Discord</a>
</p>

---

## これは何か

小さな Total War の MOD は手作業で作れます。パックを開き、数行を書き換え、ゲームを起動して見る。大きな MOD はこの方法では回らなくなります。拡張されたキャンペーンマップ、スクリプトによるメカニクス、バイナリ UI レイアウト、数百のユニット、複数言語のテキスト、そして複数の制作者（や並列 AI エージェント）の同時作業が加わると、同じ 3 つのことが何度も起こります。

- **ビルドに何が入っているか、誰にも言えない。** パックがその場で編集された。ある修正が別の箇所を壊したが、どの編集が原因か分からない。
- **ゲームしかテストがない。** 確認のたびに起動、ロード画面、そして見張る人が必要になり、結局プレイヤーが不具合を見つける。
- **修正が定着しない。** 同じ落とし穴が数週間ごとに戻ってきて、毎回別の人が踏む。

このリポジトリは、*[天下大同 (All Under Heaven)](#ケーススタディ天下大同)*（西暦 395 年の東アジア・中央アジアを加える ATTILA 向け無料大型 MOD、Windows Steam ワークショップおよび macOS で公開中）を開発・運用する中で構築した 4 層のエンジニアリング基盤です。

| 層 | 内容 | 対象 |
|---|---|---|
| **[ハンドブック](../handbook/README.md) と [次世代アーキテクチャ](../NEXT_GEN_ARCHITECTURE.md)** | 全 11 章・約 220 の実践的な落とし穴（症状、原因、対処、確認方法、適用範囲）と、次世代キャンペーン設計仕様（単一都市州＋仮想化文化統治、マクロゾーン `ΔZ`、`< 3 ms` Turn Bus 交易回廊、Warscape 攻城マトリクス）。 | Total War の MOD を設計・制作するすべての人 |
| **[`twkit/`](../../twkit/README.md) (`v0.4.0`)** | 再利用できる CLI と Python/Lua ライブラリ：PFH4/PFH5 パック、バイナリ UI 解析・無損失シリアライズ・クローン・Lint（`twkit uic`）、Steam ワークショップ用 4 フィールド VDF 生成・単調ハッシュロック・4 系統リードバック検証（`twkit workshop`）、出典・時代錯誤監査、64 KB 超の Lua セーブ状態、隔離バンドラーとリンター（`char_class_pattern` 対応）、DB ステップゲート、配布セット衝突検査、`SHA256SUMS` 固定、PS 5.1 リリースゲート。 | スクリプト、UI、データ、ワークショップ配信を扱う MOD 作者 |
| **[テンプレート](../../templates/README.md) と [スキル](../../skills/total-war-mod-engineering/SKILL.md)** | そのまま使える仕様書、作業指示書、納品レポート、リリースチェックリスト、[Single-Writer Map-Reduce 4 バトン仕様](../../templates/08-swarm-baton-spec.md)、AI エージェント用スキル。 | チームと AI 支援ワークフロー |
| **キャンペーンマップ＆エンジンパッチ・パイプライン** | キャンペーンマップ全バイナリのコンパイラ、決定的な地形パイプライン、バニラで較正した 9 つのマップ検出器（`mapcheck`）、および再現ビルド対応の Windows「チェックのみで起動」メモリパッチ＋無損失 ESF ワーカー（[`tools/auh_tick/`](../../tools/auh_tick)、`1.0.5E B14g`、58 パッチ箇所）。 | マップ制作者・エンジンツール開発者 |

> **ゲームファイルは一切含みません。今後も含みません。** すべてのツールは*あなた自身の*インストールを読みます。パック、展開アセット、`.dll`/`.esf` バイナリ、ビルド成果物は `.gitignore`、CI テスト、シークレットスキャンで厳格にブロックしています。

## ライフサイクル

大きな MOD は 6 フェーズのエンジニアリングパイプラインとして進めます。最初に実現可能性と史実の検証、中ほどに互いに切り離した 4 本の制作レーン、続いて単一統合者によるパッケージング、最後に階層化テストとワークショップの 4 系統リードバック検証です。

```mermaid
flowchart LR
    P1[1. 実現可能性<br/><i>ch.00 · pack</i>] --> P2[2. 出典と監査<br/><i>ch.05 · source-gate</i>]
    P2 --> P3[3. 設計図<br/><i>勢力 · バランス · マップ</i>]
    P3 --> P4[4. 並行レーン<br/><i>マップ · 2D/UI · 3D · データ/Lua</i>]
    P4 --> P5[5. 監査とパッケージ<br/><i>step/uic/pins/workshop</i>]
    P5 --> P6[6. L0–L6 テストとリリース<br/><i>ch.07 · ch.08 · readback</i>]
    P6 -. 教訓をゲートにする .-> P1
```

| フェーズ | 次のフェーズに進む前のゲート | ここにあるツールとテンプレート |
|---|---|---|
| 1. 実現可能性 | ハードな上限を調査、製品版フォーマット（PFH4、ESF、UIC `Version077..097`）がバイト単位で往復一致、バニラ基準値を計測 | [`twkit.pack`](../../twkit/pack.py), [`twkit.ui`](../../twkit/ui/README.md), [`01-feasibility-study.md`](../../templates/01-feasibility-study.md) |
| 2. 出典と監査 | すべての行に出典、時代錯誤や没後の名前がゼロ、不確かな項目は `to_verify` と明記 | [`twkit.design.source_gate`](../../twkit/design/source_gate.py), [`02-historical-audit.md`](../../templates/02-historical-audit.md) |
| 3. 設計図 | 勢力、ユニット性能、メカニクス、アート一覧、マップグラフにバニラ比較対象を付与、4 バトン境界を定義 | [`03-design-spec.md`](../../templates/03-design-spec.md), [`04-work-order-brief.md`](../../templates/04-work-order-brief.md), [`08-swarm-baton-spec.md`](../../templates/08-swarm-baton-spec.md) |
| 4A–C. マップ、2D/UI、3D | ロジックがバニラ西側と整合（`mapcheck`）、バイナリ UI が `twkit uic lint` を通過、等倍アイコンと 3D をバニラと並列確認 | [`tools/mapcheck/`](../../tools/mapcheck), [`twkit.ui.uic`](../../twkit/ui/uic.py), [`pytools/`](../../pytools), [`ref/esf_v2.py`](../../ref/esf_v2.py) |
| 4D. データ、Lua、テキスト | タグ付き DB 断片、Lint 合格（`char_class_pattern` 含む）、隔離 `loadstring+pcall`、`svchunk`、`.cuf` グリフ検証 | [`twkit.lua`](../../twkit/lua/README.md), [`twkit.db.step_gate`](../../twkit/db/step_gate.py) |
| 5. 統合とパッケージ | 単一統合者、単調 `SHA256SUMS`＆DLL ハッシュロック、引用符安全な VDF、PS 5.1/Batch インストーラー検証 | [`twkit.release`](../../twkit/release/README.md), [`tools/pack_type_gate.py`](../../tools/pack_type_gate.py) |
| 6. L0–L6 テストとリリース | L0–L3 オフライン合格、L4–L5 実機比較＋32 ビット `< 3,100 MB` リロード耐久試験、L6 レビュー、4 系統 `verify-readback` | [`tests/`](../../tests), [`tools/watchdog/`](../../tools/watchdog), [`07-release-checklist.md`](../../templates/07-release-checklist.md) |

これらを支える 7 つの原則は[第 01 章](../handbook/01-lifecycle.md)に、大規模キャンペーンの次世代設計は [docs/NEXT_GEN_ARCHITECTURE.md](../NEXT_GEN_ARCHITECTURE.md) にまとめています。

## 大きな MOD が必ず突き当たる 5 つの問題

### 1. 長いキャンペーンは状態を忘れる

`cm:set_saved_value()` はすべての値を**1 つの文字列**に入れ、セーブはその長さを 16 ビットで保存します。MOD の状態が 65,535 バイトを超えると、セーブを読み込んだ時にスクリプトのメカニクスがすべてリセットされます。エラーは出ません。プレイヤーからは、70 ターン目あたりで MOD が動かなくなったと報告されるだけです。

[`twkit/lua/savestate/svchunk.lua`](../../twkit/lua/savestate) は、その文字列を最大 30 KB のチャンクに分けて保存し、読み込み時に結合します。古いセーブも読めます。壊れたチャンクがあっても、解析できた分はすべて残ります。[`svprune.lua`](../../twkit/lua/savestate/svprune.lua) は、キャラクターが死んだ後にキャラクター別のキーが溜まり続けるのを防ぎます。

```lua
local svchunk = require("svchunk")
svchunk.install(cm, { prefix = "mymod_sv_", log = out })
```

CI のテストではまず、16 ビットのフィールドのように長さが折り返すモックのキャンペーンマネージャーで**バグを再現**します。そのうえで、110 KB の状態が保存と読み込みを経ても残ることを示します。

### 2. スクリプトエラー 1 つが全メカニクスを巻き込む

すべてのキャンペーンスクリプトは 1 つの Lua ステートを共有するため、読み込み時のエラー 1 つでファイル全体が止まることがあります。[`twkit/lua/bundle.py`](../../twkit/lua/bundle.py) は各メカニクスを、それぞれ独自の `loadstring` + `pcall` で包みます。壊れたモジュールはログを 1 行出すだけで、残りは動き続けます。機能スイッチをオフにすると出力は**バイト単位で同一**になるので、環境変数を 1 つ切り替えるだけで退行を二分探索できます。

```bash
python -m twkit.lua.bundle mechanics.json -o campaign/mymod_mechanics.lua
# BUNDLE_DONE 3f9a1c2e campaign/mymod_mechanics.lua (48210 bytes)
```

### 3. 静かに失敗するエンジン呼び出しとバイナリ UI 編集

`pcall` が true を返しても何の証明にもなりません。エンジンが呼び出しを無視したり、ATTILA の組み込み Lua が `%w`、`%d`、`[...]` などの文字クラスパターンで標準 Lua と異なる挙動を示したりします。バイナリ UI レイアウト（`ui/...`）も同様に、複製ノードの重複 `uid`、宙に浮いた `image_use` 参照、9 スライスの正方形キャップの横引き伸ばしなどで静かに崩れます。[`twkit/lua/lint.py`](../../twkit/lua/lint.py) と [`twkit/ui/uic.py`](../../twkit/ui/uic.py) は起動前にこれらをオフラインで検出します（詳細は[第 03 章](../handbook/03-campaign-scripting.md)と[第 09 章](../handbook/09-units-ui-art.md)）。

### 4. ベースラインを巻き戻すビルドステップとワークショップ更新

2 つのステップが同じテーブルを編集したり、緊急ホットフィックスが古いフォルダを基にステージングされたりすると、過去の修正が静かに消えます。[`twkit/db/step_gate.py`](../../twkit/db/step_gate.py) は追記専用の「パックイン・パックアウト」契約を強制し、[`twkit/release/workshop.py`](../../twkit/release/workshop.py) は不要ファイルの混入防止、ベースラインと DLL ハッシュの単調ロック（`--base-sums` / `--lock-hash`）、引用符破壊を防ぐ厳格な 4 フィールド VDF 生成、アップロード後の 4 系統オンライン検証を担います。

```bash
twkit step-gate base.pack out.pack --tag zz_mymod_int_factions --key-prefix mymod_fact_ --ref-pack "<game>/data/data.pack"
twkit workshop preflight dist/Tick_item --sums dist/SHA256SUMS --base-sums prev/SHA256SUMS --lock-hash auh_tick.dll=f58694b86ef397d3
twkit workshop verify-readback --before before.json --after after.json --local-bytes 1534298112 --changenote note.txt --changelog-html cl.html --anon-html anon.html
```

### 5. 見た目とロジックの不一致、または 32 ビットメモリ上限の突破

キャンペーンマップはアート層の下にロジックファイル群を持ち、すべて 32 ビット Windows プロセス（安全仮想メモリ上限 `< 3,100 MB`）内で動作します。両者が食い違ったり、`terrain.tile_list` の文字列インデックスが並び替わったり、`lf_sea_height_map.dds` のミップマップが漏れたりすると、崖を歩けるバグやリロード時のクラッシュが発生します。以下のマップパイプラインは 9 つの検出器で両層とメモリ予算を揃えます。

## ケーススタディ：天下大同

*天下大同 (All Under Heaven)* は **Total War: ATTILA** 向けの無料大型歴史 MOD です。西暦 395 年のキャンペーンマップに、マー・ワラー・アンナフルやタリム盆地から朝鮮半島・日本列島までの東アジア・中央アジア全域を追加し、新州、河川、山脈、関所、万里の長城、無損失 ESF 遷都・国姓システム、141 曲の歴史サウンドトラックを収録しています。

> **MOD 本体を遊ぶ：**
> - **Steam ワークショップ（Windows チェックのみで起動 `1.0.5E B14g`）**：[メイン MOD (`3854234806`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3854234806) · [サウンドトラック (`3857589706`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3857589706) · [英語パック (`3857095570`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3857095570) · [兵数 2 倍パック (`3858940794`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3858940794)
> - **macOS 版リリース**：[all-under-heaven-release](https://github.com/chrislitality-svg/all-under-heaven-release/releases)
> - **ロードマップ＆コミュニティ**：[huyicun.cloud/theword](https://www.huyicun.cloud/theword/) · [Discord](https://discord.gg/A76Hmd9Fz)

| 部分 | 役割 | 場所 |
|---|---|---|
| **フォーマットコンパイラ** | `map.hex`、`map_data.esf`、`pathfinding.ppd`、`hlp_data.esf`、`borders.pbd`、`trade_routes.ptd`、lookup TGA、`dynamic_resources.esf` の読み書きと再生成。製品版とバイト単位で往復一致。 | [`pytools/`](../../pytools), [`s0/tools/maphex.py`](../../s0/tools/maphex.py), [`ref/esf_v2.py`](../../ref/esf_v2.py) |
| **パック＆UI ツール** | PFH4/PFH5 `.pack` 読み書き、バイナリ UIC 解析・複製・Lint、パック種別ゲート、RPFM サーバー連携。 | [`twkit/ui/`](../../twkit/ui), [`tools/pack.py`](../../tools/pack.py), [`tools/rpfm_mcp.py`](../../tools/rpfm_mcp.py) |
| **地形パイプライン v2** | 高さ → 派生レイヤー → 水 → 道路と川 → 森・地表・雪・海 → ロジック再生成を 1 回だけ。全ステップが決定的。 | [`out/codex_tasks/terrain_v2/`](../../out/codex_tasks/terrain_v2) |
| **mapcheck** | マップ欠陥の検出器 9 種（D1–D9）。同じマップの手つかずのバニラ西側で 0 点になるよう較正。 | [`tools/mapcheck/`](../../tools/mapcheck) |
| **海岸と湖のヘルパー** | 海岸線、曲がった湖タイル、アルファ湖（layer-7 チャンク `<= 26×22` 制限）、海ミップマップ漏れ防止、パック仕上げ。 | [`tools/map11lib/`](../../tools/map11lib) |
| **エンジンパッチ＆ESF ワーカー (Windows)** | `auh_tick.dll`（`1.0.5E B14g` / `1.0-cg-tdb7d`、**58 パッチ箇所 / 44 チェック箇所**）：フロントエンド Lua から読み込む「チェックのみで起動」広域マップメモリパッチ、NULL ポインタ防止ガード（`CW1`/`CW2`/`ARC`）、および `auh_esf_run` 無損失 Win32 ESF 遷都・皇室姓パッチワーカー。バイト単位の再現ビルド対応（`f58694b8...`）。 | [`tools/auh_tick/`](../../tools/auh_tick), [`tools/winmm_proxy/`](../../tools/winmm_proxy) |

<p align="center"><img src="../diagrams/pipeline.svg" alt="パイプライン全体図：入力、ロジック層、地形 v2 の各スロット、ゲート、リリース経路" width="100%"></p>

### マップパイプラインの仕組み

#### 1. バニラが物差し

私たちのマップの西半分は、**出荷されたゲームとバイト単位で同一**です。マップ検出器はすべて、この半分で 0 点になるように調整されています。バニラ側を指摘する検出器は間違っており、その場合は偽の合格を出さず、`WEST_FAIL` で実行を失敗させます。生成した東側は、バニラの西側と同じ得点でなければなりません。*陸地 1000 タイルあたりの木の数*、*緯度ごとの雪線*、*山のデカールの間隔*、*陸からの距離による海の色*といった値は、**バニラで測り**、それを再現します。推測した値は 1 つもありません。

<p align="center"><img src="../images/ruler.jpg" alt="定規とコンパスで、バニラ側と新規側に分かれた地図を測っている" width="80%"></p>

#### 2. パックを入れてパックを出す、決定的に

```text
heights_derive_step.py BASE.pack HEIGHTS.npy OUT.pack
  Deterministic: no clock, no unseeded randomness; same inputs -> byte-identical OUT (run twice, compare sha).
  Members written: lf_height_map.dds, lf_height_map_lq.dds, lf_normal.dds, terrain.tile_list ...
  (everything else is copied byte for byte, member order and timestamps kept)
```

各ステップは変更してよいメンバーを列挙し、ゲート（`G1 MEMBERS`）がそれ以外の不変性を証明します。入力は `SHA256SUMS_*` で固定され、`terrain.tile_list` などの文字列テーブルはインデックスずれを防ぐため厳格に `append-only` で運用します。バグが出たら任意のステップをオフにして**二分探索**できます。

#### 3. まず谷、山はその間に

高さ場は**谷の骨格**から育てます。先に川と道路を配置し、その間に山脈を盛り上げます。川はすべて、バニラで測った谷の断面を使って、厳密に下り方向へ削ります。町の敷地と不思議（ワンダー）の基礎は完全に固定します。ロジックとアートは揃えます。通行不可の六角セルは山に見え、通行可能なセルは山に見えません（検出器 D6、*紛らわしい起伏*）。

```mermaid
flowchart LR
    A[設計テーブル<br/>河川 · 道路 · 関所] --> B[谷の骨格]
    B --> C[谷と谷の間の山脈<br/>スムース最大の裾野, やわらかい尾根]
    C --> D[川を下りに削る<br/>バニラの谷断面]
    D --> E[町, 不思議,<br/>湖盆を固定]
    E --> F[法線, LQ, CHMF を導出,<br/>新しい稜線に山のデカール]
    F --> G{mapcheck D1–D9<br/>対 バニラ西側}
    G -- NOT_WORSE --> H[次のスロット]
    G -- WORSE --> X[ステップを戻して報告]
```

#### 4. ロジックの再生成は 10 回ではなく 1 回

水、浅瀬、道路、尾根はどれもロジックの六角セルを編集します。これらのステップが書くのは**マスク**だけです。最後に `logic_regen_step.py` が 1 つだけ、`pathfinding.ppd`、`map_data.esf`、AI の高レベル経路探索を 1 回で作り直します。以前は各ステップが個別にロジックを再生成して互いに上書きし、クラッシュと古い経路データが続いていました。この方式でそれが終わりました。

#### 5. 道路はグラフの問題

`road_logic.py` は道路の辺マスクを読み、対になった辺だけを残します。行き止まりの枝を刈り込み、重複するリンクを取り除いてから、陸地ごとにすべての町グループを複数始点のダイクストラ法で結びます。コストは勾配で、既存の道路の近く（平行する重複を避ける）と他勢力の町の近くには罰則を加えます。大きな川は海として扱い、道路が渡れるのは浅瀬だけです。`plan_rivers.py` は小さな川を、**バニラの 2×2 河川ピースによる下り方向の木**として作ります。ロジックの六角セル 1 つにつきピース 1 つで、ポートは六角形の方向を向きます。

#### 6. 目で見る前にゲート

<p align="center"><img src="../images/gates.jpg" alt="城門で、守り手が地図の巻物を検査している" width="80%"></p>

| 検出器 | 捕まえるもの | バニラでの較正 |
|---|---|---|
| D1 | 砂漠や亜熱帯の地面にある雪 | 西側の砂漠：雪のクラスターは 0 |
| D2 | ギザギザや階段状の海岸線 | 西側の海岸プロファイル |
| D3 | 山や川岸以外の急斜面 | 西側の 56° 超のクラスター |
| D4 | 断片：ぽつんとした丘、小島、水たまり | 西側の個数 |
| D5 | 浮いた、または埋まった小物、迷い込んだ城壁パーツ | 西側のフットプリント余裕 |
| D6 | 通行不可なのに平ら、通行可能なのに高山 | ロジック区分ごとの西側の起伏 |
| D7 | くっきり見えるエッジ（すべてぼかすこと） | 西側のエッジの鋭さ |
| D8 | 描画された水とロジック上の水が食い違う湖盆 | 西側の湖 |
| D9 | 水とデカールの z-fighting、黒い川の帯 | 西側の重なり |

その後 `compare.py` が、候補と基準を 23 の数値で比べます。判定は `MAPCHECK_VS_BASE NOT_WORSE` か `WORSE` です。これらの数値はふるいにすぎません。最終的な審判は人で、プレイヤーのカメラでゲームを見て、バニラと並べて判断します。

#### 7. Single-Writer Map-Reduce AI スウォーム・ワークフロー

<p align="center"><img src="../images/collab.jpg" alt="地図台の前で、熟練の地図師が機械仕掛けの書記たちに指示している" width="80%"></p>

複数のエージェントが `.pack`、`.esf`、`.dds` バイナリを同時に書き換えると必ず破綻します。そこで私たちは、**並列読み取り専用調査（Map）**と**単一書き込み 4 バトン統合（Reduce）**を分離しています（仕様は [`templates/08-swarm-baton-spec.md`](../../templates/08-swarm-baton-spec.md) および[第 10 章](../handbook/10-working-with-ai-agents.md)を参照）。

```mermaid
sequenceDiagram
    participant H as 開発者
    participant P as 設計・監査ディレクター
    participant S as 並列読み取り専用スウォーム
    participant W as 単一書き込み統合パイプライン (Baton 1–4)
    H->>P: 目標 + 美的基準（バニラ品質・クラッシュゼロ）
    P->>S: 並列読み取り監査（バニラ基準計測、座標抽出、史料検証、UI/DB 差分）
    S-->>P: 構造化 JSON/CSV テーブル + 固定 SHA-256 ベースライン
    P->>W: 4 バトン仕様書：許可メンバー、32 ビットメモリ予算、ロールバック基準
    W->>W: Baton 1 (地形/論理) -> Baton 2 (小物/植生) -> Baton 3 (ロック) -> Baton 4 (耐久試験)
    W-->>P: mapcheck + twkit ゲート + REPORT + 単調 SHA256SUMS
    P->>H: diff と実機画面を監査し、リリースまたはクリーンに差し戻し
```

`out/codex_tasks/` フォルダ名は初期の作業指示書の名残であり、固定マニフェストと Python import が参照しているためそのまま維持しています。

## オープンソース、謙虚な創作、Submod 歓迎

> *「傲慢は創作の原罪です。一つのチームだけで完璧に 도달できるとは考えておらず、あらゆるご意見や批判に謙虚に耳を傾けます。閉じた開発ではなく、Total War: ATTILA の MOD コミュニティが百花繚乱のように栄え、すべてのプレイヤーが本当に好きな MOD に出会えることを願っています。」*

- **ツールと知見をオープンに共有する**：パーサー、リンター、ワークショップ配信ゲート、32 ビットエンジンのクラッシュ解析など、汎用化できるものはすべてここに公開し、後続の制作者が同じ罠で何週間も失わずに済むようにしています。
- **Submod の制作に事前の許可は一切不要です**：*天下大同*をベースにしたバランス調整、シナリオ拡張、ユニット追加、翻訳、新システムなどの Submod は自由に制作・公開してください。**事前申請は不要で、ベース MOD のクレジット表記だけで構いません**。競合しない拡張ルールは [docs/NEXT_GEN_ARCHITECTURE.md](../NEXT_GEN_ARCHITECTURE.md) に記載しています。

## クイックスタート

```bash
git clone https://github.com/chrislitality-svg/total-war-attila-map-mod-toolkit.git
cd total-war-attila-map-mod-toolkit
python3 -m venv .venv && . .venv/bin/activate
pip install -r requirements-dev.txt
pip install --no-deps -e .               # `twkit` CLI (v0.4.0) をインストール
pytest                                   # 合成フィクスチャによる 386 テスト（ゲーム本体不要）
luajit tests/lua/test_savestate.lua      # Lua セーブ状態スイート（任意の Lua 5.1 で動作）
```

自分の MOD のライフサイクル全体で、`twkit` のエンジニアリングゲートを実行します。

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

自分でビルドしたキャンペーンマップのパックに、マップゲートを実行します。

```bash
python3 tools/mapcheck/mapcheck.py --x my_map.pack --out runs/mine
python3 tools/mapcheck/compare.py runs/mine/mapcheck.json runs/base/mapcheck.json
```

地形パイプライン全体を動かすには、自分のゲームから取り出した入力（バニラの地形、ベースのマップパック）を、`SHA256SUMS_*` マニフェストが期待する場所に置く必要があります。スクリプトはリポジトリのルートを自分で見つけます。別の場所を指すには `AUH_ROOT` を設定し、`data.pack` が Steam の既定の場所にない場合は `ATTILA_DATA_PACK` を設定します。

## 他の Total War タイトルで使う

| 部品 | 移植性 |
|---|---|
| ハンドブックの原則（第 00、01、05–10 章）、`docs/NEXT_GEN_ARCHITECTURE.md`、`templates/` | あらゆるゲームの MOD |
| `twkit pack`, `twkit pack-check`, `twkit step-gate` | 暗号化されていない任意の PFH4/PFH5 パック（`--font` は ATTILA の `.cuf` レイアウト） |
| `twkit uic`（`tree`, `roundtrip`, `lint`） | Warscape バイナリ UI レイアウト（`Version077..097`、ATTILA・Rome II 世代） |
| `twkit workshop`（`vdf`, `preflight`, `verify-readback`） | SteamCMD で更新する任意の Steam ワークショップ MOD |
| `twkit source-gate`, `twkit pins`, `twkit ps-gate` | 任意の MOD（CSV/TSV/`.loc`/テキスト監査、`SHA256SUMS`、Windows PS 5.1/Batch インストーラー） |
| `twkit lua-bundle` | キャンペーン Lua を持つ任意のタイトル（`loadstring` + `pcall` は素の Lua 5.1） |
| `twkit lua-lint` | 任意のタイトル（`missing_api` と `char_class_pattern` は ATTILA 基準、設定変更可） |
| `twkit/lua/savestate` | キャンペーンマネージャーが `cm.saved_values` を 1 つの文字列で持つタイトル。先にテストを実行してください |
| キャンペーンマップのコンパイラ、地形パイプライン、`tools/auh_tick/` | ATTILA（`auh_tick.dll` は 32 ビット Windows Steam 版 `Attila.exe` `v1.6.0 build 9772.1675986` 対象） |

## リポジトリの構成

```text
docs/handbook/    Total War MOD エンジニアリングハンドブック（全 11 章、約 220 項目）
docs/             ARCHITECTURE.md, DESIGN_PRINCIPLES.md, NEXT_GEN_ARCHITECTURE.md, 図解, 多言語訳
twkit/            CLI＆再利用ライブラリ (v0.4.0): pack, ui/uic, design/, lua/, db/, release/workshop
templates/        フェーズ 1–6 テンプレート＆ 08-swarm-baton-spec.md（4 バトン仕様）
skills/           ポータブル Agent Skill (total-war-mod-engineering)
AGENTS.md         AI コーディングアシスタント向けガードレールと検証コマンド
tools/auh_tick/   1.0.5E B14g Windows チェック起動エンジンパッチ（58 箇所）＋無損失 ESF ワーカー
tools/            pack I/O, mapcheck ゲート (D1–D9), map11lib 海岸ヘルパー, RPFM 連携, watchdog/
pytools/          T1–T4 フォーマットコンパイラ, hexbuild, HLP, 動的資源, build_mod オーケストレータ
s0/tools/         map.hex 読み書き
ref/              ESF リーダー（CA の LEB128 変種とノードツリー）
out/codex_tasks/  terrain v2 各ステップとライブラリ（初期作業指示書のパス名、マニフェストが参照）
out/build/        ステップ共通ライブラリ（タイル、法線、樹木、マーカー、幾何）
tests/            合成フィクスチャによる 386 件の pytest スイート＋ tests/lua/ LuaJIT テスト
```

<p align="center"><img src="../diagrams/grids.svg" alt="1 つのキャンペーンマップが持つ 4 つの座標グリッド" width="100%"></p>

詳細：[docs/ARCHITECTURE.md](../ARCHITECTURE.md) · [docs/NEXT_GEN_ARCHITECTURE.md](../NEXT_GEN_ARCHITECTURE.md) · [docs/DESIGN_PRINCIPLES.md](../DESIGN_PRINCIPLES.md) · [CHANGELOG.md](../../CHANGELOG.md)

## 限界 — 必ずお読みください

- **`twkit/` と `tools/auh_tick/` は整理された独立コンポーネントです。** `twkit` は文書化され 386 件の単体テストで検証されており、`tools/auh_tick/` は `i686-w64-mingw32-gcc` でバイト単位の再現ビルドが可能です。一方、Python マップパイプライン（`out/codex_tasks/`）は開発現場の研究コードであり、一部中国語コメントやマニフェストが参照するラウンド接尾辞（`_r4`、`_d10`）を含みます。
- **マップの定数は私たちのマップのものです。** マップは `2040×880` の六角セルで、東アジア・中央アジアの拡張領域は `940` 列目から始まります。手法は汎用ですが、数値は固有です。
- **ATTILA の Windows 版・macOS 版の双方で実運用・検証済みです。** *天下大同*は現在 32 ビット Windows Steam 版（ワークショップ `1.0.5E B14g`）と Feral macOS 版の両方で稼働しています。ハンドブックの各項目には適用範囲を明記しています。「他のタイトルでも同じはず」は検証すべき仮説として扱ってください。
- 地形パイプラインは、自身の正規版ゲームから抽出した入力がないと通しでは動かせません。その入力データは配布できません。
- MOD 固有の歴史 DB テーブル、アート、テキストはここには含まれません。`twkit` にはどの MOD でも使える汎用ツールだけを収録しています。

## コントリビュート

プルリクエストを歓迎します。同じ形式（症状、原因、対処、確認、適用範囲）でのハンドブック項目の追加も歓迎します。[CONTRIBUTING.md](../../CONTRIBUTING.md) をお読みください。要点は、1 つの PR では 1 つの変更、テストが通ること、マップのステップは決定的でゲートの出力を添えること、ゲームデータを含めないこと、です。

## クレジット

- [CampaignMapToolkit / CAIME](https://github.com/TW-Campaign-Map-Modding-Team/CampaignMapToolkit)。私たちの T2–T4 ツールは、そのエクスポーターを Python に移植したものです。[NOTICE](../../NOTICE) を参照してください。
- [RPFM](https://github.com/Frodo45127/rpfm)（MIT）。パックとデータベースの作業と、HLP レイアウトの照合に使いました。
- [etwng](https://github.com/taw/etwng)（MIT、Tomasz Wegrzanowski；UI フォーマット解析クレジット：taw、alpaca、Cpecific）。`ui2xml`/`xml2ui` の仕様が `twkit/ui/uic.py` の参考になりました。[NOTICE](../../NOTICE) を参照してください。
- Total War: ATTILA の Creative Assembly と Feral Interactive。これは非公式のファンプロジェクトで、両社とは無関係であり、承認も受けていません。

## ライセンス

[LICENSE](../../LICENSE) / [NOTICE](../../NOTICE) を参照してください。

## 連絡先

メンテナー：**harrypotermac@gmail.com**。セキュリティ報告は公開 issue ではなくメールでお送りください（[SECURITY.md](../../SECURITY.md) を参照）。
