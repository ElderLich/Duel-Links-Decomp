"""Inspect a proposed empty x64 export. This does not produce a match receipt.

Run from Tools/Matching, or put that directory on PYTHONPATH. A reviewed
target name selects the original. The second image is for inspection only.
"""
import argparse
from pathlib import Path

from build_and_match import DECOMP, GateError, Image, load_targets, pinned_target, sha


def inspect_empty_export(image: Image, name: str) -> dict:
    """Recognize only a dedicated 16-byte slot with one RET imm16(0) instruction.

    The remaining bytes have to be INT3 padding. A prior function or the
    section boundary must independently account for the start of the slot.
    This intentionally rejects ordinary single-byte RET, arbitrary sizes,
    unlabeled exports, aliases and any intersecting unwind or fixup data.
    """
    if (image.kind, image.arch) != ("pe", "amd64") or name not in image.exports:
        raise GateError("Expected a named local AMD64 PE export")
    va = image.exports[name]
    if va % 16:
        raise GateError("Unaligned export")
    end = va + 16
    off = image.offset(va, 16, executable=True)

    # Recheck the EAT and ordinal table. The name dictionary alone would
    # lose ordinal-only exports, duplicate names and repeated ordinals.
    opt = image.unpack("I", 60)[0] + 24
    if image.unpack("I", opt + 108)[0] != 16:
        raise GateError("Unsupported PE directory inventory")
    rva, size = image.unpack("II", opt + 112)
    if not rva or size < 40:
        raise GateError("Missing or short export directory")
    exports = image.offset(image.base + rva, size)
    count, named, table, _, ordinals = image.unpack("IIIII", exports + 20)
    if count != named or count != len(image.exports):
        raise GateError("Export aliases, forwarders and anonymous entries are unsupported")
    indexes = image.unpack(f"{count}H", image.offset(image.base + ordinals, 2 * count))
    addresses = image.unpack(f"{count}I", image.offset(image.base + table, 4 * count))
    if sorted(indexes) != list(range(count)) or not all(addresses):
        raise GateError("Incomplete export table")
    if [image.base + a for a in addresses if va <= image.base + a < end] != [va]:
        raise GateError("Aliased export or competing entry inside the slot")

    # Distinct unwind entries can collapse to one key in the parsed map.
    directory, length = image.unpack("II", opt + 112 + 8 * 3)
    if bool(directory) != bool(length) or length != 12 * len(image.unwind):
        raise GateError("Inconsistent runtime function metadata")
    if any(start < end and start + length > va for start, length in image.unwind.items()):
        raise GateError("Unwind metadata overlaps the proposed leaf")
    if image.relocation_unknowns or any(
        start < end and start + width > va for start, width in image.relocations
    ):
        raise GateError("Unsupported or overlapping relocation")

    section = next(s for s in image.sections if s["va"] <= va < s["va"] + s["file_size"])
    if section["va"] != va:
        # Original: tail of the preceding runtime function followed by
        # padding. Probe build: the preceding slot is an exported scalar
        # leaf whose end is established by the ordinary gate.
        previous = max((a + n for a, n in image.unwind.items() if a + n <= va), default=0)
        if va - 16 in image.exports.values():
            previous = va - 16 + image.function({"va": va - 16, "boundary": "leaf-return-u32"})["size"]
        if not 0 < va - previous < 16 or previous <= section["va"]:
            raise GateError("No independent preceding boundary")
        if any(previous <= a < va for a in image.exports.values()):
            raise GateError("Competing export inside preceding padding")
        pad = image.offset(previous - 1, va - previous + 1, executable=True)
        if image.span(pad, va - previous + 1) != b"\xc3" + b"\xcc" * (va - previous):
            raise GateError("Preceding boundary is not a return followed by padding")

    opcode, pop = image.unpack("BH", off)
    if opcode != 0xC2 or pop != 0 or image.span(off + 3, 13) != b"\xcc" * 13:
        raise GateError("Expected only a zero-adjustment return and alignment padding")
    return {"rva": hex(va - image.base), "size": 3, "sha256": sha(image.span(off, 3))}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rebuilt", type=Path)
    parser.add_argument("--target", default="steam-current")
    parser.add_argument("--targets", type=Path, default=DECOMP / "config/targets.json")
    parser.add_argument("--export", default="DLL_SetDbgPrint")
    args = parser.parse_args()
    _, original, _ = pinned_target(load_targets(args.targets), args.target)
    compiled = Image(args.rebuilt.read_bytes())
    print("Inspection only. No compiler verification or acceptance.")
    for label, image in (("original", original), ("candidate", compiled)):
        print(label, inspect_empty_export(image, args.export))


if __name__ == "__main__":
    main()
