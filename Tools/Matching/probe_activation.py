"""Inspect fifteen 27397970 activation callbacks. Never awards match credit.

Inputs are read as files only. A successful comparison binds these linked bodies
to one COFF input. It cannot verify the compiler, source or toolchain provenance.
"""
from __future__ import annotations

import argparse
from pathlib import Path

from build_and_match import GateError, Image, activation_originals, compare_activation


def inspect(original: bytes, linked: bytes, obj: bytes):
    source = activation_originals(Image(original))
    rows = compare_activation(source, Image(linked), obj)
    for row in rows:
        if row["status"] != "matched":
            raise GateError(f"Complete comparison differs for {row['name']} at byte {row['firstDifferentByte']}")
    return {name: {"size": item["size"], "sha256": item["sha256"]} for name, item in source.items()}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("original", "linked", "obj"):
        parser.add_argument(name, type=Path)
    args = parser.parse_args()
    try:
        result = inspect(args.original.read_bytes(), args.linked.read_bytes(), args.obj.read_bytes())
    except (ValueError, OSError) as exc:
        parser.error(str(exc))
    print("Inspection only. No compiler verification or acceptance.")
    for name, row in result.items():
        print(name, row["size"], row["sha256"])


if __name__ == "__main__":
    main()
