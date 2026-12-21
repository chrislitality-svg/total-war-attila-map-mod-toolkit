# Phase 5 & 6: Pre-Release, Extreme-Boundary & Steam Workshop Checklist

No release candidate ships until every box below has a recorded command output from the **final** pack set.

## 1. Build Reproducibility, Monotonic Baseline & Hygiene (Phase 5)
- [ ] **Cloned candidate directory**: staged via copy-on-write (`cp -c` on APFS) from the latest live read-only baseline (never editing a previous candidate folder in place); main-menu version string bumped.
- [ ] **Clean-room full-chain dry-run**: rebuilt from pinned `SHA256SUMS` inputs (`--dual-build` SHA-256 match) with zero fallback paths.
- [ ] **Crash-prevention DB audit**: zero emptied/blanked vanilla entity-linked setup tables (e.g. `faction_civil_war_setups_tables`) unless C++ `NULL`-safety or a matching `auh_tick.dll` guard is verified; every tradeable custom resource has a `commodities_tables` price and valid `commodity_unit_names_tables` unit; zero unapproved cross-pack duplicate DB primary keys.
- [ ] **Historical & text freeze**: `twkit source-gate ... --fail-on-pending` passes with 0 `to_verify` rows shipped.
- [ ] **Script & UI layout checks**: `twkit lua-lint ... --fail-on warning` passes (zero `find_plain` or `char_class_pattern` hits); `twkit uic roundtrip` and `twkit uic lint --fail-on warning` pass; LuaJIT mock + `svchunk` >64 KB state tests pass; every debug/log switch is off.
- [ ] **Pack integrity & collision check**:
  ```bash
  twkit pack-check release_dir/ --json
  ```
  Zero unreadable, incoherent, wrong-type, or duplicate internal paths across the shipset (and custom movie packs include `"movies"` in their filename).
- [ ] **Release manifest, stray-file scan & monotonic DLL lock**:
  ```bash
  twkit pins create release_dir/ -o release_dir.sha256 --base-dir release_dir
  twkit workshop preflight release_dir/ --sums release_dir.sha256 \
      --base-sums prev_live.sha256 --allow-changed <changed_file> \
      --lock-hash auh_tick.dll=<min_sha8>
  ```
- [ ] **Windows installer scripts** (if shipping `.ps1`/`.bat` outside `contentfolder`):
  ```bash
  twkit ps-gate installers/ --fail-on warning
  ```
- [ ] **Secret & personal-path sweep**: zero `/Users/...`, `/home/...`, `C:\Users\...`, keys, or test harnesses inside the release folder or archives.

## 2. Layered & Extreme-Boundary Verification (Phase 6: L0–L6)
- [ ] **L0–L3 offline gates + `--selftest`**: every stage gate passes on the candidate AND catches all injected negative faults; `mapcheck` `NOT_WORSE` (vanilla half scores 0); 32-bit map limits met (`<= 210,000` trees, `tile_list` string table 100% `append-only`, `<= +8%` record growth).
- [ ] **L4 campaign & extreme-boundary stress tests** (never stop at Turn-1 load!):
  - Multi-faction 15-turn campaign runs + Turn 5 & Turn 15 save -> quit -> reload -> end turn (`0` crashes, `0` Lua errors, `patch.log` all patch sites hit).
  - **`-100` public-order rebellion / civil-war injection** across custom regions & islands completed through a full AI end-turn cycle (`0` null-pointer crashes, `100%` legal walkable rebel spawns).
  - **Ford bridge/shallows & coastal port-reinforcement 3D battle deployment** tested live (`0` 30-second hangs, `0` crashes) + navigable lake embark/disembark verified.
  - **32-bit same-process multi-reload loop** (`campaign A -> main menu -> campaign B -> 3 reloads`): `0` white squares, peak virtual memory `< 3,100 MB`.
- [ ] **L5 visual diff & vanilla twins**: fixed-camera tri-panel frames (`before | after | retail vanilla`) checked side-by-side at matching camera, season, and turn.
- [ ] **L6 human sign-off**: project owner approved aesthetics and multi-round hand tests before touching Steam Workshop.

## 3. Steam Workshop Upload & 4-Way Online Readback
- [ ] **Pre-upload API snapshot** saved (`before.json`), confirming `visibility == 0` and `banned == 0`.
- [ ] **Quote-safe 4-field update VDF** generated:
  ```bash
  twkit workshop vdf --appid 325610 --item-id <id> --content-dir release_dir \
      --changenote-file changenote.txt -o item.vdf
  ```
- [ ] **4-way post-upload readback** verified after `steamcmd` upload:
  ```bash
  twkit workshop verify-readback --before before.json --after after.json \
      --local-bytes <exact_bytes> --changenote changenote.txt \
      --changelog-html changelog.html --anon-html anon.html
  ```
- [ ] Release tag, `CHANGELOG.md`, reproducible DLL source (`tools/auh_tick/`), and `SHA256SUMS` archived; read-only baseline preserved for next hotfix/wave.
