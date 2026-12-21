# The Total War Mod Engineering Handbook

How to build a large Total War mod the way you would build software: from feasibility recon and historical verification, through decoupled map/art/model/data production lanes and single-writer Map-Reduce Swarms, to reproducible builds, offline gates, extreme-boundary testing, and Steam Workshop 4-way readback releases. Distilled from the *All Under Heaven (天下大同)* overhaul for Total War: ATTILA (~220 verified pitfalls across 11 chapters). Each entry states whether it was verified only on ATTILA or holds across the series.

| # | Chapter | Phase | You will learn |
|---|---|---|---|
| 00 | [Feasibility & engine recon](00-feasibility.md) | Phase 1 | Probing hard limits, byte-exact format round-trips, measuring vanilla baselines, scoping lanes |
| 01 | [The life of a mod as an engineering process](01-lifecycle.md) | All | The 6-phase end-to-end lifecycle, exit gates at each stage, seven principles |
| 02 | [Campaign map](02-campaign-map.md) | Phase 4A | Region limits, logic before art, vanilla calibration, rivers/roads, 32-bit `append-only` tile rules, incremental normals, bidirectional portals |
| 03 | [Campaign scripting (Lua)](03-campaign-scripting.md) | Phase 4D | Silent no-ops, heavy calls, 64 KB save wrap, character-class pattern divergence, `<3 ms` Turn Bus, `UIComponent` & frontend timers |
| 04 | [Data, packs and localisation](04-data-and-localisation.md) | Phase 3 / 4D | Pack types, first-wins duplicate rules, C++ null-pointer table red lines, `commodities_tables` pricing, `movies` pack naming, ESF `FLOAT_ZERO` routes |
| 05 | [History and design](05-history-and-design.md) | Phase 2 / 3 | Start-year anchors, row-level sources, posthumous-name scans, AI historical review, gameplay exceptions |
| 06 | [The build chain](06-build-chain.md) | Phase 5 | Switches, pack-in/pack-out steps, deterministic pins, monotonic DLL/baseline locks, shell & APFS cleanup traps |
| 07 | [Testing](07-testing.md) | Phase 6 | The L0–L6 fail-fast verification ladder, `--selftest` fault injection, `-100` public-order & 32-bit reload stress tests |
| 08 | [Release](08-release.md) | Phase 5 / 6 | Tick-to-play Workshop memory patching, quote-free 4-field VDFs, 4-way online readback, clean-machine installs, noncommercial licensing |
| 09 | [Units, UI and art](09-units-ui-art.md) | Phase 4B / 4C | Unit cloning, weapon slots, binary UIC layout traps (`flag1/2/7/8`, 9-slice inset, aged silk luminance), 2-tier siege base & courtyard prefabs |
| 10 | [Working with AI agents](10-working-with-ai-agents.md) | Cross-cutting | Briefs, evidence-based review, Single-Writer Map-Reduce Swarm batons, directory isolation, liveness checks |

For next-generation campaign architecture patterns (single-city province backbone + virtualized cultural governance, macro-zone `ΔZ` administration, `<3 ms` Turn Bus trade corridors, Warscape siege design matrix, and open Submod guidelines), see **[Next-Generation Campaign & Map Architecture](../NEXT_GEN_ARCHITECTURE.md)**.

## Format of an entry

Every pitfall in this handbook is written the same way, so it can be searched and checked:

- **Symptom**: what you see in the game or the log.
- **Root cause**: the root cause, with the evidence that confirmed it.
- **Fix**: what to do, and what not to do.
- **How to verify**: the check that shows the fix worked, ideally one that runs offline.
- **Applies to**: ATTILA only, the Total War series, or any game mod.

Keep that format when you add your own (see [`templates/06-lesson-entry.md`](../../templates/06-lesson-entry.md)). A lesson without a "verify" line is a rumour.

## Code, templates, and skills that go with it

The handbook explains; [`twkit/`](../../twkit/README.md) and [`tools/`](../../tools/) give you the pieces to reuse:

- [`twkit/pack.py`](../../twkit/pack.py) (`twkit pack`): read, build, and diff PFH4 & PFH5 packs (Phase 1 / 5).
- [`twkit/design/source_gate.py`](../../twkit/design/source_gate.py) (`twkit source-gate`): audit design table citations, unique IDs, pending rows, and banned-term lists (Phase 2 / 3).
- [`twkit/ui/uic.py`](../../twkit/ui/README.md) (`twkit uic`): parse, byte-exact round-trip, inspect (`tree`), edit, and lint (`lint`) binary ATTILA UI layouts `Version077..097` (Phase 4B, chapter 09).
- [`twkit/lua/savestate/`](../../twkit/lua/savestate/): keep campaign state past the 64 KB save limit, and prune per-character keys (Phase 4D, chapter 03).
- [`twkit/lua/bundle.py`](../../twkit/lua/bundle.py) (`twkit lua-bundle`): bundle Lua mechanics so one broken module cannot stop the others (Phase 4D, chapters 03, 06).
- [`twkit/lua/lint.py`](../../twkit/lua/lint.py) (`twkit lua-lint`): offline checks for Lua pitfalls including 4-arg `find_plain` and embedded character-class divergence `char_class_pattern` (Phase 4D, chapter 03).
- [`twkit/db/step_gate.py`](../../twkit/db/step_gate.py) (`twkit step-gate`): gates for additive database & `.loc` integration steps (Phase 4D / 5, chapters 04, 06).
- [`twkit/release/`](../../twkit/release/README.md) (`twkit pack-check`, `twkit pins`, `twkit ps-gate`, `twkit workshop`): shipset collision/type checks, `SHA256SUMS` manifests, PowerShell 5.1 / Batch installer gates, and Steam Workshop 4-field VDF / monotonic baseline preflight / 4-way readback gates (Phase 5 / 6, chapters 06, 08).
- [`tools/auh_tick/`](../../tools/auh_tick/README.md): reproducible C/x86 source for the 58-site memory-only Steam Workshop tick-to-play engine patch & lossless ESF save worker (`1.0.5E B14g`).
- [`templates/`](../../templates/README.md) (`01` through `08-swarm-baton-spec.md`) and [`skills/total-war-mod-engineering/SKILL.md`](../../skills/total-war-mod-engineering/SKILL.md): stage-by-stage templates and drop-in AI agent skill.

The campaign-map pipeline (chapter 02) lives in [`tools/`](../../tools/) and [`pytools/`](../../pytools/) and is described in [ARCHITECTURE.md](../ARCHITECTURE.md).
