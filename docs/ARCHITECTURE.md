# Architecture

The repository has five connected pieces:
1. The **[Handbook](handbook/README.md)** (11 chapters, ~220 verified pitfalls) and **[Next-Generation Campaign & Map Architecture](NEXT_GEN_ARCHITECTURE.md)** explain the 6-phase engineering method and continent-scale campaign design patterns.
2. **[`templates/`](../templates/README.md)** (`01`–`08`, including the Single-Writer Map-Reduce Swarm Baton spec) and **[`skills/`](../skills/total-war-mod-engineering/SKILL.md)** package the workflow for drop-in reuse.
3. **[`twkit/`](../twkit/README.md)** (`0.4.0`) holds the installable pure-Python + Lua 5.1 CLI and reusable library for any Total War mod: PFH4/PFH5 pack I/O, historical source audit, binary UIC layout parser/writer/linter (`Version077..097`), Lua save-state (`>64 KB`), bundler and linter (`char_class_pattern`), DB build-step gates, and release/Steam Workshop 4-way readback gates.
4. **[`tools/auh_tick/`](../tools/auh_tick/README.md)** holds the reproducible C/x86 source for the 58-site Steam Workshop tick-to-play memory patch (`auh_tick.dll`, `1.0.5E B14g`) and isolated Win32 lossless ESF save worker (`auh_esf_run`).
5. The **All Under Heaven campaign-map pipeline** (`pytools/`, `s0/`, `ref/`, `tools/mapcheck/`, `tools/map11lib/`, `out/`) compiles every ATTILA campaign-map binary and runs deterministic terrain generation calibrated against the untouched vanilla west half.

```mermaid
flowchart LR
    subgraph K["twkit CLI (0.4.0)"]
        PKIO["pack<br/>PFH4/PFH5"] --> SG["source-gate<br/>citations & bans"]
        SG --> UIC["uic<br/>Version077..097"]
        UIC --> L1["lua-lint & lua-bundle<br/>+ savestate (>64 KB)"]
        DB["step-gate<br/>pack in, pack out"] --> REL["pack-check · pins<br/>ps-gate · workshop"]
    end
    subgraph P["Map pipeline & Engine patch (ATTILA)"]
        F["Format compilers"] --> TV["Swarm Map-Reduce<br/>Terrain Batons 1–4"] --> MC["mapcheck D1–D9"]
        DLL["tools/auh_tick<br/>58-site memory patch + ESF"]
    end
    K --> PK["Verified Workshop / Release Shipset"]
    P --> PK
```

## Layers of the Campaign Map

```mermaid
flowchart TB
    subgraph IN["Inputs"]
        G[("Your ATTILA install<br/>vanilla packs, read only")]
        D["Design tables<br/>regions, rivers, roads, lakes"]
    end
    subgraph LOGIC["Logic (frozen once at Baton 1)"]
        MH["map.hex<br/>maphex.py, hexbuild.py"]
        T1["map_data.esf<br/>t1_mapdata.py"]
        T2["pathfinding.ppd<br/>t2_ppd.py"]
        HLP["hlp_data.esf<br/>hlp.py"]
        T3["borders.pbd, trade_routes.ptd<br/>t3_borders_trade.py"]
        T4["lookup TGAs<br/>t4_lookup.py"]
        DR["dynamic_resources.esf<br/>dynres.py"]
    end
    subgraph ART["Art (Batons 2–4, 32-bit safe)"]
        HT["lf_height_map + LQ + CHMF<br/>+ incremental 13-layer normals"]
        TL["terrain.tile_list<br/>append-only strings, <= +8% A-palette"]
        TR["campaign_tree_list<br/><= 210,000 trees"]
        SN["snow masks, sea mips 1..7 zero-leak"]
        PM["prop & particle markers, camera floor"]
    end
    G --> MH
    D --> MH
    MH --> T1 & T2 & T3 & T4 & DR
    T2 --> HLP
    G --> HT
    HT --> TL --> TR --> SN
    HT --> PM
    LOGIC --> PK[["candidate x pack"]]
    ART --> PK
    PK --> MC{"mapcheck D1–D9 + --selftest<br/>+ extreme boundary soak"}
```

## Single-Writer Map-Reduce Swarm Execution (4 Batons)

When overhauling a `1.65 GB` campaign-map pack across multiple AI sub-agents on one machine:

1. **Map (Orchestrator)**: Exports a `< 150 MB` read-only grid/height/mask snapshot (`work/s<N>_snapshot/` + `protected_cells.json`) so sub-agents never unpack `.pack` archives concurrently.
2. **Parallel Swarm (3–4 Sub-Agents)**: Each sub-agent computes disjoint pure-data deltas (`.json` / `.csv` / `.npz`), modular step scripts, and top-down comparison PNGs in `work/swarm/<id>/`.
3. **Reduce (Orchestrator single writer)**: Validates zero protection overlap, composes the stage `.pack` via APFS `cp -c` copy-on-write clones, proves `--dual-build` SHA-256 determinism, runs `gate_s<N>.py --selftest` (including negative fault injection), and rotates checkpoints so at most **2** `.pack` files exist on disk.

## The terrain v2 slot order

| Slot | Script | Writes | Must leave alone |
|---|---|---|---|
| heights | `heights/heights_step_d10.py` → `heights_v10.py` | `lf_height_map` | west of col 940, town pads, wonder discs |
| derive | `heights_derive_step_r4.py` | LQ, CHMF, incremental normals, mountain decals, re-grounded trees/markers | every other member |
| water | coast, bank and ford steps (masks) | water tiles (`<= 26x22` lake decals), bank tiles, logic masks | heights |
| roads + rivers | `roads_rivers_step_r3.py --masks-only` | road and river art, road masks | logic members (regenerated once) |
| look | `look_step_r15a.sh` → forest r11/r12, ground r11, snow r2 | tree list (`<= 210k`), append-only tile list, snow masks | everything else (gate G1) |
| sea | `sea_step_a4.py`, `apply_sea_dds.py` | `lf_sea_colour.dds`, `lf_sea_height_map.dds` (`mips 1..7` clamped under land) | — |
| logic | `logic_regen_step.py` | `map_data`, `pathfinding.ppd`, `hlp_data`, `borders`, `trade_routes`, `startpos` | runs **once** (frozen in Baton 1) |

## Coordinate systems & format notes

See [diagrams/grids.svg](diagrams/grids.svg). `tools/mapcheck/mc_common.py` holds the conversions
(`hex_to_px`, `px_to_hex`, `hex_to_tile`, `tile_to_hex`), and `tests/test_mapcheck_geometry.py`
tests them both ways.

- `twkit/pack.py` & `tools/pack.py`: PFH4/PFH5 headers, sorted index with optional timestamps, atomic writes.
- `twkit/ui/uic.py`: binary UI layouts (`Version077..Version097`), `F4` lossless float preservation, tree walker and linter.
- `ref/esf_v2.py` & `tools/auh_tick/esf_core.c`: ESF CAAB nodes, `FLOAT_ZERO` (tag 29), and CA's MSB-first LEB128 variant.
- `pytools/t2_ppd.py`: `pathfinding.ppd` (8-byte hex cells, movement costs, tile groups, passable edges, beaches, HLCI).
- `pytools/hlp.py`: `hlp_data.esf` (fixed 256×256 inter-region distance matrices, bidirectional amphibious portals).
- `pytools/t1_mapdata.py`, `t3_borders_trade.py`, `t4_lookup.py`: `map_data.esf` (`REGION_AREA_DATA[0] == 0`), 3D borders/trade splines, and 8-bit political lookup TGAs.
