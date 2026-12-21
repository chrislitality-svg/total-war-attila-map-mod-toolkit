"""Synthetic round-trip, tree editing, pack reading, and static lint tests for ``twkit.ui.uic``."""

from __future__ import annotations

import copy
from typing import Any

import pytest

from twkit import cli
from twkit.pack import build_pack
from twkit.ui import uic


def _f4(val: float = 0.0) -> uic.F4:
    import struct

    return uic.F4(struct.pack("<f", val))


def _make_image_use(img_id: int, x: int = 0, y: int = 0, w: int = 64, h: int = 64, version: int = 96) -> dict[str, Any]:
    iu: dict[str, Any] = {
        "id": img_id,
        "x": x,
        "y": y,
        "w": w,
        "h": h,
        "colour": (255, 255, 255, 255),
        "tiled": 0,
        "flip_x": 0,
        "flip_y": 0,
        "dock": 0,
        "dock_x": 0,
        "dock_y": 0,
        "stretch_x": 1,
        "stretch_y": 1,
        "angle": _f4(0.0),
        "pivot_x": _f4(0.0),
        "pivot_y": _f4(0.0),
        "shader": "normal_t0",
        "axis_x": _f4(0.0),
        "axis_y": _f4(0.0),
        "axis_z": _f4(0.0),
        "zero": 0,
    }
    if version <= 77:
        iu["extra"] = 0
    if version >= 92:
        for k in ("margin_t", "margin_r", "margin_b", "margin_l"):
            iu[k] = _f4(8.0)
    else:
        iu["margin_tb"] = _f4(8.0)
        iu["margin_lr"] = _f4(8.0)
    return iu


def _make_state(
    state_id: int,
    name: str = "NewState",
    w: int = 100,
    h: int = 40,
    image_uses: list[dict[str, Any]] | None = None,
    version: int = 96,
) -> dict[str, Any]:
    st: dict[str, Any] = {
        "id": state_id,
        "name": name,
        "w": w,
        "h": h,
        "text": "",
        "tooltip": "",
        "text_w": w,
        "text_h": h,
        "text_xalign": 0,
        "text_yalign": 0,
        "text_behaviour": 0,
        "text_label": "",
        "stuff3": 0,
        "stuff4": 0,
        "loc_id": "",
        "tooltip_id": "",
        "font": "la_gioconda",
        "font_size": 12,
        "font_leading": 2,
        "font_tracking": 0,
        "colour": (18, 27, 43, 255),
        "font_category": "body",
        "i_after_text": 65537,
        "shader": "normal_t0",
        "sv1": _f4(),
        "sv2": _f4(),
        "sv3": _f4(),
        "sv4": _f4(),
        "text_shader": "normal_t0",
        "tsv1": _f4(),
        "tsv2": _f4(),
        "tsv3": _f4(),
        "tsv4": _f4(),
        "image_uses": image_uses or [],
        "mouse1": 0,
        "mouse2": 0,
        "mouse_states": [],
    }
    if version >= 90:
        st["pre_font"] = ""
    if version >= 86:
        for k in ("text_left", "text_right", "text_top", "text_bottom"):
            st[k] = 0
    else:
        st["text_x"] = 0
        st["text_y"] = 0
    if 83 <= version < 90:
        for k in ("tf1", "tf2", "tf3", "tf4"):
            st[k] = 0
    elif version < 83:
        for k in ("tf1", "tf2", "tf3"):
            st[k] = 0
    return st


def _make_entry(
    entry_id: int,
    title: str,
    *,
    x: int = 0,
    y: int = 0,
    w: int = 100,
    h: int = 40,
    img_id: int | None = None,
    img_path: str = "ui/skins/default/bar.png",
    state_id: int | None = None,
    children: list[dict[str, Any]] | None = None,
    flag1: int = 0,
    flag2: int = 0,
    flag7: int = 1,
    version: int = 96,
) -> dict[str, Any]:
    sid = state_id if state_id is not None else entry_id + 1
    images: list[dict[str, Any]] = []
    iuses: list[dict[str, Any]] = []
    if img_id is not None:
        im: dict[str, Any] = {"id": img_id, "path": img_path, "w": w, "h": h}
        if version >= 78:
            im["flag"] = 0
        images.append(im)
        iuses.append(_make_image_use(img_id, 0, 0, w, h, version=version))

    node: dict[str, Any] = {
        "id": entry_id,
        "title": title,
        "title2": "",
        "x": x,
        "y": y,
        "flag1": flag1,
        "flag2": flag2,
        "flag3": 0,
        "flag4": 0,
        "flag5": 0,
        "flag6": 0,
        "flag7": flag7,
        "flag8": 0,
        "flag9": 0,
        "flag10": 0,
        "flag11": 0,
        "flag12": 0,
        "tooltip_text": "",
        "tooltip_id": "",
        "docking": 0,
        "dock_x": 0,
        "dock_y": 0,
        "b_pre_state": 0,
        "default_state": sid,
        "images": images,
        "mask_image": 0,
        "i_after_mask": 0,
        "states": [_make_state(sid, w=w, h=h, image_uses=iuses, version=version)],
        "props": [{"key": "k", "value": "v"}],
        "priority": 10,
        "funcs": [],
        "children": children or [],
        "additional": {"has": 0},
        "end1": "",
        "end2": "",
        "has_extra": 0,
        "has_model": 0,
        "end5": 0,
    }
    if version < 90:
        node["flag13"] = 0
    if version > 84 or version in (77, 78):
        node["end6"] = 0
    if version >= 94:
        node["end7"] = 0
    if version == 97:
        node["has_extra97"] = 0
        node["ref97"] = 0
    return node


