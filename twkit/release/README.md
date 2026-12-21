# `twkit.release` — Packaging, Pinning, Installer, and Steam Workshop Gates

Offline release-readiness gates for Phase 5 & Phase 6 (integration, audit, packaging, and Steam Workshop deployment):

- **`pack_check.py`** (`twkit pack-check`): checks a shipset of `.pack` files for PFH4/PFH5 validity, file coherence, pack type (e.g. `movie`), and cross-pack duplicate paths ("one path, one pack").
- **`pins.py`** (`twkit pins`): creates and verifies deterministic `SHA256SUMS` manifests, optionally rejecting any unpinned stray file in a staging or release folder (`--strict-extra`).
- **`ps51_gate.py`** (`twkit ps-gate`): pure-Python static check that verifies Windows release `.ps1`/`.psm1`/`.psd1` installers work on default **PowerShell 5.1** (catches PS7-only `&&`/`||`, `??`/`??=`, ternary `? :`, `-Parallel`/`-AsHashtable`, missing UTF-8 BOM for non-ASCII, and `Tee-Object` UTF-16 traps) and `.bat`/`.cmd` files are ASCII with CRLF line endings.
- **`workshop.py`** (`twkit workshop`): Steam Workshop staging & verification gate:
  - `twkit workshop vdf`: writes a strict 4-field update VDF (`appid`, `publishedfileid`, `contentfolder`, `changenote`), rejecting ASCII `"` double quotes that corrupt VDF parsing and omitting `visibility`/`description` on updates.
  - `twkit workshop preflight`: validates a Workshop content directory against `SHA256SUMS`, rejects `.DS_Store` / symlinks / stray `.bat`/`.ps1`/`.md`/`.sha256.txt` helpers, and enforces **monotonic baseline & DLL hash locks** (`--base-sums`, `--allow-changed`, `--lock-hash auh_tick.dll=f58694b8`) so parallel tasks never revert a hotfixed DLL.
  - `twkit workshop verify-readback`: runs 4-way post-upload checks across `before.json`, `after.json`, `changenote.txt`, `changelog.html`, and `anon.html` (`hcontent_file` flip, exact `file_size`, preserved title/description, verbatim changelog match, and public anonymous visibility).
