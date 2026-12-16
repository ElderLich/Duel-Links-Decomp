"""Inspect fifteen proposed 27397970 activation callbacks. Never awards match credit.

Inputs are read as files only. A successful comparison binds these linked bodies
to one COFF input. It cannot verify the compiler, source or toolchain provenance.
"""
from __future__ import annotations

import argparse
from pathlib import Path
import struct

from build_and_match import GateError, Image, sha

TARGET = "08a49181719b3596b819a22644338b0fcb364ad940ea9d8a2aaaff84b040ee1a"
TARGET_SIZE = 22576640
PAIRS = 0x11C2DB0
PAIR_COUNT = 0x1933
# Comparison names are inferred. Each row gives one independently checked
# CID, pointer field within the 24-byte record, entry RVA and complete size.
CHECKS = {
    "event8":              (13238,  8, 0x72B660, 11),
    "event24":             (16943,  8, 0xDF9D70, 11),
    "event26":             (4942,   8, 0xDBBE50, 11),
    "event36Or38":         (9849,   8, 0x73BB10, 26),
    "event18FlagClear":    (5487,   8, 0x73B3F0, 22),
    "positionAboveFour":   (17160,  8, 0x72CE40, 11),
    "noOtherContext":      (14660,  8, 0xDF9950,  9),
    "opponentMonsterSlot": (10457,  8, 0xDD3360, 38),
    "clearEventData":      (20581,  8, 0xE10AF0, 13),
    "eventDataBitOne":     (11481,  8, 0xE03FD0,  9),
    "event28SamePlayer":   (22919, 16, 0xDBC030, 31),
    "differentPosition":   (9554,   8, 0xDB3F50, 39),
    "opposingEvent7To9":   (8498,   8, 0x702850, 52),
    "choiceFlagSet":       (16198,  8, 0xDD8D70, 49),
    "event41Card8139":     (6410,   8, 0x7323B0, 72),
}


def require(ok, message):
    if not ok:
        raise GateError(message)


def check_flow(code: bytes):
    """Recognize only the limited integer operations in the pinned predicates.

    No calls, indirect branches, SIB, PC-relative memory operands, stack
    adjustment, implicit external transfers or arbitrary instruction prefixes.
    Each byte must belong to one reachable instruction. Every path returns.
    """
    require(0 < len(code) <= 72, "Unsupported predicate length")
    edges = {}
    pos = 0

    def byte():
        nonlocal pos
        require(pos < len(code), "Short instruction")
        value = code[pos]
        pos += 1
        return value

    while pos < len(code):
        start = pos
        op = byte()
        if op == 0xC3:
            edges[start] = ()
            continue
        if op in (0x74, 0x75):  # short conditional branch
            delta = byte()
            edges[start] = (pos, pos + (delta - 256 if delta >= 128 else delta))
            continue
        if op in (0x25, 0x3D, 0xB8, 0xB9):  # accumulator immediate or MOV
            pos += 4
        else:
            word = op == 0x66
            if word:
                op = byte()
            rex = op if op in (0x41, 0x48, 0x4C) else 0
            if rex:
                op = byte()
            if op == 0x0F:
                op = 0x0F00 + byte()
            modrm = byte()
            mode, reg, base = modrm >> 6, (modrm >> 3) & 7, modrm & 7
            require(base <= 2 and mode in (0, 1, 3), "Unsupported addressing")
            if mode != 3:
                require(base in (1, 2) or (base == 0 and rex == 0x41), "Unexpected memory base")
                if mode == 1:
                    require(byte() in (2, 4, 6, 38, 48), "Unknown field")
            if word:
                require(op in (0x39, 0x3B, 0x83) and rex in (0, 0x41), "Unsupported word operation")
            if rex:
                require((rex, op) in {(0x48, 0x85), (0x4C, 0x8B), (0x41, 0x33), (0x41, 0x3B)},
                        "Unsupported extended operation")
            if op in (0x0F92, 0x0F94, 0x0F95, 0x0F97):
                require(modrm == 0xC0, "Expected AL result")
            elif op == 0x83:
                require(reg in (4, 5, 7), "Unknown immediate operation")
                pos += 1
            elif op in (0xC1, 0xD1):
                require(mode == 3 and reg == 5, "Unsupported shift")
                pos += int(op == 0xC1)
            elif op == 0xF7:
                require(mode == 3 and reg in (0, 2), "Unsupported unary operation")
                pos += 4 if reg == 0 else 0
            elif op == 0xC7:
                require(mode == 1 and reg == 0, "Unsupported store")
                pos += 4
            else:
                require(op in (0x2B, 0x33, 0x39, 0x3B, 0x84, 0x85, 0x8B, 0x0FB7) and reg <= 2,
                        "Unsupported operation")
        require(pos <= len(code), "Truncated immediate")
        edges[start] = (pos,)

    complete = set()

    def visit(at, path):
        require(at in edges, "Branch or fallthrough outside instruction boundaries")
        require(at not in path, "Loop in proposed leaf")
        if at not in complete:
            for dest in edges[at]:
                visit(dest, path | {at})
            complete.add(at)

    visit(0, set())
    require(len(complete) == len(edges), "Unreachable bytes in body")


