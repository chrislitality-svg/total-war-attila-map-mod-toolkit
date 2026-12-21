# `twkit.ui` — Binary Total War UI Layout Tools (`Version077..Version097`)

Pure-Python bidirectional parser, byte-exact serializer, component-tree editor, and static linter for Total War: ATTILA binary UI layouts.

## CLI usage

```bash
# Print component hierarchy (positions, docking, visibility/resize flags, images, fonts)
twkit uic tree "path/to/ui_pack.pack" --member "ui/campaign ui/settlement_panel" --depth 3

# Verify byte-identical parse -> serialize round-trips across a folder or .pack
twkit uic roundtrip path/to/mod.pack

# Run static checks (duplicate cloned IDs, dangling image_uses, stretched 1:1 endcaps, 9-slice border bleed)
twkit uic lint path/to/mod.pack --fail-on warning
```

## Python editing API

```python
import copy
from twkit.ui import all_ids, find, load, new_ids, save_atomic

u = load("settlement_panel")
seen = all_ids(u["root"])
template = find(u["root"], "plaque_badge")
clone = new_ids(copy.deepcopy(template), seen)
u["root"]["children"].append(clone)
save_atomic(u, "settlement_panel.out")
```

## Key ATTILA UIC rules enforced or surfaced

- **`flag7` is initial `Visible`**: never clear `flag7` to make an overlay click-through; clear the low byte of `state["i_after_text"] &= ~0xFF` and call `SetInteractive(false)` in Lua.
- **`flag1`, `flag2` inherit parent `Resize()` scaling**: keep `flag1 = 0, flag2 = 0` on `1:1` endcaps, crests, and seals inside dynamically resized top bars (`square_cap_stretch`).
- **Cloned subtrees require `new_ids()`**: duplicate component/state/image IDs corrupt state transitions (`duplicate_id`), and cloned labels should clear inherited `loc_id` when populated dynamically.
- **Inset inner paper inside 9-slice frames**: a full-width child `scroll_frame` (`x=0, w=parent_w`) covers the parent `background` 9-slice side borders (`full_bleed_cover`).
