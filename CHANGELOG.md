# Changelog

All notable changes to `total-war-attila-map-mod-toolkit` are documented in this file.

## [0.4.0] - 2026-12-21

### Added
- **`twkit uic` (`twkit/ui/uic.py`)**: pure-Python binary UI layout reader, byte-exact writer (`F4` raw IEEE-754 float bit preservation), component-tree inspector (`tree`), `.pack` member reader, subtree ID cloner (`new_ids`), and static Warscape UI linter (`lint`: `duplicate_id`, `dangling_image_use`, `missing_default_state`, `square_cap_stretch`, `full_bleed_cover`) for ATTILA `Version077..Version097` layouts (with MIT format credit to `taw/etwng` in `NOTICE`).
- **`twkit workshop` (`twkit/release/workshop.py`)**: Steam Workshop deployment gate covering quote-safe strict 4-field update VDF generation (`vdf`), staging directory hygiene & **monotonic baseline/DLL evolution locks** (`preflight --base-sums --lock-hash`), and 4-way post-upload API/changelog/anonymous-page verification (`verify-readback`).
- **`twkit lua-lint` `char_class_pattern` rule**: flags `%w`, `%d`, `%a`, `%s`, and `[...]` character-class patterns in `string.find`/`match`/`gmatch`/`gsub` that diverge in ATTILA's embedded Lua runtime while passing offline Lua 5.1/LuaJIT mocks.
- **Next-generation architecture & Swarm Baton template**:
  - `docs/NEXT_GEN_ARCHITECTURE.md`: single-city province backbone + script-virtualized cultural governance overlays, macro-zone (`Z1..Z5`) distance-weighted administration (`ΔZ`) & frontier protectorates, `< 3 ms` 32-bit Turn Bus & multi-hub trade corridors, Warscape 2-tier siege & central courtyard prefab matrix, and open-source Submod guidelines.
  - `templates/08-swarm-baton-spec.md`: Single-Writer Map-Reduce Swarm 4-baton protocol for multi-gigabyte binary `.pack` overhauls (`< 150 MB` snapshot → read-only parallel deltas → single-writer APFS `cp -c` Reduce + `--dual-build` + `--selftest`).
- **~20 new verified handbook entries across Chapters 02, 03, 04, 06, 07, 08, 09, and 10**: 32-bit `append-only` `terrain.tile_list` string tables & `<= 210,000` tree cap against Windows white squares, incremental 13-layer normals & `lf_sea_height_map` mips 1–7 zero-leak, bidirectional amphibious portals & `terra_incognita` sealing, C++ null-pointer table-wipe red lines (`faction_civil_war_setups_tables` `CW1`/`CW2`), `commodities_tables` custom trade pricing, `movies` pack filename rules, ESF `FLOAT_ZERO` sea routes, binary UIC flag traps (`flag1/2/7/8` & 9-slice border bleed), `-100` public-order boundary injection tests, and 4-way Workshop readback.

### Changed
- **`tools/auh_tick/` updated to `1.0.5E B14g` (`1.0-cg-tdb7d`, 58 patch sites / 44 check sites)**: reproducible build (`f58694b86ef397d3d470f98e32c3544dd16fadaa0603f7eed877a7943c7f416a`) adding `CW1`/`CW2` settlement and horde civil-war null-pointer crash guards, `ARC` agent-recruit encyclopedia null-pointer guard, and `auh_esf_run` (`esfpatch.c`, `esf_core.c`, `lzstream.c`) isolated Win32 save-game ESF worker for lossless capital relocation and royal-surname patching, plus host C unit tests (`tools/auh_tick/tests/`).
- **6-language READMEs (`en`, `zh-CN`, `zh-TW`, `ja`, `ko`, `ru`)**: updated with live Steam Workshop links (`3854234806` Windows tick-to-play + official submods + macOS release + Discord), `twkit` `0.4.0` commands, Single-Writer Map-Reduce Swarm workflow, next-gen architecture links, and the *"Open Source, Humility & Submods Welcome"* community manifesto.

## [0.3.0] - 2026-12-16

### Added
- **`tools/auh_tick/`**: source of `auh_tick.dll`, the engine patch of All Under Heaven 1.0.5E B12 (Steam Workshop, tick to play). The mod's own frontend Lua loads it from the Workshop folder with `package.loadlib`; it patches the running engine in memory with all other threads suspended, all-or-nothing over 55 patch sites and 41 check sites. Includes the old-install cleanup helper (`migrate.c`), the relaunch fallback (`relaunch.c`), the shipped frontend Lua snippets (`lua/`) and a reproducible build (`BUILD.md`: SHA-256 `9c9f303f…4407f`).

### Changed
- `tools/winmm_proxy/README.md` now points to `tools/auh_tick` (the winmm.dll launcher-patch era ends with 1.0.5E B11).

## [0.2.0] - 2026-12-09

### Added
- **Six-phase mod lifecycle & `twkit` CLI**: installable `twkit` entry point (`twkit.cli`) covering:
  - `twkit pack`: PFH4 and PFH5 `.pack` read, build, info, and diff (`twkit/pack.py`).
  - `twkit source-gate`: design-table citation, unique-ID, pending-row, and banned-term audits for CSV/TSV, `.loc`, and `.txt`/`.md` (`twkit/design/source_gate.py`).
  - `twkit lua-lint` & `twkit lua-bundle`: offline Lua 5.1 static linter and isolated `loadstring` + `pcall` bundler (`twkit/lua/`).
  - `twkit step-gate`: additive DB and `.loc` build-step gate with `.cuf` font-glyph checks (`twkit/db/step_gate.py`).
  - `twkit pack-check`, `twkit pins`, `twkit ps-gate`: release shipset checks, deterministic `SHA256SUMS`, and Windows PowerShell 5.1 / Batch installer gate (`twkit/release/`).
- **11-chapter Mod Engineering Handbook** (`docs/handbook/00-feasibility.md` through `10-working-with-ai-agents.md`) covering ~200 pitfalls across the full 6-phase lifecycle.
- **Stage templates & portable AI agent skill**: `templates/01-feasibility-study.md` through `07-release-checklist.md`, `AGENTS.md`, and `skills/total-war-mod-engineering/SKILL.md`.
- **Documentation & cross-links**: 6-language READMEs (`en`, `zh-CN`, `zh-TW`, `ja`, `ko`, `ru`), aligned layer counts, accurate macOS/Windows scope notes, and links to [All Under Heaven releases](https://github.com/chrislitality-svg/all-under-heaven-release/releases) and the development log.

### Changed
- Updated `pyproject.toml` metadata, package-data, and project URLs for `twkit` `0.2.0`.
- Expanded CI (`lint`, cross-platform `test` matrix on Ubuntu/macOS/Windows, `lua` LuaJIT suite, and `secrets` gitleaks scan) and `CONTRIBUTING.md` verification commands.

## [0.1.0] - 2026-12-06

### Added
- ATTILA campaign-map binary compilers (`pytools/`, `s0/tools/maphex.py`, `ref/esf_v2.py`) with byte-exact retail round-trips.
- Deterministic Terrain Pipeline v2 (`out/codex_tasks/terrain_v2/`, `out/build/`) and coast/lake helpers (`tools/map11lib/`).
- `tools/mapcheck/` D1–D9 campaign-map defect detectors calibrated on the untouched vanilla west half.
- Initial `twkit/lua/savestate/` (`svchunk.lua`, `svprune.lua`) overcoming the 64 KB `saved_values` limit, plus synthetic pytest & LuaJIT test suites.