def check_image(image):
    require((image.kind, image.arch) == ("pe", "amd64"), "Expected AMD64 PE")
    require(not image.relocation_unknowns, "Unknown relocation")
    opt = image.unpack("I", 60)[0] + 24
    require(image.unpack("I", opt + 108)[0] == 16, "Directory count")
    rva, length = image.unpack("II", opt + 112)
    require(length >= 40, "Missing exports")
    p = image.offset(image.base + rva, length)
    count, named, table, _, ordinals = image.unpack("IIIII", p + 20)
    require(count == named == len(image.exports), "Anonymous, duplicate or forwarded export")
    slots = image.unpack(f"{count}I", image.offset(image.base + table, 4 * count))
    indexes = image.unpack(f"{count}H", image.offset(image.base + ordinals, 2 * count))
    require(sorted(indexes) == list(range(count)) and len(set(slots)) == count and all(slots),
            "Alias or invalid ordinal")
    pdata, size = image.unpack("II", opt + 112 + 8 * 3)
    require(bool(pdata) == bool(size) and size == len(image.unwind) * 12, "Unwind directory")


def read_slot(image, start, size, *, original):
    require(start % 16 == 0, "Unaligned entry")
    end = start + size
    sections = [s for s in image.sections if s["exec"] and s["va"] <= start < s["va"] + s["file_size"]]
    require(len(sections) == 1, "Missing or ambiguous executable section")
    section = sections[0]
    # The linker can end the final code section at its last return.
    section_end = section["va"] + section["file_size"]
    limit = end if not original and end == section_end else (end + 15) & ~15
    require(limit <= section_end, "Truncated slot")
    require(not any(a < limit and start < a + w for a, w in image.unwind.items()), "Unwind overlap")
    require(not any(a < limit and start < a + w for a, w in image.relocations), "Relocation overlap")
    entries = [v for v in image.exports.values() if start <= v < limit]
    require(entries == ([] if original else [start]), "Competing entry")
    if original or start != section["va"]:
        before = image.offset(start - 1, 1, executable=True)
        require(image.span(before, 1) == bytes([0xCC]), "Missing preceding padding")
    offset = image.offset(start, limit - start, executable=True)
    require(image.span(offset + size, limit - end) == bytes([0xCC]) * (limit - end), "Unexpected tail")
    result = image.span(offset, size)
    check_flow(result)
    return result


