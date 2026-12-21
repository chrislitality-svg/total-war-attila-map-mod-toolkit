<p align="center">
  <img src="docs/images/hero.jpg" alt="An ink-wash campaign map of East Asia with a faint hex grid" width="100%">
</p>

<h1 align="center">Total War: ATTILA Map Mod Toolkit</h1>

<p align="center">
  <b>Build a Total War mod the way you build software.</b><br>
  A handbook, reusable CLI &amp; libraries, next-gen architecture specs, and a full live case study:<br>
  reproducible builds, offline gates, isolated scripts, and everything measured against vanilla.
</p>

<p align="center">
  <a href="README.md">English</a> ·
  <a href="docs/i18n/README.zh-CN.md">简体中文</a> ·
  <a href="docs/i18n/README.zh-TW.md">繁體中文</a> ·
  <a href="docs/i18n/README.ja.md">日本語</a> ·
  <a href="docs/i18n/README.ko.md">한국어</a> ·
  <a href="docs/i18n/README.ru.md">Русский</a>
</p>

<p align="center">
  <a href="https://github.com/chrislitality-svg/total-war-attila-map-mod-toolkit/actions/workflows/ci.yml"><img alt="CI" src="https://github.com/chrislitality-svg/total-war-attila-map-mod-toolkit/actions/workflows/ci.yml/badge.svg"></a>
  <a href="https://github.com/chrislitality-svg/total-war-attila-map-mod-toolkit/releases"><img alt="Release" src="https://img.shields.io/github/v/release/chrislitality-svg/total-war-attila-map-mod-toolkit?label=release"></a>
  <a href="https://github.com/chrislitality-svg/all-under-heaven-release/releases"><img alt="All Under Heaven Mod" src="https://img.shields.io/badge/All%20Under%20Heaven-Play%20Mod%20(macOS)-b8860b"></a>
  <img alt="Python" src="https://img.shields.io/badge/python-3.10%20%7C%203.12-3776ab">
  <img alt="Lua" src="https://img.shields.io/badge/Lua-5.1%20%2F%20LuaJIT-2c2d72">
  <img alt="Game data" src="https://img.shields.io/badge/game%20data-not%20included-8a2b1d">
  <a href="LICENSE"><img alt="License" src="https://img.shields.io/badge/license-NC%20Share--Alike-4c1"></a>
</p>

<p align="center">
  <b>Play <i>All Under Heaven (天下大同)</i>:</b>
  <a href="https://steamcommunity.com/sharedfiles/filedetails/?id=3854234806">Steam Workshop (Windows, tick-to-play)</a> ·
  <a href="https://github.com/chrislitality-svg/all-under-heaven-release/releases">macOS Release</a> ·
  <a href="https://www.huyicun.cloud/theword/">Roadmap</a> ·
  <a href="https://discord.gg/A76Hmd9Fz">Discord</a>
</p>

---

