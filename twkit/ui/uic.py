"""Binary UI layout reader, byte-exact writer, tree inspector, and static linter (Version077..Version097).

One bidirectional schema drives both reading and writing, and ``F4`` preserves the raw 4-byte float bit-pattern
(including non-canonical NaNs), so ``dump(load(raw)) == raw`` holds byte-for-byte on unmodified ATTILA UI files.

Field order and version switches follow taw's ``etwng`` UI converter (MIT License,
https://github.com/taw/etwng, ``ui/lib/ui_file.rb``; format research credits: taw, alpaca, Cpecific).
This module is an independent pure-Python implementation for Total War: ATTILA (versions 77..97) with a
component-tree editing API, `.pack` member support, and static layout lint rules.

CLI::

    twkit uic tree <file_or_pack> [--member ui/campaign ui/layout] [--depth 4] [--no-images]
    twkit uic roundtrip <path_or_pack...>
    twkit uic lint <path_or_pack...> [--fail-on warning|error|never]
"""

from __future__ import annotations

import argparse
import os
import struct
import sys
from collections.abc import Callable, Iterable, Iterator, Sequence
from dataclasses import dataclass
from pathlib import Path
from typing import Any

from twkit.pack import Pack, norm_path

MIN_VERSION = 77
MAX_VERSION = 97
UIC_MAGIC = b"Version"
SEVERITIES: tuple[str, ...] = ("info", "warning", "error")
SQUARE_CAP_WORDS: tuple[str, ...] = ("endcap", "_cap", "cap_", "crest", "emblem", "seal")
BLEED_CHILD_WORDS: tuple[str, ...] = ("scroll_frame", "paper", "parchment")


class F4(float):
    """A float that remembers its exact 4-byte IEEE-754 little-endian representation for lossless round-trips."""

    raw: bytes

    def __new__(cls, raw: bytes) -> F4:
        if len(raw) != 4:
            raise ValueError(f"F4 expects 4 bytes, got {len(raw)}")
        obj = super().__new__(cls, struct.unpack("<f", raw)[0])
        obj.raw = bytes(raw)
        return obj

    def __copy__(self) -> F4:
        return F4(self.raw)

    def __deepcopy__(self, memo: object) -> F4:
        return F4(self.raw)

    def __reduce__(self) -> tuple[type[F4], tuple[bytes]]:
        return (F4, (self.raw,))


class _Reader:
    reading = True

    def __init__(self, data: bytes) -> None:
        self.d = data
        self.o = 0

    def take(self, n: int) -> bytes:
        if self.o + n > len(self.d):
            raise EOFError(f"read past end at {self.o} (+{n})")
        chunk = self.d[self.o : self.o + n]
        self.o += n
        return chunk

    def raw(self, obj: dict[str, Any], key: str, n: int) -> None:
        obj[key] = self.take(n)

    def u4(self, obj: dict[str, Any], key: str) -> None:
        obj[key] = struct.unpack("<I", self.take(4))[0]

    def i4(self, obj: dict[str, Any], key: str) -> None:
        obj[key] = struct.unpack("<i", self.take(4))[0]

    def u1(self, obj: dict[str, Any], key: str) -> None:
        obj[key] = self.take(1)[0]

    def b(self, obj: dict[str, Any], key: str) -> None:
        val = self.take(1)[0]
        if val > 1:
            raise ValueError(f"bool {key} = {val} at {self.o - 1}")
        obj[key] = val

    def f4(self, obj: dict[str, Any], key: str) -> None:
        obj[key] = F4(self.take(4))

    def bgra(self, obj: dict[str, Any], key: str) -> None:
        obj[key] = tuple(self.take(4))

    def s(self, obj: dict[str, Any], key: str) -> None:
        n = struct.unpack("<H", self.take(2))[0]
        obj[key] = self.take(n).decode("latin1")

    def w(self, obj: dict[str, Any], key: str) -> None:
        n = struct.unpack("<H", self.take(2))[0]
        obj[key] = self.take(n * 2).decode("utf-16-le", "surrogatepass")

    def arr(self, obj: dict[str, Any], key: str, fn: Callable[..., None], *args: Any) -> None:
        n = struct.unpack("<I", self.take(4))[0]
        if n > 0xFFFF:
            raise ValueError(f"array {key} count {n} at {self.o - 4}")
        out: list[dict[str, Any]] = []
        obj[key] = out
        for _ in range(n):
            item: dict[str, Any] = {}
            fn(self, item, *args)
            out.append(item)