def callback_entries(image):
    """Resolve the observed sorted pair table on this one target."""
    table = image.offset(image.base + PAIRS, PAIR_COUNT * 24)
    require(not any(s["exec"] and s["va"] <= image.base + PAIRS < s["va"] + s["file_size"]
                    for s in image.sections), "Executable callback table")
    relocations = set(image.relocations)
    require(len(relocations) == len(image.relocations), "Repeated relocation")
    by_cid = {}
    pointers = set()
    previous = -1
    for index in range(PAIR_COUNT):
        cid, left, right = image.unpack("QQQ", table + 24 * index)
        require(previous <= cid <= 65535, "Invalid pair keys")
        previous = cid
        pointers.update((left, right))
        by_cid.setdefault(cid, []).append((image.base + PAIRS + index * 24, left, right))
    result = {}
    for name, (cid, field, rva, size) in CHECKS.items():
        address = image.base + rva
        owners = [row for row in by_cid.get(cid, ()) if row[field // 8] == address]
        require(len(owners) == 1 and (owners[0][0] + field, 8) in relocations, f"Missing DIR64 owner for {name}")
        limit = (address + size + 15) & ~15
        require(not any(address < p < limit for p in pointers), "Interior pair reference")
        require(address not in result.values(), "Repeated callback")
        result[name] = address
    return result


def read_object(raw: bytes):
    """Read the compiler's individual unrelocated COFF code sections."""
    def unpack(fmt, offset):
        require(0 <= offset <= len(raw) - struct.calcsize("<" + fmt), "Truncated COFF")
        return struct.unpack_from("<" + fmt, raw, offset)

    machine, count, _, symbols, num, opt, _ = unpack("HHIIIHH", 0)
    require(machine == 0x8664 and opt == 0 and symbols >= 20 + 40 * count, "COFF header")
    names = symbols + 18 * num
    require(names + unpack("I", names)[0] == len(raw), "COFF string extent")
    sections = {}
    intervals = []
    for index in range(count):
        name, _, _, size, start, _, _, fixups, _, flags = unpack("8sIIIIIIHHI", 20 + index * 40)
        if flags & 0x20000000:
            require(name == b".text$mn" and not fixups and not flags & 0x01000000, "Code section or relocation")
            require(20 + 40 * count <= start < start + size <= symbols, "COFF code bounds")
            require(not any(a < start + size and start < b for a, b in intervals), "COFF overlap")
            intervals.append((start, start + size))
            sections[index + 1] = raw[start:start + size]
    output = {}
    i = 0
    while i < num:
        name, value, section, kind, storage, aux = unpack("8sIhHBB", symbols + 18 * i)
        i += 1 + aux
        if kind != 32:
            continue
        if name[:4] == bytes(4):
            offset = struct.unpack_from("<I", name, 4)[0]
            stop = raw.find(bytes(1), names + offset)
            require(offset >= 4 and stop > names + offset, "COFF name")
            name = raw[names + offset:stop]
        require(name.isascii(), "Non-ASCII function symbol")
        label = name.rstrip(bytes(1)).decode("ascii")
        require(storage == 2 and value == 0 and section in sections and label not in output,
                "Invalid or aliased function symbol")
        output[label] = sections.pop(section)
    require(i == num and not sections and set(output) == set(CHECKS), "Unexpected COFF function set")
    return output


def inspect(original: bytes, linked: bytes, obj: bytes):
    require(len(original) == TARGET_SIZE and sha(original) == TARGET, "Steam target identity")
    source, candidate = Image(original), Image(linked)
    check_image(source)
    check_image(candidate)
    require(set(candidate.exports) in (set(CHECKS), set(CHECKS) | {"DLL_GetRevision"}), "Unexpected exports")
    bodies = read_object(obj)
    entries = callback_entries(source)
    output = {}
    for name, (_, _, _, size) in CHECKS.items():
        left = read_slot(source, entries[name], size, original=True)
        right = read_slot(candidate, candidate.exports[name], size, original=False)
        require(len(bodies[name]) == size and left == right == bodies[name], f"Complete comparison differs for {name}")
        output[name] = {"size": size, "sha256": sha(left)}
    return output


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
