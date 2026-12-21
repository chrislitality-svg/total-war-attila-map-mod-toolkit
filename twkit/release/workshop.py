"""Steam Workshop VDF builder, monotonic baseline preflight gate, and 4-way readback verifier.

Implements the Steam Workshop release discipline in Handbook Chapter 08:
  1. ``twkit workshop vdf``: writes a strict 4-field update VDF (``appid``, ``publishedfileid``,
     ``contentfolder``, ``changenote``) atomically via a sibling temp file, rejecting any ASCII
     double quote ``"`` (which corrupts SteamCMD VDF parsing) and omitting ``visibility`` and
     ``description`` on updates so public Workshop pages are never reset to private or wiped.
  2. ``twkit workshop preflight``: checks a Workshop staging directory (e.g. ``Tick_item``) against
     a ``SHA256SUMS`` manifest and optional baseline manifest (``--base-sums``):
       - every item is a regular file (no symlinks, no subdirectories unless ``--allow-subdirs``);
       - exact file-set and SHA-256 match against ``--sums``;
       - rejects stray non-shipset files (``.DS_Store``, ``Thumbs.db``, ``*.sha256.txt``, ``*.bat``,
         ``*.ps1``, ``*.md``) unless explicitly allowlisted;
       - enforces **monotonic baseline & DLL locks** (``--base-sums``, ``--allow-changed``,
         ``--lock-hash NAME=HEXPREFIX``) so parallel development lanes cannot overwrite a hotfixed
         DLL or pack back to an older revision during final assembly.
  3. ``twkit workshop verify-readback``: 4-way post-upload verification over ``before.json``,
     ``after.json``, ``changenote.txt``, and optional ``changelog.html`` + ``anon.html`` snapshots:
       - ``result == 1``, ``visibility == 0``, ``banned == 0``;
       - ``hcontent_file`` changed and ``time_updated`` increased;
       - ``int(file_size) == local_bytes``;
       - ``title``, ``preview_url``, and ``description`` unchanged (unless ``--allow-meta-change``);
       - newest online changelog matches ``changenote`` verbatim;
       - anonymous Workshop HTML shows ``workshopItemTitle`` with no automated-check hold or error.

Exit status: 0 PASS, 1 FAIL, 2 bad arguments or unreadable input.
"""

from __future__ import annotations

import argparse
import hashlib
import html
import json
import os
import re
import sys
from collections.abc import Mapping, Sequence
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any

UPDATE_VDF_KEYS: tuple[str, ...] = ("appid", "publishedfileid", "contentfolder", "changenote")
FORBIDDEN_NAMES: frozenset[str] = frozenset({".ds_store", "thumbs.db"})
FORBIDDEN_SUFFIXES: tuple[str, ...] = (".sha256.txt", ".bat", ".cmd", ".ps1", ".psm1", ".psd1", ".md")


# --------------------------------------------------------------------------- VDF builder


def format_vdf(fields: Sequence[tuple[str, str]]) -> str:
    """Serialize key/value pairs into a SteamCMD ``workshopitem`` VDF, rejecting ASCII double quotes."""
    lines = ['"workshopitem"', "{"]
    for key, val in fields:
        if '"' in key:
            raise ValueError(f"ASCII double quote forbidden in VDF key: {key!r}")
        if '"' in val:
            raise ValueError(f"ASCII double quote forbidden in VDF value for {key!r} (use curved quotes instead)")
        lines.append(f'\t"{key}"\t\t"{val}"')
    lines.append("}")
    return "\n".join(lines) + "\n"


