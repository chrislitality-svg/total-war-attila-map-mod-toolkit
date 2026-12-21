# Design principles

These rules come from building, shipping, and maintaining *All Under Heaven (天下大同)* on Steam Workshop and macOS with AI coding assistants. Each rule cost us at least one crash, one wasted night, or one emergency hotfix. Most apply to any game mod, and to any codebase where humans and AI agents ship binary builds together.

## Measure, don't guess

1. **Keep a vanilla control inside your own output.** Our map's west half stays byte-identical to the shipped game. Every detector must score it at zero (`WEST_FAIL` otherwise). A gate that flags vanilla is miscalibrated, not strict.
2. **Copy the game's numbers, not your taste.** Tree density, canopy holes, snowline, decal spacing, sea colour, valley profiles, UI parchment luminance (`184–198`), and road counts per city were all measured on vanilla and reproduced.
3. **Offline green is not in-game green — and Turn 1 is not Turn 110.** Metrics guard against regressions, fixed-camera shots beside vanilla judge aesthetics, and **extreme boundary injections** (`-100` public-order end-turn checks, ford/port-reinforcement battle deployment, and `< 3,100 MB` 32-bit multi-reload loops) catch late-campaign crashes before players do.

## Make every change reversible and monotonic

4. **Pack in, pack out.** A step reads one pack and writes one pack, plus a report. It never edits in place.
5. **Declare what you touch.** Each step lists the members it may write. A gate proves that every other member is byte-identical.
6. **Deterministic or it didn't happen.** No clock, no unseeded randomness. Run `--dual-build` twice and compare the SHA-256.
7. **Pin your inputs — and lock baselines monotonically.** `SHA256SUMS_*` pins every input; pinned files and live candidate folders are never edited in place (`cp -c` clone to a new version directory). Long-running branches assemble against the **latest** live baseline with `twkit workshop preflight --lock-hash` so hotfixed DLLs or packs are never downgraded.
8. **Every feature behind a switch, and every gate with `--selftest`.** With a feature switch off, output is byte-identical. Every gate runs synthetic negative fault-injection controls so a broken check cannot silently print `PASS`.

## Respect the closed-source engine

9. **Never empty core vanilla junction tables without verifying C++ null checks.** Deleting rows in `faction_civil_war_setups_tables` passes foreign-key checks and crashes 80 turns later when `Empire.Retail.dll` dereferences `[faction + 0x288] == NULL` at `-100` public order. Disassemble C++ readers first; keep valid placeholder rows with tuned thresholds or pair with a C++ null guard (`tools/auh_tick/`).
10. **One path, one pack — and know first-wins vs last-wins.** Duplicate internal paths across packs cause load-order roulette (`twkit pack-check`), while duplicate DB primary keys or `.loc` keys *within* tables obey alphabetical **first-wins** (`!a_...`). Top-level `.ca_vp8` movie packs under Workshop `add_working_directory` must include `"movies"` in the `.pack` filename.
11. **Round-trip and respect 32-bit ceilings.** Every binary tool (`pack`, `uic`, `esf`, `hex`, `ppd`, `hlp`) proves byte-exact retail round-trips first. Keep 32-bit Windows builds safe: `campaign_tree_list <= 210,000`, `terrain.tile_list` string tables **100% `append-only`**, merged `8×8/4×4` ground tiles (`<= +8%`), `saved_values > 64 KB` chunked via `svchunk.lua`, and zero `%w/%d/[..]` character-class patterns in embedded Lua (`twkit lua-lint`).
12. **Regenerate shared logic once.** Steps that edit map logic write masks only; Baton 1 runs `logic_regen` once and freezes passability permanently while Batons 2–4 sculpt relief, ecology, and art.

## Working with AI assistants and the community

13. **Single-Writer Map-Reduce Swarms.** Never let parallel sub-agents unpack or write `1.65 GB` `.pack` files concurrently. One Orchestrator extracts a `< 150 MB` snapshot (`Map`), 3–4 sub-agents compute disjoint pure-data deltas (`Swarm`), and one Orchestrator composes, dual-builds, and gates the pack (`Reduce`).
14. **Workers deliver evidence, and Workshop uploads verify 4 ways.** Every delivery includes code, `--selftest` gate output, `REPORT.md`, and hashes; every Steam Workshop update uses a quote-free 4-field VDF (`twkit workshop vdf`) followed by 4-way online API/changelog/anonymous-page readback (`twkit workshop verify-readback`).
15. **Arrogance is the original sin of creation.** Keep the engine patch source (`tools/auh_tick/`), pipeline tools (`twkit/`), and handbook open so Submod authors can build freely without prior permission and let the community flourish.
