---
name: total-war-mod-engineering
description: >-
  End-to-end engineering methodology and offline verification workflow for building Total War mods
  (especially Total War: ATTILA / Rome II / Warscape titles): feasibility recon, historical source
  auditing, Single-Writer Map-Reduce Swarm orchestration, crash-prevention red lines, binary UIC/map
  compilers, deterministic pack-in/pack-out builds, extreme-boundary testing, and Steam Workshop
  4-way readback releases with twkit.
---

# Total War Mod Engineering Workflow

Treat a large Total War mod like software: measure retail vanilla as the spec, decouple logic from art, enforce single-writer Map-Reduce discipline for parallel AI sub-agents, gate every stage offline (with `--selftest` negative fault injection) before spending a game launch, and persist every root cause as an automated check.

## Three Mandatory Crash-Prevention Red Lines

1. **Never empty core vanilla entity-linked DB tables without disassembling C++ null checks**: Never delete all rows for custom factions/cultures/regions/events in setup tables (e.g. `faction_civil_war_setups_tables`) to disable a vanilla mechanic. Offline FK checks pass and calm early turns run fine, then C++ spawners (`Empire.Retail.dll`) dereference `NULL` 80 turns later when public order hits `-100`. Verify `NULL`-safety in the binary first; prefer numeric threshold suppression + valid placeholder rows, or ship a C++ null-pointer guard (`auh_tick.dll`).
2. **Never accept "Turn 1 fresh campaign loads" for mechanics or map changes**: Actively inject extreme boundary conditions in game (`-100` public-order rebellion/civil-war checks across custom regions/islands, last-city occupation options, ford & coastal port-reinforcement 3D battle deployment, and 32-bit `< 3,100 MB` same-process multi-campaign reload loops) and complete a full AI end-turn round with zero `patch.log` faults.
3. **Monotonic baseline & DLL evolution lock**: Never edit a read-only candidate baseline directory in place (`cp -c` clone to a new versioned folder and bump the main-menu version label). Long-running parallel branches (e.g. map overhauls) must assemble against the **latest** live baseline and enforce `twkit workshop preflight --lock-hash` so a hotfixed DLL or pack is never downgraded.

## 6-Phase End-to-End Lifecycle

1. **Phase 1 — Feasibility & Engine Recon**
   - Probe hard engine caps (511 9-bit region cap vs 255 8-bit diplomacy lookup, 64 KB `saved_values` wrap, embedded Lua character-class pattern quirks, 2-slot `tile_upgrades.xml` siege ceiling, 32-bit `~3.1 GB` safe VM budget, `movies` pack filename rule).
   - Prove **byte-identical round-trips** on every binary format (`twkit pack`, `twkit uic roundtrip`, ESF, hex, PPD, HLP, `.loc`, RMV2, DDS) before generating content.
   - Measure vanilla numeric baselines instead of inventing targets by taste.
2. **Phase 2 — Source Collection & Historical Audit**
   - Lock the campaign **start moment**; require a primary `source` column on every row; park uncertain items as `to_verify`; gate posthumous/temple names and anachronisms with `twkit source-gate`.
3. **Phase 3 — World, Faction & Next-Gen Architecture Blueprint**
   - Prefer a **single-city province physical backbone** paired with script-virtualized cultural governance overlays (star-topology commanderies, virtualized feudal titles without AI micro-vassal turn bloat) and macro-zone (`Z1..Z5`) distance-weighted administration (`ΔZ`).
4. **Phase 4 — Four Decoupled Lanes & Single-Writer Map-Reduce Swarms**
   - For 1+ GB binary packs, run **Map** (Orchestrator `<150 MB` read-only snapshot + `protected_cells.json`) → **Parallel Swarm** (3–4 sub-agents writing pure JSON/CSV/NPZ deltas, zero concurrent `.pack` I/O) → **Reduce** (single Orchestrator writer, `--dual-build` SHA-256 determinism, `--selftest` negative injection, `<= 2` packs on disk).
   - **4A Campaign Map**: Freeze logic once (`REGION_AREA_DATA[0] == 0`, 100% bidirectional `land <-> sea` portals, `terra_incognita` walkable `== 0`, `0` village footprint water overlap). Derive 13-layer normals incrementally (`base + slope_delta`), clamp `lf_sea_height_map` mips `1..7` under dry land, keep `campaign_tree_list <= 210,000`, and keep `terrain.tile_list` string tables **100% `append-only`** (`<= +8%` merged A-palette record growth).
   - **4B 2D Art & Binary UIC**: Verify binary layouts with `twkit uic roundtrip` and `twkit uic lint --fail-on warning` (`flag7` visibility vs `i_after_text & ~0xFF`, `flag1=0, flag2=0` on 1:1 endcaps, `flag8` unclipped minimap hitbox lock, 9-slice `scroll_frame` inset, calm `184–198` aged-silk luminance with `>= 5.8:1` ink contrast, `skins` crest paths).
   - **4C 3D Models & Siege**: Align weapon slots `1–4`; combine cultural `level1`/`level2` siege templates, bespoke historical capitals, subculture faction routing, and central `battlefield_buildings` courtyard prefabs.
   - **4D Data, Lua & Loc**: Additive tagged DB fragments (`twkit step-gate`), `commodities_tables` pricing + valid `commodity_unit_names_tables` units, lightweight `<3 ms` Turn Bus (`WORLD_CACHE` + `turn % 4` sharding), byte-wise parsers (`0` `%w/%d/[..]` character classes via `twkit lua-lint --fail-on warning`), isolated `twkit lua-bundle`, `svchunk`, and `.cuf` glyph checks.
5. **Phase 5 — Single-Integrator Audit & Monotonic Packaging**
   - Run `twkit step-gate`, `twkit pack-check`, `twkit pins verify --strict-extra`, `twkit ps-gate`, and `twkit workshop preflight --base-sums ... --lock-hash ...`.
6. **Phase 6 — L0–L6 Testing, Boundary Injection & 4-Way Workshop Release**
   - Pass L0–L3 (`--selftest`), L4 extreme boundary injections (`-100` public order, ford/port deployment, `< 3,100 MB` reload loop), L5 fixed-camera vanilla tri-panels, L6 owner review, quote-free 4-field `twkit workshop vdf`, and `twkit workshop verify-readback`.

## `twkit` Quick Reference

```bash
twkit pack info my_mod.pack
twkit source-gate design/ --required-cols id,name,source --id-col id --ban-list design/ban_posthumous.txt
twkit uic roundtrip ui_mod.pack && twkit uic lint ui_mod.pack --fail-on warning
twkit lua-lint campaign/scripts/ --fail-on warning
twkit lua-bundle mechanics.json -o campaign/mymod_mechanics.lua
twkit step-gate base.pack out.pack --tag zz_mymod_int_area --ref-pack data.pack --font font.cuf
twkit pack-check dist/ --require-type movie
twkit pins create dist/ -o dist.sha256 --base-dir dist && twkit pins verify dist.sha256 --strict-extra dist
twkit ps-gate installers/ --fail-on warning
twkit workshop preflight dist/Tick_item --sums dist.sha256 --base-sums live.sha256 --allow-changed zz_mymod_map.pack --lock-hash auh_tick.dll=f58694b8
twkit workshop vdf --appid 325610 --item-id 3854234806 --content-dir dist/Tick_item --changenote-file note.txt -o item.vdf
twkit workshop verify-readback --before before.json --after after.json --local-bytes 14322038825 --changenote note.txt --changelog-html cl.html --anon-html anon.html
```
