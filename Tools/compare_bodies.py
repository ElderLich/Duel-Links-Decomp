"""Report raw differences between three already extracted function bodies.

Callers must establish complete ranges, symbol identity and tool provenance.
This diagnostic does not resolve relocations or issue acceptance receipts.
"""
from __future__ import annotations

import argparse
import json
from itertools import zip_longest
from pathlib import Path


def differences(original: bytes, candidate: bytes) -> list[int]:
    """Offsets include every byte in either unmatched suffix."""
    if not original or not candidate:
        raise ValueError("A function body cannot be empty")
    return [i for i, (a, b) in enumerate(zip_longest(original, candidate)) if a != b]


def compare(original: bytes, obj: bytes, linked: bytes, rel32=()) -> dict:
    """Compare unmodified spans. REL32 offsets only explain differences."""
    fields = set()
    for start in rel32:
        if type(start) is not int or not 0 <= start <= len(obj) - 4:
            raise ValueError("REL32 outside the object body")
        positions = range(start, start + 4)
        if not fields.isdisjoint(positions):
            raise ValueError("Overlapping REL32 fields")
        fields.update(positions)
    coff = differences(original, obj)
    image = differences(original, linked)
    outside = sorted((set(coff) | set(image)) - fields)
    if len(original) != len(obj) or len(obj) != len(linked):
        category = "length"
    elif not coff and not image:
        category = "equal"
    elif outside:
        category = "other"
    else:
        category = "references"
    return {
        "category": category,
        "lengths": [len(original), len(obj), len(linked)],
        "object": coff,
        "linked": image,
        "object_to_linked": differences(obj, linked),
        "first_outside_rel32": outside[0] if outside else None,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("original", "object", "linked"):
        parser.add_argument(name, type=Path, help="File containing one complete raw function body")
    parser.add_argument("--rel32", action="append", type=lambda x: int(x, 0), default=[],
                        help="Zero-based object REL32 field offset, repeatable")
    args = parser.parse_args()
    result = compare(args.original.read_bytes(), args.object.read_bytes(),
                     args.linked.read_bytes(), args.rel32)
    print(json.dumps(result, indent=2))
    return int(result["category"] != "equal")


if __name__ == "__main__":
    raise SystemExit(main())