def write_update_vdf(
    target: str | Path,
    *,
    appid: str,
    publishedfileid: str,
    contentfolder: str | Path,
    changenote: str,
    initial_visibility: int | None = None,
) -> Path:
    """Atomically write a SteamCMD Workshop VDF file. Routine updates carry strictly 4 fields."""
    if not appid.isdigit():
        raise ValueError(f"appid must be numeric, got {appid!r}")
    if not publishedfileid.isdigit():
        raise ValueError(f"publishedfileid must be numeric, got {publishedfileid!r}")
    fields: list[tuple[str, str]] = [
        ("appid", appid),
        ("publishedfileid", publishedfileid),
        ("contentfolder", str(contentfolder)),
    ]
    if initial_visibility is not None:
        fields.append(("visibility", str(initial_visibility)))
    fields.append(("changenote", changenote))
    if initial_visibility is None and tuple(k for k, _ in fields) != UPDATE_VDF_KEYS:
        raise AssertionError("routine update VDF must contain strictly the 4 canonical fields")

    payload = format_vdf(fields).encode("utf-8")
    dst = Path(target)
    dst.parent.mkdir(parents=True, exist_ok=True)
    tmp = dst.with_name(f".{dst.name}.tmp.{os.getpid()}")
    tmp.write_bytes(payload)
    os.replace(tmp, dst)
    return dst


# --------------------------------------------------------------------------- Preflight gate