## Windows launcher patch (winmm.dll)
The [1.0.5E patch](tools/winmm_proxy) lets the 32-bit Windows game load the expanded map. [Players can follow the installation guide](https://github.com/chrislitality-svg/all-under-heaven-release/blob/main/INSTALL_en.md).
- **Build** with MinGW-w64 (`i686-w64-mingw32-gcc`) on your PATH. Run `cd tools/winmm_proxy && ./build.sh` from the repository root.
- **Verify** by comparing the SHA-256 printed for `winmm.dll` with `feb545a3914f12dcb8d2519764db64edffa0481d3cfcbf1c4f840be60817a09b`.

## What this is

Small Total War mods are made by hand: open a pack, change some rows, launch the game, look. Large mods
outgrow that. Once you have a wider campaign map, scripted mechanics, binary UI layouts, hundreds of units,
text in several languages and several contributors (or parallel AI agents) working at once, the same three
things keep going wrong:

- **Nobody can say what is in the build.** A pack was edited in place. The edit that fixed one thing broke
  another, and nobody knows which edit it was.
- **The game is the only test.** Every check costs a launch, a loading screen and a person watching, so
  players find the problems.
- **Fixes do not stick.** The same pitfall comes back every few weeks, found by someone else.

This repository is how we got out of that while building and shipping
*[All Under Heaven (天下大同)](#the-case-study-all-under-heaven)*, a free ATTILA overhaul adding East &amp;
Central Asia in 395 AD on Windows Steam Workshop and macOS. It has four layers:

| Layer | What you get | For whom |
|---|---|---|
| **[Handbook](docs/handbook/README.md) &amp; [Next-Gen Architecture](docs/NEXT_GEN_ARCHITECTURE.md)** | Eleven chapters (~220 battle-tested pitfalls across the 6-phase lifecycle: symptom, cause, fix, verify, scope) plus next-gen architecture specs (single-city provinces + virtualized governance, macro-zone `ΔZ`, `< 3 ms` Turn Bus, Warscape siege matrix). | Anyone making or architecting a Total War mod |
| **[`twkit/`](twkit/README.md) (`v0.4.0`)** | Reusable CLI &amp; Python/Lua library: PFH4/PFH5 packs, binary UI layout parser/serializer/cloner/linter (`twkit uic`), Steam Workshop VDF builder, monotonic hash-lock preflight &amp; 4-way readback verifier (`twkit workshop`), source/anachronism audit, Lua save-state (`> 64 KB`), isolated Lua bundler &amp; linter (`char_class_pattern`), DB step gate, shipset collision check, `SHA256SUMS` pins, and PS 5.1 release gate. | Modders with scripts, UI, data &amp; Workshop releases |
| **[Templates](templates/README.md) &amp; [Skill](skills/total-war-mod-engineering/SKILL.md)** | Drop-in specs, work-order briefs, delivery reports, release checklists, the [Single-Writer Map-Reduce Swarm 4-Baton Spec](templates/08-swarm-baton-spec.md), and portable AI Agent Skill. | Teams &amp; AI-assisted workflows |
| **Campaign-map &amp; engine pipeline** | Compilers for every campaign-map binary, a deterministic terrain pipeline, nine vanilla-calibrated map detectors (`mapcheck`), and the reproducible Windows tick-to-play in-memory engine patch + lossless ESF worker ([`tools/auh_tick/`](tools/auh_tick), `1.0.5E B14g`, 58 patch sites). | Map makers &amp; engine toolsmiths |

> **No game files are included, and none ever will be.** Every tool reads *your own* installation.
> Packs, extracted assets, `.dll`/`.esf` binaries and built outputs are blocked by `.gitignore`, a CI test and a secret scan.

## The lifecycle

A large mod runs as a 6-phase engineering pipeline: feasibility and historical verification first, four decoupled production lanes in the middle, single-writer packaging, and fail-fast layered testing + Workshop readback verification at the end.

```mermaid
flowchart LR
    P1[1. Feasibility<br/><i>ch.00 · pack</i>] --> P2[2. Sources &amp; Audit<br/><i>ch.05 · source-gate</i>]
    P2 --> P3[3. Blueprint<br/><i>factions · balance · map</i>]
    P3 --> P4[4. Parallel Lanes<br/><i>Map · 2D/UI · 3D · Data/Lua</i>]
    P4 --> P5[5. Audit &amp; Package<br/><i>step/uic/pins/workshop</i>]
    P5 --> P6[6. L0–L6 Test &amp; Release<br/><i>ch.07 · ch.08 · readback</i>]
    P6 -. lessons become gates .-> P1
```

| Phase | Gate before the next phase | Tool &amp; template here |
|---|---|---|
| 1. Feasibility | Hard limits probed; retail formats (PFH4, ESF, UIC `Version077..097`) round-trip byte-identically; vanilla baselines measured | [`twkit.pack`](twkit/pack.py), [`twkit.ui`](twkit/ui/README.md), [`01-feasibility-study.md`](templates/01-feasibility-study.md) |
| 2. Sources &amp; Audit | Every row cites a source; zero anachronisms or posthumous names; unsure items marked `to_verify` | [`twkit.design.source_gate`](twkit/design/source_gate.py), [`02-historical-audit.md`](templates/02-historical-audit.md) |
| 3. Blueprint | Factions, unit stats, mechanics, art checklists &amp; map graphs carry vanilla comparators; Swarm batons scoped | [`03-design-spec.md`](templates/03-design-spec.md), [`04-work-order-brief.md`](templates/04-work-order-brief.md), [`08-swarm-baton-spec.md`](templates/08-swarm-baton-spec.md) |
| 4A–C. Map, 2D/UI &amp; 3D | Logic agrees across files (`mapcheck` vs vanilla west); binary UIC layouts pass `twkit uic lint`; 1× icons &amp; 3D kits checked beside vanilla | [`tools/mapcheck/`](tools/mapcheck), [`twkit.ui.uic`](twkit/ui/uic.py), [`pytools/`](pytools), [`ref/esf_v2.py`](ref/esf_v2.py) |
| 4D. Data, Lua &amp; Loc | Tagged DB fragments, lint clean (incl. `char_class_pattern`), isolated `loadstring+pcall` modules, `svchunk`, `.cuf` glyphs | [`twkit.lua`](twkit/lua/README.md), [`twkit.db.step_gate`](twkit/db/step_gate.py) |
| 5. Integration &amp; Package | Single-writer integrator; monotonic `SHA256SUMS` &amp; DLL hash lock; quote-safe VDF; PS 5.1/Batch installer clean | [`twkit.release`](twkit/release/README.md), [`tools/pack_type_gate.py`](tools/pack_type_gate.py) |
| 6. L0–L6 Test &amp; Release | L0–L3 offline green, L4–L5 quiet game shots + 32-bit `< 3,100 MB` reload soak, L6 review, 4-way Workshop `verify-readback` | [`tests/`](tests), [`tools/watchdog/`](tools/watchdog), [`07-release-checklist.md`](templates/07-release-checklist.md) |

The seven principles behind all of it are in [chapter 01](docs/handbook/01-lifecycle.md), and the macro-scale campaign architecture patterns are in [docs/NEXT_GEN_ARCHITECTURE.md](docs/NEXT_GEN_ARCHITECTURE.md).

## Five problems every large mod hits

### 1. Long campaigns forget their state

`cm:set_saved_value()` puts every value into **one string**, and the save stores its length in 16 bits.
Once a mod's state passes 65,535 bytes, loading a save resets every scripted mechanic. There is no error.
Players just report that the mod stopped working after turn 70.

[`twkit/lua/savestate/svchunk.lua`](twkit/lua/savestate) saves that string as chunks of at most 30 KB and
puts them back together on load. Old saves still load. A damaged chunk keeps everything that parsed.
[`svprune.lua`](twkit/lua/savestate/svprune.lua) stops per-character keys from piling up after the
characters die.

```lua
local svchunk = require("svchunk")
svchunk.install(cm, { prefix = "mymod_sv_", log = out })
```

The CI suite first **reproduces the bug** with a mock campaign manager that wraps lengths the way a 16-bit
field does. It then shows 110 KB of state surviving a save and a load.

### 2. One script error takes every mechanic down with it

All campaign scripts share one Lua state, so a single error at load time can stop the whole file.
[`twkit/lua/bundle.py`](twkit/lua/bundle.py) wraps each mechanic in its own `loadstring` + `pcall`. A broken
module logs one line and the rest still run. Feature switches leave the output **byte-identical** when they
are off, so you can bisect regressions by flipping one environment variable.

```bash
python -m twkit.lua.bundle mechanics.json -o campaign/mymod_mechanics.lua
# BUNDLE_DONE 3f9a1c2e campaign/mymod_mechanics.lua (48210 bytes)
```

### 3. Engine calls and binary UI edits that fail silently

`pcall` returning true proves nothing: the engine may have ignored the call, or ATTILA's embedded Lua may
have diverged on character-class patterns (`%w`, `%d`, `[...]`). Binary UI layouts (`ui/...`) fail just as
quietly when a cloned node leaves a duplicate `uid`, a dangling `image_use` ID, or a 9-slice square cap
stretched across a wide panel. [`twkit/lua/lint.py`](twkit/lua/lint.py) and [`twkit/ui/uic.py`](twkit/ui/uic.py)
catch these defects statically offline before the game launches; [chapter 03](docs/handbook/03-campaign-scripting.md)
and [chapter 09](docs/handbook/09-units-ui-art.md) cover the runtime probes and visual standards.

### 4. Build steps and Workshop uploads that quietly regress baselines

When two steps edit the same table—or a hotfix stages against an older folder—previous fixes silently
vanish. [`twkit/db/step_gate.py`](twkit/db/step_gate.py) enforces additive "pack in, pack out" contracts per
step, while [`twkit/release/workshop.py`](twkit/release/workshop.py) blocks stray files, verifies monotonic
baseline hashes (`--base-sums` / `--lock-hash`), generates quote-safe 4-field SteamCMD VDFs, and checks 4
live Steam surfaces after `workshop_build_item` completes.

```bash
twkit step-gate base.pack out.pack --tag zz_mymod_int_factions --key-prefix mymod_fact_ --ref-pack "<game>/data/data.pack"
twkit workshop preflight dist/Tick_item --sums dist/SHA256SUMS --base-sums prev/SHA256SUMS --lock-hash auh_tick.dll=f58694b86ef397d3
twkit workshop verify-readback --before before.json --after after.json --local-bytes 1534298112 --changenote note.txt --changelog-html cl.html --anon-html anon.html
```

### 5. A map that looks right and plays wrong, or overflows 32-bit memory

A campaign map is a set of logic files (regions, heights, passability, pathfinding) under an art layer, all
loaded inside a 32-bit Windows process (`< 3,100 MB` safe virtual-memory ceiling). When art and logic
disagree you get walkable cliffs, stuck AI armies, or reload crashes from `terrain.tile_list` string-index
reordering and `lf_sea_height_map.dds` mipmap leaks. The map pipeline below keeps both layers in step and
checks the new map against the untouched vanilla half with nine detectors.

## The case study: All Under Heaven

*All Under Heaven (天下大同)* is a free overhaul mod for **Total War: ATTILA**, adding East &amp; Central Asia
in 395 AD from the Tarim Basin and Transoxiana to the Korean Peninsula and Japan—with new provinces, rivers,
mountain ranges, passes, the Great Wall, dynamic ESF capital &amp; dynastic mechanics, and a 141-track
historical soundtrack.

> **Play the live mod:**
> - **Steam Workshop (Windows, tick-to-play `1.0.5E B14g`)**: [Main Mod (`3854234806`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3854234806) · [Soundtrack (`3857589706`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3857589706) · [English Pack (`3857095570`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3857095570) · [2× Unit Size (`3858940794`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3858940794)
> - **macOS Release**: [all-under-heaven-release](https://github.com/chrislitality-svg/all-under-heaven-release/releases)
> - **Roadmap &amp; Community**: [huyicun.cloud/theword](https://www.huyicun.cloud/theword/) · [Discord](https://discord.gg/A76Hmd9Fz)

| Part | What it does | Where |
|---|---|---|
| **Format compilers** | Read, write and regenerate campaign-map binaries: `map.hex`, `map_data.esf`, `pathfinding.ppd`, `hlp_data.esf`, `borders.pbd`, `trade_routes.ptd`, lookup TGAs, `dynamic_resources.esf`. Byte-exact round trips against retail files. | [`pytools/`](pytools), [`s0/tools/maphex.py`](s0/tools/maphex.py), [`ref/esf_v2.py`](ref/esf_v2.py) |
| **Pack &amp; UI tools** | PFH4/PFH5 `.pack` reader/writer, binary UIC layout parser/cloner/linter, pack-type gate, RPFM server bridge. | [`twkit/ui/`](twkit/ui), [`tools/pack.py`](tools/pack.py), [`tools/rpfm_mcp.py`](tools/rpfm_mcp.py) |
| **Terrain pipeline v2** | Heights → derived layers → water → roads and rivers → forest, ground, snow and sea → one logic regeneration. Deterministic pack-in, pack-out steps. | [`out/codex_tasks/terrain_v2/`](out/codex_tasks/terrain_v2) |
| **mapcheck** | Nine detectors (D1–D9) for map defects, each calibrated to score zero on the untouched vanilla half of the same map. | [`tools/mapcheck/`](tools/mapcheck) |
| **Coast and lake helpers** | Shorelines, curved lake tiles, alpha lakes (capped at `<= 26×22` layer-7 chunks), zero-leak sea mipmaps, pack finishing. | [`tools/map11lib/`](tools/map11lib) |
| **Engine patch &amp; ESF worker (Windows)** | `auh_tick.dll` (`1.0.5E B14g` / `1.0-cg-tdb7d`, **58 patch sites / 44 check sites**): tick-to-play in-memory wider-map patch loaded via frontend Lua, null-pointer crash guards (`CW1`/`CW2`/`ARC`), and `auh_esf_run` lossless Win32 ESF capital-move &amp; royal-surname worker. Bit-for-bit reproducible (`f58694b8...`). | [`tools/auh_tick/`](tools/auh_tick), [`tools/winmm_proxy/`](tools/winmm_proxy) |

<p align="center"><img src="docs/diagrams/pipeline.svg" alt="Pipeline overview: inputs, logic layer, terrain v2 slots, gates, release path" width="100%"></p>

### How the map pipeline works

#### 1. Vanilla is the ruler

The western half of our map is **byte-identical to the shipped game**. Every map detector is tuned
so that this half scores zero. A detector that flags the vanilla half is wrong, and the run fails
with `WEST_FAIL` instead of shipping a false pass. The generated east has to score like the vanilla
west. Values such as *trees per 1000 land tiles*, *snowline by latitude*, *mountain-decal spacing*
and *sea colour by distance from land* are **measured on vanilla** and then reproduced. Nobody
guessed them.

<p align="center"><img src="docs/images/ruler.jpg" alt="A ruler and compass measuring a map split into a vanilla half and a new half" width="80%"></p>

#### 2. Pack in, pack out, deterministic

```text
heights_derive_step.py BASE.pack HEIGHTS.npy OUT.pack
  Deterministic: no clock, no unseeded randomness; same inputs -> byte-identical OUT (run twice, compare sha).
  Members written: lf_height_map.dds, lf_height_map_lq.dds, lf_normal.dds, terrain.tile_list ...
  (everything else is copied byte for byte, member order and timestamps kept)
```

Every step lists the members it may change. A gate (`G1 MEMBERS`) proves that nothing else moved.
Inputs are pinned with `SHA256SUMS_*` manifests. String tables such as `terrain.tile_list` are strictly
`append-only` so existing palette indices never shift. When a bug appears, you can **bisect it**: any step
can be switched off, and the output is then byte-identical to the run without it.

#### 3. Valleys first, mountains between

The height field is grown from a **valley skeleton**. Rivers and roads are laid out first, and
ranges are raised between them. Every river is carved strictly downhill with a valley profile
measured on vanilla. Town pads and wonder foundations are frozen exactly. Logic and art stay in
step: impassable hexes look like mountains, and passable hexes do not (detector D6, *misleading
relief*).

```mermaid
flowchart LR
    A[Design tables<br/>rivers · roads · passes] --> B[Valley skeleton]
    B --> C[Ranges between valleys<br/>smooth-max foot, soft ridges]
    C --> D[Rivers carved downhill<br/>vanilla valley profile]
    D --> E[Freeze towns, wonders,<br/>lake basins]
    E --> F[Derive normals, LQ, CHMF,<br/>mountain decals on new crests]
    F --> G{mapcheck D1–D9<br/>vs vanilla west}
    G -- NOT_WORSE --> H[Next slot]
    G -- WORSE --> X[Revert step, report]
```

#### 4. One logic regeneration, not ten

Water, fords, roads and ridges all edit the logic hexes. Each of those steps only writes **masks**.
A single `logic_regen_step.py` then rebuilds `pathfinding.ppd`, `map_data.esf` and the AI's
high-level pathfinder once, at the end. That ended a long run of crashes and stale pathfinding,
caused by steps that each regenerated the logic and overwrote one another.

#### 5. Roads are a graph problem

`road_logic.py` reads the road edge masks and keeps only paired edges. It prunes dead-end spurs,
removes duplicate links, and then joins every town group per landmass with a multi-source
Dijkstra. The cost is slope, plus a penalty near existing roads (no parallel duplicates) and near
foreign towns. Big rivers count as sea, and a road crosses them only at a ford.
`plan_rivers.py` builds small rivers as **downhill trees of vanilla 2×2 river pieces**: one piece per
logic hex, with ports in hex directions.

#### 6. Gates before eyes

<p align="center"><img src="docs/images/gates.jpg" alt="City gates where guardians inspect map scrolls" width="80%"></p>

| Detector | Catches | Vanilla calibration |
|---|---|---|
| D1 | snow on desert or subtropical ground | west desert: 0 snow clusters |
| D2 | jagged, stair-stepped coastlines | west coast profile |
| D3 | steep slopes outside mountains and banks | west > 56° clusters |
| D4 | fragments: lone mounds, islets, puddles | west counts |
| D5 | floating or buried props, stray wall pieces | west footprint margins |
| D6 | impassable-but-flat, passable-but-alpine | west relief by logic class |
| D7 | hard visible edges (everything must feather) | west edge sharpness |
| D8 | lake basins whose drawn water ≠ logic water | west lakes |
| D9 | water vs decal z-fighting, black river bands | west overlaps |

`compare.py` then compares a candidate with its base across 23 numbers. The verdict is
`MAPCHECK_VS_BASE NOT_WORSE` or `WORSE`. These numbers only filter. The final judge is a person
looking at the game at the player's camera, next to vanilla.

#### 7. Single-Writer Map-Reduce Swarm workflow

<p align="center"><img src="docs/images/collab.jpg" alt="A master cartographer directing mechanical scribes at a map table" width="80%"></p>

Multi-agent modding fails whenever two workers mutate binary `.pack`, `.esf`, or `.dds` files concurrently.
Our workflow separates **Parallel Read-Only Map** discovery from a **Single-Writer 4-Baton Reduce** pipeline
(formalized in [`templates/08-swarm-baton-spec.md`](templates/08-swarm-baton-spec.md) and
[chapter 10](docs/handbook/10-working-with-ai-agents.md)):

```mermaid
sequenceDiagram
    participant H as Developer
    participant P as Planner & Auditor
    participant S as Parallel Read-Only Swarm
    participant W as Single-Writer Integrator (Batons 1–4)
    H->>P: goal + aesthetic bar ("look like vanilla, zero crashes")
    P->>S: parallel read-only audits (vanilla baselines, coords, sources, UI/DB diffs)
    S-->>P: structured JSON/CSV tables + pinned SHA-256 baselines
    P->>W: 4-Baton spec: allowed members, 32-bit budgets, rollback red lines
    W->>W: Baton 1 (terrain/logic) -> Baton 2 (props/flora) -> Baton 3 (lock) -> Baton 4 (soak)
    W-->>P: mapcheck + twkit gates + REPORT + monotonic SHA256SUMS
    P->>H: audit diff & in-game frames; ship or revert cleanly
```

The legacy folder path `out/codex_tasks/` comes from early work orders and is kept verbatim because pinned
manifests and Python imports reference it.

## Open source, humility &amp; Submods welcome

> *"Arrogance is the original sin of creation. No single team holds all the answers, and we listen humbly to
> every piece of feedback and criticism. Rather than building behind closed doors, we want the Total War:
> ATTILA modding community to flourish—letting a hundred flowers bloom so every player can play the mods
> they truly love."*

- **Tools &amp; hard-won lessons belong in the open**: Every reusable parser, linter, Workshop release gate,
  and engine crash post-mortem we build is documented and open-sourced here so future modders do not have
  to lose weeks rediscovering the same 32-bit Warscape traps.
- **Submods need zero prior permission**: Anyone is warmly welcome to build Submods, balance overhauls,
  translations, unit packs, or historical expansions on top of *All Under Heaven*—no prior approval needed;
  simply credit the base mod. Clean extension rules (prefixed DB fragments, Turn Bus listeners, and binary
  override safety) are documented in [docs/NEXT_GEN_ARCHITECTURE.md](docs/NEXT_GEN_ARCHITECTURE.md).

## Quick start

```bash
git clone https://github.com/chrislitality-svg/total-war-attila-map-mod-toolkit.git
cd total-war-attila-map-mod-toolkit
python3 -m venv .venv && . .venv/bin/activate
pip install -r requirements-dev.txt
pip install --no-deps -e .               # installs the `twkit` CLI (v0.4.0)
pytest                                   # 386 tests on synthetic fixtures, no game needed
luajit tests/lua/test_savestate.lua      # the Lua save-state suite (any Lua 5.1 works)
```

Run the `twkit` engineering gates across your own mod's lifecycle:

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

Run the map gate on a campaign-map pack you built:

```bash
python3 tools/mapcheck/mapcheck.py --x my_map.pack --out runs/mine
python3 tools/mapcheck/compare.py runs/mine/mapcheck.json runs/base/mapcheck.json
```

The full terrain pipeline needs inputs extracted from your own game (vanilla terrain, the base map
pack) placed where the `SHA256SUMS_*` manifests expect them. Scripts find the repository root by
themselves. Set `AUH_ROOT` to point them somewhere else, and `ATTILA_DATA_PACK` if your `data.pack`
is not in the default Steam location.

## Using it with other Total War titles

| Piece | Portability |
|---|---|
| Handbook principles (ch. 00, 01, 05–10), `docs/NEXT_GEN_ARCHITECTURE.md` &amp; `templates/` | Any game mod |
| `twkit pack`, `twkit pack-check`, `twkit step-gate` | Any unencrypted PFH4/PFH5 pack (ATTILA `.cuf` layout for `--font`) |
| `twkit uic` (`tree`, `roundtrip`, `lint`) | Warscape binary UI layout files (`Version077..097`; ATTILA &amp; Rome II era) |
| `twkit workshop` (`vdf`, `preflight`, `verify-readback`) | Any Steam Workshop mod uploaded via SteamCMD |
| `twkit source-gate`, `twkit pins`, `twkit ps-gate` | Any mod (CSV/TSV/`.loc`/text audits, `SHA256SUMS`, Windows PS 5.1/Batch installers) |
| `twkit lua-bundle` | Any title with campaign Lua (`loadstring` + `pcall` are plain Lua 5.1) |
| `twkit lua-lint` | Any title (`missing_api` &amp; `char_class_pattern` tuned on ATTILA; configurable per title) |
| `twkit/lua/savestate` | Titles whose campaign manager keeps `cm.saved_values` in one string. Run the test against your title first |
| Campaign-map compilers, terrain pipeline &amp; `tools/auh_tick/` | ATTILA (`auh_tick.dll` targets 32-bit Windows Steam `Attila.exe` `v1.6.0 build 9772.1675986`) |

## Repository layout

```text
docs/handbook/    the Total War mod engineering handbook (11 chapters, ~220 pitfalls)
docs/             ARCHITECTURE.md, DESIGN_PRINCIPLES.md, NEXT_GEN_ARCHITECTURE.md, diagrams, i18n
twkit/            installable CLI & library (v0.4.0): pack, ui/uic, design/, lua/, db/, release/workshop
templates/        drop-in specs, briefs, reports, checklists & 08-swarm-baton-spec.md
skills/           portable Agent Skill (total-war-mod-engineering)
AGENTS.md         guardrails & verification commands for AI coding assistants
tools/auh_tick/   1.0.5E B14g reproducible Windows tick-to-play engine patch (58 sites) + ESF worker
tools/            pack I/O, mapcheck gates (D1–D9), map11lib coast helpers, RPFM bridge, watchdog/
pytools/          T1–T4 format compilers, hexbuild, HLP, dynamic resources, build_mod orchestrator
s0/tools/         map.hex reader/writer
ref/              ESF reader (CA's LEB128 variant and node tree)
out/codex_tasks/  terrain v2 steps and their libraries (legacy work-order paths; names are load-bearing)
out/build/        shared libraries the steps import (tiles, normals, trees, markers, geo)
tests/            386 pytest tests on synthetic fixtures + tests/lua/ for LuaJIT
```

<p align="center"><img src="docs/diagrams/grids.svg" alt="The four coordinate grids of one campaign map" width="100%"></p>

More detail: [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) · [docs/NEXT_GEN_ARCHITECTURE.md](docs/NEXT_GEN_ARCHITECTURE.md) · [docs/DESIGN_PRINCIPLES.md](docs/DESIGN_PRINCIPLES.md) · [CHANGELOG.md](CHANGELOG.md)

## Limits — please read

- **`twkit/` and `tools/auh_tick/` are the clean, standalone parts.** `twkit` is documented and covered by
  386 synthetic unit tests; `tools/auh_tick/` builds bit-for-bit identically with `i686-w64-mingw32-gcc`.
  The Python map pipeline (`out/codex_tasks/`) is research code built under time pressure; its comments are
  partly in Chinese, and modules carry round suffixes (`_r4`, `_d10`) pinned by manifests.
- **Map constants belong to our map.** The map is `2040×880` hexes and custom East &amp; Central Asia starts
  at hex column `940`. The methods are general, but the numbers are not.
- **Verified on ATTILA (Windows &amp; macOS).** *All Under Heaven* runs live on both the 32-bit Windows
  Steam build (Workshop tick-to-play `1.0.5E B14g`) and the Feral macOS build. Every handbook entry states
  its exact scope; treat "probably the same in other titles" as a hypothesis to test.
- The terrain pipeline cannot run end to end without game-derived inputs, and we cannot ship those.
- The mod's own historical DB tables, art and narrative text are not here. `twkit` holds the general-purpose
  engineering tools, written to work in any mod.

## Contributing

Pull requests are welcome, and so are new handbook entries in the same format: symptom, cause, fix, verify,
scope. Please read [CONTRIBUTING.md](CONTRIBUTING.md). The short version: one change per PR, tests pass,
a map step stays deterministic and comes with its gate output, and no game data.

## Credits

- [CampaignMapToolkit / CAIME](https://github.com/TW-Campaign-Map-Modding-Team/CampaignMapToolkit), whose
  exporters our T2–T4 tools port to Python. See [NOTICE](NOTICE).
- [RPFM](https://github.com/Frodo45127/rpfm) (MIT), used for pack and database work and to cross-check HLP layouts.
- [etwng](https://github.com/taw/etwng) (MIT, Tomasz Wegrzanowski; UI format research by taw, alpaca, and Cpecific),
  whose `ui2xml`/`xml2ui` specifications informed `twkit/ui/uic.py`. See [NOTICE](NOTICE).
- Creative Assembly and Feral Interactive for Total War: ATTILA. This is an unofficial fan project and
  is not affiliated with or endorsed by them.

## License

See [LICENSE](LICENSE) and [NOTICE](NOTICE).

## Contact

Maintainer: **harrypotermac@gmail.com**. Please send security reports by email, not as public issues (see [SECURITY.md](SECURITY.md)).
