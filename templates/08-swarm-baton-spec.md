# Phase 4 / 5: Single-Writer Map-Reduce Swarm & Baton Spec

Use this template when running multi-subagent parallel overhauls (e.g., a multi-stage 1.6+ GB campaign-map rebuild or a multi-pack UI/DB wave) where concurrent binary writes would exhaust RAM/disk or corrupt packs, and where a live hotfix baseline may advance while the overhaul runs.

## 0. Global Boundaries, Monotonic Baseline Lock & Machine Safety
- **Target deliverable(s)**: `<e.g. ONLY zz_<mod>_x_map.pack (+ optional spawn_delta.json)>`
- **Read-only live baseline (`cp -c` clone only; NEVER edit in place)**:
  - Path: `<baseline candidate directory>`
  - Monotonic hash locks (`twkit workshop preflight --lock-hash`):
    - `<engine_patch.dll>=<sha8_min_lock>` (`<N>` patch sites — **never downgrade to older DLL!**)
    - `<untouched_pack_1.pack>=<sha8>`
- **Resource & process red lines**:
  - Free disk floor (`df`): stop immediately (`FAIL_DISK`) below `<e.g. 40 GiB>`; keep at most **2** full `.pack` checkpoints in workspace (rotate older baton pack only after current baton passes `--selftest`).
  - Process safety: run heavy offline jobs under `nice -n 10`; **never** run broad `pkill -f` or `killall` (which kill sibling subagents or live test runners); signal only exact child PIDs you spawned.
  - Workshop safety: **never** invoke `steamcmd` upload inside build batons; assemble local candidate + hand-test scripts first.

## 1. Single-Writer Map-Reduce Swarm Protocol (Per Baton)
1. **Map (Orchestrator only)**:
   - Extract compact read-only snapshots into `work/s<N>_snapshot/` (`< 150 MB` of `.npz` / `.json` / `.csv` + `protected_cells.json` covering city hubs, satellite footprints, historical passes, starting armies, and scripted spawn coordinates).
2. **Parallel Swarm (3–4 read-only Sub-Agents)**:
   - Each Sub-Agent reads `work/s<N>_snapshot/` only — **zero concurrent `.pack` unpacking or binary `.esf`/`.ppd` writing**.
   - Writes pure data deltas (`.json` / `.csv` / `.npz`), modular step code `step_<sub_id>.py`, top-down before/after PNGs, and sub-gate receipts into `work/swarm/<sub_id>/`.
3. **Reduce (Orchestrator single writer)**:
   - Verify zero ROI/protection-mask overlap across Sub-Agent deltas.
   - Compose the stage `.pack` once in deterministic order (using APFS `cp -c` copy-on-write clones where supported).
   - Run `--dual-build` (two independent runs must produce the exact same SHA-256).
   - Run stage gate `gate_s<N>.py --selftest` (must pass all checks AND catch >= 3 synthetic fault-injection negatives).
   - Rotate out `s<N-2>.pack` and write `REPORT_BATON<N>.md` + `DONE_BATON_<N>.txt`.

## 2. Baton Breakdown
- **Baton 1 (Logic Freeze)**: Merge baseline, fix portal parity (`land <-> sea`), seal `terra_incognita` (`walkable == 0`), clear footprint water overlaps, and run `logic_regen` **once**. Freeze `map.hex`, `pathfinding.ppd`, `map_data.esf`, and `hlp_data.esf` permanently for Batons 2–4.
- **Baton 2 (Relief, Coasts, Lakes & Incremental Derived Layers)**: Sculpt mountain spines, wall-river cliffs, and lake decals (`<= 26x22`, full BC3 mipchain); derive 13-layer normals incrementally (`base + slope_delta`, zero ROI seam boxes) and zero `lf_sea_height_map` mips `1..7` under dry land.
- **Baton 3 (Ecology, Append-Only Ground Palette, Snow & Borders)**: Rebuild biome canopies within 32-bit tree cap (`<= 210,000`), apply `8x8/4x4/2x2` merged palettes (`tile_list` growth `<= +8%`, string table **100% `append-only`**), recompute snow masks (`D1 == 0`, `D7b == 0`), and soften border ribbons.
- **Baton 4 (Road Routing, Re-Grounding, `startpos` Replay & Extreme Boundary Stress Tests)**: Align fords with zero waivers, re-ground props/particles/Great Wall cuts, recompute `camera_heightmap.png`, verify `startpos.esf` HLP sync + historical patches, clone remaining files from the **latest** live baseline (`twkit workshop preflight --lock-hash`), and run:
  - Fixed-camera tri-panel shots (`before | after | vanilla twin`);
  - Multi-faction 15-turn runs + Turn 5/15 save-quit-reload;
  - **Extreme boundary injections**: `-100` public-order rebellion/civil-war end-turn checks, ford & port-reinforcement 3D battle deployment, and same-process multi-campaign reload (`< 3,100 MB` 32-bit virtual memory peak, `0` white squares, `0` `patch.log` faults).
