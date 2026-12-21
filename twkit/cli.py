"""Unified command-line entry point for ``twkit``."""

from __future__ import annotations

import argparse
import sys
from collections.abc import Callable, Sequence

from twkit import __version__
from twkit.db import step_gate
from twkit.design import source_gate
from twkit.lua import bundle, lint
from twkit.pack import main as pack_main
from twkit.release import pack_check, pins, ps51_gate, workshop
from twkit.ui import uic

COMMANDS: dict[str, tuple[str, Callable[[Sequence[str] | None], int]]] = {
    "pack": ("Phase 1/5: inspect or diff PFH4/PFH5 packs", pack_main),
    "source-gate": ("Phase 2/3: audit design tables, .loc and drafts for citations & banned terms", source_gate.main),
    "uic": ("Phase 4B: inspect, round-trip test, and lint binary Total War UI layouts (Version077..097)", uic.main),
    "lua-lint": ("Phase 4D: static checks for Total War campaign Lua (Lua 5.1)", lint.main),
    "lua-bundle": ("Phase 4D: bundle campaign Lua modules in isolated loadstring+pcall wrappers", bundle.main),
    "step-gate": ("Phase 4D/5: gate additive DB/loc integration steps (pack in, pack out)", step_gate.main),
    "pack-check": ("Phase 5: verify pack coherence, pack type, and one-path-one-pack shipsets", pack_check.main),
    "pins": ("Phase 5/6: create and verify SHA256SUMS manifests (with --strict-extra)", pins.main),
    "ps-gate": ("Phase 5/6: check PowerShell 5.1 and Batch installer compatibility", ps51_gate.main),
    "workshop": ("Phase 6: Steam Workshop 4-field VDF, monotonic preflight & 4-way readback gate", workshop.main),
}


def _help_text() -> str:
    rows = "\n".join(f"  {name:<12} {desc}" for name, (desc, _fn) in COMMANDS.items())
    return (
        "usage: twkit [--version] <command> [args...]\n\n"
        "Total War mod engineering gates and utilities:\n\n"
        f"{rows}\n\n"
        "Run `twkit <command> --help` for command-specific options."
    )


def main(argv: Sequence[str] | None = None) -> int:
    args = list(sys.argv[1:] if argv is None else argv)
    if not args or args[0] in ("-h", "--help"):
        print(_help_text())
        return 0
    if args[0] in ("-V", "--version"):
        print(f"twkit {__version__}")
        return 0

    cmd, rest = args[0], args[1:]
    entry = COMMANDS.get(cmd)
    if entry is None:
        ap = argparse.ArgumentParser(prog="twkit", add_help=False)
        ap.error(f"unknown command {cmd!r}. Valid commands: {', '.join(COMMANDS)}")
    _desc, handler = entry
    return handler(rest)


if __name__ == "__main__":
    raise SystemExit(main())