class _Writer:
    reading = False

    def __init__(self) -> None:
        self.out = bytearray()

    def raw(self, obj: dict[str, Any], key: str, n: int) -> None:
        val = obj[key]
        if len(val) != n:
            raise ValueError(f"raw {key}: {len(val)} bytes, expected {n}")
        self.out += val

    def u4(self, obj: dict[str, Any], key: str) -> None:
        self.out += struct.pack("<I", obj[key])

    def i4(self, obj: dict[str, Any], key: str) -> None:
        self.out += struct.pack("<i", obj[key])

    def u1(self, obj: dict[str, Any], key: str) -> None:
        self.out.append(obj[key])

    def b(self, obj: dict[str, Any], key: str) -> None:
        self.out.append(1 if obj[key] else 0)

    def f4(self, obj: dict[str, Any], key: str) -> None:
        val = obj[key]
        self.out += val.raw if isinstance(val, F4) else struct.pack("<f", float(val))

    def bgra(self, obj: dict[str, Any], key: str) -> None:
        self.out += bytes(obj[key])

    def s(self, obj: dict[str, Any], key: str) -> None:
        enc = obj[key].encode("latin1")
        self.out += struct.pack("<H", len(enc)) + enc

    def w(self, obj: dict[str, Any], key: str) -> None:
        enc = obj[key].encode("utf-16-le", "surrogatepass")
        self.out += struct.pack("<H", len(enc) // 2) + enc

    def arr(self, obj: dict[str, Any], key: str, fn: Callable[..., None], *args: Any) -> None:
        items = obj[key]
        self.out += struct.pack("<I", len(items))
        for item in items:
            fn(self, item, *args)


# --------------------------------------------------------------------------- schema


def _image(io: _Reader | _Writer, o: dict[str, Any], v: int) -> None:
    io.u4(o, "id")
    io.s(o, "path")
    io.i4(o, "w")
    io.i4(o, "h")
    if v >= 78:
        io.b(o, "flag")


def _image_use(io: _Reader | _Writer, o: dict[str, Any], v: int) -> None:
    io.u4(o, "id")
    io.i4(o, "x")
    io.i4(o, "y")
    io.i4(o, "w")
    io.i4(o, "h")
    io.bgra(o, "colour")
    io.b(o, "tiled")
    io.b(o, "flip_x")
    io.b(o, "flip_y")
    io.i4(o, "dock")
    if v >= 77:
        io.i4(o, "dock_x")
        io.i4(o, "dock_y")
    io.b(o, "stretch_x")
    io.b(o, "stretch_y")
    io.f4(o, "angle")
    io.f4(o, "pivot_x")
    io.f4(o, "pivot_y")
    io.s(o, "shader")
    io.f4(o, "axis_x")
    io.f4(o, "axis_y")
    io.f4(o, "axis_z")
    io.i4(o, "zero")
    if v <= 77:
        io.b(o, "extra")
    if v >= 92:
        for k in ("margin_t", "margin_r", "margin_b", "margin_l"):
            io.f4(o, k)
    else:
        io.f4(o, "margin_tb")
        io.f4(o, "margin_lr")


def _mouse_data(io: _Reader | _Writer, o: dict[str, Any], v: int) -> None:
    del v
    io.u4(o, "id")
    io.s(o, "s1")
    io.s(o, "s2")
    io.s(o, "s3")


def _mouse_state(io: _Reader | _Writer, o: dict[str, Any], v: int) -> None:
    io.i4(o, "type")
    io.u4(o, "id")
    io.i4(o, "i1")
    io.i4(o, "i2")
    io.arr(o, "data", _mouse_data, v)


def _state(io: _Reader | _Writer, o: dict[str, Any], v: int) -> None:
    io.u4(o, "id")
    io.s(o, "name")
    io.i4(o, "w")
    io.i4(o, "h")
    io.w(o, "text")
    io.w(o, "tooltip")
    io.i4(o, "text_w")
    io.i4(o, "text_h")
    io.i4(o, "text_xalign")
    io.i4(o, "text_yalign")
    io.b(o, "text_behaviour")
    io.w(o, "text_label")
    io.b(o, "stuff3")
    io.b(o, "stuff4")
    io.w(o, "loc_id")
    io.w(o, "tooltip_id")
    if v >= 90:
        io.s(o, "pre_font")
    io.s(o, "font")
    io.i4(o, "font_size")
    io.i4(o, "font_leading")
    io.i4(o, "font_tracking")
    io.bgra(o, "colour")
    io.s(o, "font_category")
    if v >= 86:
        for k in ("text_left", "text_right", "text_top", "text_bottom"):
            io.i4(o, k)
    else:
        io.i4(o, "text_x")
        io.i4(o, "text_y")
    io.i4(o, "i_after_text")
    if v >= 90:
        pass
    elif v >= 83:
        for k in ("tf1", "tf2", "tf3", "tf4"):
            io.b(o, k)
    else:
        for k in ("tf1", "tf2", "tf3"):
            io.b(o, k)
    io.s(o, "shader")
    for k in ("sv1", "sv2", "sv3", "sv4"):
        io.f4(o, k)
    io.s(o, "text_shader")
    for k in ("tsv1", "tsv2", "tsv3", "tsv4"):
        io.f4(o, k)
    io.arr(o, "image_uses", _image_use, v)
    io.i4(o, "mouse1")
    io.i4(o, "mouse2")
    io.arr(o, "mouse_states", _mouse_state, v)


def _prop(io: _Reader | _Writer, o: dict[str, Any], v: int | None = None) -> None:
    del v
    io.s(o, "key")
    io.s(o, "value")


def _anim_attr(io: _Reader | _Writer, o: dict[str, Any], v: int) -> None:
    del v
    io.u4(o, "id")
    io.s(o, "s1")
    io.s(o, "s2")
    io.s(o, "s3")


def _anim(io: _Reader | _Writer, o: dict[str, Any], v: int) -> None:
    io.f4(o, "x")
    io.f4(o, "y")
    io.i4(o, "w")
    io.i4(o, "h")
    io.bgra(o, "colour")
    for k in ("sv1", "sv2", "sv3", "sv4"):
        io.f4(o, k)
    io.f4(o, "angle")
    io.i4(o, "image1")
    io.i4(o, "image2")
    io.i4(o, "time")
    io.i4(o, "mask")
    io.f4(o, "easing")
    io.s(o, "curve")
    io.arr(o, "attrs", _anim_attr, v)
    if v >= 90:
        io.b(o, "absolute")


def _func(io: _Reader | _Writer, o: dict[str, Any], v: int) -> None:
    io.s(o, "name")
    io.b(o, "propagate")
    io.b(o, "noninteractive")
    io.arr(o, "anims", _anim, v)
    if 91 <= v < 100:
        io.s(o, "tail")


def _fl(io: _Reader | _Writer, o: dict[str, Any], v: int | None = None) -> None:
    del v
    io.f4(o, "v")


def _i4item(io: _Reader | _Writer, o: dict[str, Any], v: int | None = None) -> None:
    del v
    io.i4(o, "v")


def _table_col(io: _Reader | _Writer, o: dict[str, Any], v: int) -> None:
    del v
    for k in ("a", "b", "c", "d", "e"):
        io.f4(o, k)


def _table_row(io: _Reader | _Writer, o: dict[str, Any], v: int) -> None:
    io.arr(o, "cols", _table_col, v)


def _additional(io: _Reader | _Writer, o: dict[str, Any], v: int) -> None:
    io.b(o, "has")
    if not o["has"]:
        return
    io.s(o, "type")
    kind = o["type"]
    if kind in ("List", "HorizontalList"):
        io.arr(o, "points", _fl)
        io.i4(o, "m1")
        io.i4(o, "m2")
        io.b(o, "m3")
        io.i4(o, "m4")
        if v >= 54 and v != 77:
            io.b(o, "m5")
        if v >= 96:
            io.b(o, "m6")
            io.i4(o, "m7")
    elif kind == "Table":
        io.arr(o, "rows", _table_row, v)
    elif kind == "RadialList":
        for k in ("a1", "a2", "a3", "r"):
            io.f4(o, k)
        io.b(o, "flag")
    else:
        raise ValueError(f"unknown additional data {kind!r}")


def _model_item(io: _Reader | _Writer, o: dict[str, Any], v: int) -> None:
    io.s(o, "mesh_path")
    io.s(o, "mesh_name")
    io.raw(o, "data", 21 if v <= 77 else 29 if v in (84, 85, 86) else 1)
    io.i4(o, "anim_count")
    io.s(o, "anim_name")
    io.s(o, "anim_path")
    io.raw(o, "tail", 4)


def _model(io: _Reader | _Writer, o: dict[str, Any], v: int) -> None:
    io.s(o, "name")
    io.raw(o, "header", 37 if v == 74 else 50 if v in (84, 85, 86) else 74)
    io.i4(o, "count")
    if io.reading:
        o["items"] = [{} for _ in range(o["count"])]
    for it in o["items"]:
        _model_item(io, it, v)


def _entry(io: _Reader | _Writer, o: dict[str, Any], v: int) -> None:
    io.u4(o, "id")
    io.s(o, "title")
    io.s(o, "title2")
    io.i4(o, "x")
    io.i4(o, "y")
    for i in range(1, 13):
        if i == 3:
            io.u1(o, f"flag{i}")
        else:
            io.b(o, f"flag{i}")
    if v < 90:
        io.b(o, "flag13")
    io.w(o, "tooltip_text")
    io.w(o, "tooltip_id")
    io.i4(o, "docking")
    if v >= 77:
        io.i4(o, "dock_x")
        io.i4(o, "dock_y")
    io.b(o, "b_pre_state")
    io.i4(o, "default_state")
    io.arr(o, "images", _image, v)
    io.i4(o, "mask_image")
    io.i4(o, "i_after_mask")
    io.arr(o, "states", _state, v)
    io.arr(o, "props", _prop, v)
    io.i4(o, "priority")
    io.arr(o, "funcs", _func, v)
    io.arr(o, "children", _entry, v)
    if io.reading:
        o["additional"] = {}
    _additional(io, o["additional"], v)
    io.s(o, "end1")
    io.s(o, "end2")
    io.b(o, "has_extra")
    if o["has_extra"]:
        io.arr(o, "extra", _fl)
    if v == 97:
        io.b(o, "has_extra97")
        if o["has_extra97"]:
            io.i4(o, "extra97_i")
            io.arr(o, "extra97", _i4item)
        io.i4(o, "ref97")
    io.b(o, "has_model")
    if o["has_model"]:
        if io.reading:
            o["model"] = {}
        _model(io, o["model"], v)
    if v <= 84 and v not in (77, 78):
        io.b(o, "end5")
    else:
        io.b(o, "end5")
        io.b(o, "end6")
    if v >= 94:
        io.b(o, "end7")


# --------------------------------------------------------------------------- public API


def is_uic_bytes(data: bytes) -> bool:
    return len(data) >= 10 and data[:7] == UIC_MAGIC and data[7:10].isdigit()


def load(src: str | Path | bytes | bytearray | memoryview) -> dict[str, Any]:
    """Parse a binary UI layout from a file path or raw bytes."""
    data = Path(src).read_bytes() if isinstance(src, (str, Path)) else bytes(src)
    if not is_uic_bytes(data):
        raise ValueError("not a binary Total War UI layout (expected 'VersionNNN' header)")
    version = int(data[7:10])
    if not (MIN_VERSION <= version <= MAX_VERSION):
        raise ValueError(f"version {version} not supported ({MIN_VERSION}..{MAX_VERSION})")
    reader = _Reader(data)
    reader.o = 10
    root: dict[str, Any] = {}
    _entry(reader, root, version)
    if reader.o != len(data):
        raise ValueError(f"{len(data) - reader.o} trailing bytes after root entry")
    return {"version": version, "root": root}


def dump(layout: dict[str, Any]) -> bytes:
    """Serialize a parsed UI layout back to bytes."""
    version = int(layout["version"])
    if not (MIN_VERSION <= version <= MAX_VERSION):
        raise ValueError(f"version {version} not supported ({MIN_VERSION}..{MAX_VERSION})")
    writer = _Writer()
    writer.out += f"Version{version:03d}".encode("ascii")
    _entry(writer, layout["root"], version)
    return bytes(writer.out)


def save_atomic(layout: dict[str, Any], target: str | Path) -> bytes:
    """Atomically write a serialized UI layout to ``target`` via a sibling temp file."""
    dst = Path(target)
    dst.parent.mkdir(parents=True, exist_ok=True)
    payload = dump(layout)
    tmp = dst.with_name(f".{dst.name}.tmp.{os.getpid()}")
    tmp.write_bytes(payload)
    os.replace(tmp, dst)
    return payload


def walk(entry: dict[str, Any], path: str = "") -> Iterator[tuple[dict[str, Any], str]]:
    """Yield ``(entry, tree_path)`` depth-first."""
    cur = f"{path}/{entry['title']}"
    yield entry, cur
    for child in entry["children"]:
        yield from walk(child, cur)


def find_all(entry: dict[str, Any], name: str) -> list[dict[str, Any]]:
    return [node for node, _ in walk(entry) if node["title"] == name]


def find(entry: dict[str, Any], name: str) -> dict[str, Any] | None:
    for node, _ in walk(entry):
        if node["title"] == name:
            return node
    return None


def find_path(entry: dict[str, Any], suffix: str) -> dict[str, Any] | None:
    """Return the first entry whose ``/``-joined tree path ends with ``suffix``."""
    needle = "/" + suffix.strip("/")
    for node, path in walk(entry):
        if path.endswith(needle):
            return node
    return None


def parent_of(root: dict[str, Any], target: dict[str, Any]) -> dict[str, Any] | None:
    for node, _ in walk(root):
        if any(child is target for child in node["children"]):
            return node
    return None


def all_ids(root: dict[str, Any]) -> set[int]:
    """Collect every component, image, and state ID in ``root``."""
    seen: set[int] = set()
    for node, _ in walk(root):
        seen.add(node["id"])
        seen.update(im["id"] for im in node["images"])
        seen.update(st["id"] for st in node["states"])
    return seen


def new_ids(entry: dict[str, Any], seen: set[int], start: int = 0x7A100000) -> dict[str, Any]:
    """Assign collision-free IDs to ``entry`` and its subtree, remapping image_uses, default_state, and mouse_states."""
    cursor = start

    def fresh() -> int:
        nonlocal cursor
        while cursor in seen:
            cursor += 16
        seen.add(cursor)
        return cursor

    for node, _ in walk(entry):
        node["id"] = fresh()
        img_map: dict[int, int] = {}
        for im in node["images"]:
            nid = fresh()
            img_map[im["id"]] = nid
            im["id"] = nid
        st_map: dict[int, int] = {}
        for st in node["states"]:
            nid = fresh()
            st_map[st["id"]] = nid
            st["id"] = nid
        if node["default_state"] in st_map:
            node["default_state"] = st_map[node["default_state"]]
        for st in node["states"]:
            for iu in st["image_uses"]:
                if iu["id"] in img_map:
                    iu["id"] = img_map[iu["id"]]
            for ms in st["mouse_states"]:
                if ms["id"] in st_map:
                    ms["id"] = st_map[ms["id"]]
    return entry


def _active_state(entry: dict[str, Any]) -> dict[str, Any] | None:
    states: list[dict[str, Any]] = entry["states"]
    if not states:
        return None
    for st in states:
        if st["id"] == entry["default_state"]:
            return st
    return states[0]


def format_tree(layout: dict[str, Any], *, depth: int = 99, images: bool = True) -> str:
    """Render a compact human-readable component hierarchy."""
    lines: list[str] = [f"Version{int(layout['version']):03d}"]

    def rec(node: dict[str, Any], level: int) -> None:
        st = _active_state(node)
        size = f"{st['w']}x{st['h']}" if st else "-"
        font = f" font={st['font']}/{st['font_size']}" if st and (st["text"] or st["loc_id"]) else ""
        extra = f" [{node['additional']['type']}]" if node["additional"].get("has") else ""
        indent = "  " * level
        dock_x = node.get("dock_x", 0)
        dock_y = node.get("dock_y", 0)
        lines.append(
            f"{indent}{node['title']} @{node['x']},{node['y']} {size} "
            f"dock={node['docking']}({dock_x},{dock_y}) "
            f"vis={node['flag7']} resize=({node['flag1']},{node['flag2']}) "
            f"states={len(node['states'])} kids={len(node['children'])}{font}{extra}"
        )
        if images:
            for im in node["images"]:
                if im["path"]:
                    lines.append(f"{indent}    img {im['path']} {im['w']}x{im['h']}")
        if level < depth:
            for child in node["children"]:
                rec(child, level + 1)

    rec(layout["root"], 0)
    return "\n".join(lines)


# --------------------------------------------------------------------------- static linter


@dataclass(frozen=True)
class UicFinding:
    source: str
    tree_path: str
    rule: str
    severity: str
    message: str

    def __str__(self) -> str:
        return f"{self.source}:{self.tree_path}: {self.severity} {self.rule}: {self.message}"


def lint_layout(layout: dict[str, Any], *, source: str = "<uic>") -> list[UicFinding]:
    """Run static consistency and Warscape UI pitfall checks over a parsed layout."""
    findings: list[UicFinding] = []
    seen_ids: dict[int, str] = {}

    def record_id(uid: int, kind: str, tpath: str) -> None:
        if uid == 0:
            return
        label = f"{kind}@{tpath}"
        if uid in seen_ids:
            findings.append(
                UicFinding(
                    source,
                    tpath,
                    "duplicate_id",
                    "error",
                    f"id 0x{uid:08X} shared by {label} and {seen_ids[uid]} (run new_ids on cloned subtrees)",
                )
            )
        else:
            seen_ids[uid] = label

    def check_node(node: dict[str, Any], tpath: str, parent: dict[str, Any] | None) -> None:
        record_id(int(node["id"]), "entry", tpath)
        img_ids: set[int] = set()
        for im in node["images"]:
            iid = int(im["id"])
            record_id(iid, "image", tpath)
            img_ids.add(iid)

        state_ids: set[int] = set()
        for st in node["states"]:
            sid = int(st["id"])
            record_id(sid, f"state[{st['name']}]", tpath)
            state_ids.add(sid)
            for iu in st["image_uses"]:
                ref_id = int(iu["id"])
                if ref_id != 0 and ref_id not in img_ids:
                    findings.append(
                        UicFinding(
                            source,
                            tpath,
                            "dangling_image_use",
                            "error",
                            f"state {st['name']!r} uses image id 0x{ref_id:08X} not declared on component",
                        )
                    )

        if node["states"] and int(node["default_state"]) not in state_ids:
            findings.append(
                UicFinding(
                    source,
                    tpath,
                    "missing_default_state",
                    "error",
                    f"default_state 0x{int(node['default_state']) & 0xFFFFFFFF:08X} missing from component states",
                )
            )

        st_cur = _active_state(node)
        st_parent = _active_state(parent) if parent is not None else None
        title_lo = str(node["title"]).lower()
        if (
            st_cur is not None
            and st_parent is not None
            and st_cur["w"] == st_cur["h"]
            and 16 <= st_cur["w"] <= 128
            and st_parent["w"] >= 4 * st_cur["w"]
            and (node.get("flag1") or node.get("flag2"))
            and any(w in title_lo for w in SQUARE_CAP_WORDS)
        ):
            findings.append(
                UicFinding(
                    source,
                    tpath,
                    "square_cap_stretch",
                    "warning",
                    f"1:1 cap/emblem ({st_cur['w']}x{st_cur['h']}) inside wide parent ({st_parent['w']}px) "
                    f"has resize flags=({node['flag1']},{node['flag2']}); runtime bar:Resize() will stretch it",
                )
            )

        if parent is not None and any(w in title_lo for w in BLEED_CHILD_WORDS):
            bg = next((c for c in parent["children"] if c is not node and c["title"].lower() == "background"), None)
            bg_st = _active_state(bg) if bg is not None else None
            if bg is not None and bg_st is not None and st_cur is not None and bg_st["w"] >= 200:
                for iu in st_cur["image_uses"]:
                    if iu["x"] <= 0 and iu["w"] >= bg_st["w"] and node["x"] <= bg["x"]:
                        findings.append(
                            UicFinding(
                                source,
                                tpath,
                                "full_bleed_cover",
                                "warning",
                                f"full-width image_use ({iu['w']}px at x={iu['x']}) spans sibling background "
                                f"({bg_st['w']}px), covering 9-slice side borders",
                            )
                        )
                        break

        for child in node["children"]:
            check_node(child, f"{tpath}/{child['title']}", node)

    root = layout["root"]
    check_node(root, f"/{root['title']}", None)
    return findings


# --------------------------------------------------------------------------- input discovery & CLI


def _iter_uic_blobs(
    paths: Iterable[str | Path],
    *,
    member: str | None = None,
) -> Iterator[tuple[str, bytes]]:
    """Yield ``(label, raw_bytes)`` from loose layout files, directories, or ``.pack`` files."""
    want_member = norm_path(member) if member else None
    for raw_path in paths:
        p = Path(raw_path)
        if not p.exists():
            raise FileNotFoundError(str(p))
        if p.is_file() and p.suffix.lower() == ".pack":
            with Pack(p) as pk:
                for entry in pk.entries:
                    npath = norm_path(entry.name)
                    if want_member is not None and npath != want_member:
                        continue
                    if want_member is None and not npath.startswith("ui/"):
                        continue
                    blob = pk.read(entry)
                    if is_uic_bytes(blob):
                        yield f"{p}:{npath}", blob
        elif p.is_file():
            blob = p.read_bytes()
            if is_uic_bytes(blob):
                yield p.as_posix(), blob
        elif p.is_dir():
            for child in sorted(q for q in p.rglob("*") if q.is_file()):
                if child.suffix.lower() == ".pack":
                    continue
                head = child.open("rb").read(10)
                if is_uic_bytes(head):
                    yield child.as_posix(), child.read_bytes()


def _cmd_tree(args: argparse.Namespace) -> int:
    blobs = list(_iter_uic_blobs([args.source], member=args.member))
    if not blobs:
        print("uic tree: no matching binary UI layout found", file=sys.stderr)
        return 2
    if len(blobs) > 1 and args.member is None:
        print(
            f"uic tree: {len(blobs)} UI layouts in pack; pass --member <path> (first 5: "
            f"{', '.join(lbl.split(':', 1)[-1] for lbl, _ in blobs[:5])})",
            file=sys.stderr,
        )
        return 2
    _label, raw = blobs[0]
    layout = load(raw)
    print(format_tree(layout, depth=args.depth, images=not args.no_images))
    return 0


def _cmd_roundtrip(args: argparse.Namespace) -> int:
    ok = bad = 0
    for label, raw in _iter_uic_blobs(args.paths):
        try:
            same = dump(load(raw)) == raw
        except (ValueError, EOFError, struct.error) as exc:
            same = False
            print(f"FAIL {label}: {exc}")
        else:
            if not same:
                print(f"DIFF {label}")
        if same:
            ok += 1
        else:
            bad += 1
    if ok + bad == 0:
        print("uic roundtrip: 0 layouts matched (a gate that checked nothing must not pass)", file=sys.stderr)
        return 1
    print(f"UIC_ROUNDTRIP {'PASS' if bad == 0 else 'FAIL'} ({ok} byte-exact, {bad} failed)")
    return 0 if bad == 0 else 1


def _cmd_lint(args: argparse.Namespace) -> int:
    checked = 0
    all_findings: list[UicFinding] = []
    parse_errors = 0
    for label, raw in _iter_uic_blobs(args.paths):
        checked += 1
        try:
            layout = load(raw)
        except (ValueError, EOFError, struct.error) as exc:
            parse_errors += 1
            all_findings.append(UicFinding(label, "/", "parse_error", "error", str(exc)))
            continue
        all_findings.extend(lint_layout(layout, source=label))

    if checked == 0:
        print("uic lint: 0 layouts matched (a gate that checked nothing must not pass)", file=sys.stderr)
        return 1

    for f in all_findings:
        print(f)
    print(f"{checked} layouts checked, {len(all_findings)} findings ({parse_errors} parse errors)")
    if args.fail_on == "never":
        return 0
    floor = SEVERITIES.index(args.fail_on)
    failed = any(SEVERITIES.index(f.severity) >= floor for f in all_findings)
    print("UIC_LINT " + ("FAIL" if failed else "PASS"))
    return 1 if failed else 0


def _build_parser() -> argparse.ArgumentParser:
    ap = argparse.ArgumentParser(
        prog="twkit uic",
        description="Inspect, round-trip test, and lint binary Total War: ATTILA UI layouts (Version077..097).",
    )
    sub = ap.add_subparsers(dest="subcmd", required=True)

    p_tree = sub.add_parser("tree", help="print the component hierarchy of a layout file or pack member")
    p_tree.add_argument("source", help="layout file or .pack archive")
    p_tree.add_argument("--member", help="normalized pack path when source is a .pack (e.g. 'ui/campaign ui/layout')")
    p_tree.add_argument("--depth", type=int, default=99, help="maximum tree depth (default: 99)")
    p_tree.add_argument("--no-images", action="store_true", help="omit image declarations")
    p_tree.set_defaults(func=_cmd_tree)

    p_rt = sub.add_parser("roundtrip", help="verify byte-identical parse + serialize round-trips")
    p_rt.add_argument("paths", nargs="+", help="layout files, directories, or .pack files")
    p_rt.set_defaults(func=_cmd_roundtrip)

    p_lint = sub.add_parser("lint", help="check binary UI layouts for broken IDs, stretch flags, and border bleed")
    p_lint.add_argument("paths", nargs="+", help="layout files, directories, or .pack files")
    p_lint.add_argument(
        "--fail-on",
        choices=(*SEVERITIES, "never"),
        default="error",
        help="exit 1 if any finding has this severity or higher (default: error)",
    )
    p_lint.set_defaults(func=_cmd_lint)
    return ap


def main(argv: Sequence[str] | None = None) -> int:
    ap = _build_parser()
    args = ap.parse_args(argv)
    try:
        return int(args.func(args))
    except OSError as exc:
        print(f"uic: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
