# Next-Generation Campaign & Map Architecture

Once a large overhaul ships and stabilizes in players' hands, the bottlenecks move from *"can the engine load an expanded map?"* to four deeper design and engineering questions:

1. How do you model diverse historical governance systems across Eurasia without destabilizing settlement slots, AI pathfinding, or turn times?
2. How do you cure Total War's late-game "mindless map-painting" snowball without punishing expansion with flat, immersion-breaking arbitrary penalties?
3. How do you run interconnected continent-scale mechanics (trade corridors, seasonal cycles, regional politics) inside a 32-bit Lua VM in under 3 milliseconds per turn?
4. How do you maximize siege and settlement variety within Warscape's hard C++ battle-map limits, while keeping the mod open for community submods?

This document records the verified architectural patterns behind **All Under Heaven 2.0** and our subsequent multi-era Eurasia campaign design work.

---

## 1. Single-City Province Backbone + Script-Virtualized Governance Overlays

**The trap**: Packing 3–4 settlements into custom provinces on a 400+ region map multiplies slot-order bugs, minor-settlement 4-slot UI ceilings, fertility uncapped-sum inflation, and HLP/capital-move edge cases. Conversely, representing decentralized realms (feudal Europe or appanage states) by spawning dozens of real AI micro-vassal factions bloats `FactionTurnStart` loops and paralyses diplomacy.

**The architecture**:
- **Physical base layer (single-city provinces)**: Lock the underlying `map_data` / `startpos` backbone to **one settlement per province** wherever high region counts are needed. Every city gets predictable slot layout, deterministic fertility (`1..5`), clean `REGION_AREA_DATA[0] == 0` siege routing, and lossless ESF capital relocation.
- **Cultural governance overlays (Lua + UI)**: Build historical administrative hierarchy *above* the physical single-city layer without redrawing `map.hex`:
  - **Hub-and-spoke commanderies (East Asia)**: Group a regional seat and adjacent cities into a star topology in script (dissolve-before-reset on reorganization), keeping the base economy balanced on standalone single cities first so administrative grouping is a strategic layer rather than an economic crutch.
  - **Virtualized feudal titles & fiefs (feudal spheres)**: Bind lord/title records, retinue levies, and loyalty obligations to settlements in script and UI panels instead of spawning 150 separate AI micro-factions.
  - **Reusable regional governance templates**: Revocable military land grants (*Iqta* / *Pronoia*), dual-track oasis administration, and steppe pasture-vs-tribute toggles can all be expressed as parameterizations of those two templates plus a binary policy switch.

---

## 2. Macro-Zone (`Z1..Z5`) Distance-Weighted Administration & Frontier Protectorates

**The trap**: Vanilla imperium tiers apply a flat empire-wide corruption/upkeep curve regardless of geography. Once a player consolidates 30 rich provinces, distant deserts or steppes are painted just as effortlessly as core heartlands, turning turns 80–150 into tedious cleanup.

**The architecture**:
- **Macro-zone partition (`Z1..Z5`)**: Partition the continent into 5+ geographic-cultural macro-zones (e.g., Central Plains / Jiangnan, Steppe, Western Regions / Central Asia, Highland / Plateau, Peninsular & Insular East, South Asia / Persia).
- **Distance-weighted direct administration (`ΔZ`)**: Weight each directly held city's administrative load by zone distance `ΔZ` from the faction's current capital:
  - Home zone (`ΔZ = 0`): `1.0×` load.
  - Adjacent zone (`ΔZ = 1`): `1.5×` load.
  - Distant frontier zones (`ΔZ >= 2`): `2.0×–2.2×` load.
  - Active frontier protectorate (*Jimi* / military governorate): `0.5×` load multiplier on designated frontier zones.
- **Orthodoxy & unification reforms**: Unifying a cultural core or claiming civilization orthodoxy triggers an institutional reform that raises free administrative capacity (e.g., from ~26 regional commanderies to ~60 empire-scale seats) and unlocks extended late-empire administration tiers (14–15 tiers instead of an early hard wall).
- **Multi-tier vassal buffer boons**: Scale vassalage benefits across 8 tiers tied to total vassal city count and cross-zone buffer states, making indirect frontier rule genuinely competitive with direct annexation.

---

## 3. Lightweight 32-Bit Turn Bus (`< 3 ms`) & Multi-Hub Trade Corridors

**The trap**: When 15+ mechanics each register their own `FactionTurnStart` listener and query `cm:model():world()` across 100+ factions and 400+ regions, end-turn script overhead balloons and save-state keys fragment toward the 64 KB wall.