def _sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as fh:
        for chunk in iter(lambda: fh.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def parse_sums_file(path: str | Path) -> dict[str, str]:
    """Read a ``<sha256>  <filename>`` manifest into ``{filename: lower_hex_digest}``."""
    out: dict[str, str] = {}
    raw_lines = Path(path).read_text(encoding="utf-8").splitlines()
    for lineno, raw in enumerate(raw_lines, 1):
        line = raw.strip()
        if not line:
            continue
        parts = line.split(None, 1)
        if len(parts) != 2:
            raise ValueError(f"{path}:{lineno}: expected '<sha256> <filename>', got {raw!r}")
        digest, name = parts[0].strip().lower(), parts[1].strip()
        if name.startswith("*"):
            name = name[1:]
        if len(digest) != 64 or any(c not in "0123456789abcdef" for c in digest):
            raise ValueError(f"{path}:{lineno}: invalid SHA-256 digest {digest!r}")
        if name in out:
            raise ValueError(f"{path}:{lineno}: duplicate manifest entry {name!r}")
        out[name] = digest
    if not out:
        raise ValueError(f"{path}: manifest is empty")
    return out


@dataclass
class PreflightOptions:
    sums_path: Path
    base_sums_path: Path | None = None
    allow_changed: frozenset[str] = frozenset()
    allow_added: frozenset[str] = frozenset()
    allow_removed: frozenset[str] = frozenset()
    lock_hashes: Mapping[str, str] = field(default_factory=dict)
    allow_exts: frozenset[str] = frozenset()
    allow_subdirs: bool = False


@dataclass
class PreflightResult:
    file_count: int = 0
    total_bytes: int = 0
    untouched_count: int = 0
    changed_files: list[str] = field(default_factory=list)
    failures: list[str] = field(default_factory=list)

    @property
    def passed(self) -> bool:
        return self.file_count > 0 and not self.failures


def check_preflight(content_dir: str | Path, opts: PreflightOptions) -> PreflightResult:
    """Validate ``content_dir`` against its pinned manifest, hygiene rules, and baseline locks."""
    root = Path(content_dir)
    if not root.is_dir():
        raise FileNotFoundError(f"content directory not found: {root}")

    res = PreflightResult()
    expected = parse_sums_file(opts.sums_path)
    base_expected = parse_sums_file(opts.base_sums_path) if opts.base_sums_path else None

    entries = sorted(os.listdir(root))
    actual_files: set[str] = set()
    for name in entries:
        fpath = root / name
        if fpath.is_symlink():
            res.failures.append(f"symlink forbidden in Workshop folder: {name}")
            continue
        if fpath.is_dir():
            if not opts.allow_subdirs:
                res.failures.append(f"subdirectory forbidden in flat Workshop folder: {name}")
            continue
        if not fpath.is_file():
            res.failures.append(f"non-regular file in Workshop folder: {name}")
            continue
        actual_files.add(name)

        low = name.lower()
        if low in FORBIDDEN_NAMES or low.startswith("sha256sums"):
            res.failures.append(f"forbidden metadata/OS file inside Workshop folder: {name}")
        for suf in FORBIDDEN_SUFFIXES:
            if low.endswith(suf) and suf not in opts.allow_exts:
                res.failures.append(f"helper/checksum file inside Workshop folder ({suf}): {name}")
                break

    missing = sorted(set(expected) - actual_files)
    extra = sorted(actual_files - set(expected))
    if missing:
        res.failures.append(f"missing files declared in manifest: {missing}")
    if extra:
        res.failures.append(f"unpinned extra files in Workshop folder: {extra}")

    for name in sorted(actual_files & set(expected)):
        fpath = root / name
        digest = _sha256_file(fpath)
        res.file_count += 1
        res.total_bytes += fpath.stat().st_size
        if digest != expected[name]:
            res.failures.append(f"SHA-256 mismatch for {name}: got {digest[:12]}, expected {expected[name][:12]}")

    for locked_name, want_prefix in sorted(opts.lock_hashes.items()):
        prefix = want_prefix.lower()
        got = expected.get(locked_name)
        if got is None:
            res.failures.append(f"locked file {locked_name!r} absent from manifest")
        elif not got.startswith(prefix):
            res.failures.append(
                f"monotonic lock violated for {locked_name}: manifest has {got[:12]}, required prefix {prefix}"
            )

    if base_expected is not None:
        added = sorted(set(expected) - set(base_expected) - opts.allow_added)
        removed = sorted(set(base_expected) - set(expected) - opts.allow_removed)
        if added:
            res.failures.append(f"unexpected added files vs baseline: {added}")
        if removed:
            res.failures.append(f"unexpected removed files vs baseline: {removed}")
        for name in sorted(set(expected) & set(base_expected)):
            if expected[name] == base_expected[name]:
                res.untouched_count += 1
            else:
                res.changed_files.append(name)
                if name not in opts.allow_changed:
                    res.failures.append(
                        f"unapproved baseline drift in {name}: {base_expected[name][:8]} -> {expected[name][:8]}"
                    )

    return res


# --------------------------------------------------------------------------- 4-Way Readback gate


def _unwrap_details(doc: Mapping[str, Any]) -> Mapping[str, Any]:
    if "response" in doc and isinstance(doc["response"], Mapping):
        items = doc["response"].get("publishedfiledetails")
        if isinstance(items, list) and items and isinstance(items[0], Mapping):
            return items[0]
    return doc


def extract_newest_changelog(changelog_html: str) -> tuple[str, str]:
    """Extract ``(headline, normalized_body)`` of the topmost entry from a Steam Workshop changelog page."""
    match = re.search(r'<div class="changelog headline">(.*?)</div>.*?<p id="\d+">(.*?)</p>', changelog_html, re.S)
    if not match:
        return "NOT FOUND", ""
    headline = match.group(1).strip()
    body = re.sub(r"<br\s*/?>", "\n", match.group(2))
    text = html.unescape(re.sub(r"<[^>]+>", "", body)).replace("\r\n", "\n").strip()
    return headline, text


@dataclass
class ReadbackResult:
    checks: list[tuple[str, bool, str]] = field(default_factory=list)

    @property
    def passed(self) -> bool:
        return bool(self.checks) and all(ok for _, ok, _ in self.checks)


def verify_readback(
    before_doc: Mapping[str, Any],
    after_doc: Mapping[str, Any],
    *,
    local_bytes: int,
    changenote_text: str | None = None,
    changelog_html: str | None = None,
    anon_html: str | None = None,
    allow_meta_change: bool = False,
) -> ReadbackResult:
    """Run 4-way Workshop readback checks across API metadata, changelog HTML, and anonymous page visibility."""
    before = _unwrap_details(before_doc)
    after = _unwrap_details(after_doc)
    res = ReadbackResult()

    def chk(label: str, cond: bool, detail: str = "") -> None:
        res.checks.append((label, bool(cond), detail))

    chk("result == 1", after.get("result") == 1, f"got {after.get('result')!r}")
    chk(
        "hcontent_file changed",
        bool(after.get("hcontent_file")) and str(after.get("hcontent_file")) != str(before.get("hcontent_file")),
        f"{before.get('hcontent_file')} -> {after.get('hcontent_file')}",
    )
    chk(
        "file_size == local_bytes",
        int(after.get("file_size", -1)) == local_bytes,
        f"online={after.get('file_size')} local={local_bytes}",
    )
    chk(
        "time_updated advanced",
        int(after.get("time_updated", 0)) > int(before.get("time_updated", 0)),
        f"{before.get('time_updated')} -> {after.get('time_updated')}",
    )
    chk("visibility == 0 (public)", after.get("visibility") == 0, f"got {after.get('visibility')!r}")
    chk("banned == 0", after.get("banned") == 0, f"got {after.get('banned')!r}")

    if not allow_meta_change:
        chk("title preserved", after.get("title") == before.get("title"), repr(after.get("title")))
        chk("preview_url preserved", after.get("preview_url") == before.get("preview_url"))
        chk(
            "description preserved",
            after.get("description") == before.get("description"),
            f"len={len(str(after.get('description', '')))}",
        )

    if changenote_text is not None and changelog_html is not None:
        want = changenote_text.replace("\r\n", "\n").strip()
        headline, live = extract_newest_changelog(changelog_html)
        chk(
            "newest changelog matches changenote",
            live == want,
            f"headline={headline!r} live_len={len(live)} want_len={len(want)}",
        )

    if anon_html is not None:
        has_title = '<div class="workshopItemTitle">' in anon_html
        in_check = "automated content check" in anon_html.lower()
        has_err = 'id="message"' in anon_html
        chk(
            "anonymous Workshop page publicly visible",
            has_title and not in_check and not has_err,
            f"has_title={has_title} in_check={in_check} has_err={has_err}",
        )

    return res


# --------------------------------------------------------------------------- CLI


def _parse_locks(items: Sequence[str]) -> dict[str, str]:
    locks: dict[str, str] = {}
    for raw in items:
        if "=" not in raw:
            raise ValueError(f"--lock-hash expects NAME=HEXPREFIX, got {raw!r}")
        name, prefix = raw.split("=", 1)
        name, prefix = name.strip(), prefix.strip().lower()
        if not name or not prefix or any(c not in "0123456789abcdef" for c in prefix):
            raise ValueError(f"invalid --lock-hash specification {raw!r}")
        locks[name] = prefix
    return locks


def _cmd_vdf(args: argparse.Namespace) -> int:
    note = Path(args.changenote_file).read_text(encoding="utf-8") if args.changenote_file else (args.changenote or "")
    out = write_update_vdf(
        args.output,
        appid=args.appid,
        publishedfileid=args.item_id,
        contentfolder=args.content_dir,
        changenote=note,
        initial_visibility=args.initial_visibility,
    )
    print(f"WORKSHOP_VDF PASS {out} ({len(note)} chars)")
    return 0


def _cmd_preflight(args: argparse.Namespace) -> int:
    opts = PreflightOptions(
        sums_path=Path(args.sums),
        base_sums_path=Path(args.base_sums) if args.base_sums else None,
        allow_changed=frozenset(args.allow_changed),
        allow_added=frozenset(args.allow_added),
        allow_removed=frozenset(args.allow_removed),
        lock_hashes=_parse_locks(args.lock_hash),
        allow_exts=frozenset(e if e.startswith(".") else f".{e}" for e in args.allow_ext),
        allow_subdirs=args.allow_subdirs,
    )
    res = check_preflight(args.content_dir, opts)
    print(
        f"files={res.file_count} bytes={res.total_bytes} "
        f"untouched_vs_base={res.untouched_count} changed_vs_base={len(res.changed_files)}"
    )
    for fail in res.failures:
        print(f"  - {fail}")
    print("WORKSHOP_PREFLIGHT " + ("PASS" if res.passed else "FAIL"))
    return 0 if res.passed else 1


def _cmd_readback(args: argparse.Namespace) -> int:
    before_doc = json.loads(Path(args.before).read_text(encoding="utf-8"))
    after_doc = json.loads(Path(args.after).read_text(encoding="utf-8"))
    note = Path(args.changenote).read_text(encoding="utf-8") if args.changenote else None
    cl_html = Path(args.changelog_html).read_text(encoding="utf-8") if args.changelog_html else None
    anon_html = Path(args.anon_html).read_text(encoding="utf-8") if args.anon_html else None
    res = verify_readback(
        before_doc,
        after_doc,
        local_bytes=args.local_bytes,
        changenote_text=note,
        changelog_html=cl_html,
        anon_html=anon_html,
        allow_meta_change=args.allow_meta_change,
    )
    for label, ok, detail in res.checks:
        suffix = f" ({detail})" if detail else ""
        print(f"  {'PASS' if ok else 'FAIL'} {label}{suffix}")
    print("WORKSHOP_READBACK " + ("PASS" if res.passed else "FAIL"))
    return 0 if res.passed else 1


def _build_parser() -> argparse.ArgumentParser:
    ap = argparse.ArgumentParser(
        prog="twkit workshop",
        description="Steam Workshop VDF builder, monotonic baseline preflight gate, and 4-way readback check.",
    )
    sub = ap.add_subparsers(dest="subcmd", required=True)

    p_vdf = sub.add_parser("vdf", help="generate a quote-safe 4-field SteamCMD Workshop update VDF")
    p_vdf.add_argument("--appid", default="325610", help="Steam AppID (default: 325610 for Total War: ATTILA)")
    p_vdf.add_argument("--item-id", required=True, help="PublishedFileId (use 0 only with --initial-visibility)")
    p_vdf.add_argument("--content-dir", required=True, help="staging directory uploaded as Workshop item root")
    grp = p_vdf.add_mutually_exclusive_group(required=True)
    grp.add_argument("--changenote-file", help="UTF-8 text file containing the release changenote")
    grp.add_argument("--changenote", help="inline changenote string")
    p_vdf.add_argument(
        "--initial-visibility",
        type=int,
        choices=(0, 1, 2),
        help="set visibility ONLY on first upload (omit on updates so public items stay public)",
    )
    p_vdf.add_argument("-o", "--output", required=True, help="output .vdf file path")
    p_vdf.set_defaults(func=_cmd_vdf)

    p_pre = sub.add_parser("preflight", help="verify Workshop staging folder hygiene and monotonic baseline locks")
    p_pre.add_argument("content_dir", help="Workshop content directory (e.g. Tick_item)")
    p_pre.add_argument("--sums", required=True, help="SHA-256 manifest for this candidate")
    p_pre.add_argument("--base-sums", help="previous live baseline SHA-256 manifest for drift checks")
    p_pre.add_argument("--allow-changed", action="append", default=[], help="filename allowed to differ from base")
    p_pre.add_argument("--allow-added", action="append", default=[], help="filename allowed to be newly added vs base")
    p_pre.add_argument("--allow-removed", action="append", default=[], help="filename allowed to be removed vs base")
    p_pre.add_argument(
        "--lock-hash",
        action="append",
        default=[],
        help="assert NAME=HEXPREFIX in manifest (e.g. auh_tick.dll=f58694b8 to block DLL downgrades)",
    )
    p_pre.add_argument("--allow-ext", action="append", default=[], help="allow helper extension inside content_dir")
    p_pre.add_argument("--allow-subdirs", action="store_true", help="allow subdirectories inside content_dir")
    p_pre.set_defaults(func=_cmd_preflight)

    p_rb = sub.add_parser("verify-readback", help="run 4-way post-upload verification on Steam API & page snapshots")
    p_rb.add_argument("--before", required=True, help="pre-upload GetPublishedFileDetails JSON snapshot")
    p_rb.add_argument("--after", required=True, help="post-upload GetPublishedFileDetails JSON snapshot")
    p_rb.add_argument("--local-bytes", required=True, type=int, help="exact byte total of local Workshop folder")
    p_rb.add_argument("--changenote", help="expected changenote text file")
    p_rb.add_argument("--changelog-html", help="fetched Workshop changelog HTML page")
    p_rb.add_argument("--anon-html", help="fetched anonymous public Workshop HTML page")
    p_rb.add_argument("--allow-meta-change", action="store_true", help="allow title/description/preview changes")
    p_rb.set_defaults(func=_cmd_readback)
    return ap


def main(argv: Sequence[str] | None = None) -> int:
    ap = _build_parser()
    args = ap.parse_args(argv)
    try:
        return int(args.func(args))
    except (OSError, ValueError, json.JSONDecodeError) as exc:
        print(f"workshop: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
