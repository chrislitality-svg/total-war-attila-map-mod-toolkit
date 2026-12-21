"""Tests for ``twkit.release.workshop``: VDF builder, monotonic baseline preflight, and 4-way readback."""

from __future__ import annotations

import hashlib
import json

import pytest

from twkit import cli
from twkit.release import workshop


def _sha(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def test_vdf_strict_four_fields_and_quote_rejection(tmp_path):
    vdf_path = tmp_path / "item.vdf"
    note_path = tmp_path / "changenote.txt"
    note_path.write_text("1.0.5E B14g\n- Fixed civil-war null pointer (“Gaochang” turn 110)", encoding="utf-8")

    assert (
        cli.main(
            [
                "workshop",
                "vdf",
                "--item-id",
                "3854234806",
                "--content-dir",
                "dist/Tick_item",
                "--changenote-file",
                str(note_path),
                "-o",
                str(vdf_path),
            ]
        )
        == 0
    )
    txt = vdf_path.read_text(encoding="utf-8")
    for want in ('"appid"\t\t"325610"', '"publishedfileid"\t\t"3854234806"', '"contentfolder"\t\t"dist/Tick_item"'):
        assert want in txt
    assert '"visibility"' not in txt
    assert '"description"' not in txt

    with pytest.raises(ValueError, match="ASCII double quote"):
        workshop.write_update_vdf(
            vdf_path,
            appid="325610",
            publishedfileid="3854234806",
            contentfolder="dist/Tick_item",
            changenote='Bad "ascii" quote',
        )


def test_preflight_hygiene_and_monotonic_dll_lock(tmp_path):
    base_files = {
        "auh_tick.dll": b"dll_v_b14g_58_sites",
        "zz_mod_map.pack": b"old_map_bytes",
        "zz_mod_rules.pack": b"untouched_rules_bytes",
    }
    cand_files = {
        "auh_tick.dll": b"dll_v_b14g_58_sites",
        "zz_mod_map.pack": b"new_map_v3_bytes",
        "zz_mod_rules.pack": b"untouched_rules_bytes",
    }

    item_dir = tmp_path / "Tick_item"
    item_dir.mkdir()
    for name, payload in cand_files.items():
        (item_dir / name).write_bytes(payload)

    base_sums = tmp_path / "base.sha256"
    cand_sums = tmp_path / "cand.sha256"
    base_sums.write_text("\n".join(f"{_sha(b)}  {k}" for k, b in sorted(base_files.items())) + "\n", encoding="utf-8")
    cand_sums.write_text("\n".join(f"{_sha(b)}  {k}" for k, b in sorted(cand_files.items())) + "\n", encoding="utf-8")

    dll_prefix = _sha(cand_files["auh_tick.dll"])[:8]

    # Clean pass when zz_mod_map.pack is allowlisted and DLL matches lock
    assert (
        cli.main(
            [
                "workshop",
                "preflight",
                str(item_dir),
                "--sums",
                str(cand_sums),
                "--base-sums",
                str(base_sums),
                "--allow-changed",
                "zz_mod_map.pack",
                "--lock-hash",
                f"auh_tick.dll={dll_prefix}",
            ]
        )
        == 0
    )

    # Fails if zz_mod_map.pack change was NOT allowlisted
    assert (
        cli.main(
            [
                "workshop",
                "preflight",
                str(item_dir),
                "--sums",
                str(cand_sums),
                "--base-sums",
                str(base_sums),
            ]
        )
        == 1
    )

    # Fails if a parallel task tries to downgrade auh_tick.dll (monotonic lock)
    assert (
        cli.main(
            [
                "workshop",
                "preflight",
                str(item_dir),
                "--sums",
                str(cand_sums),
                "--lock-hash",
                "auh_tick.dll=deadbeef",
            ]
        )
        == 1
    )

    # Fails if stray .DS_Store or .bat helper slips into Tick_item
    (item_dir / ".DS_Store").write_bytes(b"junk")
    assert cli.main(["workshop", "preflight", str(item_dir), "--sums", str(cand_sums)]) == 1


def test_four_way_readback_pass_and_negative_controls(tmp_path):
    note = "1.0.5E B14g\n- Fixed end-turn civil-war check"
    before = {
        "response": {
            "publishedfiledetails": [
                {
                    "result": 1,
                    "hcontent_file": "111",
                    "file_size": "5000",
                    "time_updated": 1700000000,
                    "visibility": 0,
                    "banned": 0,
                    "title": "All Under Heaven",
                    "preview_url": "https://example.invalid/p.jpg",
                    "description": "Full mod description",
                }
            ]
        }
    }
    after = json.loads(json.dumps(before))
    d = after["response"]["publishedfiledetails"][0]
    d["hcontent_file"] = "222"
    d["file_size"] = "5120"
    d["time_updated"] = 1700000900

    cl_html = (
        '<div class="changelog headline">Update</div><p id="1">1.0.5E B14g<br>- Fixed end-turn civil-war check</p>'
    )
    anon_html = '<html><body><div class="workshopItemTitle">All Under Heaven</div></body></html>'

    p_before = tmp_path / "before.json"
    p_after = tmp_path / "after.json"
    p_note = tmp_path / "note.txt"
    p_cl = tmp_path / "cl.html"
    p_anon = tmp_path / "anon.html"
    p_before.write_text(json.dumps(before), encoding="utf-8")
    p_after.write_text(json.dumps(after), encoding="utf-8")
    p_note.write_text(note, encoding="utf-8")
    p_cl.write_text(cl_html, encoding="utf-8")
    p_anon.write_text(anon_html, encoding="utf-8")

    assert (
        cli.main(
            [
                "workshop",
                "verify-readback",
                "--before",
                str(p_before),
                "--after",
                str(p_after),
                "--local-bytes",
                "5120",
                "--changenote",
                str(p_note),
                "--changelog-html",
                str(p_cl),
                "--anon-html",
                str(p_anon),
            ]
        )
        == 0
    )

    # Negative 1: page held in Steam automated content check
    held_anon = tmp_path / "anon_held.html"
    held_anon.write_text(
        '<div class="workshopItemTitle">All Under Heaven</div><div>automated content check</div>',
        encoding="utf-8",
    )
    assert (
        cli.main(
            [
                "workshop",
                "verify-readback",
                "--before",
                str(p_before),
                "--after",
                str(p_after),
                "--local-bytes",
                "5120",
                "--anon-html",
                str(held_anon),
            ]
        )
        == 1
    )

    # Negative 2: byte size mismatch
    assert (
        cli.main(
            [
                "workshop",
                "verify-readback",
                "--before",
                str(p_before),
                "--after",
                str(p_after),
                "--local-bytes",
                "9999",
            ]
        )
        == 1
    )