**The architecture**:
- **Single-pass `WORLD_CACHE` Turn Bus**: Run at most 3 scheduler entry points per round. Take **one** pure-value Lua snapshot of region ownership, macro-zone counts, vassal links (`is_vassal`), and hub statuses at round start (`1.9–2.3 ms` measured budget, strictly `< 3.0 ms`), and shard non-urgent AI evaluations across `turn % 4`.
- **Byte-wise serialization (`0` Lua character-class patterns)**: Never parse bus or save payloads with `%w`, `%d`, or `[...]` patterns (which diverge in ATTILA's embedded Lua); use deterministic byte scanners (`string.byte` / `string.sub`) checked by `twkit lua-lint` (`char_class_pattern`) and persisted through `svchunk.lua`.
- **Multi-hub trade corridors (Silk Road & maritime lanes)**: Model long-distance trade across 8+ named corridor hubs where:
  1. Custom regional trade goods carry real prices in `commodities_tables` (never relying on the dead `resources_tables.trade_value` column) and valid `commodity_unit_names_tables` units;
  2. Enfeoffing or vassalizing a corridor hub (`bus.is_vassal`) **counts toward corridor continuity** so frontier protectorates strengthen rather than sever the Silk Road;
  3. Transit realms collect middleman tolls while distant empires unlock cross-civilization expedition and diplomatic milestones.

---

## 4. Pragmatic Siege & Settlement Architecture Under Warscape Limits

Understanding what the closed-source C++ battle engine hard-codes prevents months of dead-end 3D modelling:

| Mechanism | What Warscape actually allows | Recommended engineering use |
|---|---|---|
| **`tile_upgrades.xml` per settlement & subculture** | Strictly **2 base battle-map slots** (`level1` for main-building levels 1–2; `level2` for levels 3–4). Exhaustive 8-tier per-city baking cannot be selected without binary C++ hooks. | Author 1 `level1` + 1 `level2` cultural template per major civilization sphere, plus bespoke baked maps for top historical capitals and passes (Chang'an, Luoyang, Jiankang, Constantinople, etc.). |
| **`subculture` routing** | Selected from the **occupying faction's** `factions_tables.subculture` (static per faction; cannot switch per city inside one faction). | Give structurally distinct faction archetypes (e.g., monastic/military orders vs merchant republics) distinct subculture body-doubles so capturing a city routes to fortress vs civic layouts. |
| **Dynamic `battlefield_buildings` slots** | Swaps static/destructible 3D prefabs inside pre-baked slot footprints based on constructed campaign buildings. **Cannot** bake runtime climbable walls, stairs, or operable gates (AI siege navmesh is baked offline per tile). | Reserve a **large central plaza/citadel slot**: civic chains spawn open market/hall landmarks; fortress chains spawn a walled inner-keep courtyard prefab with wide open gateways whose collision meshes create tight street-fighting chokepoints without breaking AI wall-climbing. |
| **32-bit vs 64-bit memory ceiling** | Standard Windows ATTILA is 32-bit (`~3.1–3.5 GB` safe ceiling); community 64-bit Linux-binary wrappers lift the RAM wall but break 32-bit DLL compatibility (`auh_tick.dll`) and save parity unless maintained separately. | Design core mechanics and asset budgets to stay rock-solid under 32-bit (`< 3,100 MB` across multi-reload stress tests, `<= 210,000` campaign trees, merged `8×8/4×4` terrain tiles), treating 64-bit capacity purely as optional headroom. |

---

## 5. Open-Source Submod Ecosystem ("Arrogance is the Original Sin of Creation")

No single modding team holds a monopoly on historical interpretation, pacing, or aesthetic taste. Rather than locking packs down, design the base mod as an **open platform** where submods require zero prior permission:

1. **Clean layered shipset**: Keep engine/loader hooks (`zz_*_r_rules.pack`, PFH4 type 3), shared DB rules (`zz_*_r_rules_data.pack`), UI skin packs (`zz_*_t1_ui.pack`), faction/script content (`zz_*_east.pack`), campaign map (`zz_*_x_east.pack`), and movies (`zz_*_movies.pack`, filename must contain `"movies"`) strictly separated with **zero duplicate internal paths** (`twkit pack-check`).
2. **Submod override recipe**:
   - To override specific DB rows or `.loc` keys inside a submod pack, remember ATTILA's two-level winner rule ([Handbook ch.04](handbook/04-data-and-localisation.md)): pack load order decides whole-path replacements, while **inside DB fragments and `.loc` tables, alphabetically earlier fragment names (`!a_submod_...`) win duplicate keys**.
   - Run `twkit step-gate`, `twkit lua-lint --fail-on warning`, `twkit uic lint`, and `twkit pack-check` on your submod against the base mod's packs before publishing to Steam Workshop.
   - Never empty a vanilla junction table (`faction_civil_war_setups_tables`, etc.) in a submod to "disable" a feature — adjust numeric thresholds or keep valid placeholder rows so vanilla C++ pointers never dereference `NULL`.