@pytest.mark.parametrize("version", [77, 85, 92, 96, 97])
def test_roundtrip_across_versions_and_noncanonical_nan(version: int):
    endcap = _make_entry(0x200, "endcap_l", w=64, h=64, img_id=0x210, version=version)
    # Preserve an exact non-canonical NaN bit-pattern through load -> dump
    endcap["states"][0]["sv1"] = uic.F4(b"\x12\x34\xc0\x7f")
    root = _make_entry(0x100, "resources_bar", w=915, h=43, img_id=0x110, children=[endcap], version=version)
    layout = {"version": version, "root": root}

    raw = uic.dump(layout)
    parsed = uic.load(raw)
    assert parsed["version"] == version
    assert uic.dump(parsed) == raw
    assert uic.find(parsed["root"], "endcap_l") is not None
    assert uic.find_path(parsed["root"], "resources_bar/endcap_l") is not None
    assert uic.parent_of(parsed["root"], uic.find(parsed["root"], "endcap_l")) is parsed["root"]


def test_clone_without_new_ids_fails_lint_and_with_new_ids_passes():
    badge = _make_entry(0x200, "badge_a", w=32, h=32, img_id=0x210)
    root = _make_entry(0x100, "panel", w=400, h=200, img_id=0x110, children=[badge])
    layout = {"version": 96, "root": root}

    bad_clone = copy.deepcopy(badge)
    bad_clone["title"] = "badge_b"
    root["children"].append(bad_clone)
    rules = {f.rule for f in uic.lint_layout(layout)}
    assert "duplicate_id" in rules

    root["children"].pop()
    seen = uic.all_ids(root)
    good_clone = uic.new_ids(copy.deepcopy(badge), seen)
    good_clone["title"] = "badge_b"
    root["children"].append(good_clone)
    assert uic.lint_layout(layout) == []


def test_lint_catches_stretch_bleed_dangling_image_and_missing_default_state():
    # 1:1 endcap with flag1=1 inside 915px bar -> square_cap_stretch
    endcap = _make_entry(0x200, "mod_endcap_l", w=64, h=64, img_id=0x210, flag1=1, flag2=1)
    # Full-width scroll_frame covering background 9-slice -> full_bleed_cover
    bg = _make_entry(0x300, "background", x=-10, y=-4, w=864, h=294, img_id=0x310)
    scroll = _make_entry(0x400, "scroll_frame", x=-10, y=37, w=864, h=226, img_id=0x410)
    # Dangling image use + missing default state
    broken = _make_entry(0x500, "broken_widget", w=80, h=30)
    broken["default_state"] = 0x9999
    broken["states"][0]["image_uses"].append(_make_image_use(0xDEAD, 0, 0, 80, 30))

    root = _make_entry(0x100, "settlement_panel", w=915, h=300, children=[endcap, bg, scroll, broken])
    findings = uic.lint_layout({"version": 96, "root": root})
    rules = {f.rule for f in findings}
    assert {"square_cap_stretch", "full_bleed_cover", "dangling_image_use", "missing_default_state"} <= rules


def test_cli_tree_roundtrip_and_lint_on_pack(tmp_path, capsys):
    root = _make_entry(0x100, "resources_bar", w=915, h=43, img_id=0x110)
    raw = uic.dump({"version": 96, "root": root})

    loose = tmp_path / "layout_file"
    uic.save_atomic({"version": 96, "root": root}, loose)
    assert loose.read_bytes() == raw

    pack_path = build_pack(
        tmp_path / "ui_mod.pack",
        [(r"ui\campaign ui\layout", raw), (r"text\db\a.loc", b"not_a_uic")],
        version="PFH4",
        bitmask=4,
    )

    assert cli.main(["uic", "tree", str(pack_path), "--member", "ui/campaign ui/layout"]) == 0
    assert "resources_bar" in capsys.readouterr().out

    assert cli.main(["uic", "roundtrip", str(pack_path), str(loose)]) == 0
    assert "UIC_ROUNDTRIP PASS (2 byte-exact, 0 failed)" in capsys.readouterr().out

    assert cli.main(["uic", "lint", str(pack_path), "--fail-on", "warning"]) == 0
    assert "UIC_LINT PASS" in capsys.readouterr().out

    empty_dir = tmp_path / "empty"
    empty_dir.mkdir()
    assert cli.main(["uic", "roundtrip", str(empty_dir)]) == 1
    assert cli.main(["uic", "lint", str(empty_dir)]) == 1
