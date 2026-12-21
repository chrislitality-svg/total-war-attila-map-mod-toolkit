# Agent Instructions (`total-war-attila-map-mod-toolkit`)

This repository is an engineering toolkit, 11-chapter handbook (~220 verified pitfalls), next-generation campaign architecture guide, reproducible memory-only engine patch (`tools/auh_tick/`), and campaign-map pipeline for Total War modding. Follow these rules when modifying code, docs, or tests here, or when adopting `twkit` for a mod project.

## Repository Map

- `twkit/` — Reusable pure-Python + Lua 5.1 library & CLI (`pack`, `design.source_gate`, `ui.uic`, `lua.lint`, `lua.bundle`, `lua.savestate`, `db.step_gate`, `release.{pack_check,pins,ps51_gate,workshop}`, `cli`).
- `docs/handbook/` — 11-chapter Mod Engineering Handbook (`00-feasibility.md` through `10-working-with-ai-agents.md`).
- `docs/NEXT_GEN_ARCHITECTURE.md` — Single-city province + virtualized governance overlays, macro-zone `ΔZ` administration, `<3 ms` Turn Bus, Warscape siege matrix, and open Submod architecture.
- `templates/` — Stage-by-stage templates (`01-feasibility-study.md` through `08-swarm-baton-spec.md`).
- `skills/` — Portable Agent Skill (`skills/total-war-mod-engineering/SKILL.md`).
- `tools/auh_tick/` — Reproducible C/x86 source for the 58-site Steam Workshop tick-to-play memory patch & lossless ESF worker (`1.0.5E B14g`), plus historical `tools/winmm_proxy/`.
- `tools/` — ATTILA pack/map utilities, `mapcheck/` (D1–D9), `map11lib/`, `watchdog/`.
- `pytools/`, `ref/`, `s0/`, `out/codex_tasks/`, `out/build/` — ATTILA campaign-map binary compilers and terrain v2 steps.
- `tests/` — Synthetic-fixture pytest suite and `tests/lua/test_savestate.lua`.

## Mandatory Guardrails

1. **Zero game data or compiled binaries**: Never commit `.pack`, `.esf`, `.dds`, `.hex`, `.ppd`, `.pbd`, `.ptd`, `.npy`, `.npz`, `.rigid_model_v2`, `.variantmeshdefinition`, `.dll`, `.dylib`, `.so`, or `.exe` files (`tools/auh_tick/build.sh` is for local verification only; remove any test-built `.dll` before staging).
2. **Zero secrets or machine paths**: Never hardcode personal paths (`/Users/...`, `/home/...`, `C:\Users\...`), private tokens, or internal keys (`tests/test_repo_hygiene.py` enforces this in CI).
3. **Do not rename pinned folders**: Keep directory names under `out/codex_tasks/` intact; manifests and imports reference them.
4. **Keep `tools/pack.py` backward-compatible**: Legacy map scripts and `tests/test_pack.py` rely on it. New reusable features belong in `twkit/`.
5. **Deterministic & atomic outputs**: File writers must write to a sibling temp file and rename atomically (`os.replace`), with no unseeded randomness or embedded clocks. Gates must fail when zero inputs match and carry negative fault-injection tests.
6. **Total War crash-prevention red lines (when using this kit on live mods)**:
   - Never empty core vanilla entity-linked DB tables without disassembling C++ `NULL` checks (`CW1`/`CW2`).
   - Never stop at Turn-1 smoke checks — inject extreme boundary states (`-100` public order end-turn, ford/port battle deployment, `< 3,100 MB` 32-bit reload loops).
   - Enforce monotonic baseline & DLL hash locks (`twkit workshop preflight --lock-hash`) and Single-Writer Map-Reduce Swarm isolation (`templates/08-swarm-baton-spec.md`); never run broad `pkill`/`killall`.
7. **Verify every change offline before claiming done**:
   ```bash
   pytest
   ruff check .
   ruff check --select E,F,W,I,B,UP tests twkit
   ruff format --check tests twkit
   luajit tests/lua/test_savestate.lua
   twkit --version && twkit --help
   ```
8. **Clean PR & branch workflow**: Keep changes atomic, tested, and verified against CI gates.
