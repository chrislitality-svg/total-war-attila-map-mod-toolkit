# `twkit` — Reusable Total War Mod Engineering Toolkit

Installable pure-Python + Lua 5.1 library covering the core gates across the Total War mod lifecycle:

| Module | CLI command | Lifecycle phase | Purpose |
|---|---|---|---|
| `twkit.pack` | `twkit pack` | Phase 1 / 5 | Read, write, and diff PFH4 & PFH5 `.pack` files |
| `twkit.design.source_gate` | `twkit source-gate` | Phase 2 / 3 | Audit design CSV/TSV citations, unique IDs, pending status, and anachronism/banned-term lists (CSV, `.loc`, `.txt`/`.md`) |
| `twkit.ui.uic` | `twkit uic` | Phase 4B | Parse, byte-exact round-trip, inspect (`tree`), edit, and lint (`lint`) binary ATTILA UI layouts (`Version077..097`) |
| `twkit.lua.lint` | `twkit lua-lint` | Phase 4D | Offline static checker for Total War Lua 5.1 pitfalls (incl. `find_plain` and `char_class_pattern`) |
| `twkit.lua.bundle` | `twkit lua-bundle` | Phase 4D | Wrap campaign Lua modules in isolated `loadstring` + `pcall` blocks behind env switches |
| `twkit/lua/savestate/` | — | Phase 4D | `svchunk.lua` & `svprune.lua`: survive the 64 KB `saved_values` limit and prune dead-character keys |
| `twkit.db.step_gate` | `twkit step-gate` | Phase 4D / 5 | Additive DB/loc build-step gate (tag, foreign keys, `.cuf` font glyphs) |
| `twkit.release.pack_check` | `twkit pack-check` | Phase 5 | Multi-pack shipset gate (coherence, pack type, one-path-one-pack) |
| `twkit.release.pins` | `twkit pins` | Phase 5 / 6 | Deterministic `SHA256SUMS` creation & `--strict-extra` verification |
| `twkit.release.ps51_gate` | `twkit ps-gate` | Phase 5 / 6 | Windows PowerShell 5.1 & Batch release-installer compatibility gate |
| `twkit.release.workshop` | `twkit workshop` | Phase 6 | Steam Workshop quote-safe 4-field VDF builder, monotonic baseline/DLL preflight, and 4-way online readback verifier |
