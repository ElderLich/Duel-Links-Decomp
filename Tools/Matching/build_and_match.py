#!/usr/bin/env python3
"""Build declared C/C++ inputs and compare exact, proven native function ranges.

No byte masking, binary execution, copied-byte source generation, or inferred sizes.
Python standard library only. PE32+/AMD64 and ELF64/AArch64 can be inspected.
Acceptance supports the complete leaf-return-u32 grammar and fixed sets
of Steam 27397970 helpers and callbacks. General PC-relative code is unsupported.
The closed build adapter currently supports MSVC x64 only. Source rejection rules
are deliberately conservative heuristics, not proof of original source or a
security boundary against a malicious compiler, operating system, or recipe.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shlex
import struct
import subprocess
import sys
import tempfile

DECOMP = Path(__file__).resolve().parents[2]
ROOT = DECOMP.parent
SOURCE_EXTENSIONS = {".c", ".cc", ".cpp", ".cxx"}
TEXT_EXTENSIONS = SOURCE_EXTENSIONS | {".h", ".hh", ".hpp", ".hxx", ".inc", ".inl"}
ACCEPTANCE_POLICY = "leaf-return-u32-v2"
BUILD_PROFILE = "msvc-x64-closed-v1"


class GateError(ValueError):
    pass


def sha(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def number(value) -> int:
    return int(value, 0) if isinstance(value, str) else int(value)


def identity(path: Path) -> dict:
    data = path.read_bytes()
    return {"path": str(path.resolve()), "bytes": len(data), "sha256": sha(data)}


class Image:
    def __init__(self, data: bytes):
        self.data = data
        self.sections = []
        self.exports = {}
        self.symbol_sizes = {}
        self.unwind = {}
        self.relocations = []
        self.relocation_unknowns = []
        self.imports = []
        self.delay_imports = []
        self.clues = {}
        if data[:2] == b"MZ":
            self._pe()
        elif data[:4] == b"\x7fELF":
            self._elf()
        else:
            raise GateError("Expected PE32+/AMD64 or ELF64/AArch64")

    def span(self, offset: int, size: int) -> bytes:
        if offset < 0 or size < 0 or offset + size > len(self.data):
            raise GateError("Artifact range is outside the file")
        return self.data[offset:offset + size]

    def unpack(self, fmt, offset):
        return struct.unpack("<" + fmt, self.span(offset, struct.calcsize("<" + fmt)))

    def offset(self, va: int, size: int = 1, executable=False) -> int:
        matches = [s for s in self.sections if s["va"] <= va and va + size <= s["va"] + s["file_size"]]
        if len(matches) != 1 or (executable and not matches[0]["exec"]):
            raise GateError("Range must lie in exactly one file-backed executable section" if executable else "Unmapped or ambiguous range")
        return matches[0]["offset"] + va - matches[0]["va"]

    def cstring(self, offset: int) -> str:
        end = self.data.find(b"\0", offset, min(offset + 4096, len(self.data)))
        if end < 0:
            raise GateError("Unterminated artifact string")
        return self.span(offset, end - offset).decode("utf-8", errors="strict")

    def _pe(self):
        pe = self.unpack("I", 60)[0]
        if self.span(pe, 4) != b"PE\0\0":
            raise GateError("Invalid PE signature")
        machine, count, timestamp, symptr, symbols, optional_size, flags = self.unpack("HHIIIHH", pe + 4)
        opt = pe + 24
        if machine != 0x8664 or self.unpack("H", opt)[0] != 0x20B or optional_size < 112:
            raise GateError("Only PE32+/AMD64 is supported")
        self.kind, self.arch = "pe", "amd64"
        self.base = self.unpack("Q", opt + 24)[0]
        n = self.unpack("I", opt + 108)[0]
        if n > (optional_size - 112) // 8:
            raise GateError("PE directories exceed optional header")
        directories = [self.unpack("II", opt + 112 + 8 * i) for i in range(n)]
        for i in range(count):
            pos = opt + optional_size + 40 * i
            vs, rva, raw_size, raw = self.unpack("IIII", pos + 8)
            characteristics = self.unpack("I", pos + 36)[0]
            self.span(raw, raw_size)
            self.sections.append({"name": self.span(pos, 8).split(b"\0")[0].decode("ascii"), "va": self.base + rva,
                                  "offset": raw, "file_size": min(vs or raw_size, raw_size), "exec": bool(characteristics & 0x20000000)})
        self.clues = {"linkerVersion": f"{self.data[opt + 2]}.{self.data[opt + 3]}", "coffTimestamp": timestamp,
                      "coffSymbolCount": symbols, "richHeader": self._rich(pe),
                      "limit": "Header/linker metadata does not recover exact compiler flags or a per-function compiler."}
        # Library names only: used to close the compiler's local DLL dependencies.
        for index, stride in ((1, 20), (13, 32)):
            if len(directories) <= index or not directories[index][0]:
                continue
            rva, length = directories[index]
            off = self.offset(self.base + rva, length)
            terminated = False
            for pos in range(off, off + length - stride + 1, stride):
                row = self.unpack("I" * (stride // 4), pos)
                if not any(row):
                    terminated = True
                    break
                name_rva = row[3] if index == 1 else row[1]
                if index == 13:
                    if row[0] not in (0, 1):
                        raise GateError("Unsupported delay-import attributes")
                    if not row[0]:
                        name_rva -= self.base
                name = self.cstring(self.offset(self.base + name_rva)).lower()
                self.imports.append(name)
                if index == 13:
                    self.delay_imports.append(name)
            if not terminated:
                raise GateError("Unterminated PE import directory")
        if directories and directories[0][0]:
            rva, length = directories[0]
            off = self.offset(self.base + rva, 40)
            _, _, _, _, _, ordinal, funcs, names, addresses, namelist, ordinals = self.unpack("IIHHIIIIIII", off)
            if funcs > 1000000 or names > funcs:
                raise GateError("Invalid PE export counts")
            for i in range(names):
                nrva = self.unpack("I", self.offset(self.base + namelist + 4 * i, 4))[0]
                index = self.unpack("H", self.offset(self.base + ordinals + 2 * i, 2))[0]
                if index >= funcs:
                    raise GateError("Export ordinal outside table")
                target = self.unpack("I", self.offset(self.base + addresses + 4 * index, 4))[0]
                name = self.cstring(self.offset(self.base + nrva))
                if not rva <= target < rva + length:  # forwarded exports have no local body
                    self.exports[name] = self.base + target
        if len(directories) > 3 and directories[3][0]:
            rva, length = directories[3]
            if length % 12:
                raise GateError("Malformed PE runtime function directory")
            off = self.offset(self.base + rva, length)
            for pos in range(off, off + length, 12):
                start, end, _ = self.unpack("III", pos)
                if end <= start:
                    raise GateError("Invalid runtime function bounds")
                self.unwind[self.base + start] = end - start
        if len(directories) > 5 and directories[5][0]:
            rva, length = directories[5]
            off = self.offset(self.base + rva, length)
            end = off + length
            while off < end:
                page, size = self.unpack("II", off)
                if size < 8 or size % 2 or off + size > end:
                    raise GateError("Malformed PE base relocations")
                for pos in range(off + 8, off + size, 2):
                    raw = self.unpack("H", pos)[0]
                    kind, rel = raw >> 12, raw & 4095
                    if kind == 0:
                        continue
                    width = {3: 4, 10: 8}.get(kind)
                    if width is None:
                        self.relocation_unknowns.append(kind)
                    else:
                        self.relocations.append((self.base + page + rel, width))
                off += size

    def _rich(self, pe):
        rich = self.data.find(b"Rich", 0, pe)
        if rich < 0 or rich + 8 > pe:
            return {"present": False}
        key = self.unpack("I", rich + 4)[0]
        start = None
        for pos in range(rich - 4, 63, -4):
            if self.unpack("I", pos)[0] ^ key == 0x536E6144:
                start = pos
                break
        if start is None or (rich - start - 16) % 8:
            return {"present": True, "decoded": False}
        entries = []
        for pos in range(start + 16, rich, 8):
            comp, count = self.unpack("II", pos)
            comp ^= key
            entries.append({"productId": comp >> 16, "build": comp & 65535, "count": count ^ key})
        return {"present": True, "decoded": True, "entries": entries, "sha256": sha(self.span(start, rich + 8 - start))}

    def _elf(self):
        if self.span(4, 3) != b"\x02\x01\x01" or self.unpack("H", 18)[0] != 183:
            raise GateError("Only ELF64 little-endian AArch64 is supported")
        self.kind, self.arch, self.base = "elf", "arm64", 0
        shoff = self.unpack("Q", 40)[0]
        entsize, count, names_index = self.unpack("HHH", 58)
        if not count or entsize != 64 or names_index >= count:
            raise GateError("ELF section inventory required; extended/absent tables unsupported")
        sections = [self.unpack("IIQQQQIIQQ", shoff + i * 64) for i in range(count)]
        strings = sections[names_index]
        for s in sections:
            name, kind, flags, va, offset, size, link, info, align, stride = s
            label = self.cstring(strings[4] + name)
            if kind != 8 and size:
                self.span(offset, size)
                if flags & 2:
                    self.sections.append({"name": label, "va": va, "offset": offset, "file_size": size, "exec": bool(flags & 4)})
            if label == ".comment":
                self.clues["commentStrings"] = [x.decode("utf-8", errors="replace") for x in self.span(offset, size).split(b"\0") if x]
            if kind in (2, 11):
                if stride != 24 or size % 24 or link >= count:
                    raise GateError("Malformed ELF symbol table")
                strtab = sections[link]
                for pos in range(offset, offset + size, 24):
                    nm, sinfo, other, index, address, length = self.unpack("IBBHQQ", pos)
                    if index and sinfo & 15 == 2:
                        label = self.cstring(strtab[4] + nm)
                        if label:
                            self.exports[label] = address
                        if length:
                            self.symbol_sizes[address] = length
            if kind in (4, 9):
                wanted = 24 if kind == 4 else 16
                if stride != wanted or size % stride:
                    raise GateError("Malformed ELF relocation table")
                for pos in range(offset, offset + size, stride):
                    address, info = self.unpack("QQ", pos)
                    relkind = info & 0xFFFFFFFF
                    if relkind == 0:
                        continue
                    width = {257: 8, 258: 4, 259: 2, 260: 8, 261: 4, 262: 2, 1025: 8, 1026: 8, 1027: 8, 1032: 8}.get(relkind)
                    if width is None:
                        self.relocation_unknowns.append(relkind)
                    else:
                        self.relocations.append((address, width))

    def function(self, spec: dict) -> dict:
        if "export" in spec:
            if spec["export"] not in self.exports:
                raise GateError(f"Missing local function symbol/export: {spec['export']}")
            address = self.exports[spec["export"]]
        elif "rva" in spec and self.kind == "pe":
            address = self.base + number(spec["rva"])
        elif "va" in spec:
            address = number(spec["va"])
        else:
            raise GateError("Function needs an export, PE RVA or explicit VA")
        boundary = spec.get("boundary")
        if boundary in ("unwind", "symbol"):
            raise GateError("Unsupported acceptance boundary: unwind/symbol size does not verify decoded PC-relative targets or COFF relocations; use a complete supported leaf grammar")
        elif boundary == "leaf-return-u32":
            ranges = self.unwind if self.kind == "pe" else self.symbol_sizes
            if any(start < address < start + length for start, length in ranges.items()):
                raise GateError("Requested leaf starts inside a known function extent; a return suffix is not a complete function")
            # A recognizable instruction sequence proves neither its entry point
            # nor its ownership. PE named exports/runtime entries, or nonzero ELF
            # STT_FUNC sizes, supply independent start anchors. Zero-sized ELF
            # symbols and arbitrary caller-supplied RVAs/VAs cannot supply one.
            anchored = address in ranges or (self.kind == "pe" and address in self.exports.values())
            if not anchored:
                raise GateError("Leaf entry has no trusted start anchor: require a PE export/unwind entry or nonzero-sized ELF function symbol")
            entry_anchor = ("pe-export" if address in self.exports.values() else "pe-unwind") if self.kind == "pe" else "elf-function-symbol"
            off = self.offset(address, 1, executable=True)
            if self.arch == "amd64" and self.span(off, 1) == b"\xB8" and self.span(off + 5, 1) == b"\xC3":
                size = 6
            elif self.arch == "amd64" and self.span(off, 3) == b"\x31\xC0\xC3":
                size = 3
            elif self.arch == "arm64" and self.unpack("I", off)[0] & 0xFFE0001F == 0x52800000 and self.unpack("I", off + 4)[0] == 0xD65F03C0:
                size = 8
            else:
                raise GateError("Leaf body does not match the complete supported return-u32 instruction grammar")
            known_size = self.unwind.get(address) if self.kind == "pe" else self.symbol_sizes.get(address)
            if known_size is not None and known_size != size:
                raise GateError("Leaf grammar disagrees with declared native symbol/unwind extent")
        else:
            raise GateError("Unknown/unproven function size: acceptance requires the complete supported leaf-return-u32 grammar")
        if "size" in spec and number(spec["size"]) != size:
            raise GateError("Requested size disagrees with proven function range")
        off = self.offset(address, size, executable=True)
        if self.relocation_unknowns:
            raise GateError(f"Unresolved relocation kinds: {sorted(set(self.relocation_unknowns))}")
        if any(start < address + size and address < start + width for start, width in self.relocations):
            raise GateError("Function intersects a relocation fixup; strict gate does not mask or normalize it")
        data = self.span(off, size)
        return {"va": hex(address), "rva": hex(address - self.base), "fileOffset": off,
                "size": size, "boundary": boundary, "entryAnchor": entry_anchor, "sha256": sha(data), "hex": data.hex()}


# This is a fixed, target-specific comparison. Arbitrary internal RVAs never
# become valid input to Image.function(), even on the approved Steam build.
ACTIVATION_POLICY = "activation-pair-x64-v1"
ACTIVATION_TARGET = "steam-27397970"
ACTIVATION_SHA256 = "08a49181719b3596b819a22644338b0fcb364ad940ea9d8a2aaaff84b040ee1a"
ACTIVATION_BYTES = 22576640
ACTIVATION_PAIRS = 0x11C2DB0
ACTIVATION_PAIR_COUNT = 0x1933
# Comparison names are inferred. Each row gives one independently checked
# CID, pointer field within the 24-byte record, entry RVA and complete size.
ACTIVATION_CHECKS = {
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


def activation_manifest() -> list[dict]:
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": ACTIVATION_POLICY},
         "rebuilt": {"export": name, "boundary": ACTIVATION_POLICY}}
        for name, (_, _, rva, size) in ACTIVATION_CHECKS.items()
    ]


def recipe_policy(recipe: dict) -> str:
    functions = recipe.get("functions")
    if not isinstance(functions, list) or not functions:
        raise GateError("Missing function list")
    for item in functions:
        if not isinstance(item, dict) or not all(isinstance(item.get(side), dict) for side in ("original", "rebuilt")):
            raise GateError("Expected paired function specifications")
    sides = [item[side].get("boundary") for item in functions for side in ("original", "rebuilt")]
    for policy, proof in REVIEWED_LEAVES.items():
        if policy in sides:
            require(recipe.get("target") == ACTIVATION_TARGET and functions == reviewed_leaf_manifest(policy)
                    and type(functions[0]["original"]["size"]) is int and recipe.get("inputs") == proof["inputs"],
                    "Expected the reviewed Steam leaf and its exact header")
            return policy
    if all(side == "leaf-return-u32" for side in sides):
        return ACCEPTANCE_POLICY
    for policy, manifest, source in ((CHAIN_POLICY, chain_manifest, CHAIN_SOURCE),
                                     (COLUMN_POLICY, column_manifest, COLUMN_SOURCE),
                                     (COLUMN_HELPER_POLICY, column_helper_manifest, COLUMN_HELPER_SOURCE),
                                     (SCORE_COMPLEMENT_POLICY, score_complement_manifest, SCORE_COMPLEMENT_SOURCE),
                                     (SKILL_RANGE_POLICY, skill_range_manifest, SKILL_RANGE_SOURCE),
                                     (TUNER_MODE_POLICY, tuner_mode_manifest, TUNER_MODE_SOURCE)):
        if policy in sides:
            if (recipe.get("target") != ACTIVATION_TARGET or functions != manifest()
                    or recipe.get("inputs") != [source] or type(functions[0]["original"]["size"]) is not int):
                raise GateError("Expected the reviewed single predicate for Steam 27397970")
            return policy
    if TUNER_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != tuner_manifest()
                or recipe.get("inputs") != [TUNER_SOURCE]
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the complete Steam 27397970 tuner scope")
        return TUNER_POLICY
    if CARD_SEARCH_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != card_search_manifest()
                or recipe.get("inputs") != [CARD_SEARCH_SOURCE]
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the complete Steam 27397970 card_search scope")
        return CARD_SEARCH_POLICY
    if OPTION_SEVENTH_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != option_seventh_manifest()
                or recipe.get("inputs") != [OPTION_SEVENTH_SOURCE]
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the complete option pair for Steam 27397970")
        return OPTION_SEVENTH_POLICY
    if POSITION_SCORE_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != position_score_manifest()
                or recipe.get("inputs") != [POSITION_SCORE_SOURCE]
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the complete position score for Steam 27397970")
        return POSITION_SCORE_POLICY
    if RECURSIVE_FILTER_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != recursive_filter_manifest()
                or recipe.get("inputs") != [RECURSIVE_FILTER_SOURCE]
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the complete recursive filter pair for Steam 27397970")
        return RECURSIVE_FILTER_POLICY
    if SIDE_POSITION_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != side_position_manifest()
                or recipe.get("inputs") != SIDE_POSITION_INPUTS
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the complete side position pair for Steam 27397970")
        return SIDE_POSITION_POLICY
    if OPTION_VALUE_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != option_value_manifest()
                or recipe.get("inputs") != OPTION_VALUE_INPUTS
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the complete option value for Steam 27397970")
        return OPTION_VALUE_POLICY
    if OPTION_LINKED_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != option_linked_manifest()
                or recipe.get("inputs") != OPTION_LINKED_INPUTS
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the complete linked option for Steam 27397970")
        return OPTION_LINKED_POLICY
    if MASK_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != mask_manifest()
                or recipe.get("inputs") != [MASK_SOURCE]
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the three reviewed Steam mask queries")
        return MASK_POLICY
    if PROPERTY_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != property_manifest()
                or recipe.get("inputs") != PROPERTY_INPUTS
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the three reviewed Steam property readers")
        return PROPERTY_POLICY
    if FLAG_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != flag_manifest()
                or recipe.get("inputs") != FLAG_INPUTS
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the four reviewed Steam flag classifiers")
        return FLAG_POLICY
    if FLAG_INDEX_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != flag_index_manifest()
                or recipe.get("inputs") != FLAG_INDEX_INPUTS
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the indexed Steam flag classifier")
        return FLAG_INDEX_POLICY
    if GROUP_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != group_manifest()
                or recipe.get("inputs") != GROUP_INPUTS
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the two reviewed Steam group readers")
        return GROUP_POLICY
    if FIELD_ID_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != field_id_manifest()
                or recipe.get("inputs") != [FIELD_ID_SOURCE]
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the complete field ID pair for Steam 27397970")
        return FIELD_ID_POLICY
    if SELECTION_KEY_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != selection_key_manifest()
                or recipe.get("inputs") != SELECTION_KEY_INPUTS
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the complete reviewed selection key pair for Steam 27397970")
        return SELECTION_KEY_POLICY
    if CONTEXT_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != context_manifest()
                or recipe.get("inputs") != CONTEXT_INPUTS
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the complete reviewed context manifest for Steam 27397970")
        return CONTEXT_POLICY
    if SELECTION_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != selection_manifest()
                or recipe.get("inputs") != SELECTION_INPUTS
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the complete reviewed selection manifest for Steam 27397970")
        return SELECTION_POLICY
    if REGISTRY_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != registry_manifest()
                or recipe.get("inputs") != REGISTRY_INPUTS
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the complete reviewed registry manifest for Steam 27397970")
        return REGISTRY_POLICY
    if POSITION_POLICY in sides:
        if (recipe.get("target") != ACTIVATION_TARGET or functions != position_manifest()
                or recipe.get("inputs") != [POSITION_SOURCE]
                or any(type(item["original"]["size"]) is not int for item in functions)):
            raise GateError("Expected the complete reviewed position manifest for Steam 27397970")
        return POSITION_POLICY
    if (recipe.get("target") != ACTIVATION_TARGET or functions != activation_manifest()
            or any(type(item["original"]["size"]) is not int for item in functions)):
        raise GateError("Expected the complete reviewed activation manifest for Steam 27397970")
    return ACTIVATION_POLICY


def require(ok, message):
    if not ok:
        raise GateError(message)


def check_activation_flow(code: bytes):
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

    check_leaf_edges(edges)


def check_leaf_edges(edges):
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


def check_activation_image(image):
    require((image.kind, image.arch) == ("pe", "amd64"), "Expected AMD64 PE")
    require(not image.relocation_unknowns, "Unknown relocation")
    sections = [s for s in image.sections if s["file_size"]]
    for i, section in enumerate(sections):
        for other in sections[:i]:
            for key in ("va", "offset"):
                require(section[key] + section["file_size"] <= other[key]
                        or other[key] + other["file_size"] <= section[key], "PE section overlap")
    opt = image.unpack("I", 60)[0] + 24
    require(image.unpack("I", opt + 108)[0] == 16, "Directory count")
    rva, length = image.unpack("II", opt + 112)
    require(rva and length >= 40, "Missing exports")
    p = image.offset(image.base + rva, length)
    count, named, table, _, ordinals = image.unpack("IIIII", p + 20)
    require(count == named == len(image.exports), "Anonymous, duplicate or forwarded export")
    slots = image.unpack(f"{count}I", image.offset(image.base + table, 4 * count))
    indexes = image.unpack(f"{count}H", image.offset(image.base + ordinals, 2 * count))
    require(sorted(indexes) == list(range(count)) and len(set(slots)) == count and all(slots),
            "Alias or invalid ordinal")
    pdata, size = image.unpack("II", opt + 112 + 8 * 3)
    require(bool(pdata) == bool(size) and size == len(image.unwind) * 12, "Unwind directory")


def read_activation_slot(image, start, size, *, original, flow=check_activation_flow, preceding=None):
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
    if preceding is not None and flow is check_context_flow:
        require(not original and preceding in CONTEXT_JOINS and CONTEXT_CHECKS[preceding][1] == 16
                and image.exports.get(preceding) == start - 16
                and image.exports.get(CONTEXT_JOINS[preceding]) == start, "Invalid adjacent context export")
        prior = image.offset(start - 16, 16, executable=True)
        flow(image.span(prior, 16))
    elif preceding is not None:
        # Only the checked selection export whose 16-byte body ends at this
        # exact address may replace a preceding padding byte in a linked DLL.
        require(not original and flow is check_selection_flow and preceding in SELECTION_CHECKS
                and SELECTION_CHECKS[preceding][1] == 16 and image.exports.get(preceding) == start - 16
                and start in image.exports.values(), "Invalid adjacent selection export")
        prior = image.offset(start - 16, 16, executable=True)
        flow(image.span(prior, 16))
    elif original or start != section["va"]:
        before = image.offset(start - 1, 1, executable=True)
        require(image.span(before, 1) == bytes([0xCC]), "Missing preceding padding")
    offset = image.offset(start, limit - start, executable=True)
    require(image.span(offset + size, limit - end) == bytes([0xCC]) * (limit - end), "Unexpected tail")
    result = image.span(offset, size)
    flow(result)
    return result


def activation_entries(image):
    """Resolve the observed sorted pair table on this one target."""
    table = image.offset(image.base + ACTIVATION_PAIRS, ACTIVATION_PAIR_COUNT * 24)
    require(not any(s["exec"] and s["va"] <= image.base + ACTIVATION_PAIRS < s["va"] + s["file_size"]
                    for s in image.sections), "Executable callback table")
    relocations = set(image.relocations)
    require(len(relocations) == len(image.relocations), "Repeated relocation")
    by_cid = {}
    pointers = set()
    previous = -1
    for index in range(ACTIVATION_PAIR_COUNT):
        cid, left, right = image.unpack("QQQ", table + 24 * index)
        require(previous <= cid <= 65535, "Invalid pair keys")
        previous = cid
        pointers.update((left, right))
        by_cid.setdefault(cid, []).append((image.base + ACTIVATION_PAIRS + index * 24, left, right))
    result = {}
    for name, (cid, field, rva, size) in ACTIVATION_CHECKS.items():
        address = image.base + rva
        owners = [row for row in by_cid.get(cid, ()) if row[field // 8] == address]
        require(len(owners) == 1 and (owners[0][0] + field, 8) in relocations, f"Missing DIR64 owner for {name}")
        limit = (address + size + 15) & ~15
        require(not any(address < p < limit for p in pointers), "Interior pair reference")
        require(address not in result.values(), "Repeated callback")
        result[name] = address
    return result


def read_activation_object(raw: bytes):
    """Read the compiler's individual unrelocated COFF code sections."""
    def unpack(fmt, offset):
        require(0 <= offset <= len(raw) - struct.calcsize("<" + fmt), "Truncated COFF")
        return struct.unpack_from("<" + fmt, raw, offset)

    machine, count, _, symbols, num, opt, _ = unpack("HHIIIHH", 0)
    require(machine == 0x8664 and opt == 0 and symbols >= 20 + 40 * count, "COFF header")
    names = symbols + 18 * num
    length = unpack("I", names)[0]
    require(length >= 4 and names + length == len(raw), "COFF string extent")
    sections = {}
    intervals = []
    for index in range(count):
        name, _, _, size, start, _, _, fixups, _, flags = unpack("8sIIIIIIHHI", 20 + index * 40)
        if size:
            require(20 + 40 * count <= start < start + size <= symbols, "COFF section bounds")
            require(not any(a < start + size and start < b for a, b in intervals), "COFF overlap")
            intervals.append((start, start + size))
        if flags & 0x20000000:
            require(name == b".text$mn" and not fixups and not flags & 0x01000000, "Code section or relocation")
            require(size and (flags & 0xE0000020) == 0x60000020, "COFF code flags")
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
    require(i == num and not sections and set(output) == set(ACTIVATION_CHECKS), "Unexpected COFF function set")
    return output


def activation_body(image, start, size, *, original):
    raw = read_activation_slot(image, start, size, original=original)
    return {"va": hex(start), "rva": hex(start - image.base),
            "fileOffset": image.offset(start, size, executable=True),
            "size": size, "boundary": ACTIVATION_POLICY,
            "entryAnchor": "pe-activation-pair" if original else "pe-export",
            "sha256": sha(raw), "hex": raw.hex()}


def activation_originals(image: Image) -> dict:
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256,
            "Steam target identity")
    check_activation_image(image)
    entries = activation_entries(image)
    return {name: activation_body(image, entries[name], size, original=True)
            for name, (_, _, _, size) in ACTIVATION_CHECKS.items()}


def compare_activation(originals: dict, rebuilt: Image, obj: bytes) -> list[dict]:
    """The one complete object and linked DLL must contain exactly the same bodies."""
    check_activation_image(rebuilt)
    require(set(rebuilt.exports) == set(ACTIVATION_CHECKS), "Unexpected activation exports")
    bodies = read_activation_object(obj)
    results = []
    for name, (_, _, _, size) in ACTIVATION_CHECKS.items():
        right = activation_body(rebuilt, rebuilt.exports[name], size, original=False)
        require(len(bodies[name]) == size and bodies[name].hex() == right["hex"],
                f"COFF/linked comparison differs for {name}")
        results.append(comparison_result(name, originals[name], right))
    return results


POSITION_POLICY = "position-table-x64-v1"
POSITION_SOURCE = "Source/steam_27397970/position_predicates.cpp"
POSITION_TABLE = 0x1177F40
POSITION_COUNT = 59
# Inferred comparison name -> (zero-based pointer index, original RVA, size).
POSITIONS = {
    "signedPositionAtMostFour": (22, 0x2A8210, 9),
    "positionFiveOrSix": (23, 0x2A8220, 12),
    "positionTwelve": (25, 0x2A8230, 9),
}


def position_entries(image: Image):
    """Check all base relocations, including references outside the table."""
    table = image.base + POSITION_TABLE
    end = table + 8 * POSITION_COUNT
    image.offset(table, end - table)
    require(not any(s["exec"] and s["va"] <= table < s["va"] + s["file_size"]
                    for s in image.sections), "Executable position table")
    sites = {va for va, width in image.relocations if width == 8}
    require(len(sites) == len(image.relocations), "Repeated or non-DIR64 relocation")
    require({va for va in sites if table - 8 <= va <= end} == set(range(table, end, 8)),
            "Position table extent or relocation")
    expected = {image.base + rva: table + index * 8 for index, rva, _ in POSITIONS.values()}
    require(len(expected) == len(POSITIONS) and len(set(expected.values())) == len(POSITIONS),
            "Repeated position or owner")
    found = {}
    for site in sites:
        pointer, = image.unpack("Q", image.offset(site, 8))
        if table <= site < end:
            image.offset(pointer, 1, executable=True)
        if (pointer & ~15) in expected:
            require(pointer in expected and site == expected[pointer], "Interior or aliased reference")
            found[pointer] = site
    require(found == expected, "Missing position owner")


def check_position_flow(code: bytes):
    """Straight-line comparison from EDX. No branches, stack or memory access."""
    require(len(code) in (9, 12), "Unexpected position body size")
    require(code[0] == 0x33 and code[1] == 0xC0, "Expected zeroed EAX")
    # Optional 32-bit index adjustment, LEA with RDX base and disp8 into ECX.
    offset = 2
    if len(code) == 12:
        require(code[2] == 0x8D and code[3] == 0x4A, "Unsupported index adjustment")
        offset += 3
    # Compare that register with a sign-extended immediate. No RIP/stack operands.
    register = 1 if offset == 5 else 2
    require(code[offset] == 0x83 and code[offset + 1] == 0xF8 + register, "Expected register CMP")
    require(code[-4] == 0x0F and code[-3] in (0x94, 0x96, 0x9E) and code[-2] == 0xC0,
            "Expected equality, unsigned <= or signed <= into AL")
    require(code[-1] == 0xC3, "Missing terminal return")


def read_position_slot(image: Image, start: int, size: int, *, original: bool):
    require(start % 16 == 0 and size in (9, 12), "Invalid position slot")
    end = start + 16
    off = image.offset(start, size, executable=True)
    text = next(s for s in image.sections if s["va"] <= start < s["va"] + s["file_size"])
    if not original and start + size == text["va"] + text["file_size"]:
        end = start + size
    image.offset(start, end - start, executable=True)
    require(not any(a < end and start < a + w for a, w in image.unwind.items()), "Unwind overlap")
    require(not any(a < end and start < a + w for a, w in image.relocations), "Relocation overlap")
    exports = [a for a in image.exports.values() if start <= a < end]
    require(exports == ([] if original else [start]), "Competing position entry")
    if original or start != text["va"]:
        require(image.unpack("B", image.offset(start - 1, 1, executable=True))[0] == 0xCC,
                "Missing preceding padding")
    require(all(b == 0xCC for b in image.span(off + size, end - start - size)), "Unexpected tail")
    code = image.span(off, size)
    check_position_flow(code)
    return code


def read_predicate_object(raw: bytes, functions):
    """Read the fixed MSVC /O2 layout with one unrelocated COMDAT per function."""
    def unpack(fmt, offset):
        require(0 <= offset <= len(raw) - struct.calcsize("<" + fmt), "Short COFF input")
        return struct.unpack_from("<" + fmt, raw, offset)

    machine, count, _, symbols, num, opt, flags = unpack("HHIIIHH", 0)
    require(machine == 0x8664 and opt == flags == 0 and count == len(functions) + 3, "COFF header")
    strings = symbols + 18 * num
    length, = unpack("I", strings)
    require(length >= 4 and strings + length == len(raw), "COFF string extent")
    cursor = 20 + 40 * count
    sections = {}
    layout = [(b".drectve", 0x100A00), (b".debug$S", 0x42100040)]
    layout += [(b".text$mn", 0x60501020)] * len(functions)
    layout.append((b".chks64", 0xA00))
    for i, (name, expected) in enumerate(layout):
        label, vs, va, size, off, reloc, line, fixes, lines, flags = unpack("8sIIIIIIHHI", 20 + i * 40)
        require(label.rstrip(b"\0") == name and flags == expected and not any((vs, va, reloc, line, fixes, lines)),
                "Unsupported COFF section or fixup")
        require(size > 0 and off == cursor and off + size <= symbols, "COFF section extent")
        cursor += size
        data = raw[off:cursor]
        if name == b".drectve":
            wanted = ["/EXPORT:" + key for key in functions]
            require(sorted(data.decode("ascii").split()) == sorted(wanted), "Unexpected linker directives")
        sections[i + 1] = (name, data)
    require(cursor == symbols, "COFF section gap")
    result, defined = {}, set()
    index = 0
    while index < num:
        at = symbols + 18 * index
        name, value, section, kind, storage, aux = unpack("8sIhHBB", at)
        index += 1 + aux
        if section == -1:
            require(storage == 3 and kind == aux == 0, "Unexpected absolute symbol")
            continue
        require(section in sections and value == 0, "Invalid COFF section or offset")
        label, data = sections[section]
        if storage == 3:
            require(aux == 1 and not kind and section not in defined and name.rstrip(b"\0") == label,
                    "Unexpected section symbol")
            n, fixups, lines, _, parent, selection, reserved, high = unpack("IHHIhBBH", at + 18)
            require(n == len(data) and not any((fixups, lines, parent, reserved, high))
                    and selection == int(label == b".text$mn"), "Invalid auxiliary section definition")
            defined.add(section)
            continue
        require(kind == 32 and storage == 2 and not aux and label == b".text$mn", "Unexpected COFF symbol")
        if name[:4] == bytes(4):
            offset, = struct.unpack_from("<I", name, 4)
            stop = raw.find(b"\0", strings + offset)
            require(offset >= 4 and stop > strings + offset, "Invalid symbol name")
            name = raw[strings + offset:stop]
        symbol = name.rstrip(b"\0").decode("ascii")
        require(symbol not in result and section not in result.values(), "COFF alias")
        result[symbol] = section
    require(index == num and defined == set(sections) and set(result) == set(functions),
            "Incomplete COFF function or section set")
    return {name: sections[section][1] for name, section in result.items()}


def read_position_object(raw: bytes):
    return read_predicate_object(raw, POSITIONS)


def position_manifest() -> list[dict]:
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": POSITION_POLICY},
         "rebuilt": {"export": name, "boundary": POSITION_POLICY}}
        for name, (_, rva, size) in POSITIONS.items()
    ]


def position_body(image: Image, start: int, size: int, *, original: bool):
    code = read_position_slot(image, start, size, original=original)
    return {"va": hex(start), "rva": hex(start - image.base),
            "fileOffset": image.offset(start, size, executable=True),
            "size": size, "boundary": POSITION_POLICY,
            "entryAnchor": "pe-position-table" if original else "pe-export",
            "sha256": sha(code), "hex": code.hex()}


def position_originals(image: Image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam target identity")
    check_activation_image(image)
    position_entries(image)
    return {name: position_body(image, image.base + rva, size, original=True)
            for name, (_, rva, size) in POSITIONS.items()}


def check_linked_predicates(output: Image):
    check_activation_image(output)
    require(not (output.relocations or output.unwind or output.imports), "Unexpected linked metadata")
    opt = output.unpack("I", 60)[0] + 24
    require(output.unpack("I", opt + 16) == (0,), "Unexpected DLL entry point")
    for index in range(1, 16):
        if index != 6:  # MSVC may emit a debug directory.
            require(output.unpack("II", opt + 112 + index * 8) == (0, 0), "Unsupported linked directory")


def compare_positions(originals: dict, output: Image, obj: bytes) -> list[dict]:
    check_linked_predicates(output)
    require(set(output.exports) == set(POSITIONS), "Wrong linked function set")
    text = [s for s in output.sections if s["exec"]]
    require(len(text) == 1 and sorted(output.exports.values()) ==
            [text[0]["va"] + 16 * i for i in range(len(POSITIONS))], "Unexpected linked layout")
    require(max(output.exports[k] + size for k, (_, _, size) in POSITIONS.items()) ==
            text[0]["va"] + text[0]["file_size"], "Unexpected linked extent")
    bodies = read_position_object(obj)
    results = []
    for name, (_, _, size) in POSITIONS.items():
        right = position_body(output, output.exports[name], size, original=False)
        require(bodies[name].hex() == right["hex"], f"Object and linked bytes disagree for {name}")
        results.append(comparison_result(name, originals[name], right))
    return results


REGISTRY_POLICY = "registry-condition-x64-v1"
REGISTRY_SOURCE = "Source/steam_27397970/registry_conditions.cpp"
REGISTRY_INPUTS = [REGISTRY_SOURCE, "include/duel_activation.h"]
# Table type -> (first row RVA, total rows, first searchable index).
REGISTRY_TABLES = {
    0: (0x132C620, 4982, 4),
    1: (0x12A9A50, 5383, 0),
    3: (0x1259940, 6832, 0),  # primary only
}
# Name -> (table type, row index, entry RVA, complete body length).
REGISTRY_CHECKS = {
    "event32SamePlayer":      (0,  199, 0xDBC050, 31),
    "positionAtMostFour":     (3, 2955, 0xDFE7C0, 11),
    "event22MainPosition":    (1, 3325, 0xDF9930, 28),
    "event12OpponentFlags":   (0,  130, 0xDB9A20, 58),
    "event27OpposingPlayers": (0,  739, 0x737720, 59),
}


def registry_manifest() -> list[dict]:
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": REGISTRY_POLICY},
         "rebuilt": {"export": name, "boundary": REGISTRY_POLICY}}
        for name, (_, _, rva, size) in REGISTRY_CHECKS.items()
    ]


def registry_entries(image: Image):
    """Resolve the single +24 owner and exclude aliases across all relocation sites."""
    tables = {}
    for kind, (rva, count, first) in REGISTRY_TABLES.items():
        table = image.base + rva
        offset = image.offset(table, count * 48)
        require(not any(s["exec"] and s["va"] <= table < s["va"] + s["file_size"]
                        for s in image.sections), "Executable registry")
        keys = [image.unpack("H", offset + 48 * i)[0] for i in range(count)]
        require(keys[first:] == sorted(keys[first:]), "Unsorted registry")
        tables[kind] = table, keys, first
    owners, occupied = {}, {}
    for name, (kind, index, rva, size) in REGISTRY_CHECKS.items():
        table, keys, first = tables[kind]
        require(first <= index < len(keys) and keys.count(keys[index]) == 1, "Missing or ambiguous key")
        start = image.base + rva
        image.offset(start, size, executable=True)
        for block in range(start, start + size, 16):
            require(block not in occupied, "Overlapping registry entries")
            occupied[block] = start
        owners[start] = table + 48 * index + 24
    require(len(set(owners.values())) == len(REGISTRY_CHECKS), "Repeated registry owner")
    sites = {va for va, width in image.relocations if width == 8}
    require(len(sites) == len(image.relocations), "Repeated or non-DIR64 relocation")
    found = {}
    for site in sites:
        pointer, = image.unpack("Q", image.offset(site, 8))
        if (pointer & ~15) in occupied:
            require(pointer in owners and site == owners[pointer], "Interior or aliased registry reference")
            found[pointer] = site
    require(found == owners, "Missing +24 registry owner")


def check_registry_flow(code: bytes):
    """Decode only observations from the five leaf predicates.

    All memory reads use the RCX prefix. ModRM forms are restricted to
    register operations or four proven fields. Calls, writes, SIB, stack
    accesses, RIP references and arbitrary prefixes are unsupported.
    """
    require(0 < len(code) <= 59, "Unexpected registry body length")
    edges = {}
    pos = 0

    def byte():
        nonlocal pos
        require(pos < len(code), "Short registry instruction")
        value = code[pos]
        pos += 1
        return value

    while pos < len(code):
        start = pos
        op = byte()
        if op == 0xC3:
            edges[start] = ()
            continue
        if op in (0x72, 0x73, 0x75):  # JB, JAE, JNE
            delta = byte()
            require(delta < 128, "Backward registry branch")
            edges[start] = (pos, pos + delta)
            continue
        if op in (0xB8, 0xBA):  # MOV EAX/EDX, imm32
            pos += 4
        else:
            prefix = op if op in (0x66, 0x41, 0x44) else 0
            if prefix:
                op = byte()
            if op == 0x0F:
                op = 0x0F00 + byte()
            modrm = byte()
            if prefix == 0x66:
                if op == 0x83:
                    require(modrm == 0x79 and byte() in (4, 6), "Expected position or event comparison")
                    pos += 1
                else:
                    require(op == 0x3B and modrm == 0x41 and byte() == 2, "Expected player comparison")
            elif op == 0x0FB7:
                require(prefix in (0, 0x44) and modrm == 0x41 and byte() == 2, "Expected player load")
            elif op == 0x8B and modrm < 0xC0:
                require((prefix, modrm) in {(0, 0x41), (0, 0x49), (0, 0x51), (0x44, 0x41)}
                        and byte() == 48, "Expected event data load")
            elif op == 0x0FBA:
                require((prefix, modrm) in {(0x41, 0xE0), (0, 0xE2)} and byte() < 32, "Invalid bit test")
            elif op in (0x0F94, 0x0F96):
                require(not prefix and modrm == 0xC0, "Expected AL result")
            elif op == 0x81:
                require(not prefix and modrm in (0xE1, 0xF9), "Unsupported immediate operation")
                pos += 4
            elif op in (0x83, 0xC1):
                base = 0xE0 if op == 0x83 else 0xE8  # AND or SHR
                require(not prefix and base <= modrm <= base + 2, "Unsupported mask or shift")
                pos += 1
            else:
                require((prefix, op, modrm) in {
                    (0, 0x33, 0xC0), (0, 0x2B, 0xD0), (0x41, 0x2B, 0xC0),
                    (0, 0x8B, 0xCA), (0x41, 0x8B, 0xC8), (0, 0x3B, 0xCA),
                    (0, 0x3B, 0xC8), (0x44, 0x3B, 0xC2),
                }, "Unsupported registry register operation")
        require(pos <= len(code), "Truncated registry immediate")
        edges[start] = (pos,)

    check_leaf_edges(edges)


def registry_body(image, start, size, *, original):
    raw = read_activation_slot(image, start, size, original=original, flow=check_registry_flow)
    return {"va": hex(start), "rva": hex(start - image.base),
            "fileOffset": image.offset(start, size, executable=True),
            "size": size, "boundary": REGISTRY_POLICY,
            "entryAnchor": "pe-registry-condition" if original else "pe-export",
            "sha256": sha(raw), "hex": raw.hex()}


def registry_originals(image: Image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam target identity")
    check_activation_image(image)
    registry_entries(image)
    return {name: registry_body(image, image.base + rva, size, original=True)
            for name, (_, _, rva, size) in REGISTRY_CHECKS.items()}


def compare_registry(originals: dict, output: Image, obj: bytes) -> list[dict]:
    check_linked_predicates(output)
    require(set(output.exports) == set(REGISTRY_CHECKS), "Wrong registry function set")
    text = [s for s in output.sections if s["exec"]]
    require(len(text) == 1, "Expected one linked code section")
    cursor = text[0]["va"]
    bodies = read_predicate_object(obj, REGISTRY_CHECKS)
    for name in sorted(output.exports, key=output.exports.get):
        require(output.exports[name] == (cursor + 15) & ~15, "Unexpected linked registry layout")
        cursor = output.exports[name] + REGISTRY_CHECKS[name][3]
    require(cursor == text[0]["va"] + text[0]["file_size"], "Unexpected registry extent")
    results = []
    for name, (_, _, _, size) in REGISTRY_CHECKS.items():
        right = registry_body(output, output.exports[name], size, original=False)
        require(bodies[name].hex() == right["hex"], f"Object and linked bytes disagree for {name}")
        results.append(comparison_result(name, originals[name], right))
    return results


# Six activation callbacks. Table rows, field offsets and owner ordinals are fixed.
CONTEXT_POLICY = "activation-context-x64-v1"
CONTEXT_SOURCE = "Source/steam_27397970/activation_contexts.cpp"
CONTEXT_INPUTS = [CONTEXT_SOURCE, "include/duel_activation.h"]
CONTEXT_HEADER_SHA256 = "c8ff6fd19895ab34e9b46e579cd5cddf6adebd887a072d7344b35d2c305b2573"
CONTEXT_CHECKS = {
    "event41SameCard": (0xE0A0C0, 53),
    "word32Count": (0x73A610, 12),
    "word40Present": (0xDDA700, 10),
    "eventSixWithoutOther": (0xDDD340, 16),
    "eventTwoWithoutOther": (0xDF56E0, 16),
    "positionTwo": (0xDDC470, 11),
}
# Table name -> (RVA, rows, stride, digest). The owner records below give
# the callback, table, row, field, duplicate-key ordinal and root registrations.
CONTEXT_TABLES = {
    "pairs": (0x11C2DB0, 6451, 24,
            "3c6c42504e2ab83f227cc54279702f374566c0528dc1b7c8c92595f3652b52a1"),
    "triples": (0x11B2470, 2006, 32,
            "22eb3c1dc61e8fcb3677c03dce765e40fa971d9e4d09fbaa4967b24f68020954"),
    "quad": (0x11E9E20, 291, 40,
            "0afe06152b715dd6254a0b82f36b9f07eaee251216336f9af1f2dcd69d70eff4"),
    "either": (0x11C2060, 142, 24,
            "074186a5c888dbcf351d5525bec2f1f85c39c2d570ddfa857df1f2766682bc90"),
}
CONTEXT_DISPATCH = {
    "pairs": (0x6CCC70, 0x6CCCE0), "triples": (0x6CD060, 0x6CD0E0),
    "quad": (0x6CD220, 0x6CD2B0), "either": (0x6CCD50,),
}
# Three dispatchers are called from another callback row for the same key.
CONTEXT_NESTED = {
    ("quad", 183): ("pairs", 4228, 16),
    ("either", 100): ("triples", 1780, 8),
    ("either", 128): ("quad", 276, 8),
}
CONTEXT_OWNERS = (
    ("event41SameCard", "triples", 79, 8, 0, (0x12EEB50,)),
    ("event41SameCard", "triples", 390, 8, 0, (0x12FD220,)),
    ("event41SameCard", "triples", 600, 8, 1, (0x13061F0,)),
    ("event41SameCard", "triples", 649, 8, 0, (0x1308C20,)),
    ("event41SameCard", "triples", 650, 8, 0, (0x1308C50,)),
    ("event41SameCard", "triples", 651, 8, 0, (0x1308C80,)),
    ("event41SameCard", "triples", 652, 8, 0, (0x1308CB0,)),
    ("event41SameCard", "triples", 653, 8, 0, (0x1308D10,)),
    ("event41SameCard", "triples", 654, 8, 0, (0x1308D40,)),
    ("event41SameCard", "triples", 881, 8, 0, (0x13106C0,)),
    ("event41SameCard", "triples", 1286, 8, 0, (0x131A530,)),
    ("event41SameCard", "triples", 1870, 8, 0, (0x1328AE0,)),
    ("event41SameCard", "triples", 1872, 8, 0, (0x1328B40,)),
    ("event41SameCard", "triples", 1873, 8, 0, (0x1328B70,)),
    ("event41SameCard", "triples", 1875, 8, 0, (0x1328BA0,)),
    ("event41SameCard", "triples", 1876, 8, 0, (0x1328C00,)),
    ("event41SameCard", "triples", 1884, 8, 0, (0x1328ED0,)),
    ("event41SameCard", "quad", 183, 16, 0, (0x1318AF0,)),
    ("event41SameCard", "either", 100, 8, 0, (0x13262C0,)),
    ("event41SameCard", "either", 128, 8, 0, (0x132A2E0,)),
    ("word32Count", "triples", 143, 24, 0, (0x12BB030,)),
    ("word40Present", "triples", 1547, 8, 0, (0x135E5D0, 0x135E600)),
    ("eventSixWithoutOther", "pairs", 4697, 8, 0, (0x131C8A0,)),
    ("eventSixWithoutOther", "triples", 1165, 16, 0, (0x1318640,)),
    ("eventSixWithoutOther", "triples", 1824, 8, 0, (0x1327520, 0x1327550)),
    ("eventTwoWithoutOther", "triples", 455, 8, 0, (0x13001C0,)),
    ("eventTwoWithoutOther", "quad", 140, 24, 0, (0x1312F10,)),
    ("eventTwoWithoutOther", "quad", 282, 16, 0, (0x132AEB0,)),
    ("positionTwo", "quad", 261, 8, 0, (0x12A21E0,)),
)
# Reviewed original code only. These dependencies receive no coverage.
# Each record pins the full body and every constituent unwind span.
CONTEXT_CALLERS = {
    0x5F41A0: ((5963,), "cde4b4c1bec88c97389867b9d8db9bebde14b1e76f711b5ef5db96c7ce5ef333"),
    0x4FEDB0: ((7023,), "178df1289f0188d81e00639d253d35c0bc15b8512aa9b15e48b3b9a137be3a88"),
    0x6CCBB0: ((187,), "2c22082761172f6b57224faf538df34577863cff215a95c93484f9fbf46cc482"),
    0x6CCC70: ((102,), "5cc323f8203f598219151037338b7956f85cb2304663a073662a2f0762dc5113"),
    0x6CCCE0: ((105,), "d9e6d4eefdfc6a0e63ae1e2f7b0242960fc17acd2eadbec21beb2a8f50210fbe"),
    0x6CCFA0: ((188,), "85cf465535a93bacf6c4af64e36705595e76e08048742e409de749b707cc7cd2"),
    0x6CD060: ((118,), "d5f49208a8e7fc61dd69c5c96f625cc10f8f6e0bbe2956a57c85eb54a6e09ef6"),
    0x6CD0E0: ((121,), "e54ef8a6ba897a1878dced7f6e420beda3d0d2f386b3307d23eafeddc80f1724"),
    0x6CD160: ((187,), "257b33df73ddebc0b0920342234681d8e2518774111cb3bfb0087d7feb6e442f"),
    0x6CD220: ((134,), "fa0e1eadb0898e049c933453d86c1db6d1b9882db74cf7d298dbc1fea3dc36a8"),
    0x6CD2B0: ((137,), "2d4d7330196d2a55de87fb81400a6e05cfc6371c67f08011d4d2cf9f89006d6e"),
    0x6CCD50: ((182,), "20ca18f6ed3a4213efe39a50fd19c3d9476af0f3c88759b976954855c7d3f69e"),
    0x6C4550: ((23766,), "fd0a7940baf87163f210bf08a040ae468c2699d467248d1511772e273dd8ca4e"),
    0xE1DFA0: ((143,), "a36d39c41476af072adabdefb900a629eb9a6d437175f6084a5d940604fa955f"),
    0x6CE850: ((261, 133, 190), "6f9b60b68b98132fcbf2259d49ee6cddce845ee80f57ff939d21d1a38d81f3ee"),
}
# Each 16-byte predicate is followed by a separately owned original entry.
# The second successor is an independent leaf without an unwind record.
CONTEXT_NEXT = {
    0xDDD350: (240, True, "65ebb76ad0c0ea88be8bc407add89eadc5a5a91490cc6e8903e41bec4590d5ad",
               (0x11DB540,)),
    0xDF56F0: (43, False, "6f80b505389b6c59a4b6a949d4fc1b49f97f40afd165e9f0e4c2074725972c03",
               (0x11B5DB8, 0x11B5DD8, 0x11B5DF8, 0x11B9740, 0x11CD858, 0x11CF550, 0x11E2A50, 0x13D01D8)),
}
CONTEXT_JOINS = {"eventSixWithoutOther": "eventTwoWithoutOther", "eventTwoWithoutOther": "positionTwo"}


def context_manifest() -> list[dict]:
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": CONTEXT_POLICY},
         "rebuilt": {"export": name, "boundary": CONTEXT_POLICY}}
        for name, (rva, size) in CONTEXT_CHECKS.items()
    ]


def context_callers(image: Image):
    """Pin the complete argument producers, table searches and pointer comparison."""
    def code(rva, size):
        return image.span(image.offset(image.base + rva, size, executable=True), size)

    for rva, (spans, expected) in CONTEXT_CALLERS.items():
        require(sha(code(rva, sum(spans))) == expected, "Changed context caller or argument setup")
        cursor = image.base + rva
        for size in spans:
            require(image.unwind.get(cursor) == size, "Context caller extent")
            cursor += size

    def call(site, target):
        op, delta = struct.unpack("<Bi", code(site, 5))
        require(op == 0xE8 and site + 5 + delta == target, "Wrong context call destination")

    def address(site, register, target):
        rex, op, mode, delta = struct.unpack("<BBBi", code(site, 7))
        require((rex, op, mode) == (0x48, 0x8D, 5 + register * 8) and site + 7 + delta == target,
                "Wrong context address reference")

    for group, lookup in (("pairs", 0x6CCBB0), ("triples", 0x6CCFA0), ("quad", 0x6CD160)):
        first, second = CONTEXT_DISPATCH[group]
        call(first + 26, lookup)
        call(second + 29, lookup)
        address(lookup + 23, 6, CONTEXT_TABLES[group][0])
    # Both first and second paths pass the context in RCX. The first call
    # retains incoming RDX and the second restores it from RBP. The full
    # dispatcher hash above covers the intervening instructions.
    either, = CONTEXT_DISPATCH["either"]
    address(either + 24, 3, CONTEXT_TABLES["either"][0])
    # A separate equality check takes the callback address, not its result.
    address(0xE1E002, 2, CONTEXT_CHECKS["positionTwo"][0])
    call(0xE1E00C, 0x6CE850)
    # The option resolver supplies both arguments to the third row entry.
    call(0x5F5230, 0x4FEDB0)
    call(0x4FEDD4, 0x4FEBF0)
    require(sha(code(0x4FEBF0, 433)) == "8074a01c3c2eb468860ffdf7c84a531856d7d3d1fab851d6264759242ff13448",
            "Changed option word selection")


def context_tables(image: Image, sites: set[int]):
    """Resolve the keyed tables independently of the manifest's owner slots."""
    def table(rva, count, stride, expected):
        start = image.base + rva
        size = count * stride
        require(not any(s["exec"] and s["va"] <= start < s["va"] + s["file_size"]
                        for s in image.sections), "Executable context table")
        raw = image.span(image.offset(start, size), size)
        require(sha(raw) == expected, "Context table identity")
        return raw

    keys = {}
    for group, spec in CONTEXT_TABLES.items():
        rva, count, stride, _ = spec
        data = table(*spec)
        items = [row[0] for row in struct.iter_unpack("<Q" + str(stride - 8) + "x", data)]
        require(0 < items[0] and items[-1] <= 65535 and items == sorted(items), "Context key order")
        for i in range(count):
            for field in range(8, stride, 8):
                require(image.base + rva + stride * i + field in sites, "Missing context table relocation")
        keys[group] = items
    options = table(0x11A1DC0, 98, 32, "c951c64e59a76aad0969e17be6a9f928b4a2e1cb6ece8e2bf174f48f64bdbcff")
    # A sibling consuming the second pointer in the first either slot
    # independently corroborates the register convention.
    selectors = table(0x11ECBA0, 763, 6, "ab262470b2b6a36d513669a11e9d23ca24e8c008ab06f26a9b0e72cb0db143a5")
    choices = {k: selector for k, selector, _ in struct.iter_unpack("<Hhh", selectors)}
    sibling_keys = []
    for i, key in enumerate(keys["either"]):
        site = image.base + CONTEXT_TABLES["either"][0] + 24 * i + 8
        if image.unpack("Q", image.offset(site, 8))[0] == image.base + 0x6C4550:
            sibling_keys.append(key)
    require(len(sibling_keys) == 17 and sum(choices.get(k) == 4 for k in sibling_keys) == 8,
            "Missing first-slot second-context witnesses")
    return keys, struct.unpack_from("<H", options, 76 * 32)[0]


def context_owners(image: Image, sites: set[int], keys, option_key):
    owners = {}

    def pointer(rva, expected):
        va = image.base + rva
        require(va in sites and image.unpack("Q", image.offset(va, 8))[0] == image.base + expected,
                "Wrong context path or missing relocation")

    def slot(group, index, field, ordinal):
        base, count, stride, _ = CONTEXT_TABLES[group]
        require(0 <= index < count and 8 <= field < stride and field % 8 == 0, "Invalid context row")
        key = keys[group][index]
        require(0 <= ordinal < len(CONTEXT_DISPATCH[group]) and index >= ordinal
                and keys[group][index - ordinal] == key
                and (index == ordinal or keys[group][index - ordinal - 1] != key), "Context row ordinal")
        return key, base + stride * index + field, CONTEXT_DISPATCH[group][ordinal]

    for name, group, index, field, ordinal, roots in CONTEXT_OWNERS:
        key, site, dispatch = slot(group, index, field, ordinal)
        require(roots and site not in owners, "Missing root or repeated context slot")
        owners[site] = CONTEXT_CHECKS[name][0]
        pointer(site, owners[site])
        root_field = 24
        if (group, index) in CONTEXT_NESTED:
            outer_key, outer_site, outer = slot(*CONTEXT_NESTED[group, index], 0)
            require(outer_key == key, "Nested context key mismatch")
            pointer(outer_site, dispatch)
            dispatch = outer
        elif name == "word40Present":
            require(key == option_key, "Option context key mismatch")
            pointer(0x11A1DC0 + 76 * 32 + 24, dispatch)
            root_field, dispatch = 8, 0x5F41A0
        for root in roots:
            require(image.unpack("H", image.offset(image.base + root, 2))[0] == key, "Wrong context root key")
            pointer(root + root_field, dispatch)
    require(set(owners.values()) == {rva for rva, _ in CONTEXT_CHECKS.values()}, "Unowned context predicate")
    return owners


def context_entries(image: Image):
    context_callers(image)
    sites = {va for va, width in image.relocations if width == 8}
    require(len(sites) == len(image.relocations), "Repeated or non-DIR64 relocation")
    owners = context_owners(image, sites, *context_tables(image, sites))
    occupied = set()

    def reserve(rva, size):
        require(rva % 16 == 0 and size > 0, "Invalid context extent")
        for block in range(rva, rva + size, 16):
            require(block not in occupied, "Overlapping context predicates")
            occupied.add(block)

    for rva, size in CONTEXT_CHECKS.values():
        reserve(rva, size)
    require({a + n for a, n in CONTEXT_CHECKS.values() if n % 16 == 0} == set(CONTEXT_NEXT),
            "Unproven adjacent context boundary")
    for rva, (size, has_unwind, expected, references) in CONTEXT_NEXT.items():
        reserve(rva, size)
        start = image.base + rva
        body = image.span(image.offset(start, size, executable=True), size)
        require(references and sha(body) == expected, "Changed following context entry")
        unwind = {a: n for a, n in image.unwind.items() if a < start + size and a + n > start}
        require(unwind == ({start: size} if has_unwind else {}), "Wrong following context unwind")
        for site in references:
            require(site not in owners, "Repeated following context reference")
            owners[site] = rva
    actual = {}
    for va in sites:
        value = image.unpack("Q", image.offset(va, 8))[0] - image.base
        if (value & ~15) in occupied:
            actual[va - image.base] = value
    require(actual == owners, "Missing, aliased or interior context reference")


def check_context_flow(code: bytes):
    """Decode read-only RCX fields, an RDX null test and local integer operations."""
    require(0 < len(code) <= 53, "Context length")
    edges = {}
    pos = 0

    def byte():
        nonlocal pos
        require(pos < len(code), "Short context instruction")
        pos += 1
        return code[pos - 1]

    while pos < len(code):
        start, op = pos, byte()
        if op == 0xC3:
            edges[start] = ()
            continue
        arg = byte()
        if op in (0x74, 0x75):
            require(0 < arg < 128, "Invalid context branch")
            edges[start] = (pos, pos + arg)
            continue
        if op == 0x66:
            mode = byte()
            if (arg, mode) == (0x83, 0x79):
                require(byte() in (4, 6), "Unknown context comparison")
                byte()
            elif (arg, mode) == (0x39, 0x41):
                require(byte() in (6, 32, 40), "Unknown context word")
            elif (arg, mode) == (0x3B, 0x41):
                require(byte() == 2, "Unknown player field")
            elif (arg, mode) == (0x3B, 0x51):
                require(byte() == 22, "Unknown context data field")
            else:
                require((arg, mode) == (0x3B, 1), "Unsupported context word operation")
        elif op == 0x0F:
            require(arg in (0x94, 0x95) and byte() == 0xC0, "Expected AL result")
        elif (op, arg) == (0x48, 0x85):
            require(byte() == 0xD2, "Expected second-context null test")
        elif (op, arg) == (0x8B, 0x51):
            require(byte() == 48, "Unknown event data access")
        elif (op, arg) == (0xC1, 0xE8):
            require(0 < byte() < 32, "Invalid context shift")
        elif (op, arg) == (0x83, 0xE0):
            byte()
        elif (op, arg) == (0x81, 0xE2):
            require(pos + 4 <= len(code), "Missing context mask")
            pos += 4
        else:
            require((op, arg) in ((0x33, 0xC0), (0x8B, 0xC2), (0xFF, 0xC0)), "Unsupported context operation")
        edges[start] = (pos,)
    check_leaf_edges(edges)


def context_body(image, start, size, *, original, preceding=None):
    raw = read_activation_slot(image, start, size, original=original,
                               flow=check_context_flow, preceding=preceding)
    return {"va": hex(start), "rva": hex(start - image.base),
            "fileOffset": image.offset(start, size, executable=True),
            "size": size, "boundary": CONTEXT_POLICY,
            "entryAnchor": "pe-activation-context" if original else "pe-export",
            "sha256": sha(raw), "hex": raw.hex()}


def context_originals(image: Image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam target identity")
    check_activation_image(image)
    context_entries(image)
    return {name: context_body(image, image.base + rva, size, original=True)
            for name, (rva, size) in CONTEXT_CHECKS.items()}


def compare_contexts(originals: dict, output: Image, obj: bytes) -> list[dict]:
    check_linked_predicates(output)
    require(set(output.exports) == set(CONTEXT_CHECKS), "Wrong context export set")
    text = [s for s in output.sections if s["exec"]]
    require(len(text) == 1, "Expected one linked context code section")
    bodies = read_predicate_object(obj, CONTEXT_CHECKS)
    cursor = text[0]["va"]
    linked = {}
    previous = None
    for name in sorted(output.exports, key=output.exports.get):
        start = output.exports[name]
        require(start == (cursor + 15) & ~15, "Unexpected linked context layout")
        size = CONTEXT_CHECKS[name][1]
        right = context_body(output, start, size, original=False, preceding=previous)
        require(bodies[name].hex() == right["hex"], f"Object and linked bytes disagree for {name}")
        linked[name] = right
        cursor = start + size
        previous = name if size % 16 == 0 else None
    require(previous is None and cursor == text[0]["va"] + text[0]["file_size"], "Unexpected context extent")
    return [comparison_result(name, originals[name], linked[name]) for name in CONTEXT_CHECKS]


SELECTION_POLICY = "selection-condition-x64-v1"
SELECTION_SOURCE = "Source/steam_27397970/selection.cpp"
SELECTION_INPUTS = [SELECTION_SOURCE, "include/duel_selection.h"]
SELECTION_TABLE = (0x11EF3C0, 13139, "7d779868ee793157638181325b0fe641c06bcb58c2e4ba97748941fb2997f17a")
# Name -> (entry RVA, complete size, (row index, primary wrapper RVA) pairs).
SELECTION_CHECKS = {
    "sameSelectionPlayer": (0x74A550, 20, ((90, 0x744EC0),)),
    "selectionBitTwo": (0x74B390, 27, (
        (137, 0x745050), (141, 0x745050), (142, 0x745050), (144, 0x745050),
        (1185, 0x744710), (1728, 0x744710), (3573, 0x744710), (7995, 0x744710))),
    "selectionBitThree": (0x74B770, 27, ((143, 0x745050),)),
    "selectionBitFour": (0x78C5E0, 34, ((5246, 0x744710),)),
    "rawSelectionBitTwo": (0x756330, 16, ((569, 0x744710), (867, 0x74F810))),
}
# A primary loads its callback from row +24 into R9. Its direct call at +80
# passes a pointer to a local 32-bit key as argument 5 of the consumer.
SELECTION_WRAPPERS = {
    0x744EC0: (0x73EB40, "38dcf58565fa59810286445018f6db7597392f5575464bcaae6ca9699fc43be1"),
    0x745050: (0x740BC0, "810286648542c80de5e015712c3c221792aee6c617b5bb7f43187c061d42a5cf"),
    0x744710: (0x740BC0, "e3d3f98352167e97f8845daa039287fe6a56901e93dc0277b70ccb6913cf1de4"),
    0x74F810: (0x740BC0, "b156473a6e7fdeaa34850bc73374459b3c6807713a797e3fbc410c6463c01d36"),
}
# Pin the entire two consumer bodies, including the callback calls at
# 0x73F1F3 and 0x741200, their frame setup and the argument 5/6 stores.
SELECTION_CONSUMERS = {
    0x73EB40: (1924, "36557beae421df606ebd356dcc91a020c4d6e8a2439abd6f2df2142a1108b2d0"),
    0x740BC0: (1814, "2f4aff7841a1dd806d5be0c5a4101bce3f04d059e95ac30a54f8a2c328fc1d5a"),
}
# The unpadded 16-byte entry ends at a separate, relocated unwind entry.
SELECTION_NEXT = (0x756340, 161, 0x11F3B28, "d3e7bdcae324e4df1c4fe914fc45d1da11b9ae281334bf5b453cef7fbd6e7cd4")


def selection_manifest() -> list[dict]:
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": SELECTION_POLICY},
         "rebuilt": {"export": name, "boundary": SELECTION_POLICY}}
        for name, (rva, size, _) in SELECTION_CHECKS.items()
    ]


def selection_callers(image: Image, sites: set[int]):
    def checked(rva, size, expected):
        start = image.base + rva
        require(image.unwind.get(start) == size, "Selection caller extent")
        raw = image.span(image.offset(start, size, executable=True), size)
        require(sha(raw) == expected, "Selection caller or stack setup changed")
        return raw

    for rva, (size, expected) in SELECTION_CONSUMERS.items():
        checked(rva, size, expected)
    require({dest for dest, _ in SELECTION_WRAPPERS.values()} == set(SELECTION_CONSUMERS),
            "Wrong selection consumer set")
    for rva, (dest, expected) in SELECTION_WRAPPERS.items():
        raw = checked(rva, 103, expected)
        op, delta = struct.unpack_from("<Bi", raw, 80)
        require(op == 0xE8 and rva + 85 + delta == dest, "Wrong selection wrapper destination")
    rva, size, owner, expected = SELECTION_NEXT
    checked(rva, size, expected)
    site = image.base + owner
    require(site in sites and image.unpack("Q", image.offset(site, 8))[0] == image.base + rva,
            "Missing independent entry after selection predicate")


def selection_rows(image: Image):
    rva, count, expected = SELECTION_TABLE
    table = image.base + rva
    offset = image.offset(table, count * 32)
    require(not any(s["exec"] and s["va"] <= table < s["va"] + s["file_size"]
                    for s in image.sections), "Executable selection table")
    data = image.span(offset, count * 32)
    require(sha(data) == expected, "Selection table identity")
    keys = [row[0] for row in struct.iter_unpack("<H30x", data)]
    require(keys == sorted(keys) and keys[-1] == 65535, "Selection order or sentinel")
    sites = {va for va, width in image.relocations if width == 8}
    require(len(sites) == len(image.relocations), "Repeated or non-DIR64 relocation")
    return table, data, keys, sites


def selection_entries(image: Image):
    """Check all paired +8/+24 row owners, including repeated uses of one predicate."""
    table, _, keys, sites = selection_rows(image)
    offset = image.offset(table, len(keys) * 32)
    count = len(keys)
    selection_callers(image, sites)
    occupied, owners, wrappers = set(), {}, set()
    for rva, size, rows in SELECTION_CHECKS.values():
        start = image.base + rva
        require(rows and rva % 16 == 0 and size > 0, "Invalid selection entry")
        if size % 16 == 0:
            require(rva + size == SELECTION_NEXT[0], "Unknown unpadded selection boundary")
        for block in range(start, start + size, 16):
            require(block not in occupied, "Overlapping selection predicates")
            occupied.add(block)
        for index, primary in rows:
            require(0 <= index < count - 1 and primary in SELECTION_WRAPPERS, "Invalid selection row")
            row = table + 32 * index
            require(row + 24 not in owners, "Repeated selection owner")
            require(row + 8 in sites and image.unpack("Q", offset + 32 * index + 8)[0] == image.base + primary,
                    "Wrong selection wrapper or relocation")
            owners[row + 24] = start
            wrappers.add(primary)
    require(wrappers == set(SELECTION_WRAPPERS), "Unused selection wrapper")
    found = {}
    for site in sites:
        pointer, = image.unpack("Q", image.offset(site, 8))
        if (pointer & ~15) in occupied:
            require(owners.get(site) == pointer, "Aliased or interior selection reference")
            found[site] = pointer
    require(found == owners, "Missing +24 selection owner")


def check_selection_flow(code: bytes):
    """Only arg5 -> word at +2 and the reviewed register/short-branch forms."""
    require(9 < len(code) <= 34, "Selection length")
    rex, op, modrm, sib, disp = struct.unpack_from("<5B", code)
    require((rex, op, modrm, sib, disp) == (0x48, 0x8B, 0x44, 0x24, 40), "Expected argument five")
    op, reg, disp = struct.unpack_from("<HBB", code, 5)
    require(op == 0xB70F and reg in (0x40, 0x48, 0x50) and disp == 2, "Expected selection flags")
    edges = {0: (5,), 5: (9,)}
    pos = 9
    while pos < len(code):
        start, op = pos, code[pos]
        pos += 1
        if op == 0xC3:
            edges[start] = ()
            continue
        require(pos < len(code), "Short selection instruction")
        arg = code[pos]
        pos += 1
        if op in (0x74, 0x75):
            require(0 < arg < 128, "Invalid selection branch")
            edges[start] = (pos, pos + arg)
            continue
        if op == 0x0F:
            require(pos < len(code) and (arg, code[pos]) in ((0xB7, 0xC1), (0x94, 0xC0), (0x95, 0xC0)),
                    "Unsupported selection register operation")
            pos += 1
        elif op == 0xB8:
            require(code[start + 1:start + 5] == bytes(4), "Expected zero result initialization")
            pos = start + 5
        elif (op, arg) in ((0xF6, 0xC1), (0xC1, 0xE8), (0x83, 0xE0), (0x83, 0xE2)):
            require(pos < len(code), "Missing selection immediate")
            if op == 0xC1:
                require(0 < code[pos] < 16, "Invalid selection shift")
            pos += 1
        else:
            require((op, arg) in ((0x33, 0xC0), (0x3B, 0xD1)), "Unsupported selection instruction")
        edges[start] = (pos,)
    check_leaf_edges(edges)


def selection_body(image, start, size, *, original, preceding=None):
    raw = read_activation_slot(image, start, size, original=original,
                               flow=check_selection_flow, preceding=preceding)
    return {"va": hex(start), "rva": hex(start - image.base),
            "fileOffset": image.offset(start, size, executable=True),
            "size": size, "boundary": SELECTION_POLICY,
            "entryAnchor": "pe-selection-condition" if original else "pe-export",
            "sha256": sha(raw), "hex": raw.hex()}


def selection_originals(image: Image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam target identity")
    check_activation_image(image)
    selection_entries(image)
    return {name: selection_body(image, image.base + rva, size, original=True)
            for name, (rva, size, _) in SELECTION_CHECKS.items()}


def compare_selection(originals: dict, output: Image, obj: bytes) -> list[dict]:
    check_linked_predicates(output)
    require(set(output.exports) == set(SELECTION_CHECKS), "Wrong selection export set")
    text = [s for s in output.sections if s["exec"]]
    require(len(text) == 1, "Expected one linked selection code section")
    bodies = read_predicate_object(obj, SELECTION_CHECKS)
    cursor = text[0]["va"]
    linked = {}
    previous = None
    for name in sorted(output.exports, key=output.exports.get):
        start = output.exports[name]
        require(start == (cursor + 15) & ~15, "Unexpected linked selection layout")
        size = SELECTION_CHECKS[name][1]
        right = selection_body(output, start, size, original=False, preceding=previous)
        require(bodies[name].hex() == right["hex"], f"Object and linked bytes disagree for {name}")
        linked[name] = right
        cursor = start + size
        previous = name if size == 16 else None
    require(cursor == text[0]["va"] + text[0]["file_size"], "Unexpected selection extent")
    return [comparison_result(name, originals[name], linked[name]) for name in SELECTION_CHECKS]


# Selection callbacks with an additional pointer to a local 32-bit key.
# Only these two callbacks are credited. The intervening functions are witnesses.
SELECTION_KEY_POLICY = "selection-key-x64-v1"
SELECTION_KEY_SOURCE = "Source/steam_27397970/selection_keys.cpp"
SELECTION_KEY_INPUTS = [SELECTION_KEY_SOURCE, "include/duel_selection.h"]
SELECTION_KEY_HEADER_SHA256 = "8810b5dc492305a640a9acd850a5233fcdbf2977d86c99af7dee6eabe4e4baed"
# Entry, size, primary wrapper, zero-based row indices.
SELECTION_KEYS = {
    "matchingCard": (0x756610, 21, 0x756630, (593,)),
    "packedSelectionKey": (0x7697D0, 33, 0x769800, (2054, 7395, 9191)),
}
# Wrapper -> local store, then (callback address load, key address load, call).
KEY_VISITS = {
    0x756630: (0x756661, ((0x756657, 0x756677, 0x756681),)),
    0x769800: (0x76983C, ((0x76981C, 0x769837, 0x76984D), (0x769855, 0x769872, 0x76987C))),
}
KEY_CALLERS = {
    0x756630: ((104,), "f6b45c911952c6ba825381ed45d3fa2b3350737b7fe2215a30147872fb5a78be"),
    0x769800: ((153,), "5a54d3d8f773a6ffc4e974327b93199b78716e2d6c699c7f3505fc5b5492a358"),
    0x6E9F30: ((54, 22, 85, 41, 35), "5da07bfdbf5cac528dcfd7a73c7a78632da4466d85f77df49f021f68d4fb019a"),
    0x6EA040: ((50, 27, 83, 43, 27), "bfaad778c3f47b3ef102127288a53dcb44154bab4db09610347dc74dbd44d958"),
    0x6E9AD0: ((124, 70, 92), "7b256e19662330e7def1ab437d4732d5468099ba1b65ff8456aab140020151c4"),
    0x6E5620: ((167, 111, 17305), "df12936c636837f5583d849de58fc1ebf84632ee1edcb7aa858ab5caab72a0e7"),
}


def selection_key_manifest() -> list[dict]:
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": SELECTION_KEY_POLICY},
         "rebuilt": {"export": name, "boundary": SELECTION_KEY_POLICY}}
        for name, (rva, size, _, _) in SELECTION_KEYS.items()
    ]


def key_callers(image: Image):
    """Pin full callers and check all three transfers to the shared visitor."""
    def decode(rva, fmt):
        n = struct.calcsize("<" + fmt)
        return struct.unpack("<" + fmt, image.span(image.offset(image.base + rva, n, executable=True), n))

    def direct_call(site, target):
        op, delta = decode(site, "Bi")
        require(op == 0xE8 and site + 5 + delta == target, "Wrong key call destination")

    def stack(site, opcode, modrm, displacement, prefix=0x48):
        rex, op, mode, sib, disp = decode(site, "4BI" if displacement >= 128 else "5B")
        require((rex, op, mode, sib, disp) == (prefix, opcode, modrm, 0x24, displacement),
                "Wrong selection key stack operand")

    visitor = 0x73EB40
    length, digest = SELECTION_CONSUMERS[visitor]
    for rva, (spans, expected) in {**KEY_CALLERS, visitor: ((length,), digest)}.items():
        start, n = image.base + rva, sum(spans)
        require(sha(image.span(image.offset(start, n, executable=True), n)) == expected,
                "Selection key caller or argument setup changed")
        for size in spans:
            require(image.unwind.get(start) == size, "Selection key caller extent")
            start += size

    # Two upstream dispatches pass the incoming fourth value to the primary
    # wrapper in R8D. Both use the same search and duplicate-key selector.
    for site in (0x6E9F4B, 0x6EA057):
        direct_call(site, 0x6E9AD0)
    for site in (0x6E9B69, 0x6E9B81):
        direct_call(site, 0x6E5620)

    for target, _, primary, _ in SELECTION_KEYS.values():
        store, visits = KEY_VISITS[primary]
        if primary == 0x769800:
            require(decode(store, "B") == (0x44,), "Expected R8D key")
            store += 1
        require(decode(store, "4B") == (0x89, 0x44, 0x24, 64), "Expected local dword key")
        # The second visit deliberately uses the same local. Both address
        # loads and calls precede the wrapper's stack release.
        for load, address, call in visits:
            rex, op, mode, delta = decode(load, "3Bi")
            require((rex, op, mode) == (0x4C, 0x8D, 0x0D) and load + 7 + delta == target,
                    "Wrong selection key callback in R9")
            require(primary < load < address < call and store < call, "Invalid local key lifetime")
            stack(address, 0x8D, 0x44, 64)
            stack(call - 5, 0x89, 0x44, 32)
            direct_call(call, visitor)

    # The visitor saves R9 before eight pushes and a 152-byte allocation.
    # It reads the key pointer once, forwards it as argument six and forwards
    # the current record as argument five. Both callbacks only read the key.
    stack(visitor, 0x89, 0x4C, 32, 0x4C)
    frame = 8 * 8 + 152
    stack(0x73ED2C, 0x89, 0x5C, 120)
    stack(0x73F1B5, 0x8B, 0x94, frame + 32, 0x4C)
    stack(0x73F1CF, 0x8B, 0x84, frame + 40)
    stack(0x73F1DA, 0x89, 0x44, 40)
    stack(0x73F1E2, 0x8B, 0x44, 120)
    stack(0x73F1EE, 0x89, 0x44, 32)
    require(decode(0x73F1F3, "3B") == (0x41, 0xFF, 0xD2), "Expected key callback through R10")


def selection_key_entries(image: Image):
    table, data, keys, sites = selection_rows(image)
    key_callers(image)
    owners, occupied = {}, set()
    for rva, size, wrapper, rows in SELECTION_KEYS.values():
        require(wrapper in KEY_VISITS and rows and 0 < size < 48 and size % 16, "Invalid selection key scope")
        for entry, length in ((rva, size), (wrapper, sum(KEY_CALLERS[wrapper][0]))):
            require(entry % 16 == 0, "Invalid key entry alignment")
            for block in range(entry, entry + length, 16):
                require(block not in occupied, "Overlapping selection key entries")
                occupied.add(block)
        for i in rows:
            require(0 <= i < len(keys) - 1 and keys.count(keys[i]) == 1, "Ambiguous selection key row")
            primary, _, secondary = struct.unpack_from("<3Q", data, 32 * i + 8)
            site = table + 32 * i + 8
            require(site not in owners and site in sites and primary == image.base + wrapper
                    and secondary == 0 and site + 16 not in sites, "Wrong selection key row or relocation")
            owners[site] = wrapper

    require(set(owners.values()) == set(KEY_VISITS), "Unused selection key wrapper")
    for site in sites:
        value = image.unpack("Q", image.offset(site, 8))[0] - image.base
        if (value & ~15) in occupied:
            require(owners.get(site) == value, "Aliased or interior selection key reference")


def check_selection_key_flow(code: bytes):
    """Read the record word and a dword key. No writes, jumps, calls or extra instructions."""
    require(len(code) in (21, 33), "Unexpected key predicate length")
    pos = 0

    def operands(fmt):
        nonlocal pos
        start = pos
        pos += struct.calcsize("<" + fmt)
        require(pos <= len(code), "Short key instruction")
        return struct.unpack_from("<" + fmt, code, start)

    def pointer(mode, offset):
        rex, op, modrm, sib, disp = operands("5B")
        require((rex, op, modrm, sib, disp) == (0x48, 0x8B, mode, 0x24, offset),
                "Wrong selection key argument")

    pointer(0x44, 40)
    if len(code) == 21:
        pointer(0x4C, 48)
        require(operands("HB") == (0xB70F, 0x10), "Expected card ID word")
    else:
        require(operands("HBB") == (0xB70F, 0x48, 2), "Expected selection flags word")
        require(operands("BB") == (0x8B, 0xC1), "Expected flags copy")
        op, mode, mask = operands("3B")
        require((op, mode) == (0x83, 0xE1) and mask in (1, 2), "Unsupported selection key mask")
        op, mode, shift = operands("3B")
        require((op, mode) == (0xC1, 0xE8) and shift in (7, 8), "Unsupported selection key shift")
        require(operands("3B") == (0x8D, 0x14, 0x41), "Expected packed key calculation")
        pointer(0x4C, 48)
    require(operands("BB") == (0x33, 0xC0), "Expected zero result initialization")
    require(operands("BB") == (0x3B, 0x11), "Expected 32-bit key comparison")
    op, condition, result = operands("3B")
    require(op == 0x0F and condition in (0x94, 0x95) and result == 0xC0, "Expected AL comparison result")
    require(operands("B") == (0xC3,) and pos == len(code), "Missing final key return")


def selection_key_body(image, start, size, *, original):
    raw = read_activation_slot(image, start, size, original=original, flow=check_selection_key_flow)
    return {"va": hex(start), "rva": hex(start - image.base),
            "fileOffset": image.offset(start, size, executable=True),
            "size": size, "boundary": SELECTION_KEY_POLICY,
            "entryAnchor": "pe-selection-key" if original else "pe-export",
            "sha256": sha(raw), "hex": raw.hex()}


def selection_key_originals(image: Image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam target identity")
    check_activation_image(image)
    selection_key_entries(image)
    return {name: selection_key_body(image, image.base + rva, size, original=True)
            for name, (rva, size, _, _) in SELECTION_KEYS.items()}


def compare_selection_keys(originals: dict, output: Image, obj: bytes) -> list[dict]:
    check_linked_predicates(output)
    require(set(output.exports) == set(SELECTION_KEYS), "Wrong selection key exports")
    text = [s for s in output.sections if s["exec"]]
    require(len(text) == 1, "Expected one linked selection key code section")
    bodies = read_predicate_object(obj, SELECTION_KEYS)
    cursor = text[0]["va"]
    linked = {}
    for name in sorted(output.exports, key=output.exports.get):
        start = output.exports[name]
        require(start == (cursor + 15) & ~15, "Unexpected linked selection key layout")
        size = SELECTION_KEYS[name][1]
        right = selection_key_body(output, start, size, original=False)
        require(bodies[name].hex() == right["hex"], f"Object and linked bytes disagree for {name}")
        linked[name] = right
        cursor = start + size
    require(cursor == text[0]["va"] + text[0]["file_size"], "Unexpected selection key extent")
    return [comparison_result(name, originals[name], linked[name]) for name in SELECTION_KEYS]


# Two independently reviewed singletons. They have separate recipes and
# original witnesses. Neither changes the position or registry manifest.
CHAIN_POLICY = "chain-id-x64-v1"
COLUMN_POLICY = "position-column-x64-v1"
CHAIN_SOURCE = "Source/steam_27397970/chain_id.cpp"
COLUMN_SOURCE = "Source/steam_27397970/position_column.cpp"
CHAIN_UNIT = ("equals6210", 0x724F80, 12)
COLUMN_UNIT = ("sameColumn", 0x2A8920, 67)

# Original witnesses only. Each digest covers every listed unwind span.
CHAIN_CALLERS = {
    0x58B450: ((59, 212, 27), "692185c4e72dba70e700f40a7dc44ca49a109faf75f76bfa9c3149e93c53e45a"),
    0x589B20: ((737,), "f9d95329805ab987b26425bb51f2c52f9f801afd1be84e9acceb81086d005a6c"),
    0x585F10: ((422, 3355, 73, 500, 43, 57, 6162, 4754),
               "571ad79a790e9ca3dbdba194d61e2d8ff1b23855fac5a8eda949b3e8155e93c0"),
    0x724F90: ((38,), "91494fb7a3d8e9fb5fd8dc72f5995c7742721bc2918d6a20e263f836c1b87aa5"),
    0x239550: ((213,), "e7265a6b9006bfcd38ef9b7c5fdc673fac4c6a43dedb401613c200f6ee6c5c35"),
}
COLUMN_CALLERS = {
    0x2AC6C0: ((108, 1302, 1366), "87ef0b470b469c3fbdea73467e81376ec907aab96a244be00ffa2e0db4b7df50"),
    0x2B0D90: ((290,), "b0dcab68290461059b82ff73b5fae086f4fad71075608e76e68a5bcf06571641"),
    0x2B10A0: ((274,), "6be3f9e3b9eb498f5a37d48b89dd100617f446a7c837a04bdc7411445c970615"),
    0x2B2CE0: ((989,), "73ce65eef2e2399ed7ea2553ba24ecf7d385d81c0ce5c73fe3894fe46d15dcbb"),
    0x2C3480: ((3254,), "370b7732c972aaa0c843b0689ffc22b5aec353c6b8e0235821ac87413ca3ddc9"),
}
# RIP-relative base load, scaled R9 load, indirect call, EAX test.
COLUMN_VISITS = (
    (0x2ACA7C, 0x2ACB52, 0x2ACB5A, 0x2ACB5D),
    (0x2ACD24, 0x2ACD30, 0x2ACD3A, 0x2ACD3D),
    (0x2ACF7D, 0x2ACF8A, 0x2ACF94, 0x2ACF97),
    (0x2B0E55, 0x2B0E62, 0x2B0E68, 0x2B0E6B),
    (0x2B1151, 0x2B115E, 0x2B1164, 0x2B1167),
    (0x2B2EC9, 0x2B2EDA, 0x2B2EE1, 0x2B2EE8),
)


def singleton_manifest(unit, policy):
    name, rva, size = unit
    return [{"name": name, "original": {"rva": hex(rva), "size": size, "boundary": policy},
             "rebuilt": {"export": name, "boundary": policy}}]


def chain_manifest():
    return singleton_manifest(CHAIN_UNIT, CHAIN_POLICY)


def column_manifest():
    return singleton_manifest(COLUMN_UNIT, COLUMN_POLICY)


def verify_witnesses(image, callers):
    for rva, (spans, digest) in callers.items():
        start, size = image.base + rva, sum(spans)
        require(sha(image.span(image.offset(start, size, executable=True), size)) == digest,
                "Changed callback witness")
        for span in spans:
            require(image.unwind.get(start) == span, "Changed witness extent")
            start += span


def singleton_owner(image, begin, end, entry, owner):
    """Exclude aliases, including relocated references to internal aligned blocks."""
    sites = {va for va, width in image.relocations if width == 8}
    require(len(sites) == len(image.relocations), "Repeated or non-DIR64 relocation")
    require(image.base + owner in sites, "Missing owner relocation")
    for site in sites:
        value = image.unpack("Q", image.offset(site, 8))[0] - image.base
        if begin <= value < end or site == image.base + owner:
            require(site == image.base + owner and value == entry, "Wrong, aliased or interior callback owner")
    return sites


def read_instruction(image, rva, fmt):
    n = struct.calcsize("<" + fmt)
    return image.unpack(fmt, image.offset(image.base + rva, n, executable=True))


def require_call(image, site, target):
    op, delta = read_instruction(image, site, "Bi")
    require(op == 0xE8 and site + 5 + delta == target, "Wrong direct caller destination")


def chain_entries(image):
    verify_witnesses(image, CHAIN_CALLERS)
    table, count, _ = REGISTRY_TABLES[3]
    begin = image.base + table
    offset = image.offset(begin, count * 48)
    require(not any(s["exec"] and s["va"] <= begin < s["va"] + s["file_size"] for s in image.sections),
            "Executable chain registry")
    require(sha(image.span(offset, count * 48)) ==
            "585bab34ac821f1f4cec3c18cede9f38435b116c5bc9f4c631d4b648260dd3e8", "Changed chain registry")
    keys = [image.unpack("H", offset + 48 * i)[0] for i in range(count)]
    # Only the first of two consecutive rows supplies this visitor.
    require(keys == sorted(keys) and [i for i, key in enumerate(keys) if key == keys[353]] == [353, 354],
            "Unexpected chain key ordinals")
    owner = table + 353 * 48 + 24
    wrapper, visitor = 0x724F90, 0x239550
    _, entry, _ = CHAIN_UNIT
    sites = singleton_owner(image, entry, wrapper + 48, wrapper, owner)
    require(image.base + owner + 48 not in sites and
            image.unpack("Q", image.offset(image.base + owner + 48, 8))[0] == 0, "Competing chain row")
    for site in (0x58B46A, 0x58B4A1):
        require_call(image, site, 0x589B20)
    require_call(image, 0x589CAC, 0x585F10)
    require(read_instruction(image, 0x58B500, "4B") == (0x48, 0x8B, 0x46, 24) and
            read_instruction(image, 0x58B50F, "2B") == (0xFF, 0xD0), "Expected +24 dispatch")
    lea = 0x724F98
    rex, op, mode, delta = read_instruction(image, lea, "3Bi")
    require((rex, op, mode) == (0x4C, 0x8D, 0x05) and lea + 7 + delta == entry, "Wrong R8 callback")
    require_call(image, 0x724FA3, visitor)
    require(read_instruction(image, 0x23955F, "3B") == (0x49, 0x8B, 0xE8), "Expected R8 saved in RBP")
    require(read_instruction(image, 0x2395F4, "5B") == (0x0F, 0xB7, 0x4C, 0x01, 92) and
            read_instruction(image, 0x2395F9, "2B") == (0xFF, 0xD5), "Expected unsigned word to ECX and RBP call")
    require(read_instruction(image, 0x724FAA, "2B") == (0x85, 0xC0) and
            read_instruction(image, 0x724FAC, "3B") == (0x0F, 0x94, 0xC1), "Expected zero count test")


def column_entries(image):
    verify_witnesses(image, COLUMN_CALLERS)
    position_entries(image)
    size = POSITION_COUNT * 8
    offset = image.offset(image.base + POSITION_TABLE, size)
    require(sha(image.span(offset, size)) ==
            "44ad01abf62c881d92008718f7d7a9ecce883f426cb892f1d6f825c0bf97bd33", "Changed column table")
    _, entry, n = COLUMN_UNIT
    singleton_owner(image, entry, (entry + n + 15) & ~15, entry, POSITION_TABLE + 52 * 8)
    for i, (base, load, call, test) in enumerate(COLUMN_VISITS):
        rex, op, mode, delta = read_instruction(image, base, "3Bi")
        require((rex, op, mode) == ((0x4C, 0x8D, 0x25) if i == 0 else (0x48, 0x8D, 0x0D)),
                "Wrong column base")
        address = base + 7 + delta
        rex, op, mode, sib = read_instruction(image, load, "4B")
        require((rex, op, mode, sib) == (0x4D if i == 0 else 0x4C, 0x8B, 0x8C if i < 3 else 0x0C,
                                        0xC4 if i == 0 else 0xC1), "Wrong column index or scale")
        if i < 3:
            address += read_instruction(image, load + 4, "i")[0]
        require(address == POSITION_TABLE, "Wrong column table address")
        require(read_instruction(image, call, "3B") == (0x41, 0xFF, 0xD1) and
                read_instruction(image, test, "2B") == (0x85, 0xC0), "Expected R9 call and EAX test")
    # One upstream caller supplies the helper result and literal selector 52.
    require_call(image, 0x2C3E0A, 0x2BBA00)
    require(read_instruction(image, 0x2C3E30, "4B") == (0x89, 0x44, 0x24, 40) and
            read_instruction(image, 0x2C3E37, "4BI") == (0xC7, 0x44, 0x24, 32, 52), "Wrong column arguments")
    require_call(image, 0x2C3E3F, 0x2B2CE0)


def check_chain_flow(code):
    """No truncation of the ECX input. Only equality or its negative control."""
    require(len(code) == 12, "Unexpected chain predicate length")
    clear, cmp_op, _, set_op, condition, result, ret = struct.unpack("<HHI4B", code)
    require(clear == 0xC033 and cmp_op == 0xF981, "Expected EAX clear and ECX compare")
    require(set_op == 0x0F and condition in (0x94, 0x95) and result == 0xC0 and ret == 0xC3,
            "Expected comparison in AL and a final return")


def check_column_flow(code):
    """Signed position partitions, register-only reflection and equality."""
    require(len(code) == 67, "Unexpected column predicate length")
    pos = 0
    edges = {}

    def instruction(fmt, *expected, destination=None, conditional=False):
        nonlocal pos
        start = pos
        pos += struct.calcsize("<" + fmt)
        require(pos <= len(code), "Short column instruction")
        operands = struct.unpack_from("<" + fmt, code, start)
        require(operands[:len(expected)] == expected, "Unexpected column operation or operand")
        if destination is not None:
            require(pos + operands[-1] == destination, "Wrong column branch target")
            edges[start] = (pos, destination) if conditional else (destination,)
        else:
            edges[start] = () if pos == len(code) else (pos,)

    instruction("3B", 0x44, 0x8B, 0xC9)  # R9D saves side
    instruction("BI", 0xB8)              # EAX sentinel
    instruction("3B", 0x83, 0xFA, 4)
    instruction("Bb", 0x7F, destination=17, conditional=True)
    instruction("2B", 0x8B, 0xC2)
    instruction("Bb", 0xEB, destination=45)
    instruction("3B", 0x83, 0xFA, 6)
    instruction("Bb", 0x7F, destination=37, conditional=True)
    instruction("BI", 0xB8)
    instruction("BI", 0xB9)
    instruction("3B", 0x0F, 0x44, 0xC1)
    instruction("Bb", 0xEB, destination=45)
    instruction("3B", 0x83, 0xFA, 11)
    instruction("Bb", 0x7F, destination=45, conditional=True)
    instruction("3B", 0x8D, 0x42, 0xF9)  # EAX = EDX - 7
    instruction("BI", 0xB9)
    instruction("2B", 0x2B, 0xC8)
    instruction("3B", 0x45, 0x85, 0xC9)
    instruction("3B", 0x0F, 0x44, 0xC8)
    instruction("2B", 0x33, 0xC0)
    instruction("3B", 0x41, 0x3B, 0xC8)
    instruction("3B", 0x0F, 0x94, 0xC0)
    instruction("B", 0xC3)
    require(pos == len(code), "Trailing column code")
    check_leaf_edges(edges)


def singleton_body(image, start, unit, policy, anchor, flow, *, original):
    size = unit[2]
    raw = read_activation_slot(image, start, size, original=original, flow=flow)
    return {"va": hex(start), "rva": hex(start - image.base),
            "fileOffset": image.offset(start, size, executable=True),
            "size": size, "boundary": policy, "entryAnchor": anchor if original else "pe-export",
            "sha256": sha(raw), "hex": raw.hex()}


def singleton_original(image, unit, policy, anchor, flow, witnesses):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam target identity")
    check_activation_image(image)
    witnesses(image)
    name, rva, _ = unit
    return {name: singleton_body(image, image.base + rva, unit, policy, anchor, flow, original=True)}


def compare_singleton(originals, output, obj, unit, policy, flow):
    name, _, size = unit
    check_linked_predicates(output)
    require(set(output.exports) == {name}, "Unexpected singleton exports")
    text = [s for s in output.sections if s["exec"]]
    require(len(text) == 1 and text[0]["va"] == output.exports[name] and text[0]["file_size"] == size,
            "Unexpected singleton layout or size")
    right = singleton_body(output, output.exports[name], unit, policy, None, flow, original=False)
    bodies = read_predicate_object(obj, {name: unit})
    require(bodies[name].hex() == right["hex"], "Object and linked singleton disagree")
    return [comparison_result(name, originals[name], right)]


def chain_originals(image):
    return singleton_original(image, CHAIN_UNIT, CHAIN_POLICY, "pe-chain-id", check_chain_flow, chain_entries)


def compare_chain(originals, output, obj):
    return compare_singleton(originals, output, obj, CHAIN_UNIT, CHAIN_POLICY, check_chain_flow)


def column_originals(image):
    return singleton_original(image, COLUMN_UNIT, COLUMN_POLICY, "pe-position-column", check_column_flow, column_entries)


def compare_column(originals, output, obj):
    return compare_singleton(originals, output, obj, COLUMN_UNIT, COLUMN_POLICY, check_column_flow)


# Two comparisons of the full 32-bit field lookup result.
FIELD_ID_POLICY = "field-id-x64-v1"
FIELD_ID_SOURCE = "Source/steam_27397970/field_ids.cpp"
# Entry, size, wrapper, skill row, pointer offset, RDX load and visit.
FIELD_IDS = {
    "either5094Or5097": (0x1E4100, 25, 0x1E4120, 423, 0, 0x1E41AA, 0x1E41B9),
    "equals7581": (0x215960, 12, 0x215970, 413, 24, 0x215A58, 0x215A76),
}
FIELD_ID_TABLE = (0x115C2E0, 2201, "be6b5a95ea6525d28e92dc855437e166d71d81255b1a2e5b813f642616b212bc")
FIELD_ID_CALLERS = {
    0x1E4120: ((181,), "8aa1bad493f143e514934e68f62105959c01646005e8914acd962a06a5bfba49"),
    0x215970: ((185, 204, 247), "d8283b74c8ef85f0cd0e0a095bd469fd970f22cb6b9d4bebf7fb7b006468ae19"),
    0x2B2670: ((778,), "0be4e96d5fd4e4b95bef32c5d251e6ccbe95246039fe410990671c0eb74dfd46"),
    0x246000: ((2334,), "68e3f72161d304e0790560d4af5b6a8233c4f52fc78bfd66c608f8f6b3759293"),
    0x245EC0: ((298,), "b973b21c6f3d27b7573e746a4f37171d64d59db6b564b203da0050b8d74ac0f6"),
    0xD390: ((644,), "958ca2a10253ad2c8e6d6c4d76455da49b016ba4a2daf3c0a2d90ee9aae72b63"),
    0xCEB0: ((138,), "ff24de0f5940e4aef6246c93211890bf9193b12201579c75861f286d141365af"),
    0xCF40: ((167,), "ca53fc091f57c2777fb1b94f0225d28a72654516e882610f072ebacfda09eb4f"),
    0xCBB0: ((488,), "d6c0e37a9bebff49f66e7fbcf017889b102cabc4c29b161dc104dfed2bf88b12"),
    0x4D440: ((37, 764, 95, 112, 515), "dbef6e4f7b29901378ce9e8885f075752c866ca30881395488fa88700789abcc"),
    0xB3B0: ((28, 1808, 2479), "ec58c02d6a9c803da5f9a92145bc7ed32cea0050ebb23097e7b2b374b3cf1a52"),
}
# Other dependencies have no unwind entry. These original-only hashes
# include the secondary skill selector's two-level switch data.
FIELD_ID_REFERENCES = {
    0x2474E0: (224, "06c3052b0cf1e57cebe53fbb0031de7187bf528af6f975acf22b54e39629b1b7"),
    0x245FF0: (8, "e45240ad725da1cc91bc39da63ab3b4e69ab3ae714dadf9e05bb336e43b41d2f"),
    0xC900: (216, "7f27532f41406038420016525fbc3621b36191e411b002548acf8a5cd664b6b4"),
    0xC9D8: (243, "d25d6a3f8eeef2fe1042facefb63303bcbc093c6fde4626f6f78f1645f2cc77c"),
    0x2FE060: (173, "b3c15c067387787403b29ecf4fc97043abca16b742592eca7ebdc9737db66ce5"),
}
# Lookup, capture of EAX, substitution test, alternate call and direct predicate.
FIELD_ID_VISITS = (
    (0x2B26BA, 0x2B26BF, 0x2B26F9, 0x2B2702, 0x2B2708),
    (0x2B2716, 0x2B271B, 0x2B2756, 0x2B2760, 0x2B2764),
    (0x2B2774, 0x2B2779, 0x2B27B7, 0x2B27C3, 0x2B27C7),
    (0x2B27D7, 0x2B27DC, 0x2B281A, 0x2B2826, 0x2B282A),
    (0x2B283A, 0x2B283F, 0x2B287D, 0x2B2889, 0x2B288D),
    (0x2B289D, 0x2B28A2, 0x2B28E0, 0x2B28EC, 0x2B28F0),
    (0x2B2900, 0x2B294F, 0x2B293F, 0x2B294B, 0x2B2951),
)


# Three consecutive Steam mask queries. The first entry follows an unpadded return.
MASK_POLICY = "mask-queries-x64-v1"
MASK_SOURCE = "Source/steam_27397970/mask_queries.cpp"
MASK_UNITS = {"countSetBits": (0x23EFC0, 84), "countSetBits64": (0x23F020, 197),
              "firstMarkedPosition": (0x23F0F0, 70)}
MASK_BODIES = {
    "countSetBits": "11cd634699d84de44a3867f238444d9496d7a6f83548326397a475706c63e8bd",
    "countSetBits64": "12ecacf4fdb47ca67d9651681b3c6ded5ee3e490dabadb7caac14efae77271e3",
    "firstMarkedPosition": "eca3a4eb3d7557c0e9d58ff1c1f2333b2bb089013ff9e13d0f225c8687578496",
}


def mask_manifest():
    return [{"name": name, "original": {"rva": hex(rva), "size": size, "boundary": MASK_POLICY},
             "rebuilt": {"export": name, "boundary": MASK_POLICY}}
            for name, (rva, size) in MASK_UNITS.items()]


def mask_flow(code, name):
    require(name in MASK_UNITS and len(code) == MASK_UNITS[name][1], "Wrong mask body length")
    require(code[-1] == 0xC3, "Missing final mask return")
    if name == "firstMarkedPosition":
        # Exit on a set bit, advance through positions 0..12, then advance by one player.
        for at, op, dest in ((29, 0x72, 57), (36, 0x7E, 18), (49, 0x7C, 16)):
            opcode, step = struct.unpack_from("<Bb", code, at)
            require(opcode == op and at + 2 + step == dest, "Wrong position scan branch")
        require((code[35], code[44], code[48], code[62]) == (12, 16, 32, 8), "Wrong position scan bounds")
        require(struct.unpack_from("<i", code, 52)[0] == -1 and code[56] == 0xC3, "Wrong empty position")
    else:
        if name == "countSetBits":
            positions = ((4, 11), (21, 30), (40, 49), (59, 67))
        else:
            require(code[21] == 32, "Wrong upper half shift")
            positions = ((14, 23, 81, 98), (36, 45, 119, 128),
                         (56, 65, 138, 147), (91, 108, 157, 166))
        for value, offsets in zip((0x55555555, 0x33333333, 0x0F0F0F0F, 0x00FF00FF), positions):
            require(all(struct.unpack_from("<I", code, x)[0] == value for x in offsets),
                    "Wrong population count mask")
    require(sha(code) == MASK_BODIES[name], "Changed mask instruction")


def mask_bounds(image):
    lo, hi = image.base + 0x23EFC0, image.base + 0x23F140
    for start, n, digest in (
        (lo - 32, 32, "40f024c042834c8e5fcfe46fdd9c4c7a27c12a10cf1e3a77846f7b4ed5dcee62"),
        (hi, 369, "cb857a484dd8eb3553d3457aa1d5d0fdec90ce5d143f29cf27e0f3fd3601cca8"),
    ):
        require(image.unwind.get(start) == n and
                sha(image.span(image.offset(start, n, executable=True), n)) == digest, "Changed mask neighbour")
    require(read_instruction(image, 0x23EFBF, "B") == (0xC3,), "Missing preceding mask return")
    require(not any(a < hi and lo < a + n for a, n in image.unwind.items()), "Mask unwind overlap")
    require(not any(lo <= a < hi for a in image.exports.values()), "Mask export or alias")
    require(len(image.relocations) == len({a for a, n in image.relocations if n == 8}) == 146608,
            "Wrong mask reference inventory")
    for a, n in image.relocations:
        require(a >= hi or a + n <= lo, "Mask fixup overlap")
        target, = image.unpack("Q", image.offset(a, n))
        require(not lo <= target < hi, "Relocated mask entry, interior or tail pointer")


def mask_entries(image):
    from bisect import bisect_right

    # Scan all executable sections, including transfers to alignment gaps. The sole
    # apparent short branch is the final displacement byte of a verified word load.
    far, near = tuner_transfers(image, ("mask queries", 0x23EFC0, 374))
    require(near == {(0x23F186, 0x23F10B)} and
            read_instruction(image, 0x23F181, "6B") == (0x43, 0x0F, 0xB7, 0x4C, 0x19, 122),
            "Wrong short transfer near mask queries")
    owners = {
        0x23EFC0: (311, 42, "cb86f12bf9bda9925b2ecdac9581bb061fa4dd3f1bc6bf2e3943c47be9821f7c"),
        0x23F020: (101, 71, "de151eb021ec08545c2342472feb02d7341ca12e01ff61a67a7bb9c26482ca7b"),
        0x23F0F0: (10, 8, "a90a534384cb6be3aeb6b9ca11e8c401c74d77f65ce6695df5f879c2937667d4"),
    }
    require(len(far) == 422 and {dest for _, dest in far} == set(owners), "Wrong mask entries or interior target")
    # Keep the whole caller span and the logical owner of each chained x64 unwind fragment.
    opt = image.unpack("I", 60)[0] + 24
    rva, size = image.unpack("II", opt + 112 + 8 * 3)
    require(size == 33693 * 12, "Wrong mask caller table length")
    table = image.span(image.offset(image.base + rva, size), size)
    records = {a: (b, h) for a, b, h in struct.iter_unpack("<III", table)}
    starts = list(records)
    require(len(starts) == 33693 and starts == sorted(starts) and
            all(a < records[a][0] <= b for a, b in zip(starts, starts[1:])) and
            {image.base + a: b - a for a, (b, _) in records.items()} == image.unwind,
            "Unordered, overlapping or incomplete mask owners")
    for dest, (count, distinct, digest) in owners.items():
        rows = []
        for site, target in sorted(far):
            if target != dest:
                continue
            require_call(image, site, target)
            index = bisect_right(starts, site) - 1
            require(index >= 0, "Missing mask caller")
            begin = starts[index]
            end = records[begin][0]
            require(site + 5 <= end, "Mask transfer crosses caller boundary")
            owner, seen = begin, set()
            while True:
                require(owner not in seen and len(seen) < 8, "Cyclic mask caller chain")
                seen.add(owner)
                info = image.base + records[owner][1]
                flags, _, codes, _ = image.unpack("4B", image.offset(info, 4))
                if not flags & 0x20:
                    break
                chain = info + 4 + 2 * ((codes + 1) & ~1)
                owner, stop, header = image.unpack("III", image.offset(chain, 12))
                require(records.get(owner) == (stop, header), "Wrong chained mask owner")
            rows.append((site, begin, end, owner))
        require(len(rows) == count and len({row[3] for row in rows}) == distinct and
                sha(b"".join(struct.pack("<4I", *row) for row in rows)) == digest, "Changed mask caller set")


def mask_bodies(image, original):
    base = image.base + 0x23EFC0
    if not original:
        check_linked_predicates(image)
        require(set(image.exports) == set(MASK_UNITS), "Wrong linked mask exports")
        text = [s for s in image.sections if s["exec"]]
        require(len(text) == 1 and text[0]["file_size"] == 374, "Wrong linked mask extent")
        base = text[0]["va"]
        require(base == image.base + 0x1000, "Wrong linked mask start")
    result = {}
    for name, (rva, size) in MASK_UNITS.items():
        start = base + (rva - 0x23EFC0)
        if original and rva == 0x23EFC0:
            # mask_bounds checks the unpadded return, complete slot and both neighbours.
            off = image.offset(start, 96, executable=True)
            require(image.span(off + size, 96 - size) == bytes([0xCC]) * 12, "Wrong first mask tail")
            body = image.span(off, size)
            mask_flow(body, name)
            result[name] = dict(va=hex(start), rva=hex(rva), fileOffset=off, size=size, boundary=MASK_POLICY,
                                entryAnchor="pe-mask-calls", sha256=sha(body), hex=body.hex())
        else:
            require(original or image.exports[name] == start, "Changed mask export order")
            result[name] = singleton_body(image, start, (name, rva, size), MASK_POLICY, "pe-mask-calls",
                                          lambda code: mask_flow(code, name), original=original)
    return result


def mask_originals(image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam target identity")
    check_activation_image(image)
    mask_bounds(image)
    mask_entries(image)
    return mask_bodies(image, True)


def compare_masks(originals, output, obj):
    linked = mask_bodies(output, False)
    parts = read_predicate_object(obj, MASK_UNITS)
    for name in MASK_UNITS:
        require(parts[name].hex() == linked[name]["hex"], "Object and linked mask bodies disagree")
    return [comparison_result(name, originals[name], linked[name]) for name in MASK_UNITS]


# One translation unit for the three adjacent Steam property readers.
PROPERTY_POLICY = "record-property-bits-x64-v1"
PROPERTY_INPUTS = ["Source/steam_27397970/record_properties.cpp", "include/duel_property_record.h"]
PROPERTY_BITS = {"hasProperty29": (0xCCF940, 24), "hasProperty30": (0xCCF960, 24),
                 "hasProperty31": (0xCCF980, 24)}


def property_manifest():
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": PROPERTY_POLICY},
         "rebuilt": {"export": name, "boundary": PROPERTY_POLICY}}
        for name, (rva, size) in PROPERTY_BITS.items()
    ]


def property_flow(code, bit):
    """Both null and a clear bit lead to the same zero return."""
    require(len(code) == 24 and bit in (29, 30, 31), "Invalid property reader")
    require(code[7] == 64 and code[12] == bit, "Wrong property offset or bit")
    for pos, op in ((3, 0x74), (13, 0x73)):
        opcode, displacement = struct.unpack_from("<Bb", code, pos)
        require(opcode == op and pos + 2 + displacement == 21, "Wrong property rejection")
    require(code[20] == code[23] == 0xC3 and struct.unpack_from("<I", code, 16)[0] == 1, "Wrong property returns")
    check_leaf_edges({0: (5, 21), 5: (15, 21), 15: (), 21: ()})
    digests = ("91e482b0c77fb35cc1f07055e515b50253ae862a75e6e2718e6f1c0489e9194a",
               "6d0eb812468a6cd3300012ef09309b1675bc0fae0b81022677807a6c198acc8e",
               "d4ac60eaa7766d314d1e8ac5381602fc4ca370c10d2c458b77f7e16aae8f04ea")
    require(sha(code) == digests[bit - 29], "Changed property instruction")


def property_record_proof(image):
    """Check neighbors, dispatcher, lookup wrappers and the independent eight-byte reader."""
    witnesses = (
        (0xccf8a0, 149, (), "827005255fa2142bd159b8db6f8810d6928fec77e69b6278b4f2a50c5171ed70"),
        (0xccf9a0, 38, (), "c4910392f082c214e73740125264ed8229ff2c86b471c56888e722d2515c242e"),
        (0xccf9d0, 72, (72,), "4d9ab0212920c27bfb873dacc5aae33dc1ce99dd55483aaf1206a80a9adb9982"),
        (0xd431d0, 60689, (365, 346, 39, 59939), "bf575a7ca7d434f3c37b50b8e7e58215795b63888ddf1a6ceeea438a9682c419"),
        (0xcc92a0, 886, (886,), "960db8dc144ae165c1676c833a02c4be3aa0b19cbb74f50b948c33e11c5fe499"),
        (0xcc9620, 48, (48,), "113b7e7a74610ec46acd46acac24769d6d2a2f63619edc67b8954f1b0bcc57fd"),
        (0xcc9650, 31, (31,), "ab065f5c0bda08d8096a850fe0c48e983649a65003ba0c3ed20c95b54fe647c7"),
        (0xcc97e0, 464, (59, 190, 170, 5, 40), "2e5b2e7be996b97da754ab3816f06913d31bf1e8f5c7b3337ff149f9b75d7fad"),
    )
    for rva, size, lengths, digest in witnesses:
        a = image.base + rva
        body = image.span(image.offset(a, size, executable=True), size)
        actual = {x: n for x, n in image.unwind.items() if x < a + size and a < x + n}
        expected = {}
        for n in lengths:
            expected[a] = n
            a += n
        require(actual == expected and sha(body) == digest, "Changed property witness or unwind regions")
    for rva, end in ((0xCCF935, 0xCCF940), (0xCCF9C6, 0xCCF9D0)):
        gap = image.offset(image.base + rva, end - rva, executable=True)
        require(image.span(gap, end - rva) == bytes([204]) * (end - rva), "Bad property neighbor")
    for caller, callee in ((0xD4C863, 0xCC9620), (0xD4CF09, 0xCC9620), (0xD4DA8C, 0xCC9650),
                           (0xD4C8C9, 0xCCF940), (0xD4CF1D, 0xCCF940), (0xD4DA97, 0xCCF940),
                           (0xD4C963, 0xCCF960), (0xD4C8E6, 0xCCF980), (0xD4D98F, 0xCCF980)):
        op, rel = image.unpack("Bi", image.offset(image.base + caller, 5, executable=True))
        require(op == 0xE8 and caller + 5 + rel == callee, "Bad property call")
    n = 2751 * 80
    rows = image.span(image.offset(image.base + 0x138F790, n), n)
    require(sha(rows) == "58353c59e86b28643373c90c9baa62a2da6bcc6a2789c39ec6281321153d3fcb", "Wrong property records")
    require(struct.unpack_from("<I", rows, n - 80)[0] == 65535, "Wrong terminal property row")
    require([struct.unpack_from("<I", rows, i)[0] for i in range(0, n, 80)
             if struct.unpack_from("<I", rows, i + 68)[0]] == [7171], "Bad extended property value")


def property_owners(image):
    slots = {a for a, n in image.relocations if n == 8}
    require(len(slots) == len(image.relocations) == 146608, "Wrong property reference inventory")
    for slot in slots:
        rva = image.unpack("Q", image.offset(slot, 8))[0] - image.base
        require(not 0xCCF940 <= rva < 0xCCF9A0, "Unexpected property pointer")


def property_bodies(image, original):
    if original:
        first = image.base + 0xCCF940
    else:
        check_linked_predicates(image)
        require(set(image.exports) == set(PROPERTY_BITS), "Wrong linked property exports")
        text = [s for s in image.sections if s["exec"]]
        require(len(text) == 1 and text[0]["file_size"] == 88, "Bad linked property extent")
        first = text[0]["va"]
    result = {}
    for i, (name, (_, size)) in enumerate(PROPERTY_BITS.items()):
        a = first + 32 * i
        require(original or image.exports[name] == a, "Changed property export order")
        code = read_activation_slot(image, a, size, original=original,
                                    flow=lambda body, bit=29 + i: property_flow(body, bit))
        result[name] = dict(va=hex(a), rva=hex(a - image.base), fileOffset=image.offset(a, size), size=size,
                            boundary=PROPERTY_POLICY, entryAnchor="pe-property-calls" if original else "pe-export",
                            sha256=sha(code), hex=code.hex())
    return result


def property_originals(image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam identity")
    check_activation_image(image)
    property_record_proof(image)
    property_owners(image)
    return property_bodies(image, True)


def compare_properties(originals, output, obj):
    linked = property_bodies(output, False)
    parts = read_predicate_object(obj, PROPERTY_BITS)
    for name in PROPERTY_BITS:
        require(parts[name].hex() == linked[name]["hex"], "Object and linked properties disagree")
    return [comparison_result(name, originals[name], linked[name]) for name in PROPERTY_BITS]


# Four fixed Steam record classifiers. The intervening variable-index reader is a witness only.
FLAG_POLICY = "record-flag-checks-x64-v1"
FLAG_INPUTS = ["Source/steam_27397970/record_flags.cpp", "include/duel_property_record.h"]
FLAG_READERS = {"classifySpecialFlag": (0xCCF620, 140), "classifyFlag16": (0xCCF760, 149),
                "classifyFlag13": (0xCCF800, 149), "classifyFlag15": (0xCCF8A0, 149)}
FLAG_DIGESTS = {
    "classifySpecialFlag": "ee66d5d587a52af17ef7dfcb0acd0c90fe9bd50b5d55b44ac046d34cdc33dcf0",
    "classifyFlag16": "41845596856f67db27f7798ad5c48e54df37b22be76a0e4b41ecfaf486050cc8",
    "classifyFlag13": "87a7ac007cf974dfee10ee5d3e6a6826b64fc0ce66c908718842db342e73b811",
    "classifyFlag15": "827005255fa2142bd159b8db6f8810d6928fec77e69b6278b4f2a50c5171ed70",
}


def flag_manifest():
    return [{"name": name, "original": {"rva": hex(rva), "size": size, "boundary": FLAG_POLICY},
             "rebuilt": {"export": name, "boundary": FLAG_POLICY}}
            for name, (rva, size) in FLAG_READERS.items()]


def flag_flow(code, name):
    """Check all terminal paths, including the low-five exception shared with the general classifier."""
    require(name in FLAG_READERS and len(code) == FLAG_READERS[name][1], "Wrong flag body length")
    special = name == "classifySpecialFlag"
    offset, null = (3, 137) if special else (6, 146)
    op, rel = struct.unpack_from("<Hi", code, offset)
    require(op == 0x840F and offset + 6 + rel == null, "Wrong flag null path")
    if special:
        require((code[11], code[18], code[22], code[35]) == (16, 12, 1, 8), "Wrong flag field or selection")
        masks = ((46, 54), (64, 73), (83, 92), (102, 110), (27,), (36,))
        short = ((23, 0x75, 42), (31, 0x75, 137), (40, 0x74, 137))
        returns = (136, 139)
        edges = {0: (9, 137), 9: (25, 42), 25: (33, 137), 33: (42, 137), 42: (), 137: ()}
    else:
        selected = {"classifyFlag16": 16, "classifyFlag13": 13, "classifyFlag15": 15}[name]
        require((code[15], code[20], code[112], code[127]) == (16, selected, 1, 8), "Wrong flag or group input")
        require(struct.unpack_from("<I", code, 135)[0] == 1 and struct.unpack_from("<I", code, 141)[0] == 2,
                "Wrong flag class")
        masks = ((32, 38), (48, 57), (67, 76), (86, 94), (118,), (128,))
        short = ((21, 0x73, 146), (113, 0x77, 140), (122, 0x75, 134), (132, 0x75, 140))
        returns = (139, 145, 148)
        edges = {0: (12, 146), 12: (23, 146), 23: (115, 140), 115: (124, 134), 124: (134, 140),
                 134: (), 140: (), 146: ()}
    for pos, opcode, target in short:
        op, rel = struct.unpack_from("<Bb", code, pos)
        require(op == opcode and pos + 2 + rel == target, "Wrong flag branch")
    values = (0x55555555, 0x33333333, 0x0F0F0F0F, 0x00FF00FF, 0xFFFFFFE0, 0xFE01798A)
    for positions, mask in zip(masks, values):
        require(all(struct.unpack_from("<I", code, p)[0] == mask for p in positions), "Wrong flag reduction or mask")
    require(all(code[p] == 0xC3 for p in returns), "Missing flag return")
    check_leaf_edges(edges)
    require(sha(code) == FLAG_DIGESTS[name], "Changed flag instruction")


def flag_witnesses(image):
    """Pin the complete predecessor, variable-index sibling, record layout and following property group."""
    property_record_proof(image)
    property_bodies(image, True)
    for rva, size, lengths, digest in (
        (0xCCF440, 475, (140, 308, 27), "47a78a96f26ca052e15468c6fb326015f994ea92ab72f45d3d23af821d796c77"),
        (0xCCF6B0, 166, (), "6f10ab0ec60457305027137a499361a234f4f68de2dfd9595929e024d9c4505a"),
    ):
        a = image.base + rva
        body = image.span(image.offset(a, size, executable=True), size)
        actual = {x: n for x, n in image.unwind.items() if x < a + size and a < x + n}
        expected = {}
        for n in lengths:
            expected[a] = n
            a += n
        require(actual == expected and sha(body) == digest, "Changed flag witness or unwind regions")
    for start, n in ((0xCCF61B, 5), (0xCCF756, 10)):
        require(read_instruction(image, start, str(n) + "B") == (204,) * n, "Wrong flag alignment")
    lo, hi = image.base + 0xCCF620, image.base + 0xCCF940
    require(not any(a < hi and lo < a + n for a, n in image.unwind.items()), "Flag unwind overlap")
    require(not any(lo <= a < hi for a in image.exports.values()), "Competing flag entry")
    require(len(image.relocations) == len({a for a, n in image.relocations if n == 8}) == 146608,
            "Wrong flag reference inventory")
    for a, n in image.relocations:
        require(a >= hi or a + n <= lo, "Flag fixup overlap")
        ptr, = image.unpack("Q", image.offset(a, n))
        require(not lo <= ptr < hi, "Unexpected flag pointer")


def flag_entries(image):
    from bisect import bisect_right

    # The four apparent short transfers lie inside three instructions in the checked predecessor.
    far, near = tuner_transfers(image, ("flag readers", 0xCCF620, 800))
    require(near == {(0xCCF5CF, 0xCCF637), (0xCCF5FD, 0xCCF623), (0xCCF5FF, 0xCCF649), (0xCCF610, 0xCCF653)},
            "Wrong short transfers into flag readers")
    wanted = {0xCCF620: 4, 0xCCF6B0: 19, 0xCCF760: 1, 0xCCF800: 2, 0xCCF8A0: 15}
    require(len(far) == sum(wanted.values()) and all(sum(dest == a for _, dest in far) == n
                                                    for a, n in wanted.items()), "Wrong flag entries")
    starts = sorted(image.unwind)
    inventory = bytearray()
    for site, dest in sorted(far):
        require_call(image, site, dest)
        i = bisect_right(starts, image.base + site) - 1
        require(i >= 0, "Missing flag caller")
        start = starts[i]
        n = image.unwind[start]
        require(image.base + site + 5 <= start + n, "Flag call crosses owner boundary")
        inventory.extend(struct.pack("<4I", site, dest, start - image.base, start + n - image.base))
        inventory.extend(bytes.fromhex(sha(image.span(image.offset(start, n, executable=True), n))))
        if dest == 0xCCF6B0:
            continue
        lead, op, reg = read_instruction(image, site - 3, "3B")
        require(lead in (0x48, 0x49) and op == 0x8B and reg & 0xF8 == 0xC8, "Missing record pointer in RCX")
        if site == 0xC917BA:
            require(read_instruction(image, site + 5, "3B") == (0x83, 0xF8, 1), "Wrong class-one test")
        else:
            delta = 13 if site == 0xBA3661 else 5
            require(read_instruction(image, site + delta, "2B") == (0x85, 0xC0), "Wrong flag return width")
    require(sha(inventory) == "b1c381b75b158aa59aa305caa0b84e76eef9e2f6bf29aadd13f16bb9b4fbef77",
            "Changed flag calls or enclosing unwind fragments")
    for site, target in ((0xA53FFF, 0xCC9620), (0xBA7284, 0xCC92A0), (0xC9177C, 0xCC9620)):
        require_call(image, site, target)


def flag_bodies(image, original):
    if not original:
        check_linked_predicates(image)
        require(set(image.exports) == set(FLAG_READERS), "Wrong linked flag exports")
        text = [s for s in image.sections if s["exec"]]
        require(len(text) == 1 and text[0]["file_size"] == 620 and text[0]["va"] == image.base + 0x1000,
                "Wrong linked flag extent")
    result = {}
    for name, (rva, size) in FLAG_READERS.items():
        a = image.base + (rva if original else 0x1000 + 160 * sorted(FLAG_READERS).index(name))
        require(original or image.exports[name] == a, "Wrong flag export order")
        code = read_activation_slot(image, a, size, original=original,
                                    flow=lambda body, key=name: flag_flow(body, key))
        result[name] = dict(va=hex(a), rva=hex(a - image.base), fileOffset=image.offset(a, size), size=size,
                            boundary=FLAG_POLICY, entryAnchor="pe-flag-callers" if original else "pe-export",
                            sha256=sha(code), hex=code.hex())
    return result


def flag_originals(image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam identity")
    check_activation_image(image)
    flag_witnesses(image)
    flag_entries(image)
    return flag_bodies(image, True)


def compare_flags(originals, output, obj):
    linked = flag_bodies(output, False)
    parts = read_predicate_object(obj, FLAG_READERS)
    for name in FLAG_READERS:
        require(parts[name].hex() == linked[name]["hex"], "Object and linked flags disagree")
    return [comparison_result(name, originals[name], linked[name]) for name in FLAG_READERS]


# This rule covers only the variable-index reader between two fixed classifiers.
FLAG_INDEX_POLICY = "record-flag-index-x64-v1"
FLAG_INDEX_INPUTS = ["Source/steam_27397970/record_flag_index.cpp", "include/duel_property_record.h",
                     "include/duel_flag_index.h"]
FLAG_INDEX = {"classifyFlag": (0xCCF6B0, 166)}


def flag_index_manifest():
    return [{"name": "classifyFlag", "original": {"rva": "0xccf6b0", "size": 166, "boundary": FLAG_INDEX_POLICY},
             "rebuilt": {"export": "classifyFlag", "boundary": FLAG_INDEX_POLICY}}]


def flag_index_flow(code):
    require(len(code) == 166 and (code[15], code[24], code[120], code[135]) == (16, 1, 1, 8),
            "Wrong flag index field, selection or count")
    require(struct.unpack_from("<6B", code, 19) == (0x8B, 0xCA, 0xD3, 0xE8, 0xA8, 1),
            "Wrong indexed flag shift")
    for pos in (6, 25):
        op, rel = struct.unpack_from("<Hi", code, pos)
        require(op == 0x840F and pos + 6 + rel == 163, "Wrong flag index zero path")
    for pos, opcode, target in ((121, 0x77, 157), (130, 0x75, 151)):
        op, rel = struct.unpack_from("<Bb", code, pos)
        require(op == opcode and pos + 2 + rel == target, "Wrong flag index class branch")
    masks = ((40, 46), (56, 65), (75, 84), (94, 102), (126,), (136,))
    values = (0x55555555, 0x33333333, 0x0F0F0F0F, 0x00FF00FF, 0xFFFFFFE0, 0xFE01798A)
    for positions, mask in zip(masks, values):
        require(all(struct.unpack_from("<I", code, p)[0] == mask for p in positions), "Wrong indexed flag mask")
    require([struct.unpack_from("<I", code, p)[0] for p in (141, 152, 158)] == [0, 1, 2],
            "Wrong indexed flag result")
    require(all(code[p] == 0xC3 for p in (150, 156, 162, 165)), "Missing indexed flag return")
    check_leaf_edges({0: (12, 163), 12: (31, 163), 31: (123, 157), 123: (132, 151),
                      132: (), 151: (), 157: (), 163: ()})
    require(sha(code) == "6f10ab0ec60457305027137a499361a234f4f68de2dfd9595929e024d9c4505a",
            "Changed indexed flag instruction")


def flag_index_callers(image):
    # The complete direct-call inventory and hashes of its enclosing unwind fragments
    # are checked by flag_entries. Eighteen calls take an immediate selector in EDX.
    flag_entries(image)
    immediate = (
        (0x864669, 0x864661, 16), (0xB45A1F, 0xB45A17, 13), (0xBA3B67, 0xBA3B5F, 16),
        (0xBA72B4, 0xBA72A3, 16), (0xBA828F, 0xBA8287, 16), (0xCC078B, 0xCC0783, 16),
        (0xCC9446, 0xCC9436, 16), (0xCC9465, 0xCC9455, 13), (0xCC9947, 0xCC993F, 16),
        (0xCC996A, 0xCC9962, 13), (0xCC9A0F, 0xCC9A07, 13), (0xCCC81D, 0xCCC815, 16),
        (0xCCE1F9, 0xCCE1F4, 16), (0xCCE338, 0xCCE307, 16), (0xCCE351, 0xCCE307, 16),
        (0xCCF9F3, 0xCCF9EE, 15), (0xCFA48D, 0xCFA485, 16), (0xCFE358, 0xCFE350, 16),
    )
    for site, assignment, bit in immediate:
        require_call(image, site, 0xCCF6B0)
        require(read_instruction(image, assignment, "BI") == (0xBA, bit), "Wrong flag selector")
    # The final call gets EDX from R14D. The sole reaching definition also supplies
    # the upper bound of a 14-entry switch in this complete owner.
    require_call(image, 0xD02AC9, 0xCCF6B0)
    require(read_instruction(image, 0xD00603, "BBI") == (0x41, 0xBE, 13) and
            read_instruction(image, 0xD02AC3, "6B") == (0x41, 0x8B, 0xD6, 0x48, 0x8B, 0xC8),
            "Wrong saved flag selector")
    start = image.base + 0xCFE700
    require(image.unwind.get(start) == 20225 and sha(image.span(image.offset(start, 20225, executable=True),
            20225)) == "9fb2533112783f18845a0a6d37b9e4f57a5d7ddd118aaf419fab641d4ed6a6f7",
            "Wrong flag index host or switch tables")


def flag_index_bodies(image, original):
    if original:
        a = image.base + 0xCCF6B0
    else:
        check_linked_predicates(image)
        a = image.base + 0x1000
        text = [s for s in image.sections if s["exec"]]
        require(len(text) == 1 and text[0]["file_size"] == 166 and text[0]["va"] == a and
                image.exports == {"classifyFlag": a}, "Wrong linked flag index extent or export")
    code = read_activation_slot(image, a, 166, original=original, flow=flag_index_flow)
    return {"classifyFlag": dict(va=hex(a), rva=hex(a - image.base), fileOffset=image.offset(a, 166), size=166,
                                 boundary=FLAG_INDEX_POLICY, entryAnchor="pe-flag-index-callers" if original else "pe-export",
                                 sha256=sha(code), hex=code.hex())}


def flag_index_originals(image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam identity")
    check_activation_image(image)
    flag_witnesses(image)
    flag_bodies(image, True)
    flag_index_callers(image)
    return flag_index_bodies(image, True)


def compare_flag_index(originals, output, obj):
    linked = flag_index_bodies(output, False)
    parts = read_predicate_object(obj, FLAG_INDEX)
    key = "classifyFlag"
    require(parts[key].hex() == linked[key]["hex"], "Object and linked flag index disagree")
    return [comparison_result(key, originals[key], linked[key])]


GROUP_POLICY = "record-group-checks-x64-v1"
GROUP_INPUTS = ["Source/steam_27397970/record_groups.cpp", "include/duel_property_record.h"]
GROUP_READERS = {"classifyGroup20Or21": (0xCCF9A0, 38), "hasCombinedGroups": (0xCCFA20, 46)}


def group_manifest():
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": GROUP_POLICY},
         "rebuilt": {"export": name, "boundary": GROUP_POLICY}}
        for name, (rva, size) in GROUP_READERS.items()
    ]


def group_flow(code, name):
    """Check null paths, bit order and all three classification results."""
    require(name in GROUP_READERS and len(code) == GROUP_READERS[name][1], "Invalid group reader")
    require(code[8] == 8, "Wrong group field")
    if name == "classifyGroup20Or21":
        require((code[13], code[26]) == (21, 20), "Wrong group priority")
        branches = ((3, 0x74, 35), (14, 0x73, 22), (27, 0x73, 35))
        require(struct.unpack_from("<I", code, 17)[0] == 2 and struct.unpack_from("<I", code, 30)[0] == 1,
                "Wrong group classification")
        edges = {0: (5, 35), 5: (16, 22), 16: (), 22: (29, 35), 29: (), 35: ()}
        digest = "c4910392f082c214e73740125264ed8229ff2c86b471c56888e722d2515c242e"
    else:
        require((code[11], code[19], code[29]) == (28, 22, 9), "Wrong combined group mask")
        branches = ((3, 0x74, 43), (35, 0x74, 43))
        require(struct.unpack_from("<I", code, 38)[0] == 1, "Wrong combined group result")
        edges = {0: (5, 43), 5: (37, 43), 37: (), 43: ()}
        digest = "2ec8ebe838050ecaea06196f37913d652087bf78bb355ddc22a502a850db8e3a"
    for pos, opcode, target in branches:
        op, rel = struct.unpack_from("<Bb", code, pos)
        require(op == opcode and pos + 2 + rel == target, "Wrong group branch")
    check_leaf_edges(edges)
    require(sha(code) == digest, "Changed group instruction")


def group_witnesses(image):
    """The original nonmember between the two functions has its own unwind record."""
    property_record_proof(image)
    property_bodies(image, True)
    for rva, lengths, digest in (
        (0xCCFA50, (142,), "45f20b23dc6c09bce8c72db1f8e6c2e7eb06b1ffdfe4b379bea9cad6852a1b0f"),
        (0xCC9670, (153,), "e69abe018fc418ce8ea435d9a1fc91a8120369c5451a16ee52212da55ffd2745"),
        (0xC8C940, (136, 32161, 1670), "976e1697b24a05aeaceb934bbc0622504fdc6acc12460708de40bacc6eb109f1"),
    ):
        a = image.base + rva
        size = sum(lengths)
        body = image.span(image.offset(a, size, executable=True), size)
        actual = {x: n for x, n in image.unwind.items() if x < a + size and a < x + n}
        expected = {}
        for n in lengths:
            expected[a] = n
            a += n
        require(actual == expected and sha(body) == digest, "Changed group witness or unwind regions")
    for caller, callee in ((0xD4C8F1, 0xCCF9A0), (0xC8DCF0, 0xCC9670)):
        op, rel = image.unpack("Bi", image.offset(image.base + caller, 5, executable=True))
        require(op == 0xE8 and caller + 5 + rel == callee, "Wrong group call")
    load = image.offset(image.base + 0xC8DCE4, 7, executable=True)
    require(0xC8DCEB + image.unpack("i", load + 3)[0] == 0xCCFA20, "Wrong group callback")
    gap = image.offset(image.base + 0xCCFA18, 8, executable=True)
    require(image.span(gap, 8) == bytes([204]) * 8, "Missing group boundary")


def group_owners(image):
    slots = {a for a, n in image.relocations if n == 8}
    require(len(slots) == len(image.relocations) == 146608, "Wrong group reference inventory")
    for slot in slots:
        rva = image.unpack("Q", image.offset(slot, 8))[0] - image.base
        require(not (0xCCF9A0 <= rva < 0xCCF9D0 or 0xCCFA20 <= rva < 0xCCFA50), "Unexpected group pointer")


def group_bodies(image, original):
    if not original:
        check_linked_predicates(image)
        require(set(image.exports) == set(GROUP_READERS), "Wrong linked group exports")
        text = [s for s in image.sections if s["exec"]]
        require(len(text) == 1 and text[0]["file_size"] == 94, "Bad linked group extent")
        first = text[0]["va"]
    result = {}
    for i, (name, (rva, size)) in enumerate(GROUP_READERS.items()):
        a = image.base + rva if original else first + 48 * i
        require(original or image.exports[name] == a, "Changed group export order")
        code = read_activation_slot(image, a, size, original=original,
                                    flow=lambda body, key=name: group_flow(body, key))
        result[name] = dict(va=hex(a), rva=hex(a - image.base), fileOffset=image.offset(a, size), size=size,
                            boundary=GROUP_POLICY, entryAnchor="pe-group-callers" if original else "pe-export",
                            sha256=sha(code), hex=code.hex())
    return result


def group_originals(image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam identity")
    check_activation_image(image)
    group_witnesses(image)
    group_owners(image)
    return group_bodies(image, True)


def compare_groups(originals, output, obj):
    linked = group_bodies(output, False)
    parts = read_predicate_object(obj, GROUP_READERS)
    for name in GROUP_READERS:
        require(parts[name].hex() == linked[name]["hex"], "Object and linked groups disagree")
    return [comparison_result(name, originals[name], linked[name]) for name in GROUP_READERS]


def field_id_manifest():
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": FIELD_ID_POLICY},
         "rebuilt": {"export": name, "boundary": FIELD_ID_POLICY}}
        for name, (rva, size, *_) in FIELD_IDS.items()
    ]


def field_id_visits(image):
    """Both supplied predicates survive the visitor's optional replacement lookup."""
    require(read_instruction(image, 0x2B2697, "3B") == (0x4C, 0x8B, 0xFA) and
            read_instruction(image, 0x2B26A1, "3B") == (0x48, 0x8B, 0xF0), "Expected R15 and RSI saves")
    require_call(image, 0x2B269C, 0x2474E0)
    # Ten early comparisons and the final conditional move all miss.
    for site in (*range(0x2474E0, 0x2475A8, 20), 0x2475AA):
        rex, op, mode, delta = read_instruction(image, site, "3Bi")
        require((rex, op, mode) == (0x48, 0x8D, 0x15 if site == 0x2475AA else 0x05) and
                all(site + 7 + delta != unit[0] for unit in FIELD_IDS.values()), "Field predicate substituted")
    op, delta = read_instruction(image, 0x245FF3, "Bi")
    require(op == 0xE9 and 0x245FF8 + delta == 0x246000, "Wrong field lookup")
    require_call(image, 0x246025, 0x245EC0)
    for i, (lookup, move, test, alternate, direct) in enumerate(FIELD_ID_VISITS):
        require_call(image, lookup, 0x245FF0)
        # Position zero briefly holds the value in EDX. Position six keeps
        # it in EAX through the branch. All other paths save ECX immediately.
        require(read_instruction(image, move, "2B") == (0x8B, 0xD0 if i == 0 else 0xC8), "Field result width")
        if i == 0:
            require(read_instruction(image, direct - 2, "2B") == (0x8B, 0xCA), "First field result")
        rex, op, mode, branch, jump = read_instruction(image, test, "4Bb")
        require((rex, op, mode, branch) == (0x48, 0x85, 0xF6, 0x74) and
                test + 5 + jump == (direct - 2 if i in (0, 6) else direct), "Wrong field fork")
        require(read_instruction(image, alternate, "2B") == (0xFF, 0xD6) and
                read_instruction(image, direct, "3B") == (0x41, 0xFF, 0xD7) and
                read_instruction(image, direct + 3, "2B") == (0x85, 0xC0), "Field callback or return width")


def field_id_entries(image):
    verify_witnesses(image, FIELD_ID_CALLERS)
    for rva, (n, digest) in FIELD_ID_REFERENCES.items():
        start = image.base + rva
        require(sha(image.span(image.offset(start, n, executable=True), n)) == digest,
                "Changed field lookup dependency")
        require(not any(a < start + n and start < a + w for a, w in image.unwind.items()),
                "Unrecognized field lookup extent")
    table, count, digest = FIELD_ID_TABLE
    start = image.base + table
    n = 32 * count
    require(not any(s["exec"] and s["va"] <= start < s["va"] + s["file_size"] for s in image.sections),
            "Executable skill table")
    raw = image.span(image.offset(start, n), n)
    require(sha(raw) == digest, "Changed skill table")
    sites = {va for va, width in image.relocations if width == 8}
    require(len(sites) == len(image.relocations), "Repeated or non-DIR64 relocation")
    slots = set()
    for i, (value,) in enumerate(struct.iter_unpack("<Q", raw)):
        if value:
            image.offset(value, 1, executable=True)
            slots.add(start + 8 * i)
    require(slots == {site for site in sites if start <= site < start + n}, "Skill pointer relocations")
    # Six event calls use +24. The activation tail uses +0. The secondary
    # tail has a separate eligibility filter before it can load that slot.
    for load in (0xD3F4, 0xD451, 0xD4B0, 0xD50F, 0xD56E, 0xD5CE, 0xCEF9, 0xCF9A):
        require(read_instruction(image, load + 4, "I") == (table + (24 if load >= 0xD390 else 0),),
                "Wrong skill column")
    for call, target in ((0xCEBC, 0x2FE060), (0xCF12, 0x4D440), (0xCF8A, 0xCBB0),
                         (0xCBC7, 0xC900), (0xCFB5, 0x4D440)):
        require_call(image, call, target)
    for entry, size, wrapper, index, field, load, call in FIELD_IDS.values():
        require(0 <= index < count and field in (0, 24) and wrapper == (entry + size + 15) & ~15,
                "Invalid field callback layout")
        end = wrapper + sum(FIELD_ID_CALLERS[wrapper][0])
        singleton_owner(image, entry, (end + 15) & ~15, wrapper, table + 32 * index + field)
        rex, op, mode, delta = read_instruction(image, load, "3Bi")
        require((rex, op, mode) == (0x48, 0x8D, 0x15) and load + 7 + delta == entry, "Wrong RDX predicate")
        require_call(image, call, 0x2B2670)
    field_id_visits(image)


def check_field_id_flow(code):
    if len(code) == 12:
        check_chain_flow(code)
        return
    require(len(code) == 25, "Unexpected field predicate size")
    for pos in (0, 8):
        cmp_op, _, je, jump = struct.unpack_from("<HIBb", code, pos)
        require(cmp_op == 0xF981 and je == 0x74 and pos + 8 + jump == 19,
                "Expected full ECX comparison and local success branch")
    clear, early, move, value, ret = struct.unpack_from("<HBBIB", code, 16)
    require(clear == 0xC033 and early == ret == 0xC3 and move == 0xB8 and value == 1,
            "Expected zero and one returns")


def field_id_body(image, start, size, *, original):
    raw = read_activation_slot(image, start, size, original=original, flow=check_field_id_flow)
    return {"va": hex(start), "rva": hex(start - image.base),
            "fileOffset": image.offset(start, size, executable=True),
            "size": size, "boundary": FIELD_ID_POLICY,
            "entryAnchor": "pe-field-id" if original else "pe-export",
            "sha256": sha(raw), "hex": raw.hex()}


def field_id_originals(image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam target identity")
    check_activation_image(image)
    field_id_entries(image)
    return {name: field_id_body(image, image.base + rva, size, original=True)
            for name, (rva, size, *_) in FIELD_IDS.items()}


def compare_field_ids(originals, output, obj):
    check_linked_predicates(output)
    require(set(output.exports) == set(FIELD_IDS), "Wrong field predicate exports")
    text = [s for s in output.sections if s["exec"]]
    require(len(text) == 1, "Unexpected field code sections")
    bodies = read_predicate_object(obj, FIELD_IDS)
    cursor = text[0]["va"]
    linked = {}
    for name in sorted(output.exports, key=output.exports.get):
        start = output.exports[name]
        require(start == (cursor + 15) & ~15, "Field predicate layout")
        size = FIELD_IDS[name][1]
        right = field_id_body(output, start, size, original=False)
        require(bodies[name].hex() == right["hex"], "Object and linked field predicates disagree")
        linked[name] = right
        cursor = start + size
    require(cursor == text[0]["va"] + text[0]["file_size"], "Unexpected field code extent")
    return [comparison_result(name, originals[name], linked[name]) for name in FIELD_IDS]


# One predicate used by both the seven-position and the distinct-card visitors.
SKILL_RANGE_POLICY = "skill-range-x64-v1"
SKILL_RANGE_SOURCE = "Source/steam_27397970/skill_range.cpp"
SKILL_RANGE_UNIT = ("range11189Or10457", 0x288F0, 28)
SKILL_RANGE_ROWS = (19, 22, 58, 75, 140, 478, 570, 951, 953, 954, 955, 991, 1130)
SKILL_RANGE_CALLERS = {
    0xC490: ((389,), "9ba1d00ccdbdb80fa0df042efe8283c7967a26d6e64bccee83d4ed3f25595277"),
    0x53940: ((1476,), "1bbc8203f5d592e9675f2c39e9ab63c16bda8b2c68ec02ba4ded038fddc3b4c4"),
    0x39F80: ((592,), "d9351199a80eb5afc49703d68c6f61803c21cde8e4ef55fa8e779abf0278f295"),
    0x1610: ((225,), "99ddaf480f650467c8541d384805e0f0f4b57c986372055b23d1ad1cb2d27ec7"),
    0x22D840: ((107,), "726edfac2f1240400f4b715f11cef2f602b5867c211c01830601f8917818f1f1"),
    0x3B930: ((763,), "e139f35cd01785ffc06dcb5ad2e0134ac604d5f76e4694fe1caddcd41e0d2326"),
    0x3BDF0: ((162,), "fe7c04993b8962a9b8973be3d018b6560ba4b71a4f10558a537a559a5343e5b4"),
    0x2FE1B0: ((345,), "fb36483986f5db444eb932c1c38873d89bdc5d29dc63643abb85784bac0a38aa"),
    0x1F3B20: ((137,), "2dc6a593cb6545bea8695c232890bfc9163ab5d6d5d78a38d2c04ae9d4a2d102"),
}


def skill_range_manifest():
    return singleton_manifest(SKILL_RANGE_UNIT, SKILL_RANGE_POLICY)


def skill_range_owners(image):
    """Distinguish the one field owner from every alias of the deck wrapper."""
    table, count, _ = FIELD_ID_TABLE
    _, entry, size = SKILL_RANGE_UNIT
    require(count > 1130, "Short skill table")
    expected = {table + 32 * row + 8: 0x53940 for row in SKILL_RANGE_ROWS}
    expected[table + 32 * 1129] = 0x1F3B20
    spans = ((entry, (entry + size + 15) & ~15), (0x53940, 0x53F10), (0x1F3B20, 0x1F3BB0))
    for site, width in image.relocations:
        require(width == 8, "Unexpected skill relocation")
        target = image.unpack("Q", image.offset(site, 8))[0] - image.base
        if any(start <= target < end for start, end in spans):
            require(expected.pop(site - image.base, None) == target, "Wrong, aliased or interior skill owner")
    require(not expected, "Missing skill owner")
    for site, header in ((0x53BE7, (0x4C, 0x8D, 0x35)), (0x1F3B7E, (0x48, 0x8D, 0x15))):
        rex, op, mode, delta = read_instruction(image, site, "3Bi")
        require((rex, op, mode) == header and site + 7 + delta == entry, "Wrong skill predicate address")


def skill_range_switch(image):
    # The upper group uses one byte per skill and seven possible destinations.
    # The lower group branches directly to its own initializers.
    require(read_instruction(image, 0x53B8A, "I") == (0x53E50,) and
            read_instruction(image, 0x53B92, "I") == (0x53E34,), "Changed skill switch addresses")
    branches = read_instruction(image, 0x53E34, "7I")
    require(branches == (0x53B9B, 0x53BA9, 0x53BC2, 0x53BB7, 0x53BCE, 0x53BE7, 0x53DF6),
            "Changed skill switch destinations")
    keys = read_instruction(image, 0x53E50, "180B")
    require(all(i < len(branches) for i in keys), "Invalid skill switch index")
    active = {951 + n: branches[i] for n, i in enumerate(keys) if branches[i] != 0x53DF6}
    require(active == dict(zip(SKILL_RANGE_ROWS[7:], branches[:6], strict=True)), "Wrong shared skill switch")


def skill_range_entries(image):
    # Reuse the unchanged skill table, alternate route and seven field paths.
    # The replacement lookup must also miss this distinct predicate.
    field_id_entries(image)
    verify_witnesses(image, SKILL_RANGE_CALLERS)
    skill_range_owners(image)
    skill_range_switch(image)
    for site in (*range(0x2474E0, 0x2475A8, 20), 0x2475AA):
        delta, = read_instruction(image, site + 3, "i")
        require(site + 7 + delta != SKILL_RANGE_UNIT[1], "Substituted skill predicate")
    guard = image.base + 0x4ACC0
    require(sha(image.span(image.offset(guard, 126, executable=True), 126)) ==
            "487d2d5ebbbbce41107a32308f19a3dd61fc30eeea95e86c9276f8eb66058d2c", "Changed skill guard")
    require(not any(a < guard + 126 and guard < a + w for a, w in image.unwind.items()), "Skill guard overlap")
    for site, target in ((0x1F3B41, 0x4ACC0), (0x1F3B8D, 0x2B2670), (0x539B2, 0x2FE060),
                         (0x53A12, 0x2FE060), (0x53BFB, 0x39F80), (0x39FA8, 0x2FE060),
                         (0x3A073, 0x1610), (0x3A166, 0x1610), (0x53C11, 0x3B930),
                         (0x53D0E, 0x2FE1B0), (0x53DA9, 0x3BDF0)):
        require_call(image, site, target)
    require(read_instruction(image, 0xC5D7, "I") == (FIELD_ID_TABLE[0] + 8,) and
            read_instruction(image, 0xC5E7, "3B") == (0x41, 0xFF, 0xD1), "Wrong deck dispatcher")
    require(read_instruction(image, 0x53BEE, "3B") == (0x49, 0x8B, 0xFE) and
            read_instruction(image, 0x53BF1, "BI") == (0xBB, 4) and
            read_instruction(image, 0x53BF6, "3B") == (0x48, 0x8B, 0xD7) and
            read_instruction(image, 0x39F9B, "3B") == (0x4C, 0x8B, 0xD2), "Wrong distinct-card arguments")
    # The count can fall back to the ordinary list when the mode is zero.
    # The second pass instead branches on the original tag result alone.
    require(read_instruction(image, 0x39FBC, "2BI") == (0x39, 0xBD, 0x482C) and
            read_instruction(image, 0x53C85, "I") == (1130,) and
            read_instruction(image, 0x53C9B, "4B") == (0x49, 0x0F, 0x45, 0xFE), "Wrong deck follow-up")
    for site in (0x3A02B, 0x3A128):
        require(read_instruction(image, site, "3B") == (0x41, 0xFF, 0xD2), "Expected distinct-card call")
    for site in (0x53CD5, 0x53D5B):
        require(read_instruction(image, site, "4B") == (0xFF, 0xD7, 0x85, 0xC0), "Expected second-pass call")


def check_skill_range_flow(code):
    require(len(code) == 28, "Unexpected skill predicate size")
    # A 32-bit LEA computes the offset. Unsigned JBE accepts four consecutive
    # values. Both success edges lead to the same full-width return.
    lea, _, compare, limit, branch, jump = struct.unpack_from("<HiHBBb", code)
    require(lea == 0x818D and compare == 0xF883 and limit == 3 and branch == 0x76 and 11 + jump == 22,
            "Expected unsigned skill range")
    compare, _, branch, jump = struct.unpack_from("<HIBb", code, 11)
    require(compare == 0xF981 and branch == 0x74 and 19 + jump == 22, "Expected separate ECX comparison")
    clear, early, move, value, ret = struct.unpack_from("<HBBIB", code, 19)
    require(clear == 0xC033 and early == ret == 0xC3 and move == 0xB8 and value == 1,
            "Expected zero and one returns")


def skill_range_originals(image):
    return singleton_original(image, SKILL_RANGE_UNIT, SKILL_RANGE_POLICY, "pe-skill-range",
                              check_skill_range_flow, skill_range_entries)


def compare_skill_range(originals, output, obj):
    return compare_singleton(originals, output, obj, SKILL_RANGE_UNIT, SKILL_RANGE_POLICY, check_skill_range_flow)


# Check two +16 callbacks that read argument seven in the option dispatcher.
OPTION_SEVENTH_POLICY = "option-seventh-x64-v1"
OPTION_SEVENTH_SOURCE = "Source/steam_27397970/option_seventh.cpp"
# Entry, size and (row, key) owners.
OPTION_SEVENTH = {
    "equals3715": (0xE6D490, 14, ((1, 3633),)),
    "nonzeroSeventhArgument": (0xE1DEC0, 10, ((12, 9272), (14, 9486), (17, 10562))),
}
OPTION_SEVENTH_TABLE = (0x13CF8E0, 30, "1e3a2f87324c37e0cdb7ac0d26a999505c2291483cfec8a7e41a0a0ab28b3f85")
OPTION_SEVENTH_ALIASES = (0x13CF730, 22, "6bac3ecbd90ee2f5bc75c11345c4dc3a63091782f3d2d7a3f686b53151e44efe")
OPTION_SEVENTH_CALLERS = {
    0xEEB010: ((29502,), "832b542891fcf2a3fcf172d07bdd62d030fe6dfbae8b676bc083fdadab07d44a"),
    0xEE91A0: ((365,), "8925ab78a7472a2986eea1f642d2d0442587aa9198229ec2863e592def528571"),
    0x22D840: ((107,), "726edfac2f1240400f4b715f11cef2f602b5867c211c01830601f8917818f1f1"),
    0xEE5FE0: ((542, 11515, 455), "b9feb0d00b2b4283308c248c2d48bc9ec0bf5ee8a20b97c171c223c23a105d89"),
    # The other three dispatch calls select distinct tables.
    0xEE9560: ((378, 1935, 25), "ca9cd23d1ac5f7e79d94f1ba0210d5acfc76687867a34c7dfdeacad0213b278c"),
    0xEEA9F0: ((851,), "1231338abee15549d7874f59e99e6fe06ae5aabdcefcd5f9806e7b66ab05a988"),
    0xEF5120: ((7564,), "079e54aeeff9e4e746f2f8470aa386b5310ef358203263a7e1b68f4c3dbd18db"),
    0xEF6EB0: ((12680,), "867d8b4d7169cd0edac9180e3ed438173182765b07665ed408f430d01d30ef3f"),
    0xEE90C0: ((216,), "86c54456c1d15213f2b434c75cf37205bdfe820dd85e955d70f3be91df485219"),
}


def option_seventh_manifest():
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": OPTION_SEVENTH_POLICY},
         "rebuilt": {"export": name, "boundary": OPTION_SEVENTH_POLICY}}
        for name, (rva, size, _) in OPTION_SEVENTH.items()
    ]


def option_seventh_owners(image):
    table, count, table_hash = OPTION_SEVENTH_TABLE
    aliases, length, alias_hash = OPTION_SEVENTH_ALIASES
    for start, n in ((table, 72 * count), (aliases, 4 * length)):
        require(not any(s["exec"] and s["va"] <= image.base + start < s["va"] + s["file_size"]
                        for s in image.sections), "Executable option data")
    raw = image.span(image.offset(image.base + table, 72 * count), 72 * count)
    keys = [struct.unpack_from("<I", raw, i * 72)[0] for i in range(count)]
    require(count == 30 and keys == sorted(set(keys)) and keys[-1] == 65535 and sha(raw) == table_hash,
            "Unexpected option table")
    mapping = image.span(image.offset(image.base + aliases, 4 * length), 4 * length)
    require(length == 22 and sha(mapping) == alias_hash, "Changed option aliases")
    owners = {}
    selected = set()
    for entry, size, rows in OPTION_SEVENTH.values():
        for index, key in rows:
            require(0 <= index < count and keys[index] == key, "Wrong option key")
            owners[table + index * 72 + 16] = entry
            selected.add(key)
    require(len(owners) == 4 and len(selected) == 4, "Duplicate option owner")
    for source, target in struct.iter_unpack("<Hh", mapping):
        require(source not in selected and target not in selected, "Remapped option key")
    slots = set()
    for i in range(count):
        for j in range(16, 72, 8):
            pos = i * 72 + j
            value, = struct.unpack_from("<Q", raw, pos)
            if value:
                image.offset(value, 1, executable=True)
                slots.add(table + pos)
    for site, width in image.relocations:
        pos = site - image.base
        require(width == 8 and not (aliases - 8 < pos < aliases + 4 * length), "Option alias relocation")
        if table - 8 < pos < table + len(raw):
            require(pos in slots, "Unexpected option row relocation")
            slots.remove(pos)
        target = image.unpack("Q", image.offset(site, 8))[0] - image.base
        if any(start <= target < (start + size + 15) & ~15 for start, size, _ in OPTION_SEVENTH.values()):
            require(owners.pop(pos, None) == target, "Wrong, aliased or interior option owner")
    require(not owners and not slots, "Missing option relocation")


def option_seventh_entries(image):
    verify_witnesses(image, OPTION_SEVENTH_CALLERS)
    option_seventh_owners(image)
    for site, target in ((0xEF05DF, 0xEE91A0), (0xEE91EE, 0x22D840), (0xEE9303, 0xEE5FE0),
                         (0xEE9BEE, 0xEE5FE0), (0xEEABC5, 0xEE5FE0), (0xEF6B8D, 0xEE5FE0),
                         (0xEF96BF, 0xEF5120), (0xEF5A63, 0xEE90C0), (0xEF5A96, 0xEE90C0)):
        require_call(image, site, target)
    for site, target, header in ((0xEE91DF, OPTION_SEVENTH_ALIASES[0], (0x48, 0x8D, 0x15)),
                                 (0xEE91FC, OPTION_SEVENTH_TABLE[0], (0x4C, 0x8D, 0x0D))):
        rex, op, mode, delta = read_instruction(image, site, "3Bi")
        require((rex, op, mode) == header and site + 7 + delta == target, "Wrong option lookup")
    # Argument six of the lookup becomes seven for both subsequent calls.
    require(read_instruction(image, 0xEF05D5, "5B") == (0x44, 0x89, 0x74, 0x24, 0x28) and
            read_instruction(image, 0xEE92E7, "3BI") == (0x8B, 0x84, 0x24, 0xB8) and
            read_instruction(image, 0xEE92EE, "4B") == (0x89, 0x44, 0x24, 0x30) and
            read_instruction(image, 0xEE67AE, "2BI") == (0x8B, 0x8D, 0xDC0), "Wrong option argument source")
    require(read_instruction(image, 0xEE92A2, "5B") == (0x48, 0x89, 0x7C, 0x24, 0x68) and
            read_instruction(image, 0xEE600B, "3BI") == (0x48, 0x8B, 0x9D, 0xDF8) and
            read_instruction(image, 0xEE603B, "4B") == (0x48, 0x89, 0x5D, 0xB8) and
            read_instruction(image, 0xEE674A, "4B") == (0x48, 0x8B, 0x75, 0xB8) and
            read_instruction(image, 0xEE674E, "4B") == (0x48, 0x8B, 0x46, 16), "Wrong option row or field")
    # Arguments 5 through 15. Two words and two pointers interrupt the dwords.
    sites = (0xEE67C7, 0xEE67BF, 0xEE67B4, 0xEE67AA, 0xEE679F, 0xEE6794,
             0xEE678A, 0xEE6780, 0xEE6778, 0xEE6773, 0xEE6768)
    for number, site in enumerate(sites, 5):
        prefix = {5: (0x44,), 6: (0x66,), 9: (0x66,), 13: (0x48,), 14: (0x48,)}.get(number, ())
        register = {5: 0x64, 14: 0x74}.get(number, 0x4C)
        expected = (*prefix, 0x89, register, 0x24, 8 * (number - 1))
        require(read_instruction(image, site, f"{len(expected)}B") == expected, "Wrong option argument layout")
    require(read_instruction(image, 0xEE67CC, "2B") == (0xFF, 0xD0) and
            read_instruction(image, 0xEE67CE, "3B") == (0x89, 0x45, 0x88) and
            read_instruction(image, 0xEE67D3, "4B") == (0x85, 0xC0, 0x0F, 0x85), "Wrong option result use")


def check_option_seventh_flow(code):
    require(len(code) in (10, 14), "Unexpected option predicate size")
    clear, cmp_op, mode, base, slot = struct.unpack_from("<H4B", code)
    expected = (0x39, 0x44) if len(code) == 10 else (0x81, 0x7C)
    require(clear == 0xC033 and (cmp_op, mode) == expected and (base, slot) == (0x24, 0x38),
            "Expected comparison of the seventh dword argument")
    op, condition, result, ret = struct.unpack_from("<4B", code, len(code) - 4)
    require(op == 0x0F and condition in (0x94, 0x95) and result == 0xC0 and ret == 0xC3,
            "Expected zero-extended equality result")


def option_seventh_originals(image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam target identity")
    check_activation_image(image)
    option_seventh_entries(image)
    return {name: singleton_body(image, image.base + rva, (name, rva, size), OPTION_SEVENTH_POLICY,
                                 "pe-option-seventh", check_option_seventh_flow, original=True)
            for name, (rva, size, _) in OPTION_SEVENTH.items()}


def compare_option_seventh(originals, output, obj):
    check_linked_predicates(output)
    require(set(output.exports) == set(OPTION_SEVENTH), "Wrong option predicate exports")
    text = [s for s in output.sections if s["exec"]]
    require(len(text) == 1, "Unexpected option code sections")
    bodies = read_predicate_object(obj, OPTION_SEVENTH)
    cursor = text[0]["va"]
    linked = {}
    for name in sorted(output.exports, key=output.exports.get):
        start = output.exports[name]
        require(start == (cursor + 15) & ~15, "Option predicate layout")
        size = OPTION_SEVENTH[name][1]
        right = singleton_body(output, start, (name, start - output.base, size), OPTION_SEVENTH_POLICY,
                               None, check_option_seventh_flow, original=False)
        require(bodies[name].hex() == right["hex"], "Object and linked option predicates disagree")
        linked[name] = right
        cursor = start + size
    require(cursor == text[0]["va"] + text[0]["file_size"], "Unexpected option code extent")
    return [comparison_result(name, originals[name], linked[name]) for name in OPTION_SEVENTH]


# The sole +16 owner uses the +8 wrapper with a zero visitor mode.
POSITION_SCORE_POLICY = "position-score-x64-v1"
POSITION_SCORE_SOURCE = "Source/steam_27397970/position_score.cpp"
POSITION_SCORE = {"signedThresholdSix": (0x93A8D0, 11, (267, 10704))}
POSITION_SCORE_TABLE = (0x137F0F0, 492, "9b25900207d2808d810791c15b5f01eb9151f3858dbea2970bfb8923296f7ab7")
POSITION_SCORE_ALIASES = (0x1382A80, 1143, "179288cfd349102ff9c06f88f0e774090d8cd655381f64d23de95c7bfa98292e")
POSITION_SCORE_CALLERS = {
    0x9592E0: ((29, 433, 1259, 117), "8558516bb44ada6bf0146c0294a175c28acbb99c2633bae9f3b24e82ed87363e"),
    0x957400: ((631, 193, 24), "efeb232cf8ef66e57f87561d4335643164a9e3f5bbccd8664d1bbb95f5668de4"),
    0x954150: ((12976,), "fb4b3fdd3f603f3b660e2fb7abe3925277a8efbbf4c3fecb5002b9600b9a3190"),
    0x953560: ((3052,), "e434e5a2d4d3a8728bfe3bebbb7b6b98d1207c737fe9af875bfb380c18420fe7"),
    0x957750: ((236, 6778, 32), "82880652d98185df5f5f11568e4931c140c74fc9b4fd4615d94d9d9e1f91520e"),
    0x952BC0: ((845,), "f9a97b48ad8acee81427d8b919b6e522d9d6bd45747bb823a806c8ea995dd2eb"),
    0x952F10: ((1514,), "10fcfb91d8b7a24f3e609a257c88b5a0ba9ea7a6ee699136f13f4f24d5b6e8ed"),
    0x8EC220: ((109,), "f68f1a4e27fa3d2d2fbce2cb098438a5034cff67bcf5b9f9ea66fb06b212cda8"),
    0x8EC090: ((44, 332, 12), "d4b202f4dd3297ba73eb24c7a634b1152a9b9f493b23a72b5e28358f24491a63"),
    0x8E38A0: ((563,), "3bac11354f4af0f6a106db92275b164062a92d203e9247c989c39c1e951e454f"),
    0x8E1C70: ((177,), "c0bcd3844cc9f1c2d16433fb2c5ad2f662246579e9f686fec83ac923f07e4257"),
}


def position_score_manifest():
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": POSITION_SCORE_POLICY},
         "rebuilt": {"export": name, "boundary": POSITION_SCORE_POLICY}}
        for name, (rva, size, _) in POSITION_SCORE.items()
    ]


def position_score_owners(image):
    table, count, table_hash = POSITION_SCORE_TABLE
    aliases, length, alias_hash = POSITION_SCORE_ALIASES
    for start, n in ((table, 24 * count), (aliases, 4 * length)):
        require(not any(s["exec"] and s["va"] < image.base + start + n and
                        image.base + start < s["va"] + s["file_size"] for s in image.sections),
                "Executable position score data")
    raw = image.span(image.offset(image.base + table, 24 * count), 24 * count)
    mapping = image.span(image.offset(image.base + aliases, 4 * length), 4 * length)
    require(count == 492 and sha(raw) == table_hash, "Changed position score table")
    require(length == 1143 and sha(mapping) == alias_hash, "Changed position score aliases")
    entries = list(struct.iter_unpack("<HHIQQ", raw))
    keys = [r[0] for r in entries]
    (entry, size, (index, key)), = POSITION_SCORE.values()
    require(keys == sorted(keys) and keys.count(key) == 1 and keys[7] == 19 and
            entries[index] == (key, 0xF204, 0, image.base + 0x8EC220, image.base + entry),
            "Wrong position score owner")
    pairs = list(struct.iter_unpack("<Hh", mapping))
    sources = [src for src, dst in pairs]
    require(sources == sorted(set(sources)) and key not in sources and
            [src for src, dst in pairs if dst == key] == [12150, 13409] and
            all(alias not in keys for alias in (12150, 13409)), "Unexpected position score alias")
    slots = set()
    for i, (_, _, reserved, primary, score) in enumerate(entries):
        require(not reserved and primary, "Missing primary or invalid reserved field")
        for field, value in ((8, primary), (16, score)):
            if value:
                image.offset(value, 1, executable=True)
                slots.add(table + i * 24 + field)
    owner = table + 24 * index + 16
    for site, width in image.relocations:
        pos = site - image.base
        require(width == 8 and not (aliases - 8 < pos < aliases + len(mapping)), "Score alias relocation")
        if table - 8 < pos < table + len(raw):
            require(pos in slots, "Wrong position score relocation")
            slots.remove(pos)
        target = image.unpack("Q", image.offset(site, 8))[0] - image.base
        if entry <= target < (entry + size + 15) & ~15:
            require(pos == owner and target == entry, "Unexpected position score reference")
    require(not slots, "Missing position score relocation")


def position_score_entries(image):
    verify_witnesses(image, POSITION_SCORE_CALLERS)
    position_score_owners(image)
    for site, dst in ((0x959775, 0x957400), (0x9597EC, 0x957750), (0x957433, 0x954150),
                      (0x9576CA, 0x953560), (0x957815, 0x952BC0), (0x95782D, 0x952F10),
                      (0x952EE6, 0x8E38A0), (0x8EC283, 0x8EC090), (0x8EC126, 0x8E38A0),
                      (0x8EC1A2, 0x8E38A0), (0x8EC1F2, 0x8E38A0), (0x8E397A, 0x8E1C70)):
        require_call(image, site, dst)
    table, count, _ = POSITION_SCORE_TABLE
    aliases, length, _ = POSITION_SCORE_ALIASES
    require(read_instruction(image, 0x95742A, "2BI") == (0x41, 0xBE, count - 1) and
            read_instruction(image, 0x957615, "2BI") == (0x41, 0xB9, length - 1) and
            read_instruction(image, 0x95765B, "3BI") == (0x49, 0x8D, 0x95, aliases) and
            read_instruction(image, 0x957693, "5BI") == (0x41, 0x0F, 0xB7, 0x8C, 0xD5, table),
            "Wrong position score lookup")
    require(read_instruction(image, 0x959781, "2B") == (0x8B, 0xC8) and
            read_instruction(image, 0x9597C3, "4B") == (0x89, 0x4C, 0x24, 0x48) and
            read_instruction(image, 0x95786B, "4B") == (0x4B, 0x8D, 0x0C, 0x64) and
            read_instruction(image, 0x957872, "3BI") == (0x4C, 0x8D, 0xBA, table) and
            read_instruction(image, 0x95787F, "4B") == (0x4D, 0x8D, 0x3C, 0xCF),
            "Wrong score index or row stride")
    require(read_instruction(image, 0x957ABF, "4B") == (0x49, 0x8B, 0x47, 16) and
            read_instruction(image, 0x957AD3, "4B") == (0x4D, 0x8B, 0x57, 8) and
            read_instruction(image, 0x957AD7, "5B") == (0x48, 0x89, 0x44, 0x24, 0x60) and
            read_instruction(image, 0x957B3B, "3B") == (0x41, 0xFF, 0xD2),
            "Wrong score field or primary")
    require(read_instruction(image, 0x8EC224, "4BI") == (0x48, 0x8B, 0x84, 0x24, 0xE0) and
            read_instruction(image, 0x8EC22C, "4BI") == (0xC7, 0x44, 0x24, 0x68, 0) and
            read_instruction(image, 0x8EC234, "5B") == (0x48, 0x89, 0x44, 0x24, 0x60) and
            read_instruction(image, 0x8EC09A, "4BI") == (0x4C, 0x8B, 0xB4, 0x24, 0xA0),
            "Wrong score pointer or mode")
    # Row flags select the opposite side first. A failed search allows the other side.
    for site, mode in ((0x8EC18E, 0x8EC179), (0x8EC1E7, 0x8EC1DF)):
        require(read_instruction(image, site, "3B") == (0x49, 0x8B, 0xD6) and
                read_instruction(image, mode, "4BI") == (0x44, 0x8B, 0x8C, 0x24, 0xA8),
                "Wrong visitor arguments")
    require(read_instruction(image, 0x8E38CF, "5B") == (0x48, 0x89, 0x54, 0x24, 0x28) and
            read_instruction(image, 0x8E38E4, "3B") == (0x45, 0x8B, 0xE1) and
            read_instruction(image, 0x8E39B2, "3B") == (0x45, 0x85, 0xE4) and
            read_instruction(image, 0x8E39B5, "2Bi") == (0x0F, 0x84, 0x8E3A72 - 0x8E39BB),
            "Wrong score loop")
    require(read_instruction(image, 0x8E3A80, "5B") == (0x0F, 0xB7, 0x5C, 0x7C, 0x30) and
            read_instruction(image, 0x8E3A85, "2B") == (0x8B, 0xD3) and
            read_instruction(image, 0x8E3A87, "3B") == (0x0F, 0xB6, 0xCB) and
            read_instruction(image, 0x8E3A8A, "3B") == (0xC1, 0xEA, 8) and
            read_instruction(image, 0x8E3A8D, "4B") == (0xFF, 0x54, 0x24, 0x28) and
            read_instruction(image, 0x8E3A91, "4B") == (0x3B, 0xC5, 0x7E, 14),
            "Wrong side, position or signed maximum")


def check_position_score_flow(code):
    require(len(code) == 11, "Unexpected position score length")
    clear, compare, register, _, flag, condition, result, increment, ret = struct.unpack("<H6BHB", code)
    require((clear, compare, register) == (0xC033, 0x83, 0xFA) and
            flag == 0x0F and condition in (0x9E, 0x9F) and result == 0xC0 and
            (increment, ret) == (0xC0FF, 0xC3), "Expected a signed score from the second argument")


def position_score_originals(image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam target identity")
    check_activation_image(image)
    position_score_entries(image)
    return {name: singleton_body(image, image.base + rva, (name, rva, size), POSITION_SCORE_POLICY,
                                 "pe-position-score", check_position_score_flow, original=True)
            for name, (rva, size, _) in POSITION_SCORE.items()}


def compare_position_score(originals, output, obj):
    check_linked_predicates(output)
    require(set(output.exports) == set(POSITION_SCORE), "Wrong position score exports")
    text = [s for s in output.sections if s["exec"]]
    require(len(text) == 1, "Unexpected position score code sections")
    bodies = read_predicate_object(obj, POSITION_SCORE)
    cursor = text[0]["va"]
    linked = {}
    for name in sorted(output.exports, key=output.exports.get):
        start = output.exports[name]
        require(start == (cursor + 15) & ~15, "Position score layout")
        size = POSITION_SCORE[name][1]
        right = singleton_body(output, start, (name, start - output.base, size), POSITION_SCORE_POLICY,
                               None, check_position_score_flow, original=False)
        require(bodies[name].hex() == right["hex"], "Object and linked position scores disagree")
        linked[name] = right
        cursor = start + size
    require(cursor == text[0]["va"] + text[0]["file_size"], "Unexpected position score code extent")
    return [comparison_result(name, originals[name], linked[name]) for name in POSITION_SCORE]


# The two-argument helper has direct callers and returns a column index.
COLUMN_HELPER_POLICY = "position-column-helper-x64-v1"
COLUMN_HELPER_UNIT = ("positionColumn", 0x2BBA00, 83)
COLUMN_HELPER_SOURCE = "Source/steam_27397970/position_column_helper.cpp"
COLUMN_HELPER_CALLERS = {
    0x2C3480: ((3254,), "370b7732c972aaa0c843b0689ffc22b5aec353c6b8e0235821ac87413ca3ddc9"),
    0x2D4400: ((31141,), "62b5d514b4e43cae8b568e400e8cbb268666b7fd0623dfae323f6eae3500a4c9"),
    0x6A9FA0: ((28606,), "d69967b919c9132432f52c0109183d20e3df5a4b4e4484b362e91f7180135c1e"),
    0x6DED00: ((23264,), "c57a321c35a4a06353d7193ec6f45968d32144ffae0f9a8ee50c689616ded34b"),
    0x6EFEA0: ((22512,), "9e467e5b25ba4cd52942a44d4ea76cca4df6eee9a0430f874d4f7327de1c5bb9"),
    0x9BD350: ((49157,), "849f64a00ed09a05b7cf4dee435c215fdcc82c4674d9d739a64c8785e22153fd"),
    0xAC9F70: ((40572,), "6d8c40f59344306ed5446813750bbafc57aba59f68c050169e5a0f2a18b1f826"),
}
COLUMN_HELPER_SITES = (
    0x2C3E0A, 0x2C3EAC, 0x2DA491, 0x6B02BD, 0x6E0D88, 0x6E1051, 0x6E105D,
    0x6F259E, 0x6F25AA, 0x9C5008, 0xACA1A2, 0xAD0E41, 0xAD1C06, 0xAD1C11,
)


def column_helper_manifest():
    return singleton_manifest(COLUMN_HELPER_UNIT, COLUMN_HELPER_POLICY)


def column_helper_entries(image):
    verify_witnesses(image, COLUMN_HELPER_CALLERS)
    _, rva, size = COLUMN_HELPER_UNIT
    for site in COLUMN_HELPER_SITES:
        require_call(image, site, rva)
    end = (rva + size + 15) & ~15
    for address, width in image.relocations:
        require(width == 8, "Unexpected column helper relocation width")
        target = image.unpack("Q", image.offset(address, width))[0] - image.base
        require(not rva <= target < end, "Unexpected column helper pointer")
    # Signed bytes, zero-extended words and full dword arguments all occur.
    require(read_instruction(image, 0x6F2597, "4B") == (0x0F, 0xBE, 0x50, 1) and
            read_instruction(image, 0x6F259B, "3B") == (0x0F, 0xBE, 0x08) and
            read_instruction(image, 0x6E1049, "4B") == (0x0F, 0xB7, 0x53, 4) and
            read_instruction(image, 0x6E104D, "4B") == (0x0F, 0xB7, 0x4B, 2) and
            read_instruction(image, 0x2C3E05, "3B") == (0x41, 0x8B, 0xD6) and
            read_instruction(image, 0x2C3E08, "2B") == (0x8B, 0xCD), "Wrong column helper input")
    require(read_instruction(image, 0xACA1A9, "4B") == (0x85, 0xC0, 0x78, 0x4B) and
            read_instruction(image, 0x6E1062, "2B") == (0x3B, 0xC7) and
            read_instruction(image, 0x6F25AF, "2B") == (0x3B, 0xC3) and
            read_instruction(image, 0xAD1C16, "2B") == (0x3B, 0xD8) and
            read_instruction(image, 0x2C3E30, "4B") == (0x89, 0x44, 0x24, 40) and
            read_instruction(image, 0x2C3E37, "4BI") == (0xC7, 0x44, 0x24, 32, 52),
            "Wrong signed column test, pair comparison or selector")
    require_call(image, 0x2C3E3F, 0x2B2CE0)


def check_column_helper_flow(code):
    """Three signed partitions, each ending in a reflected or unmodified index."""
    require(len(code) == 83, "Unexpected column helper length")
    pos = 0
    edges = {}

    def instruction(fmt, *expected, destination=None, terminal=False):
        nonlocal pos
        start = pos
        pos += struct.calcsize("<" + fmt)
        require(pos <= len(code), "Short column helper instruction")
        operands = struct.unpack_from("<" + fmt, code, start)
        require(operands[:len(expected)] == expected, "Wrong column helper operation or operand")
        if destination is not None:
            require(pos + operands[-1] == destination, "Wrong column helper branch target")
            edges[start] = (pos, destination)
        else:
            edges[start] = () if terminal else (pos,)

    def reflection(register):
        instruction("2B", 0x2B, register)
        instruction("3B", 0x45, 0x85, 0xC0)
        instruction("3B", 0x0F, 0x45, 0xC1)
        instruction("B", 0xC3, terminal=True)

    instruction("3B", 0x44, 0x8B, 0xC1)
    instruction("BI", 0xB8)
    instruction("3B", 0x83, 0xFA, 4)
    instruction("Bb", 0x7F, destination=29)
    instruction("BI", 0xB9)
    instruction("2B", 0x8B, 0xC2)
    reflection(0xCA)
    instruction("3B", 0x83, 0xFA, 6)
    instruction("Bb", 0x7F, destination=61)
    instruction("BI", 0xB9)
    instruction("BI", 0xB8)
    instruction("3B", 0x0F, 0x44, 0xC1)
    instruction("BI", 0xB9)
    reflection(0xC8)
    instruction("3B", 0x83, 0xFA, 11)
    instruction("Bb", 0x7F, destination=69)
    instruction("3B", 0x8D, 0x42, 0xF9)
    instruction("BI", 0xB9)
    reflection(0xC8)
    require(pos == len(code), "Trailing column helper code")
    check_leaf_edges(edges)


def column_helper_originals(image):
    return singleton_original(image, COLUMN_HELPER_UNIT, COLUMN_HELPER_POLICY, "pe-position-column-helper",
                              check_column_helper_flow, column_helper_entries)


def compare_column_helper(originals, output, obj):
    return compare_singleton(originals, output, obj, COLUMN_HELPER_UNIT, COLUMN_HELPER_POLICY, check_column_helper_flow)


# Single scalar entry used in a signed score calculation.
SCORE_COMPLEMENT_POLICY = "score-complement-x64-v1"
SCORE_COMPLEMENT_UNIT = ("complementWithFloor", 0x8E1710, 18)
SCORE_COMPLEMENT_SOURCE = "Source/steam_27397970/score_complement.cpp"
SCORE_COMPLEMENT_CALLERS = {
    0x902300: ((58467,), "60d5d35dbdfb30b7681c7d8766b1a2e9773296094c0c5ca4b265921c47a04519"),
    0xA45710: ((48,), "7f8c0d967d3f5d8c1667af65472ae8c057de52a6fcf576d575f8ef6ce02fa7c2"),
    0xA47480: ((18,), "a364c01d451851a6c3ade5c69a362585f35f9e03570998907548a982f20747ec"),
}


def score_complement_manifest():
    return singleton_manifest(SCORE_COMPLEMENT_UNIT, SCORE_COMPLEMENT_POLICY)


def score_complement_entries(image):
    verify_witnesses(image, SCORE_COMPLEMENT_CALLERS)
    _, rva, size = SCORE_COMPLEMENT_UNIT
    end = (rva + size + 15) & ~15
    for address, width in image.relocations:
        require(width == 8, "Unexpected score complement relocation width")
        target = image.unpack("Q", image.offset(address, width))[0] - image.base
        require(not rva <= target < end, "Unexpected score complement pointer")

    # Either contribution can be absent. Both use the same signed dword reader.
    for site in (0x90DCD1, 0x90DD19):
        require_call(image, site, 0x8EFCC0)
    op, delta = read_instruction(image, 0x8EFCC8, "Bi")
    require(op == 0xE9 and 0x8EFCCD + delta == 0xA45710, "Wrong score reader destination")
    require(read_instruction(image, 0x90DCD8, "BI") == (0xB8, 0x51EB851F) and
            read_instruction(image, 0x90DD22, "BI") == (0xB8, 0x51EB851F) and
            all(read_instruction(image, site, "5B") == (0xF7, 0xE9, 0xC1, 0xFA, 5)
                for site in (0x90DCDD, 0x90DD27)), "Wrong signed score contributions")
    require_call(image, 0x90DD42, 0xA47480)
    op, condition, delta = read_instruction(image, 0x90DD37, "BBi")
    require(read_instruction(image, 0x90DD35, "2B") == (0x85, 0xDB) and
            (op, condition, 0x90DD3D + delta) == (0x0F, 0x84, 0x90DAC1) and
            read_instruction(image, 0x90DD47, "5B") == (0x83, 0xF8, 4, 0x7F, 0x1D),
            "Wrong zero or signed bypass")
    require(read_instruction(image, 0x90DD4C, "2B") == (0x8B, 0xCB), "Wrong score complement input")
    require_call(image, 0x90DD4E, rva)
    # The low 32 bits of the product feed a signed division by one million.
    require(read_instruction(image, 0x90DD53, "3B") == (0x6B, 0xC8, 127) and
            read_instruction(image, 0x90DD56, "BI") == (0xB8, 0x431BDE83) and
            read_instruction(image, 0x90DD5B, "4B") == (0xF7, 0xE9, 0x8B, 0xDA) and
            read_instruction(image, 0x90DD5F, "3B") == (0xC1, 0xFB, 18) and
            read_instruction(image, 0x90DD77, "4B") == (0x45, 0x0F, 0x4F, 0xF4),
            "Wrong score complement consumption")


def check_score_complement_flow(code):
    """Signed upper cap, subtraction in EAX and one terminal return."""
    require(len(code) == 18, "Unexpected score complement length")
    require(struct.unpack_from("<B", code)[0] == 0xB8 and
            struct.unpack_from("<2B", code, 5) == (0x3B, 0xC8) and
            struct.unpack_from("<3B", code, 7) == (0x0F, 0x4F, 0xC8) and
            struct.unpack_from("<B", code, 10)[0] == 0xB8 and
            struct.unpack_from("<2B", code, 15) == (0x2B, 0xC1) and code[17] == 0xC3,
            "Wrong score complement operation or operand")
    check_leaf_edges({0: (5,), 5: (7,), 7: (10,), 10: (15,), 15: (17,), 17: ()})


def score_complement_originals(image):
    return singleton_original(image, SCORE_COMPLEMENT_UNIT, SCORE_COMPLEMENT_POLICY, "pe-score-complement",
                              check_score_complement_flow, score_complement_entries)


def compare_score_complement(originals, output, obj):
    return compare_singleton(originals, output, obj, SCORE_COMPLEMENT_UNIT, SCORE_COMPLEMENT_POLICY,
                             check_score_complement_flow)


# Two filters passed through the same tenth argument, one also through a fifth.
RECURSIVE_FILTER_POLICY = "recursive-filter-x64-v1"
RECURSIVE_FILTER_SOURCE = "Source/steam_27397970/recursive_filter.cpp"
RECURSIVE_FILTERS = {
    "atMostSixWithZero": (0x8EA540, 19),
    "secondNotThirteen": (0x95AF20, 9),
}
RECURSIVE_FILTER_CALLERS = {
    0x964790: ((51864,), "c7bbe2928f74eb06ba61784707e8da8e9fd6ade4f3f85bd3350be42a1fdfe014"),
    0x972900: ((667, 10010, 34), "66d8b097d832c1710cfadad32f65227cb9df50a83400eccaf3377dca0d98aa9e"),
    0xA07180: ((27019,), "4b23c354e240435c3ac126ccc49799a0abc8119a89a55ab233a6908469e65fb5"),
    0x8E4170: ((131, 14, 3284, 236, 91), "3798dd1daeab06ff5238e36587ed81094dfaa881e64892342a075818676d1065"),
    0xA0DE60: ((131,), "777b117766a0d41dea5e11d3a71c15861b06a9eb9763c266cad1a0f62ea59248"),
    0xA0DB10: ((841,), "c15c007349ff2629061b85180d18f724a351285c7424cc339ce6615e9c847295"),
    0x8E5020: ((211,), "d52e43a3df78f66bcb79d624284ca52df420ce7093eef0a104c833ab41c960cc"),
    0x8E5290: ((782,), "5371ac8b8f9a8d00e83a26a3cb880573007fa1e76411fa71be119c2940609702"),
    0x963350: ((291,), "1a4be4bc27899fbe8be6620d879f63ed8ca6282e23c860eb8ef6dce7b0496942"),
    0xA06F10: ((618,), "b6bc1432e40ec8ef89686516dea2661d0d8dfbaa484ad95b075cfab24af57b53"),
    0x8E3B50: ((160,), "a0847db13ea5a700f07c95b5fea14340db7db6ffdd9231276708dd76cf5e870d"),
    0x643140: ((143,), "1e220a69fcbc12b5d7a23e41fb9d8003a7d2f641232dd86c89434da7bf0e0441"),
    0x114D250: ((904,), "322c240572f1834e8d99599d2f6099cfeec8186902f2f92aac924c9678b82a5e"),
    0x114D610: ((1645,), "ceade4e65f9e994f08ff041c9166279b8dfb782d1e67dbe43e018314b5881243"),
    0xAE0A60: ((44, 101, 243, 37), "e920d8c45ccfa38c9a22ed495af869de8056bef4f764f779edf4a4042ac8be24"),
    0x11413B0: ((30,), "88d809d5cbea3212e449cd454d0bd66f0cec5c9e19447c896dac2f818703c4f9"),
}

# Both recursive consumers, the three forwards of an existing filter, and
# the downstream transfers to other helpers. No caller receives match credit.
RECURSIVE_FILTER_TRANSFERS = {
    0x964790: (0x966408, 0x966FD6, 0x967697, 0x96779E, 0x9678A6, 0x967942, 0x967BE3),
    0x972900: (0x973934,),
    0x8E5290: (0x9680DD, 0x968463, 0x968560, 0x968872, 0x9688FC, 0x96898C, 0x968A1A, 0x968B36),
    0x963350: (0x968B7B,),
    0xA0DE60: (0x968D02,),
    0xA0DB10: (0x97109C, 0x9711F7, 0xA0DEB9),
    0xA07180: (0xA0DE16,),
    0xA06F10: (0xA075D2, 0xA07787, 0xA07CDE, 0xA07DAD, 0xA08355, 0xA086D4, 0xA08B58,
               0xA096E7, 0xA09BF3, 0xA0A0CA, 0xA0A28B, 0xA0A529, 0xA0C193),
    0x8E5020: (0x97524A,),
    0x8E4170: (0x8E5087,),
}

# The three dword producers precede each indirect call in this order.
# Columns give the start, the call, and the callback register number.
RECURSIVE_FILTER_VISITS = (
    (0x96498B, 0x964995, 0), (0x964A0B, 0x964A12, 0), (0x964A97, 0x964AA1, 0),
    (0x964B1B, 0x964B22, 0), (0x96830A, 0x968314, 0),
    (0x972BCD, 0x972BD4, 15), (0x9743C5, 0x9743CF, 0), (0x9744B5, 0x9744BF, 13),
    (0x9745E0, 0x9745E7, 0), (0x9746F1, 0x9746FB, 0), (0x974906, 0x974910, 15),
    (0x974D78, 0x974D82, 15), (0x974F23, 0x974F2D, 0),
    (0x8E5493, 0x8E549E, 10), (0x963406, 0x963410, 14), (0xA07A2B, 0xA07A34, 0),
    (0xA06F82, 0xA06F8C, 0), (0x8E4757, 0x8E4762, 0), (0x8E48C7, 0x8E48D2, 0),
    (0x8E4A05, 0x8E4A10, 0), (0x8E4DA9, 0x8E4DB0, 9),
)


def recursive_filter_manifest():
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": RECURSIVE_FILTER_POLICY},
         "rebuilt": {"export": name, "boundary": RECURSIVE_FILTER_POLICY}}
        for name, (rva, size) in RECURSIVE_FILTERS.items()
    ]


def recursive_filter_visit(image, start, call, register):
    # The enclosing digests also bind each source register and branch target.
    third = read_instruction(image, start, "3B")
    require(third in ((0x45, 0x33, 0xC0), (0x44, 0x8B, 0xC3), (0x44, 0x8B, 0xC6),
                      (0x44, 0x8B, 0xC7)), "Expected a dword index")
    pos = start + 3
    for target in (2, 1):
        if target == 2 and read_instruction(image, pos, "B") == (0xBA,):
            require(read_instruction(image, pos + 1, "I")[0] in (13, 14, 16), "Unexpected position")
            pos += 5
        else:
            if read_instruction(image, pos, "B") == (0x41,):
                pos += 1
            op, mode = read_instruction(image, pos, "2B")
            require(op == 0x8B and mode >> 3 == 24 + target, "Wrong dword argument")
            pos += 2
    require(pos == call, "Wrong indirect call offset")
    if register >= 8:
        require(read_instruction(image, pos, "B") == (0x41,), "Missing high register")
        pos += 1
    require(read_instruction(image, pos, "2B") == (0xFF, 0xD0 + register % 8), "Wrong callback")
    pos += 2
    if call in (0x964995, 0x964A12, 0x964AA1, 0x964B22):
        require(read_instruction(image, pos, "3B") == (0x41, 0x3B, 0xC6), "Wrong ranking operand")
    else:
        if call in (0x8E4A10, 0x8E4DB0):
            require(read_instruction(image, pos, "2B") == (0x8B, 0xF8), "Missing saved result")
            pos += 2
        require(read_instruction(image, pos, "2B") == (0x85, 0xC0), "Expected a dword result")


def recursive_filter_entries(image):
    verify_witnesses(image, RECURSIVE_FILTER_CALLERS)
    for rva, size in RECURSIVE_FILTERS.values():
        for offset in range(rva, (rva + size + 15) & ~15):
            require(struct.pack("<Q", image.base + offset) not in image.data, "Unexpected filter pointer")

    # Six address loads select a filter. One additional load compares its identity.
    for site in (0x9651BB, 0x9651E1, 0x9663D7, 0x966F99, 0x967AF9, 0x967B9C, 0x97391F):
        name = "secondNotThirteen" if site == 0x9651BB else "atMostSixWithZero"
        rex, op, mode, delta = read_instruction(image, site, "3Bi")
        require((rex, op, mode) == (0x48, 0x8D, 5) and site + 7 + delta == RECURSIVE_FILTERS[name][0],
                "Wrong filter load")
    for site in (0x9651C2, 0x9651E8):
        op, delta = read_instruction(image, site, "Bi")
        require(op == 0xE9 and site + 5 + delta == 0x967656, "Wrong shared filter branch")
    require(read_instruction(image, 0x967B00, "4B") == (0x48, 0x39, 0x45, 0xC0) and
            read_instruction(image, 0x967B04, "2B") == (0x0F, 0x84), "Wrong identity comparison")
    for site in (0x9663E0, 0x966FA0, 0x967656, 0x967BA3, 0x97392D):
        slot = 0x20 if site == 0x97392D else 0x48
        require(read_instruction(image, site, "5B") == (0x48, 0x89, 0x44, 0x24, slot),
                "Wrong outgoing filter argument")
    require(read_instruction(image, 0x9647D3, "3BI") == (0x48, 0x8B, 0x8D, 0x1B8) and
            read_instruction(image, 0x9647DA, "4B") == (0x48, 0x89, 0x4D, 0xC0) and
            read_instruction(image, 0x97292E, "4BI") == (0x4C, 0x8B, 0xBC, 0x24, 0x110) and
            read_instruction(image, 0x97297C, "4BI") == (0x4C, 0x89, 0xBC, 0x24, 0x80),
            "Wrong incoming filter argument")
    # The other identity test selects neither of these two filters.
    rex, op, mode, delta = read_instruction(image, 0x97296C, "3Bi")
    require((rex, op, mode, 0x972973 + delta) == (0x4C, 0x8D, 0x0D, 0x971710) and
            read_instruction(image, 0x972A1D, "3B") == (0x4D, 0x3B, 0xF9), "Wrong alternate identity")
    # The wrapper clears the seventh argument. The later R13 call cannot
    # forward a surviving R9 from this path.
    require(read_instruction(image, 0x8E504C, "2B") == (0x33, 0xDB) and
            read_instruction(image, 0x8E5079, "5B") == (0x48, 0x89, 0x5C, 0x24, 0x30) and
            read_instruction(image, 0x8E41BC, "3BI") == (0x48, 0x8B, 0x85, 0x670) and
            read_instruction(image, 0x8E41C3, "4B") == (0x48, 0x89, 0x45, 0x90) and
            read_instruction(image, 0x8E4D73, "4B") == (0x4C, 0x8B, 0x6D, 0x90),
            "Wrong auxiliary filter guard")
    for target, sites in RECURSIVE_FILTER_TRANSFERS.items():
        for site in sites:
            require_call(image, site, target)
    for visit in RECURSIVE_FILTER_VISITS:
        recursive_filter_visit(image, *visit)


def check_recursive_filter_flow(code):
    """Check all operations and branch endpoints, leaving comparisons to the byte matcher."""
    if len(code) == 9:
        require(struct.unpack_from("<4B", code) == (0x33, 0xC0, 0x83, 0xFA) and
                struct.unpack_from("<4B", code, 5) == (0x0F, 0x95, 0xC0, 0xC3),
                "Expected a dword inequality")
        check_leaf_edges({0: (2,), 2: (5,), 5: (8,), 8: ()})
        return
    require(len(code) == 19, "Unexpected filter size")
    require(struct.unpack_from("<2B", code) == (0x83, 0xFA) and code[3] == 0x7F and
            struct.unpack_from("<4B", code, 5) == (0x45, 0x85, 0xC0, 0x75) and
            struct.unpack_from("<BIB", code, 10) == (0xB8, 1, 0xC3) and
            struct.unpack_from("<3B", code, 16) == (0x33, 0xC0, 0xC3), "Expected signed bound and zero index")
    for offset in (4, 9):
        require(offset + 1 + struct.unpack_from("<b", code, offset)[0] == 16, "Wrong rejection path")
    check_leaf_edges({0: (3,), 3: (5, 16), 5: (8,), 8: (10, 16), 10: (15,), 15: (), 16: (18,), 18: ()})


def recursive_filter_body(image, start, size, *, original):
    raw = read_activation_slot(image, start, size, original=original, flow=check_recursive_filter_flow)
    return {"va": hex(start), "rva": hex(start - image.base),
            "fileOffset": image.offset(start, size, executable=True),
            "size": size, "boundary": RECURSIVE_FILTER_POLICY,
            "entryAnchor": "pe-recursive-filter" if original else "pe-export",
            "sha256": sha(raw), "hex": raw.hex()}


def recursive_filter_originals(image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam target identity")
    check_activation_image(image)
    recursive_filter_entries(image)
    return {name: recursive_filter_body(image, image.base + rva, size, original=True)
            for name, (rva, size) in RECURSIVE_FILTERS.items()}


def compare_recursive_filters(originals, output, obj):
    check_linked_predicates(output)
    require(set(output.exports) == set(RECURSIVE_FILTERS), "Wrong recursive filter exports")
    text = [s for s in output.sections if s["exec"]]
    require(len(text) == 1, "Unexpected filter code sections")
    bodies = read_predicate_object(obj, RECURSIVE_FILTERS)
    cursor = text[0]["va"]
    linked = {}
    for name in sorted(output.exports, key=output.exports.get):
        start = output.exports[name]
        require(start == (cursor + 15) & ~15, "Recursive filter layout")
        size = RECURSIVE_FILTERS[name][1]
        right = recursive_filter_body(output, start, size, original=False)
        require(bodies[name].hex() == right["hex"], "Object and linked recursive filters disagree")
        linked[name] = right
        cursor = start + size
    require(cursor == text[0]["va"] + text[0]["file_size"], "Unexpected filter code extent")
    return [comparison_result(name, originals[name], linked[name]) for name in RECURSIVE_FILTERS]


# Two helpers use the same 228-byte position context. Callers remain separate.
SIDE_POSITION_POLICY = "side-position-x64-v1"
SIDE_POSITION_SOURCE = "Source/steam_27397970/side_position.cpp"
SIDE_POSITION_INPUTS = [SIDE_POSITION_SOURCE, "include/position_context.h"]
SIDE_POSITION_HEADER_SHA256 = "61cbeb0f953a5c824e2aed29024d8a78c3476655bc903c6fc01d125dbab8f598"
SIDE_POSITIONS = {
    "setSideValue": (0xBA8BA0, 19),
    "oppositePositionAtLeastSeven": (0xBA8C50, 22),
}
SIDE_POSITION_CALLERS = {
    0x2E5BD0: ((153, 5294, 84, 8707), "bfe3b35fef405b9da1b342e83c3f86bb947d2a5315a76529385266a82b69f0f6"),
    0x843650: ((2303,), "2a1437923e9aeab5e56f0493c75a384d88975de51b70d0ff8dc81ff9d0e01871"),
    0x8E34E0: ((147,), "55cc9bca05a59cb7d729055179fb7b6c13607ee55abdf3921e54cfe9dbb6b447"),
    0x8E3580: ((794,), "24b97bb4c4207116ad15dbca2245d200d3629bbb53a3555d07e45dd11aac2222"),
    0x929920: ((43, 339, 128), "559ed0ef310e009548ee58a617f91ee67d5bc00fb336bb6a1b2ace333d8bd034"),
    0x92AD10: ((167, 364, 34), "a7083d6e48c4946b60d7a244ededd538d208d3e456ca4d20737f5ef8b92051df"),
    0x937BD0: ((2775,), "5a9f99800349db745358904ce083b107650a6614d2304e05e7b6e0931b7eb46d"),
    0xA1E1C0: ((75989,), "88bf9b4dd8b88a0ad7d0b62af49278eeddc520bd99305c0f7e66aea486535229"),
    0xAA64B0: ((1580,), "f6120f1c03ffc908288ab9c8bac32ef86f4f4f1c5f327f6a38596209fc5f5cbd"),
    0xAA7C50: ((134,), "201b7ed9a5ef2b82053001458f70d772f79b4da6c1f5d4f070e31dbad9991245"),
    0xAA7CE0: ((1014,), "e08a6872acba1c04742ca709e6e371bc8e885b7e74012e098d6499002741c9d4"),
    0xAA80E0: ((190, 144, 29), "214794ea80f54500a309b63919b82feb9de1e1074318ab70eb43c4c8a4b12f20"),
    0xAA8250: ((142,), "3ffd8b6d604a1c299ab82b87160b141f9ed6e1ce0222dfbfffe3d4ab00e459f2"),
    0xAA82E0: ((157,), "42d7bd351a8d76dc7aac4943a7e9a0134e7ed6b834acb0e2bdefc75832fc195b"),
    0xAA8380: ((198,), "ea170762e6c2229b66f29d0899cca30e7d23cdc7c38cc8c4ab4652180d2da606"),
    0xBA8C70: ((256,), "0daf7a561b1d0dc53f01ebc8b653a0ff8d2ab0e9ccd18072358d3ebf8e2d3f5e"),
    0xBC9AB0: ((277,), "9267fd7d0d4ce809e9847fb08708a478130c6e253b89a74469d7c51c51526fce"),
    0xBDC900: ((29537,), "06b59cce8bafd8205df0f354c667f7aeac321aebc34845e25e929f38a281783e"),
    0xBEB4F0: ((600,), "912ccd55cd8dac808501806e9878726642c2dd044190eb9fd38361b736ed8b50"),
    0xBF5C10: ((32644,), "d70fdc8ac5db60abb0f2a5b9483f3ce05d22a94ecb5660f3ddaa022ac91a3fbb"),
    0xC01A90: ((512,), "e4867415b7bafd728b2ae645918a2815bc6c0a3b9c9b5ad72d0adc52e3ec8a04"),
    0xC31040: ((1502,), "41874f124d525ff43ace7fb977be2d2ae85ac4b47c730c47d8943f7bc9ee2153"),
    0xC336F0: ((42, 53, 2654, 157, 95), "aef69c967e0ee2edd10ee6ea1429e1970e9fc36bd9835da61995dc6c5bc40e6b"),
    0xC353F0: ((1824,), "694691882a46a979364efc614536215debf7d2f225fb5ff74337c1449f0c4608"),
    0xC35B10: ((3065,), "e106357712f7cee2992d02d4d0f611212a8625f5e55c01a95881194091eaba9c"),
    0xC36710: ((1610,), "ba022f57ee49bb806f4ca285baad2d3d86c218cf2ccd10d3e95b87ab7f0be21f"),
    0xC36D60: ((7565,), "779f05e1f2c8686c74b6e6eba4a45edab804fcfa04999ff33343c873f486b8a9"),
    0xC5F900: ((4659,), "4cda0b9006217c8d6274c1b74ced4172d80cc937537be940c26df755c1df41c6"),
    0xC64700: ((54143,), "c4e4ee4590df8af88df3d293b24c52e998891fcce49a46a691f3d0c3148122c5"),
    0xC72870: ((36681,), "58a5a8d55e5f46129513be8986053a112aa5e514e75a713bfa3aeba4ec175b8f"),
    0xC7B7C0: ((623,), "c5f1a43fab7457e82b1d766944f5ef8c3dfe16a44bc6191975ed74bc29a92aba"),
    0xC7FCE0: ((1588,), "06e1396bb5c5a208796f2a35c3d06316acee5d07354182e68f04493db9da741a"),
    0xF07870: ((89, 245, 33), "7783c6496fe92e3ec946a6540cd237cb341038262c413fdc15bc075fa5b1b8d5"),
    0xFC4BA0: ((431,), "898f2d68c646cadd278c7950531a025553fc64ad07fb341f970f501a5fdac7a9"),
    0xFC82E0: ((676,), "b1f0864d702cf5d41aeeffbb303edff8cf550e49283fb590cac4e2b8d8c9ec35"),
    0xFC8590: ((121,), "b0825563fffd24f3563755f38bdba34af653ba78289cf20a3abb3f797b008738"),
    0x1015C00: ((22337,), "ef937a256ee29015b127a5669481f6b6cb238c81d86eea088801217835e43373"),
    0x1091D30: ((1297,), "e7b90808b5c672474c52200cf13a8cdc287fe0cae7192b0ddc8e71686534e1b4"),
    0x109CA70: ((826,), "03031ac7ec681150693ac33913cc03f9c93797b86b1127ce2fe6395f232b4de0"),
    0x10EC570: ((222,), "b2983453712aeb7aa0c5e159229ab891acd58cc12603a59c59629d2c0d2e4eb7"),
    0x10ED220: ((402,), "3eb307a9e0fbfff38113588c418a606fd069f4c25f3c8ae3bfeac4cc780a589c"),
    0x10EE490: ((239, 117, 190, 24, 37), "d1d0e45a2c5c86d472058d10ef908b1d07578df26f41afb950e9c92974361a3c"),
    0x10F8BE0: ((1780,), "e2420381117e38ff95dfdfa4bc9d79307268145167d0a67da71b7ac3bc675e68"),
    0x11060C0: ((248,), "7dbd3c69f2573c4fa2eaa1b2740afbb60920270e53bf85e6fa9f92909c479009"),
}
SIDE_POSITION_REFERENCES = {
    0xBA8BC0: (29, "50dc342353d861ebfd615aac4d3a21a3fc317e4a706998f4abe3cd9e4a2e5255"),
    0xBA8BE0: (105, "a8b610efaff3967773c8f10e56f363c0f669d3c81b59d744d089d918e1e54463"),
}

# Each chain ends at one of the four direct parents. The longer chains
# also bind the alternate stack buffers supplied by outer callers.
SIDE_POSITION_TRANSFERS = {
    0xAA64B0: (0x937E2F, 0x937EDC, 0xA23042, 0xA230CF, 0xAA7C93, 0xAA7D3C, 0xAA8181, 0xAA81F8, 0xAA8292,
               0xAA8322, 0xAA83C2, 0xFC4C22, 0xFC4CDB, 0xFC83F1, 0xFC84E3, 0x1091E61, 0x1091F21,
               0x109CC93, 0x10EC5BF, 0x10ED30C, 0x10ED346, 0x10EE5CC, 0x10EE626, 0x10F907C, 0x10F911E,
               0x1106146,),
    0xBDC900: (0xBEB5F2, 0xBEB700,),
    0xBEB4F0: (0xC31453, 0xC35798,),
    0xBF5C10: (0xC01AF1, 0xC01B27,),
    0xC01A90: (0xC311A1, 0xC34180,),
    0xC31040: (0xC35A8B,),
    0xC336F0: (0xC359E1,),
    0xC353F0: (0xC3664E,),
    0xC35B10: (0xC3695E, 0xC36F60,),
    0xC36D60: (0x2E6FE1, 0x8437B7, 0x8E3548, 0x8E369C, 0x929A64, 0x92AD9D, 0x92AEBC, 0xAA6A44, 0xC5FE44,
               0xF07915,),
    0xC64700: (0xC733BE, 0xC73408,),
    0xC72870: (0xC7B8C3, 0xC7FF99,),
    0xFC82E0: (0xFC85E1, 0x1018A10, 0x1018B2C, 0x1018C55, 0x1018D7E, 0x1018EAA, 0x1018FD6, 0x1019102,),
}
SIDE_POSITION_WRITES = (
    (0xBE3AB7, 0xBE3AAF, 0xBE3AB4, 14),
    (0xBFB173, 0xBFB152, 0xBFB157, 6),
    (0xC661F1, 0xC661E9, 0xC661EE, 12),
    (0xC683BB, 0xC683B3, 0xC683B8, 12),
    (0xC7879B, 0xC78792, 0xC78798, 12),
)
SIDE_POSITION_READS = (
    (0xBF745E, 0xBF745B, 6), (0xBF7888, 0xBF7885, 6),
    (0xC6742F, 0xC6742C, 12), (0xC674CF, 0xC674CC, 12),
    (0xC6768C, 0xC67689, 12), (0xC67BC4, 0xC67BC1, 12),
    (0xC72F6A, 0xC72F59, 15), (0xC733C9, 0xC733C3, 15),
)


def side_position_manifest():
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": SIDE_POSITION_POLICY},
         "rebuilt": {"export": name, "boundary": SIDE_POSITION_POLICY}}
        for name, (rva, size) in SIDE_POSITIONS.items()
    ]


def side_position_layout(image):
    # Independent 228-byte clears and final dwords of the two context copies.
    for site, call in ((0xC367D4, 0xC367DA), (0xC7FD78, 0xC7FD7E), (0xC7FD8A, 0xC7FD90)):
        require(read_instruction(image, site, "2BI") == (0x41, 0xB8, 228), "Wrong position context size")
        require_call(image, call, 0x114D250)
    require(read_instruction(image, 0xC7B8B3, "3B") == (0x8B, 0x40, 96) and
            read_instruction(image, 0xC7B8BE, "3B") == (0x89, 0x41, 96) and
            read_instruction(image, 0xC7FF76, "3B") == (0x8B, 0x49, 96) and
            read_instruction(image, 0xC7FF81, "3B") == (0x89, 0x4A, 96), "Incomplete position context copy")

    # The initializer preserves the high byte of flags, sets side bit zero
    # and stores two signed words as full dword positions.
    for call in (0xC36929, 0xC36E13):
        require_call(image, call, 0xBC9AB0)
    require(read_instruction(image, 0xBC9AC9, "3B") == (0x83, 0xE0, 1) and
            read_instruction(image, 0xBC9ACC, "3BI") == (0x41, 0x81, 0xE2, 0xFF000000) and
            read_instruction(image, 0xBC9AD9, "3B") == (0x44, 0x89, 0x11) and
            read_instruction(image, 0xBC9AEB, "4B") == (0x48, 0x6B, 0xF0, 108) and
            read_instruction(image, 0xBC9B06, "4B") == (0x48, 0x6B, 0xF8, 108) and
            read_instruction(image, 0xBC9AF4, "4B") == (0x41, 0x0F, 0xBF, 0xC0) and
            read_instruction(image, 0xBC9B0A, "3B") == (0x0F, 0xBF, 0xC3) and
            read_instruction(image, 0xBC9AFE, "3B") == (0x89, 0x46, 20) and
            read_instruction(image, 0xBC9B10, "3B") == (0x89, 0x47, 20), "Changed position initialization")
    # The mask update can clear the other field only on a matching position.
    require(read_instruction(image, 0xBA8C0B, "5B") == (0x46, 0x3B, 0x4C, 0x10, 20) and
            read_instruction(image, 0xBA8C1A, "5BI") == (0x42, 0xC7, 0x44, 0x10, 60, 0) and
            read_instruction(image, 0xBA8C23, "4B") == (0x45, 0x09, 0x5A, 8), "Changed position mask update")
    require(read_instruction(image, 0xBA8C99, "4B") == (0x8B, 0x7C, 8, 60) and
            read_instruction(image, 0xBA8CA5, "4B") == (0x8B, 0x54, 8, 20), "Wrong paired field read")
    require_call(image, 0xBA8CAC, 0xA3EA70)
    require(read_instruction(image, 0xC36E53, "2B") == (0xF7, 0xD0) and
            read_instruction(image, 0xC36E5B, "6B") == (0x42, 0x83, 0x7C, 0x38, 20, 7) and
            read_instruction(image, 0xC36E61, "B") == (0x7D,), "Wrong independent signed position check")


def side_position_entries(image):
    verify_witnesses(image, SIDE_POSITION_CALLERS)
    for rva, (n, digest) in SIDE_POSITION_REFERENCES.items():
        offset = image.offset(image.base + rva, n, executable=True)
        require(sha(image.span(offset, n)) == digest, "Changed context reference")
    for rva, size in SIDE_POSITIONS.values():
        for offset in range(rva, (rva + size + 15) & ~15):
            require(struct.pack("<Q", image.base + offset) not in image.data, "Unexpected position helper pointer")
    for dest, sites in SIDE_POSITION_TRANSFERS.items():
        for site in sites:
            require_call(image, site, dest)
    side_position_layout(image)

    def context(site, reg):
        require(read_instruction(image, site, "3B") == (0x48 + reg // 8, 0x8B, 0xC8 + reg % 8),
                "Wrong context pointer")

    for site, clear, move, reg in SIDE_POSITION_WRITES:
        context(move, reg)
        require(read_instruction(image, clear, "3B") == (0x45, 0x33, 0xC0), "Expected zero side value")
        require_call(image, site, SIDE_POSITIONS["setSideValue"][0])
    for site, move, reg in SIDE_POSITION_READS:
        context(move, reg)
        require_call(image, site, SIDE_POSITIONS["oppositePositionAtLeastSeven"][0])
        if site == 0xC72F6A:
            require(read_instruction(image, 0xC72F72, "3B") == (0x88, 0x47, 2), "Wrong byte result")
        else:
            test = 0xBF7890 if site == 0xBF7888 else site + 5
            require(read_instruction(image, test, "2B") == (0x85, 0xC0), "Wrong dword result")


def check_side_position_flow(code):
    """Fixed four-byte field accesses on the reviewed position context."""
    if len(code) == 19:
        require(struct.unpack_from("<2B", code) == (0x8B, 0xC2) and
                struct.unpack_from("<4B", code, 2) == (0x45, 0x0F, 0xBF, 0xC8) and
                struct.unpack_from("<3B", code, 6) == (0x83, 0xE0, 1) and
                struct.unpack_from("<4B", code, 9) == (0x48, 0x6B, 0xC0, 108) and
                struct.unpack_from("<5B", code, 13) == (0x44, 0x89, 0x4C, 8, 60) and
                code[18] == 0xC3, "Unexpected signed side store")
        check_leaf_edges({0: (2,), 2: (6,), 6: (9,), 9: (13,), 13: (18,), 18: ()})
        return
    require(len(code) == 22, "Unexpected position helper length")
    require(struct.unpack_from("<4B", code) == (0x8B, 1, 0xF7, 0xD0) and
            struct.unpack_from("<3B", code, 4) == (0x83, 0xE0, 1) and
            struct.unpack_from("<4B", code, 7) == (0x48, 0x6B, 0xD0, 108) and
            struct.unpack_from("<2B", code, 11) == (0x33, 0xC0) and
            struct.unpack_from("<4B", code, 13) == (0x83, 0x7C, 10, 20) and
            struct.unpack_from("<4B", code, 18) == (0x0F, 0x9D, 0xC0, 0xC3),
            "Unexpected signed position check")
    check_leaf_edges({0: (2,), 2: (4,), 4: (7,), 7: (11,), 11: (13,), 13: (18,), 18: (21,), 21: ()})


def side_position_body(image, start, size, *, original):
    raw = read_activation_slot(image, start, size, original=original, flow=check_side_position_flow)
    return {"va": hex(start), "rva": hex(start - image.base),
            "fileOffset": image.offset(start, size, executable=True),
            "size": size, "boundary": SIDE_POSITION_POLICY,
            "entryAnchor": "pe-side-position" if original else "pe-export",
            "sha256": sha(raw), "hex": raw.hex()}


def side_position_originals(image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam target identity")
    check_activation_image(image)
    side_position_entries(image)
    return {name: side_position_body(image, image.base + rva, size, original=True)
            for name, (rva, size) in SIDE_POSITIONS.items()}


def compare_side_positions(originals, output, obj):
    check_linked_predicates(output)
    require(set(output.exports) == set(SIDE_POSITIONS), "Wrong position helper exports")
    text = [s for s in output.sections if s["exec"]]
    require(len(text) == 1, "Unexpected position code sections")
    bodies = read_predicate_object(obj, SIDE_POSITIONS)
    cursor = text[0]["va"]
    linked = {}
    for name in sorted(output.exports, key=output.exports.get):
        start = output.exports[name]
        require(start == (cursor + 15) & ~15, "Position helper layout")
        size = SIDE_POSITIONS[name][1]
        right = side_position_body(output, start, size, original=False)
        require(bodies[name].hex() == right["hex"], "Object and linked position helpers disagree")
        linked[name] = right
        cursor = start + size
    require(cursor == text[0]["va"] + text[0]["file_size"], "Unexpected position code extent")
    return [comparison_result(name, originals[name], linked[name]) for name in SIDE_POSITIONS]


# Seven dispatch tables and the separate follow-up value table. Each
# tuple binds a complete row range and its independent substitution list.
OPTION_ROW_TABLES = (
    (0x13CF8E0, 30, "1e3a2f87324c37e0cdb7ac0d26a999505c2291483cfec8a7e41a0a0ab28b3f85",
     0x13CF730, 22, "6bac3ecbd90ee2f5bc75c11345c4dc3a63091782f3d2d7a3f686b53151e44efe"),
    (0x13D2B30, 138, "f1fbc239880a2e9868e309a1ee8586821ae73dead787cc10b6aca3da1a44221c",
     0x13E1110, 284, "cb04ac62b00ef3e731fc059075035ba536f4e1d58c999b01af563abf8583bd37"),
    (0x13D5680, 530, "f5b04c67c59ba6d1af2465286ad4434deb9202ca3249e8c80e191de7a1fd5b8a",
     0x13E7DE0, 1267, "abcbe6b17ef3078a731e77ac8e231b48d190409bc33716ecf6db5e9617b89cbc"),
    (0x13DEB90, 115, "e2097917ab3e9efb0d6a9dd512457b80a15a93fef20d7e9dbc2937d5d2c49306",
     0x13CF790, 84, "7f0d2b1d0b6ec44a65a662043bcd0381e6db73e6fc494ec495d1055231800dd2"),
    (0x13E1580, 314, "1e4cbb46c1465be42caee8e181a71fe5a3fe2422de0c0be8cbe0060d3a22e595",
     0x13E6DD0, 1028, "4f7393c6a593d33c3fa3ebf2a756e775145205d2aab075cde5fc864fc5b20e5e"),
    (0x13E91B0, 1587, "b43de71f4f04ba7acf8e32d08638dcce71fb953bc1728dabe00229e8d932d85f",
     0x13D0200, 1581, "73953cbb4dcaf6e3fef9147ca5f0dcce66427541d40b36676bc90b373c5b71b3"),
    (0x1405050, 9, "458f93ed7fd80288c541d733742f7b06a98fbfd79c17f6a8166022e95a6e25a4",
     0x13D5608, 7, "2b15f45053c3abe5a4fd41bab9a3467be6b63202589724c382dd9447c76328c8"),
    (0x13D5200, 14, "53196f6860dbd249c5e0a4d4d62029ddf39cfdeb6cad63071d6d96ed6fab1951",
     0x13D2AF0, 3, "b22cd6f1a9c322bc6f15d179b4ddead37517ea8e83ca44a44882a193bd9a632c"),
)
OPTION_ROW_CALLERS = {
    0xEFB240: ((61, 25, 800, 25, 15), "4c8f815894f72bc31325e9ffe346f2a172d2763dd119c439e445911f6eaf2682"),
    0x9B5BF0: ((104, 585, 76, 13), "2268d672f11e46677b0a4a356906b6ccb493ba8669442ae3a455ee6374511ad9"),
    0xE1F770: ((3064,), "276c5b4f28120aec9279bcd6f61b669be7c0604f21af354df00d7b6ff3817283"),
    0xEE9E90: ((185,), "41d8052f810730952e8915a6271948f1ab41433609608c82c287f4a06fff1980"),
    0x85CBC0: ((211, 12212, 33), "aeed88b915c69de9cf75b4c24bec6fce542fecbd53a2d2a79a852cf573fc9a02"),
    0xE53470: ((3292,), "768ac3f098cc803561da8ef5488264a93f5b49f5578e3298165cae17b432aff9"),
}


def option_row_owners(image, entry, size, offset):
    """Check all slots, relocation widths, table sentinels and competing owners."""
    slots, owners = set(), []
    regions = []
    for table, count, table_hash, aliases, length, alias_hash in OPTION_ROW_TABLES:
        raw = image.span(image.offset(image.base + table, 72 * count), 72 * count)
        regions.append((table, table + len(raw)))
        keys = [struct.unpack_from("<I", raw, i * 72)[0] for i in range(count)]
        require(sha(raw) == table_hash and keys == sorted(keys) and keys[-1] == 65535
                and keys.count(65535) == 1, "Changed dispatch rows")
        mapping = {}
        if length:
            data = image.span(image.offset(image.base + aliases, 4 * length), 4 * length)
            regions.append((aliases, aliases + len(data)))
            mapping = dict(struct.iter_unpack("<Hh", data))
            require(sha(data) == alias_hash and len(mapping) == length and list(mapping) == sorted(mapping)
                    and set(mapping.values()) <= set(keys), "Changed dispatch aliases")
        for i, key in enumerate(keys):
            for field in range(16, 72, 8):
                value, = struct.unpack_from("<Q", raw, 72 * i + field)
                if value:
                    image.offset(value, 1, executable=True)
                    slots.add(table + 72 * i + field)
                if value == image.base + entry:
                    require(field == offset and key != 65535, "Wrong dispatch slot")
                    linked, = struct.unpack_from("<Q", raw, 72 * i + 40)
                    owners.append((table, i, keys.index(key), keys.count(key), linked,
                                   key in mapping or key in mapping.values()))
    for index, (start, end) in enumerate(regions):
        require(not any(s["exec"] and s["va"] < image.base + end and image.base + start < s["va"] + s["file_size"]
                        for s in image.sections), "Executable dispatch data")
        require(not any(a < end and start < b for a, b in regions[:index]), "Overlapping dispatch data")
    expected = {base + 72 * index + offset for base, index, *_ in owners}
    for site, width in image.relocations:
        pos = site - image.base
        require(width == 8, "Unexpected dispatch relocation width")
        if any(start - width < pos < end for start, end in regions):
            require(pos in slots, "Unexpected dispatch relocation")
            slots.remove(pos)
        destination = image.unpack("Q", image.offset(site, width))[0] - image.base
        if entry <= destination < (entry + size + 15) & ~15:
            require(destination == entry and pos in expected, "Alias or interior dispatch reference")
            expected.remove(pos)
    require(not slots and not expected, "Missing dispatch relocation")
    return owners


def option_row_dispatch(image):
    # Reuse the reviewed common entry, four callers, and argument-14 forwarding.
    option_seventh_entries(image)
    verify_witnesses(image, OPTION_ROW_CALLERS)
    for site, reg, rex in ((0xEE92A2, 0x7C, 0x48), (0xEE9B9F, 0x74, 0x4C),
                           (0xEEAB92, 0x5C, 0x48), (0xEF6B35, 0x74, 0x48)):
        require(read_instruction(image, site, "5B") == (rex, 0x89, reg, 0x24, 0x68),
                "Wrong dispatch row argument")
    require_call(image, 0xEF0934, 0xEE90C0)
    require_call(image, 0xE1F810, 0xEE9E90)
    require(read_instruction(image, 0xEE735D, "4BI") == (0x48, 0x8B, 0x84, 0xD8, 0x13E0D28),
            "Wrong auxiliary option source")


OPTION_VALUE_POLICY = "option-value-x64-v1"
OPTION_VALUE_SOURCE = "Source/steam_27397970/option_value.cpp"
OPTION_VALUE_INPUTS = [OPTION_VALUE_SOURCE, "include/duel_activation.h"]
OPTION_VALUE_HEADER_SHA256 = "c8ff6fd19895ab34e9b46e579cd5cddf6adebd887a072d7344b35d2c305b2573"
OPTION_VALUES = {"nextValue": (0xE1F760, 7)}


def option_value_manifest():
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": OPTION_VALUE_POLICY},
         "rebuilt": {"export": name, "boundary": OPTION_VALUE_POLICY}}
        for name, (rva, size) in OPTION_VALUES.items()
    ]


def option_value_entries(image):
    option_row_dispatch(image)
    owners = option_row_owners(image, *OPTION_VALUES["nextValue"], 40)
    require(owners == [(0x13D5680, 507, 507, 1, image.base + 0xE1F760, False)],
            "Unexpected value owner or remapped key")
    # Both the fallback allocation and the subsequent clear use 56 bytes.
    require_call(image, 0xEF7028, 0x9B5BF0)
    require(read_instruction(image, 0x9B5C32, "4B") == (0x48, 0x6B, 0xF0, 56) and
            read_instruction(image, 0xEF9479, "4B") == (0x48, 0x8B, 0x75, 0xA8) and
            read_instruction(image, 0xEF968D, "3B") == (0x48, 0x8B, 0xD6) and
            read_instruction(image, 0xEF514E, "3B") == (0x4C, 0x8B, 0xF2) and
            read_instruction(image, 0xEF5AF2, "4B") == (0x49, 0x8D, 0x4E, 56) and
            read_instruction(image, 0xEF5B34, "5B") == (0x66, 0x41, 0x89, 0x46, 22) and
            read_instruction(image, 0xEF6B4D, "3B") == (0x49, 0x8B, 0xCE), "Wrong value descriptor")
    # Both reaching row loads use the same local. Argument one stays in R13.
    for site in (0xEE7A2A, 0xEE7C3F):
        require(read_instruction(image, site, "4B") == (0x48, 0x8B, 0x7D, 0xB8), "Wrong value row")
    require(read_instruction(image, 0xEE6025, "3B") == (0x4C, 0x8B, 0xE9) and
            read_instruction(image, 0xEE7C6E, "4B") == (0x4C, 0x8B, 0x57, 40) and
            read_instruction(image, 0xEE7C87, "3B") == (0x49, 0x8B, 0xCD) and
            read_instruction(image, 0xEE7C99, "5B") == (0x48, 0x89, 0x7C, 0x24, 0x68) and
            read_instruction(image, 0xEE7CF4, "3B") == (0x41, 0xFF, 0xD2) and
            read_instruction(image, 0xEE7CF7, "3B") == (0x89, 0x45, 0x88) and
            read_instruction(image, 0xEE7CFE, "2B") == (0x85, 0xC0), "Wrong value transfer or width")


def check_option_value_flow(code):
    require(len(code) == 7, "Wrong value callback size")
    opcode, addressing, offset = struct.unpack_from("<HBb", code)
    require(opcode == 0xB70F and addressing == 0x41, "Expected unsigned word from argument one")
    require(offset == 22, "Wrong descriptor field")
    require(struct.unpack_from("<H", code, 4) == (0xC0FF,), "Expected dword increment")
    require(code[6] == 0xC3, "Missing value callback return")
    check_leaf_edges({0: (4,), 4: (6,), 6: ()})


def option_value_body(image, start, size, *, original):
    raw = read_activation_slot(image, start, size, original=original, flow=check_option_value_flow)
    return {"va": hex(start), "rva": hex(start - image.base),
            "fileOffset": image.offset(start, size, executable=True),
            "size": size, "boundary": OPTION_VALUE_POLICY,
            "entryAnchor": "pe-option-value" if original else "pe-export",
            "sha256": sha(raw), "hex": raw.hex()}


def option_value_originals(image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam target identity")
    check_activation_image(image)
    option_value_entries(image)
    return {name: option_value_body(image, image.base + rva, size, original=True)
            for name, (rva, size) in OPTION_VALUES.items()}


def compare_option_values(originals, output, obj):
    check_linked_predicates(output)
    require(set(output.exports) == set(OPTION_VALUES), "Wrong option value exports")
    text = [s for s in output.sections if s["exec"]]
    require(len(text) == 1, "Unexpected option value code sections")
    bodies = read_predicate_object(obj, OPTION_VALUES)
    cursor = text[0]["va"]
    linked = {}
    for name in sorted(output.exports, key=output.exports.get):
        start = output.exports[name]
        require(start == (cursor + 15) & ~15, "Option value layout")
        size = OPTION_VALUES[name][1]
        right = option_value_body(output, start, size, original=False)
        require(bodies[name].hex() == right["hex"], "Object and linked option value disagree")
        linked[name] = right
        cursor = start + size
    require(cursor == text[0]["va"] + text[0]["file_size"], "Unexpected option value code extent")
    return [comparison_result(name, originals[name], linked[name]) for name in OPTION_VALUES]


OPTION_LINKED_POLICY = "option-linked-x64-v1"
OPTION_LINKED_SOURCE = "Source/steam_27397970/option_linked.cpp"
OPTION_LINKED_INPUTS = [OPTION_LINKED_SOURCE, "include/duel_option.h"]
OPTION_LINKED_HEADER_SHA256 = "879a0038fa331f2d49fccaa220ac89bab9541874783298dbe66b69ea9ce97449"
LINKED_OPTIONS = {"optionLinked": (0xE14850, 26)}


def option_linked_manifest():
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": OPTION_LINKED_POLICY},
         "rebuilt": {"export": name, "boundary": OPTION_LINKED_POLICY}}
        for name, (rva, size) in LINKED_OPTIONS.items()
    ]


def option_linked_entries(image):
    option_row_dispatch(image)
    owners = option_row_owners(image, *LINKED_OPTIONS["optionLinked"], 16)
    require(len(owners) == 93 and all(first < i for _, i, first, *_ in owners),
            "Wrong linked row position")
    require([(base, i, value) for base, i, _, _, value, _ in owners if value] ==
            [(0x13DEB90, 95, image.base + 0xE26F50)], "Changed linked value owner")
    for site, rex, mode in ((0xE1F846, 0x48, 0x0D), (0xEE8288, 0x48, 5), (0xEE834B, 0x48, 5),
                            (0xEE9834, 0x4C, 5), (0xEE9E1A, 0x48, 5)):
        prefix, op, register, displacement = read_instruction(image, site, "3Bi")
        require((prefix, op, register) == (rex, 0x8D, mode) and site + 7 + displacement == 0xE14850,
                "Unexpected linked predicate identity")
    require(read_instruction(image, 0xEE9A77, "4B") == (0x4D, 0x39, 0x46, 0x58) and
            read_instruction(image, 0xEE9E2C, "4B") == (0x49, 0x39, 0x46, 16),
            "Changed linked row comparison")


def check_option_linked_flow(code):
    require(len(code) == 26 and struct.unpack_from("<5B", code) == (0x48, 0x8B, 0x44, 0x24, 112) and
            struct.unpack_from("<5B", code, 5) == (0x48, 0x85, 0xC0, 0x74, 13) and
            struct.unpack_from("<7B", code, 10) == (0x48, 0x83, 0x78, 40, 0, 0x74, 6) and
            struct.unpack_from("<BI4B", code, 17) == (0xB8, 1, 0xC3, 0x33, 0xC0, 0xC3),
            "Expected non-null row and value checks")
    check_leaf_edges({0: (5,), 5: (8,), 8: (10, 23), 10: (15,), 15: (17, 23),
                      17: (22,), 22: (), 23: (25,), 25: ()})


def option_linked_body(image, start, size, *, original):
    raw = read_activation_slot(image, start, size, original=original, flow=check_option_linked_flow)
    return {"va": hex(start), "rva": hex(start - image.base),
            "fileOffset": image.offset(start, size, executable=True),
            "size": size, "boundary": OPTION_LINKED_POLICY,
            "entryAnchor": "pe-option-linked" if original else "pe-export",
            "sha256": sha(raw), "hex": raw.hex()}


def option_linked_originals(image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam target identity")
    check_activation_image(image)
    option_linked_entries(image)
    return {name: option_linked_body(image, image.base + rva, size, original=True)
            for name, (rva, size) in LINKED_OPTIONS.items()}


def compare_linked_options(originals, output, obj):
    check_linked_predicates(output)
    require(set(output.exports) == set(LINKED_OPTIONS), "Wrong linked option exports")
    text = [s for s in output.sections if s["exec"]]
    require(len(text) == 1, "Unexpected linked option code sections")
    bodies = read_predicate_object(obj, LINKED_OPTIONS)
    cursor = text[0]["va"]
    linked = {}
    for name in sorted(output.exports, key=output.exports.get):
        start = output.exports[name]
        require(start == (cursor + 15) & ~15, "Linked option layout")
        size = LINKED_OPTIONS[name][1]
        right = option_linked_body(output, start, size, original=False)
        require(bodies[name].hex() == right["hex"], "Object and linked option bodies disagree")
        linked[name] = right
        cursor = start + size
    require(cursor == text[0]["va"] + text[0]["file_size"], "Unexpected linked option code extent")
    return [comparison_result(name, originals[name], linked[name]) for name in LINKED_OPTIONS]


# Signed material-count switch behind the Steam Fusion export.
TUNER_UNIT = ("requiredTunerCount", 0x316780, 104)
TUNER_POLICY = "tuner-count-x64-v1"
TUNER_EXPORT = "DLL_FusionHowManyTunerThisSyncNeed"
TUNER_THUNK = 0x4F90
# (first instruction producing ECX, CALL, first EAX use) grouped by enclosing parent.
TUNER_USES = {
    0x319BF0: ((0x31AA78, 0x31AA7A, 0x31AA7F),),
    0x31D0E0: ((0x31D580, 0x31D586, 0x31D58B),),
    0x33D1D0: ((0x33E7A3, 0x33E7A5, 0x33E7AA),),
    0x773590: ((0x7736EC, 0x7736F1, 0x773701),),
    0x87D040: ((0x883D03, 0x883D09, 0x883D0E), (0x884828, 0x88482E, 0x884833)),
    0x964790: ((0x970095, 0x970099, 0x97009E),),
    0xB26430: ((0xB26638, 0xB26688, 0xB26691),),
    0xD34070: ((0xD373A2, 0xD373F6, 0xD373FB),),
    0xD90E80: ((0xD90F76, 0xD90F78, 0xD90F7D),),
    0xF76F20: ((0xF7E8DC, 0xF7E8DF, 0xF7E8EA),),
}
# Prior 273-byte body, owner of a false-positive near jump, and all ten call parents.
TUNER_PARENTS = {
    0x316660: ((273,), "670228f687a38dc231324e258d6aac57b0b8693ca379db99fd90681812e6d00e"),
    0x30B1E0: ((40257,), "234797673dc1afb4c878fb52ade940bfaee0404f7d38abc1b109fd93dc5f22c4"),
    0x319BF0: ((4857,), "502cee8b5f44e365652e7f2eaa78f1a8075be9d56ee8abddb09a0a1c8b47fb74"),
    0x31D0E0: ((2496,), "bf1f19bc201cebf7200d0a62e3aca63a4208f778c98020d0e47f7720b58c96bc"),
    0x33D1D0: ((11760,), "89765493eba846ed8d151c050392114d2dfdbc2df86187a8a97f9eda321a67e6"),
    0x773590: ((1541,), "58ecff8cc42a9bba168f6126d439126e11fd8e33bc33e4fe484a795197304393"),
    0x87D040: ((216, 474, 33, 1584, 182, 8669, 422, 23054, 15),
                 "38062f822116115b442beaa0dec173db89ef55d0fc615969dd7a6a8427549b66"),
    0x964790: ((51864,), "c7bbe2928f74eb06ba61784707e8da8e9fd6ade4f3f85bd3350be42a1fdfe014"),
    0xB26430: ((2059,), "6751e9debbeb78a3b52a5d089b1cc27876259a6548ce3c89a1a8ccbc63dc9c66"),
    0xD34070: ((106, 16434, 17), "4d658beb2c80f9dcf4e9ced95a2ee56aecd8bb23cc5948d5c27fb6b937cef419"),
    0xD90E80: ((1939,), "d27c11c8f2c39a798b74ce9d5dc3e04176874b1c0c957a7274d3ba6b7735113a"),
    0xF76F20: ((136717,), "8ab2c2dbe013a04e9789b23169661fdd6ad1a3fc3da1332c82f72de92b097e2e"),
}


def tuner_flow(code):
    """Fixed signed dword partition, equality arms, and full-width results."""
    require(len(code) == TUNER_UNIT[2], "Unexpected tuner switch size")
    pos = 0
    edges = {}

    def instruction(fmt, *expected, destination=None, terminal=False):
        nonlocal pos
        start = pos
        pos += struct.calcsize("<" + fmt)
        require(pos <= len(code), "Short tuner instruction")
        operands = struct.unpack_from("<" + fmt, code, start)
        if destination is not None:
            require(pos + operands[-1] == destination, "Wrong tuner branch target")
            operands = operands[:-1]
            edges[start] = pos, destination
        else:
            edges[start] = () if terminal else (pos,)
        require(operands == expected, "Wrong tuner operation, card ID or count")

    def result(count):
        instruction("BI", 0xB8, count)
        instruction("B", 0xC3, terminal=True)

    def test(card, target):
        instruction("2Bi", 0x81, 0xF9, card)
        instruction("Bb", 0x74, destination=target)

    instruction("2Bi", 0x81, 0xF9, 12781)
    instruction("Bb", 0x7F, destination=48)
    instruction("Bb", 0x74, destination=92)
    for card in (9119, 9394, 12080, 12449):
        test(card, 92)
    result(1)
    test(14957, 98)
    test(20607, 92)
    test(22547, 86)
    instruction("2B", 0x33, 0xC0)
    instruction("2Bi", 0x81, 0xF9, 22723)
    instruction("3B", 0x0F, 0x94, 0xC0)
    instruction("2B", 0xFF, 0xC0)
    instruction("B", 0xC3, terminal=True)
    for count in (4, 2, 3):
        result(count)
    require(pos == len(code), "Trailing bytes in tuner switch")
    check_leaf_edges(edges)


def tuner_transfers(image, unit):
    """Conservative scan includes operands that resemble control transfers."""
    _, start, size = unit
    end = (start + size + 15) & ~15
    far, near = set(), set()
    for sec in image.sections:
        if not sec["exec"]:
            continue
        data = image.span(sec["offset"], sec["file_size"])
        base = sec["va"] - image.base
        for match in re.finditer(rb"(?=[\xe8\xe9\x0f\x8d])", data):
            i = match.start()
            a = base + i
            if start <= a < end or i + 5 > len(data):
                continue
            op = data[i]
            n = 5 if op in (0xE8, 0xE9) else 6
            if n == 6 and (i+n > len(data) or
                           (op == 0x0F and not 0x80 <= data[i+1] <= 0x8F) or
                           (op == 0x8D and data[i+1] & 0xC7 != 5)):
                continue
            dest = a+n + struct.unpack_from("<i", data, i+n-4)[0]
            if start <= dest < end:
                far.add((a, dest))
        for i in range(max(start-base-129, 0), min(end-base+126, len(data)-1)):
            a = base + i
            if start <= a < end:
                continue
            if 0x70 <= data[i] <= 0x7F or data[i] == 0xEB or 0xE0 <= data[i] <= 0xE3:
                dest = a+2 + struct.unpack_from("<b", data, i+1)[0]
                if start <= dest < end:
                    near.add((a, dest))
    return far, near


def tuner_check_transfers(image):
    _, start, _ = TUNER_UNIT
    far, near = tuner_transfers(image, TUNER_UNIT)
    # The only interior near-jump candidate starts on the ModRM byte of a subtract.
    require(read_instruction(image, 0x310F82, "2BI") == (0x81, 0xE9, 22549),
                 "Changed false near jump")
    expected = {(site, start) for uses in TUNER_USES.values() for _, site, _ in uses}
    expected.update({(TUNER_THUNK, start), (0x310F83, 0x31679D)})
    require(far == expected, "Unexpected tuner transfer or address formation")
    # Three apparent short branches occur within stack restores of the preceding function.
    require(near == {(0x31675B, 0x316781), (0x316768, 0x31678E), (0x31676D, 0x316793)},
                 "Unexpected short transfer")
    for site, reg, displacement in ((0x316759, 0x7C, 24), (0x316766, 0x74, 16), (0x31676B, 0x7C, 24)):
        require(read_instruction(image, site, "5B") == (0x48, 0x8B, reg, 0x24, displacement),
                     "Changed preceding stack restore")


def tuner_callers(image):
    _, start, size = TUNER_UNIT
    limit = (start + size + 15) & ~15
    require(image.exports.get(TUNER_EXPORT) == image.base + TUNER_THUNK, "Missing Fusion export")
    op, rel = read_instruction(image, TUNER_THUNK, "Bi")
    require(op == 0xE9 and TUNER_THUNK + 5 + rel == start, "Wrong Fusion tail")
    require(read_instruction(image, TUNER_THUNK + 5, "11B") == (0xCC,) * 11, "Fusion thunk extent")
    verify_witnesses(image, TUNER_PARENTS)
    require(read_instruction(image, 0x316770, "16B") == (0xC3,) + (0xCC,) * 15,
                 "Missing previous endpoint")
    require(read_instruction(image, limit, "2Bi") == (0x81, 0xF9, 21960),
                 "Changed adjacent helper")
    require(read_instruction(image, 0x33E79A, "Bi") == (0xE8, limit-0x33E79F),
                 "Lost independent adjacent caller")
    for va, width in image.relocations:
        require(width == 8, "Unexpected relocation type")
        target = image.unpack("Q", image.offset(va, width))[0] - image.base
        require(not start <= target < limit, "Tuner pointer or alias")
    for owner, uses in TUNER_USES.items():
        end = owner + sum(TUNER_PARENTS[owner][0])
        for producer, call, consumer in uses:
            require(owner <= producer < call < call + 5 <= consumer < end, "Unbounded caller")
            require_call(image, call, start)
    # Dword descriptor arguments, dword stores and signed/unsigned consumers.
    for site in (0x31D580, 0xB26638, 0x883D03, 0x884828):
        require(read_instruction(image, site, "2BI") ==
                     (0x8B, {0x31D580: 0x8B, 0xB26638: 0x88}.get(site, 0x89), 0xD70),
                     "Unexpected tuner input")
    require(read_instruction(image, 0xB26691, "4B") == (0x89, 0x44, 0x24, 0x4C) and
                 read_instruction(image, 0x33E7AA, "4B") == (0x44, 0x3B, 0xF0, 0x7C) and
                 read_instruction(image, 0x884833, "3B") == (0x3B, 0xF8, 0x73),
                 "Unexpected tuner use")
    tuner_check_transfers(image)

TUNER_SOURCE = "Source/steam_27397970/tuner_count.cpp"


def tuner_manifest():
    return singleton_manifest(TUNER_UNIT, TUNER_POLICY)


def tuner_originals(image):
    return singleton_original(image, TUNER_UNIT, TUNER_POLICY, "pe-fusion-export-tail", tuner_flow, tuner_callers)


def compare_tuner(originals, output, obj):
    return compare_singleton(originals, output, obj, TUNER_UNIT, TUNER_POLICY, tuner_flow)


# One signed mode switch, distinct from the tuner count.
TUNER_MODE_UNIT = ("tunerOnlyMode", 0x3167F0, 120)
TUNER_MODE_POLICY = "tuner-mode-x64-v1"
TUNER_MODE_SOURCE = "Source/steam_27397970/tuner_mode.cpp"
TUNER_MODE_SOURCE_SHA256 = "a1b219b1bb9397397a576504dca75f7cd717097dda782daa16059be54f21d116"
# ECX producer, call site, first result use.
TUNER_MODE_USES = {
    0x319BF0: (0x31AA78, 0x31AE8C, 0x31AE91),
    0x31DF10: (0x31DF6F, 0x31DF71, 0x31DF81),
    0x33D1D0: (0x33E798, 0x33E79A, 0x33E79F),
    0x4A97C0: (0x4A9CF2, 0x4A9CF4, 0x4A9CF9),
    0x76FCF0: (0x76FEE4, 0x76FEE6, 0x76FEEB),
}
TUNER_MODE_PARENTS = {
    0x136430: ((3611,), "16cb36bbb02f585800a032027e06f8ab64a007f8efeb3983738dd873138b7203"),
    0x319BF0: TUNER_PARENTS[0x319BF0],
    0x31DF10: ((944,), "c397f44240c9e0288393bb60cece804cca2d68a6429d444863bddd49ac04e75e"),
    0x33D1D0: TUNER_PARENTS[0x33D1D0],
    0x4A97C0: ((2169,), "2b3871e255bb8afb2e69a1379c84b67ee394a4a6d4b471d52e695e24e7f20dcc"),
    0x76FCF0: ((1389,), "2731b5df1983469d68bc7c4c0b2041504baea39460270df9bf5213c1025310be"),
    0x316870: ((253,), "f0256f1afeb8b0c18875a5ed0803b47256a9f3d01a2a7fe8620b9490a7a9dd6c"),
}


def tuner_mode_flow(code):
    require(len(code) == TUNER_MODE_UNIT[2], "Invalid mode length")
    pos = 0
    edges = {}

    def op(fmt, *expected, destination=None, terminal=False):
        nonlocal pos
        start = pos
        pos += struct.calcsize("<" + fmt)
        require(pos <= len(code), "Short mode instruction")
        operands = struct.unpack_from("<" + fmt, code, start)
        if destination is not None:
            require(pos + operands[-1] == destination, "Mode branch target")
            operands = operands[:-1]
            edges[start] = (destination,) if expected == (0xEB,) else (pos, destination)
        else:
            edges[start] = () if terminal else (pos,)
        require(operands == expected, "Mode operation, card ID or class")

    def cmp(card):
        op("2Bi", 0x81, 0xF9, card)

    def sub(card):
        op("2Bi", 0x81, 0xE9, card)

    def jump(cond, offset):
        op("Bb", cond, destination=offset)

    def ret():
        op("B", 0xC3, terminal=True)

    cmp(21960)
    jump(0x7F, 63)
    jump(0x74, 57)
    cmp(21957)
    jump(0x7F, 44)
    jump(0x74, 57)
    cmp(8334)
    jump(0x74, 114)
    cmp(18506)
    jump(0x74, 114)
    cmp(18826)
    jump(0xEB, 89)
    sub(21958)
    jump(0x74, 57)
    op("3B", 0x83, 0xF9, 1)
    jump(0x75, 91)
    op("BI", 0xB8, 2)
    ret()
    cmp(22550)
    jump(0x7F, 94)
    jump(0x74, 57)
    sub(22145)
    jump(0x74, 114)
    op("3B", 0x83, 0xE9, 48)
    jump(0x74, 114)
    op("3B", 0x83, 0xF9, 1)
    jump(0x74, 114)
    op("2B", 0x33, 0xC0)
    ret()
    cmp(22551)
    jump(0x74, 114)
    op("2B", 0x33, 0xC0)
    cmp(25635)
    op("3B", 0x0F, 0x94, 0xC0)
    ret()
    op("BI", 0xB8, 1)
    ret()
    require(pos == len(code), "Mode trailing code")
    check_leaf_edges(edges)


def tuner_mode_callers(image):
    _, start, size = TUNER_MODE_UNIT
    end = (start + size + 15) & ~15
    verify_witnesses(image, TUNER_MODE_PARENTS)
    # At 0x31AA78 the caller sets ECX before the preceding switch, which preserves it.
    read_activation_slot(image, image.base + 0x316780, 104, original=True, flow=tuner_flow)
    require_call(image, 0x31AA7A, 0x316780)
    require_call(image, 0x33E7A5, 0x316780)
    for owner, (producer, site, read) in TUNER_MODE_USES.items():
        limit = owner + sum(TUNER_MODE_PARENTS[owner][0])
        require(owner <= producer < site < site + 5 <= read < limit, "Mode caller extent")
        require_call(image, site, start)
        require(read_instruction(image, producer, "2B") ==
                (0x8B, 0xCA if owner in (0x319BF0, 0x33D1D0) else 0xCB), "Mode source register")
    for addr in (0x33E79F, 0x4A9CF9):
        require(read_instruction(image, addr, "2B") == (0x85, 0xC0), "Mode zero test")
    require(read_instruction(image, 0x31AE91, "3B") == (0x83, 0xF8, 2) and
            read_instruction(image, 0x31DF81, "3BI") == (0x89, 0x84, 0x24, 128) and
            read_instruction(image, 0x76FEEB, "2B") == (0x8B, 0xF0) and
            read_instruction(image, 0x76FF90, "3B") == (0x83, 0xFE, 1) and
            read_instruction(image, 0x76FF95, "3B") == (0x83, 0xFE, 2), "Mode result widths")
    for va, width in image.relocations:
        require(width == 8, "Unknown mode relocation")
        target = image.unpack("Q", image.offset(va, width))[0] - image.base
        require(not start <= target < end, "Mode alias or interior pointer")
    # Two transfer-shaped operands are part of an immediate store and a comparison.
    require(read_instruction(image, 0x1366B1, "4BII") ==
            (0x43, 0xC7, 0x84, 0x2C, 0x14DE988, 30), "Changed store")
    require(read_instruction(image, 0x3167B8, "2Bi") ==
            (0x81, 0xF9, 20607), "Changed adjacent comparison")
    far, near = tuner_transfers(image, TUNER_MODE_UNIT)
    expected = {(call, start) for _, call, _ in TUNER_MODE_USES.values()}
    expected.add((0x1366B6, 0x316808))
    require(far == expected and near == {(0x3167BA, 0x31680C)}, "Unexpected tuner mode transfer")


# Original diagnostic witnesses only. The two leaves share a registry ABI.
# Other relocated uses are counted without assigning that ABI to them.
CONSTANT_OWNERS = {
    # RVA -> count, SHA-256 of sorted owner RVAs as little-endian uint32
    0x585F00: (1779, "8449184bab6a7e2549e310bece704a17438b45695c27a529eadfe75b01bc02a7"),
    0x29AE60: (56, "1c6d757e263bef9a0ce779bf84d2747099e9121bbc3a0be05b529cfc84a0341f"),
}
CONSTANT_REFERENCES = {
    # Full producers of the eight additional zero-return address references.
    0x53E890: ((302,), "86d25058dc310d8ea060235870d35d4b9e4d996cb632958a0994735b74c20375"),
    0x5436C0: ((747, 40, 1035, 1208), "e79798c8d94b7391b3be6dc1cfc8ce95f511e8df1e7b9ef7526fdb69a68c6196"),
    0x9484B0: ((598,), "372888983f6a50132e86d59c77dd2d60d2991570ad52ad85e257e5fba893191b"),
    0xAB4040: ((2363,), "fc26897f52d867f280194c91486764b6da40baa954195ccbc8d7d39eac6dc2d7"),
    0xD30B60: ((4405,), "4f762889056b5b7046ece675b4b97dd0b4ee955946b6f97e3e316ee0b623fc27"),
}


def constant_entries(image):
    """Check all aliases and two independent dispatch rows for the same card."""
    sites = {va for va, width in image.relocations if width == 8}
    require(len(sites) == len(image.relocations), "Repeated or non-DIR64 relocation")
    owners = {rva: [] for rva in CONSTANT_OWNERS}
    for site in sites:
        value = image.unpack("Q", image.offset(site, 8))[0] - image.base
        if (value & ~15) in owners:
            require(value in owners, "Interior constant callback reference")
            require(site % 8 == 0 and not any(
                s["exec"] and s["va"] <= site < s["va"] + s["file_size"] for s in image.sections),
                "Invalid constant callback owner section or alignment")
            owners[value].append(site - image.base)
    for rva, (count, digest) in CONSTANT_OWNERS.items():
        slots = sorted(owners[rva])
        require(len(slots) == count and sha(struct.pack(f"<{count}I", *slots)) == digest,
                "Changed constant callback owner set")

    # The dispatcher uses the selected row's +24 field, passes the incoming
    # context pair, tests the full result for one and returns signed result > 0.
    verify_witnesses(image, {rva: CHAIN_CALLERS[rva] for rva in (0x58B450, 0x589B20, 0x585F10)})
    for site in (0x58B46A, 0x58B4A1):
        require_call(image, site, 0x589B20)
    require_call(image, 0x589CAC, 0x585F10)
    require(read_instruction(image, 0x58B500, "4B") == (0x48, 0x8B, 0x46, 24) and
            read_instruction(image, 0x58B50F, "2B") == (0xFF, 0xD0) and
            read_instruction(image, 0x58B513, "3B") == (0x83, 0xFB, 1),
            "Wrong constant callback dispatch or result test")

    # Registry type 0 and type 1 select different code for card 3489. The
    # unique key removes ordinal ambiguity. Neither row has the option flag.
    for kind, index, load, target, digest in (
        (0, 16, 0x589C48, 0x29AE60, "a46e90c9c7a534523e405bfdc1e5fe07dc92c03bdc7bb7046d22d70d90c98b90"),
        (1, 0, 0x589C39, 0x585F00, "787214c9768672b3e3e5cf6cd68a366cd79314f5a0e31b59e5b8330186752379"),
    ):
        table, count, first = REGISTRY_TABLES[kind]
        rex, op, mode, delta = read_instruction(image, load, "BBBi")
        require((rex, op, mode) == (0x48, 0x8D, 0x2D) and load + 7 + delta == table,
                "Wrong constant callback registry reference")
        begin = image.base + table
        size = count * 48
        data = image.span(image.offset(begin, size), size)
        require(sha(data) == digest, "Changed constant callback registry")
        keys = [key for key, in struct.iter_unpack("<H46x", data)]
        require(keys[first:] == sorted(keys[first:]) and first <= index < count and
                keys[index] == 3489 and keys.count(3489) == 1, "Ambiguous constant callback key")
        flags, pointer = struct.unpack_from("<H20xQ", data, index * 48 + 2)
        require(not flags & 0x400 and pointer == image.base + target and
                table + index * 48 + 24 in owners[target], "Wrong constant callback path")

    verify_witnesses(image, CONSTANT_REFERENCES)
    for site, reg in ((0x53E927, 0), (0x543E91, 1), (0x948574, 2), (0xAB481B, 1),
                      (0xD30BC1, 1), (0xD310DA, 0), (0xD31870, 1), (0xD31B11, 0)):
        rex, op, mode, delta = read_instruction(image, site, "BBBi")
        require((rex, op, mode) == (0x48, 0x8D, 5 + reg * 8) and site + 7 + delta == 0x29AE60,
                "Wrong zero-return address reference")


# The preceding multi-range function ends exactly at this aligned entry.
# Include the event writers, both key lookups and all reached dispatch forms.
EVENT_FOUR_WITNESSES = {
    0xDB9A60: ((1055, 47, 135, 14, 1165), "e0645a443a774a66fc6672e17e3aa843786f0b537d50a334fe3651cd3e891753"),
    0x50BA40: ((41, 15, 93, 62, 15), "0a8396679e1a93450e932de25d962eb3ff84e984045dd4e4f416d7114c1d8584"),
    0x10421D0: ((287, 917, 39), "f1674dc252db86ca96b8f264c83df1e3a77db207d2a1b42b08c3113156e8d29d"),
    0x6CCBB0: ((187,), "2c22082761172f6b57224faf538df34577863cff215a95c93484f9fbf46cc482"),
    0x6CCFA0: ((188,), "85cf465535a93bacf6c4af64e36705595e76e08048742e409de749b707cc7cd2"),
    0x6CCC70: ((102,), "5cc323f8203f598219151037338b7956f85cb2304663a073662a2f0762dc5113"),
    0x6CCCE0: ((105,), "d9e6d4eefdfc6a0e63ae1e2f7b0242960fc17acd2eadbec21beb2a8f50210fbe"),
    0x6CD060: ((118,), "d5f49208a8e7fc61dd69c5c96f625cc10f8f6e0bbe2956a57c85eb54a6e09ef6"),
    0x6CE850: ((261, 133, 190), "6f9b60b68b98132fcbf2259d49ee6cddce845ee80f57ff939d21d1a38d81f3ee"),
    0x521470: ((77, 118, 211), "9f6ff46ce09275b07d37d83df77594bf265a219dfc6c2c4cf266500d20392781"),
    0x6CE3E0: ((1129,), "56017ca7d6ec5db943808d878c4eb18877899e4d7c070bc0987df496525a0720"),
    0xEE9560: ((378, 1935, 25), "ca9cd23d1ac5f7e79d94f1ba0210d5acfc76687867a34c7dfdeacad0213b278c"),
    0xEF3340: ((696, 976, 168), "252c517a797d4f7d8cfa973e8b46589de62be458af8519eba9c09b026d229e21"),
}
# Registry RVA, number of records, first searchable index and complete table hash.
EVENT_FOUR_REGISTRIES = (
    (0x1257030, 219, 0, "d5ca72b6677764acfd3da9689ef28109d8fd0709dae5b188e99147666789ce01"),
    (0x1259940, 6832, 0, "585bab34ac821f1f4cec3c18cede9f38435b116c5bc9f4c631d4b648260dd3e8"),
    (0x12A9A50, 5383, 0, "787214c9768672b3e3e5cf6cd68a366cd79314f5a0e31b59e5b8330186752379"),
    (0x12E8BB0, 5735, 0, "f1ab1c5b226c8bb60bb64e1f94bddc9c8a1e5cfa616dfc23e95f40235a1e7671"),
    (0x132C620, 4982, 4, "a46e90c9c7a534523e405bfdc1e5fe07dc92c03bdc7bb7046d22d70d90c98b90"),
)


def event_four_callers(image):
    verify_witnesses(image, EVENT_FOUR_WITNESSES)
    verify_witnesses(image, {p: CHAIN_CALLERS[p] for p in (0x58B450, 0x589B20, 0x585F10)})
    op, delta = read_instruction(image, 0xDBA3CB, "Bi")
    require(op == 0xE9 and 0xDBA3D0 + delta == 0xDB9D5A and
            0xDB9A60 + sum(EVENT_FOUR_WITNESSES[0xDB9A60][0]) == 0xDBA3D0,
            "Previous function must branch back within its own unwind extent")
    # Two independent event writes, including a dispatch with a null second pointer.
    require(read_instruction(image, 0x50BA9B, "5B") == (0x66, 0x41, 0x89, 0x4E, 6) and
            read_instruction(image, 0x50BAA7, "3B") == (0x49, 0x8B, 0xCE) and
            read_instruction(image, 0x1042243, "4BH") == (0x66, 0xC7, 0x45, 6, 42),
            "Expected two unsigned event-word producers")
    for site in (0x50BAAA, 0x104224C):
        require_call(image, site, 0x58B450)
    for site in (0x58B46A, 0x58B4A1):
        require_call(image, site, 0x589B20)
    require_call(image, 0x589CAC, 0x585F10)
    require(read_instruction(image, 0x58B500, "4B") == (0x48, 0x8B, 0x46, 24) and
            read_instruction(image, 0x58B509, "3B") == (0x49, 0x8B, 0xD6) and
            read_instruction(image, 0x58B50C, "3B") == (0x48, 0x8B, 0xCF) and
            read_instruction(image, 0x58B50F, "2B") == (0xFF, 0xD0) and
            read_instruction(image, 0x58B511, "2B") == (0x8B, 0xD8),
            "Expected two descriptor inputs and full registry result")
    for site, table in ((0x6CCBC7, 0x11C2DB0), (0x6CCFB7, 0x11B2470)):
        rex, op, mode, delta = read_instruction(image, site, "3Bi")
        require((rex, op, mode) == (0x48, 0x8D, 0x35) and site + 7 + delta == table,
                "Admission lookup selected a different table")
    # Each dispatcher reads the first field of the chosen row. The second
    # pair check selects ordinal one after the lookup rewinds duplicate keys.
    for entry, lookup, second in ((0x6CCC70, 0x6CCBB0, False), (0x6CCCE0, 0x6CCBB0, True),
                                  (0x6CD060, 0x6CCFA0, False)):
        require(read_instruction(image, entry + 21, "3B") == (0x0F, 0xB7, 9),
                "Expected descriptor card ID")
        if second:
            require(read_instruction(image, entry + 24, "BI") == (0xBA, 1), "Wrong second row")
        else:
            require(read_instruction(image, entry + 24, "2B") == (0x33, 0xD2), "Wrong first row")
        call = entry + (29 if second else 26)
        require_call(image, call, lookup)
        require(read_instruction(image, call + 13, "4B") == (0x4C, 0x8B, 0x40, 8) and
                read_instruction(image, call + 17, "3B") == (0x48, 0x8B, 0xD6) and
                read_instruction(image, call + 20, "3B") == (0x48, 0x8B, 0xCB) and
                read_instruction(image, call + 23, "3B") == (0x41, 0xFF, 0xD0) and
                read_instruction(image, call + 26, "2B") == (0x85, 0xC0),
                "Expected first-column callback with two forwarded pointers and dword test")
    # The other two code references query identity. Neither invokes the
    # function through a different argument convention.
    for site in (0xEE98D3, 0xEF3424):
        rex, op, mode, delta = read_instruction(image, site, "3Bi")
        require((rex, op, mode) == (0x48, 0x8D, 0x15) and site + 7 + delta == 0xDBA3D0,
                "Wrong event callback identity")
        require_call(image, site + 10, 0x6CE850)
    require_call(image, 0x6CE9EB, 0x521470)
    require(read_instruction(image, 0x6CE401, "3B") == (0x49, 0x3B, 0xD0),
            "Expected condition identity comparison")


def event_four_entries(image):
    """Verify all 24 relocated owners and each matching registration."""
    event_four_callers(image)
    target = image.base + 0xDBA3D0
    sites = {va for va, width in image.relocations if width == 8}
    require(len(sites) == len(image.relocations), "Repeated or non-DIR64 relocation")

    def table_offset(rva, length, digest):
        start = image.base + rva
        off = image.offset(start, length)
        require(not any(s["exec"] and s["va"] < start + length and start < s["va"] + s["file_size"]
                        for s in image.sections), "Executable event table")
        require(sha(image.span(off, length)) == digest, "Changed event table")
        return off

    # Associate each indirect +8 owner with its actual +24 dispatcher.
    parents = {}
    owners = set()
    for table, count, stride, dispatch, digest in (
        (0x11C2DB0, 6451, 24, (0x6CCC70, 0x6CCCE0), "3c6c42504e2ab83f227cc54279702f374566c0528dc1b7c8c92595f3652b52a1"),
        (0x11B2470, 2006, 32, (0x6CD060,), "22eb3c1dc61e8fcb3677c03dce765e40fa971d9e4d09fbaa4967b24f68020954"),
    ):
        off = table_offset(table, stride * count, digest)
        previous = -1
        for i in range(count):
            cid, first = image.unpack("QQ", off + stride * i)
            require(previous <= cid <= 65535, "Invalid admission key order")
            if cid != previous:
                begin = i
            previous = cid
            if first == target:
                require(cid not in parents and i - begin < len(dispatch), "Unexpected admission row")
                parents[cid] = image.base + dispatch[i - begin]
                owners.add(image.base + table + stride * i + 8)
    require(len(parents) == 17, "Wrong admission owner count")
    rows = {}
    for table, count, first, digest in EVENT_FOUR_REGISTRIES:
        off = table_offset(table, 48 * count, digest)
        previous = -1
        for i in range(first, count):
            cid, = image.unpack("H", off + i * 48)
            require(previous <= cid, "Invalid registry key order")
            previous = cid
            fn, = image.unpack("Q", off + i * 48 + 24)
            if fn == target or fn == parents.get(cid):
                slot = image.base + table + 48 * i + 24
                require(cid not in rows and slot in sites, "Missing or duplicate event registration")
                rows[cid] = fn
                if fn == target:
                    owners.add(slot)
    require(len(rows) == len(owners) == 24 and all(rows.get(cid) == fn for cid, fn in parents.items()),
            "Missing event dispatch path")
    actual = set()
    for site in sites:
        value, = image.unpack("Q", image.offset(site, 8))
        if target <= value < target + 16:
            require(value == target, "Interior event callback reference")
            actual.add(site)
    require(actual == owners, "Missing or aliased event callback")


# Reviewed normal-flow paths, grouped by function RVA, extent and stack frame.
# Each tuple gives offsets of the callback address, key address, dword store
# and scanner call. Multiple reaching definitions can share a call or a load.
KEY_SUPPLIERS = (
    (0x74B920, 12361, 152, ((1013, 1001, 81, 7272),)),
    (0x74F6E0, 96, 88, ((23, 63, 41, 73),)),
    (0x751240, 3743, 168, ((640, 691, 687, 704),)),
    (0x752410, 96, 88, ((23, 63, 41, 73),)),
    (0x7568E0, 96, 88, ((23, 63, 41, 73),)),
    (0x7578A0, 112, 88, ((38, 79, 75, 89),)),
    (0x7580F0, 175, 104, ((118, 125, 114, 135),)),
    (0x758690, 901, 200, ((853, 841, 84, 873),)),
    (0x7591F0, 777, 168, ((324, 344, 76, 374),)),
    (0x75A700, 352, 136, ((157, 184, 58, 220),)),
    (0x75ADF0, 5859, 168, ((296, 284, 162, 319), (408, 430, 162, 442), (654, 642, 162, 677), (1799, 1787, 162, 1819), (1891, 1884, 162, 1908), (2089, 2121, 162, 2133))),
    (0x75CFF0, 4538, 152, ((325, 344, 72, 383), (556, 571, 72, 607), (747, 762, 72, 798), (2886, 2904, 72, 2940))),
    (0x760930, 342, 152, ((87, 184, 55, 215), (87, 184, 80, 215))),
    (0x762C50, 2379, 136, ((2323, 2313, 101, 2335), (2323, 2313, 212, 2335), (2323, 2313, 340, 2335), (2323, 2313, 399, 2335), (2323, 2313, 415, 2335), (2323, 2313, 696, 2335))),
    (0x763D10, 120, 88, ((38, 84, 80, 97),)),
    (0x765A60, 112, 88, ((38, 79, 75, 89),)),
    (0x765DB0, 4962, 168, ((4823, 4840, 71, 4872),)),
    (0x767620, 112, 88, ((38, 79, 75, 89),)),
    (0x767A60, 163, 88, ((110, 97, 92, 139),)),
    (0x768280, 315, 152, ((34, 271, 83, 281), (131, 152, 83, 183), (220, 271, 83, 281))),
    (0x768A70, 149, 88, ((105, 92, 56, 126),)),
    (0x7698A0, 120, 88, ((38, 84, 80, 97),)),
    (0x769980, 214, 88, ((179, 151, 65, 191),)),
    (0x769AC0, 209, 88, ((174, 148, 32, 186),)),
    (0x769BA0, 211, 88, ((176, 151, 65, 188),)),
    (0x76CA20, 1596, 120, ((784, 808, 64, 840),)),
    (0x76D680, 266, 120, ((131, 154, 56, 188),)),
    (0x7708C0, 113, 88, ((73, 80, 69, 90),)),
    (0x7714B0, 93, 88, ((22, 47, 52, 70),)),
    (0x7718B0, 603, 152, ((32, 491, 424, 508), (32, 564, 77, 574), (177, 200, 77, 230), (290, 491, 424, 508), (290, 564, 77, 574))),
    (0x772D20, 1143, 136, ((1103, 1090, 78, 1125),)),
    (0x773E60, 751, 104, ((383, 422, 390, 437),)),
    (0x774B70, 115, 88, ((38, 82, 78, 92),)),
    (0x776820, 394, 152, ((128, 200, 56, 233), (128, 272, 56, 300))),
    (0x7769B0, 617, 168, ((291, 376, 40, 406), (291, 462, 40, 583))),
    (0x7782E0, 121, 88, ((38, 79, 75, 89),)),
    (0x778AF0, 93, 88, ((22, 47, 52, 70),)),
    (0x77A0F0, 115, 88, ((38, 82, 78, 92),)),
    (0x77B2F0, 282, 104, ((99, 86, 42, 124), (99, 86, 73, 124), (163, 150, 42, 188), (163, 150, 73, 188))),
    (0x77B450, 193, 88, ((125, 154, 45, 164),)),
    (0x77E3D0, 386, 168, ((309, 296, 100, 328),)),
    (0x7806B0, 205, 104, ((85, 118, 30, 128), (140, 169, 30, 179))),
    (0x781D20, 7818, 168, ((4809, 4800, 94, 4838),)),
    (0x784F80, 96, 88, ((23, 63, 41, 73),)),
    (0x7858C0, 599, 152, ((38, 559, 52, 569), (239, 264, 52, 294), (381, 559, 52, 569))),
    (0x787000, 151, 88, ((83, 112, 45, 122),)),
    (0x788150, 124, 88, ((89, 79, 57, 101),)),
    (0x78C780, 155, 104, ((39, 31, 51, 80), (102, 85, 51, 121))),
    (0x78CB20, 9598, 216, ((3884, 3872, 96, 3909),)),
    (0x790D30, 124, 88, ((89, 79, 57, 101),)),
    (0x797770, 121, 88, ((38, 79, 75, 89),)),
    (0x798F70, 124, 88, ((38, 82, 78, 92),)),
    (0x79AE50, 491, 136, ((250, 312, 61, 347), (250, 382, 61, 412))),
    (0x79CBD0, 364, 136, ((178, 200, 66, 233),)),
    (0x79EF50, 348, 120, ((209, 232, 65, 262),)),
    (0x7A0E30, 156, 88, ((29, 70, 49, 80), (88, 117, 49, 127))),
    (0x7A1360, 595, 104, ((357, 364, 353, 374),)),
    (0x7A17C0, 196, 88, ((119, 144, 53, 158),)),
    (0x7A1890, 163, 88, ((94, 122, 79, 134),)),
    (0x7A4DA0, 347, 152, ((98, 184, 62, 217), (98, 252, 62, 280))),
    (0x7A4F00, 587, 168, ((307, 507, 65, 545), (395, 410, 65, 440), (478, 507, 65, 545))),
    (0x7A5150, 284, 120, ((142, 168, 77, 198),)),
    (0x7A5A10, 124, 88, ((38, 82, 78, 92),)),
    (0x7A81A0, 121, 88, ((38, 79, 75, 89),)),
    (0x7AA6C0, 668, 120, ((533, 552, 294, 582),)),
    (0x7AA9C0, 409, 104, ((134, 214, 195, 224),)),
    (0x7AABA0, 196, 88, ((119, 144, 53, 158),)),
    (0x7AF130, 163, 88, ((48, 98, 94, 108),)),
    (0x7B0AD0, 638, 136, ((476, 463, 373, 498), (597, 584, 373, 619))),
    (0x7B0E70, 255, 88, ((137, 124, 60, 156), (186, 173, 60, 205))),
    (0x7B0F70, 407, 88, ((291, 318, 232, 328), (336, 358, 232, 373))),
    (0x7B3220, 282, 120, ((132, 121, 62, 160),)),
    (0x7B3AE0, 1218, 120, ((1140, 1165, 31, 1175),)),
    (0x7B5340, 124, 88, ((38, 82, 78, 92),)),
    (0x7B8C80, 197, 88, ((135, 114, 60, 154),)),
    (0x7B8D50, 254, 88, ((186, 210, 119, 220),)),
    (0x7B92D0, 144, 104, ((99, 49, 94, 109),)),
    (0x7B99A0, 302, 120, ((124, 139, 67, 173),)),
    (0x7BA0B0, 256, 88, ((157, 144, 54, 176),)),
    (0x7BA210, 378, 104, ((190, 208, 204, 218),)),
    (0x7C2DF0, 249, 120, ((114, 136, 59, 170),)),
    (0x7C4210, 316, 152, ((34, 272, 60, 282), (131, 152, 60, 183), (220, 272, 60, 282))),
    (0x7C4A20, 397, 152, ((38, 253, 64, 263), (38, 299, 64, 309), (38, 345, 64, 355), (123, 138, 64, 169), (215, 253, 64, 263), (215, 299, 64, 309), (215, 345, 64, 355))),
    (0x7C4C30, 1422, 168, ((640, 664, 47, 694), (640, 664, 244, 694), (640, 664, 459, 694), (640, 664, 502, 694))),
    (0x7C6BD0, 174, 104, ((109, 138, 42, 148),)),
    (0x7C7C60, 96, 88, ((23, 63, 41, 73),)),
    (0x7CA8E0, 316, 152, ((34, 272, 60, 282), (131, 152, 60, 183), (220, 272, 60, 282))),
    (0x7CE5B0, 228, 104, ((167, 154, 60, 189),)),
    (0x7D0000, 1929, 152, ((1209, 1224, 47, 1255), (1209, 1224, 250, 1255), (1209, 1224, 392, 1255), (1209, 1224, 498, 1255), (1209, 1224, 610, 1255), (1209, 1224, 722, 1255), (1209, 1224, 834, 1255), (1209, 1224, 946, 1255), (1209, 1224, 1058, 1255), (1209, 1224, 1078, 1255))),
    (0x7D0960, 121, 88, ((34, 79, 75, 89),)),
    (0x7D3C00, 103, 88, ((23, 70, 30, 80),)),
    (0x7D4040, 121, 88, ((34, 79, 75, 89),)),
    (0x7D40C0, 122, 88, ((38, 79, 75, 89),)),
    (0x7D4310, 300, 120, ((228, 215, 82, 249),)),
    (0x7D5010, 286, 88, ((117, 104, 55, 142), (204, 191, 55, 229))),
    (0x7D5CE0, 717, 104, ((413, 401, 76, 425),)),
    (0x7D8550, 372, 120, ((160, 184, 81, 219),)),
)

KEY_SCANNER_BODIES = {
    0x73FC60: ((1415,), "464cfc977e35d34c48c0e9b98954f8cafb8ec183157965d93e5ef2b4f5943c86"),
    0x73F2D0: ((2440,), "84be8743020580d020d6b7f85aca9efb4788d3dac30e31a37c50222707727a20"),
    0x73EB40: ((1924,), "36557beae421df606ebd356dcc91a020c4d6e8a2439abd6f2df2142a1108b2d0"),
    0x740BC0: ((1814,), "2f4aff7841a1dd806d5be0c5a4101bce3f04d059e95ac30a54f8a2c328fc1d5a"),
    0x7412E0: ((86, 117, 97, 893, 22, 28, 664), "9564e3a93097f32fcaa61c2e9657e91113b9a5ff8935682a3649b57bfdd8cf96"),
    0x740360: ((253, 828, 1052), "bbacc25b5f28ecf662d2cf4857c821f688dec8645b477402fe2ebcd674b35bc0"),
}


def selection_inequality_scanners(image):
    """Check how each scanner forwards its key as predicate argument six."""
    verify_witnesses(image, KEY_SCANNER_BODIES)
    # Entry, key load, displacement, outgoing store, source register, callback call.
    for entry, load, offset, store, reg, invoke in (
        (0x73FC60, 0x740129, 184, 0x740134, 0, 0x74014D),
        (0x73F2D0, 0x73FB20, 256, 0x73FB2B, 0, 0x73FB44),
        (0x73EB40, 0x73F1CF, 256, 0x73F1DA, 0, 0x73F1F3),
        (0x740BC0, 0x7411DA, 240, 0x7411F1, 1, 0x741200),
        (0x7412E0, 0x741949, 256, 0x741960, 1, 0x741974),
        (0x740360, 0x740A00, 136, 0x740A12, 0, 0x740A23),
    ):
        require(entry in KEY_SCANNER_BODIES and
                read_instruction(image, load, "4BI") == (0x48, 0x8B, 0x84 + 8 * reg, 0x24, offset) and
                read_instruction(image, store, "5B") == (0x48, 0x89, 0x44 + 8 * reg, 0x24, 40),
                "Changed key forwarding")
        target = 12 if entry == 0x740360 else 0 if reg == 1 else 10
        if target >= 8:
            require(read_instruction(image, invoke, "3B") == (0x41, 0xFF, 0xD0 + target - 8),
                    "Changed indirect scanner call")
        else:
            require(read_instruction(image, invoke, "2B") == (0xFF, 0xD0), "Expected call through RAX")
    # The field scanner first spills the key received in slot five.
    require(read_instruction(image, 0x74038A, "4BI") == (0x48, 0x8B, 0x84, 0x24, 256) and
            read_instruction(image, 0x7403B6, "4BI") == (0x48, 0x89, 0x84, 0x24, 136),
            "Changed field scanner key spill")


def selection_inequality_suppliers(image):
    """Bind the complete supplier bodies and re-read the reviewed operand tuples."""
    selection_inequality_scanners(image)
    frame_bases = {0x74B920: 96, 0x758690: 121, 0x75ADF0: 104, 0x765DB0: 104, 0x78CB20: 137}
    parents = bytearray()
    proofs = []
    for start, size, frame, paths in KEY_SUPPLIERS:
        parents.extend(struct.pack("<III", start, size, frame))
        first = image.base + start
        current = first
        while current < first + size:
            length = image.unwind.get(current)
            require(length and 0 < length <= first + size - current, "Changed supplier extent")
            parents.extend(struct.pack("<I", length))
            current += length
        data = image.span(image.offset(first, size, executable=True), size)
        parents.extend(bytes.fromhex(sha(data)))
        for origin, address, writer, call in paths:
            require(all(0 <= p < size for p in (origin, address, writer, call)), "Invalid witness offset")
            rex, op, mode, delta = read_instruction(image, start + origin, "BBBi")
            require(rex in (0x48, 0x4C) and op == 0x8D and mode & 0xC7 == 5 and
                    start + origin + 7 + delta == 0x741E40, "Changed key predicate reference")
            op, delta = read_instruction(image, start + call, "Bi")
            target = start + call + 5 + delta
            require(op == 0xE8 and target in KEY_SCANNER_BODIES, "Changed scanner destination")
            pointer = selection_inequality_local(image, start + address, start, frame, frame_bases, True)
            written = selection_inequality_local(image, start + writer, start, frame, frame_bases, False)
            require(pointer == written and 64 <= pointer <= frame - 4 and pointer % 4 == 0,
                    "Expected the initialized local key")
            proofs.append((start, start + origin, start + address, start + writer, start + call, target, pointer))
    require(len(KEY_SUPPLIERS) == 97 and len({p[1] for p in proofs}) == 127 and
            len({p[4] for p in proofs}) == 127 and len(proofs) == 157, "Incomplete scanner evidence")
    require(sha(parents) == "3ffcbf82397112fa0a62551fa89a76bc5596120286ba13c9cd4934501f9d655e",
            "Changed key supplier code or unwind ranges")
    require(sha(b"".join(struct.pack("<7I", *t) for t in sorted(proofs))) ==
            "797c031265a88b2974cc43370e0945ad86871387fe5e196c1dabadb26e23f775", "Changed scanner paths")


def selection_inequality_local(image, site, owner, frame, bases, pointer):
    """Resolve the reviewed stack-relative LEA or four-byte write."""
    first, = read_instruction(image, site, "B")
    rex = first if first in (0x48, 0x44, 0x45) else 0
    pos = site + bool(rex)
    op, mode = read_instruction(image, pos, "BB")
    if pointer:
        require(rex == 0x48 and op == 0x8D, "Expected stack key address")
    else:
        require(rex != 0x48 and (op == 0x89 or (not rex and op == 0xC7 and mode & 0x38 == 0)),
                "Expected dword key assignment")
    base = mode & 0xC7
    if base == 0x44:
        sib, disp = read_instruction(image, pos + 2, "Bb")
        require(rex != 0x45 and sib == 0x24, "Expected RSP base")
        return disp
    disp, = read_instruction(image, pos + 2, "b")
    if base == 0x45:
        require(rex != 0x45 and owner in bases, "Unknown RBP frame")
        return bases[owner] + disp
    require(base == 0x43 and rex == 0x45 and owner == 0x7769B0, "Unknown key stack base")
    return frame + disp


# The complete IDA extents here agree with consecutive PE runtime records.
# Keep these 20 table consumers separate from direct address suppliers.
INEQUALITY_ROW_CALLERS = {
    0x7440B0: ((66, 84, 119, 28, 273), "0541a89e60d6d082856e68956658f5c220fd40fe66f1c17758b87615c6088d22"),
    0x7442F0: ((422,), "78f933a7d036dbf3627f4f9b0826755f1de5cdc14275eeae2356dc147885453d"),
    0x744710: ((103,), "e3d3f98352167e97f8845daa039287fe6a56901e93dc0277b70ccb6913cf1de4"),
    0x7447F0: ((103,), "a8540d509eccd35a4cac21ac26f0759a71620bfc9b63695eaccc185b7656eb21"),
    0x744CD0: ((121, 118, 74), "effd0f159fe4a224966b5dc8e4e0834a39824123a6226507fd49982bb5d87024"),
    0x744F30: ((142,), "cbc81bdc99098e1b83a71a16c8e322eb745f9bf80bb9e7fd530406875597c267"),
    0x745050: ((103,), "810286648542c80de5e015712c3c221792aee6c617b5bb7f43187c061d42a5cf"),
    0x7450C0: ((125, 84, 124, 28, 126), "3a84a98a6f89c72be0f39a27d3e1f5da9eb1e82b8eec5ab90ae76d769d030110"),
    0x74A8D0: ((107, 164, 359), "70f6d06c341267eb28e0aa38c69c037a51b195535e93f0793d92e3b72aa321e5"),
    0x74AC90: ((103,), "15a283a7eb383deeb9dd8e030db9a97900c76a868a8fb1ca70eed8d2d151466d"),
    0x74E9D0: ((103,), "9452a5c3b9d814b18b537573c6b88022539ce9f69de59bea43cc193091535bf4"),
    0x750690: ((103,), "0228ee6b56c04604e43da7488f4785e5201aca4cc99656a88d685fb6d8acae57"),
    0x7521E0: ((66, 93, 190, 28, 173), "457681c5852377506c2a99b8f4f1863adaabf3f7fa678ddb473407fc4cea6e92"),
    0x756340: ((161,), "d3e7bdcae324e4df1c4fe914fc45d1da11b9ae281334bf5b453cef7fbd6e7cd4"),
    0x758E10: ((66, 84, 119, 28, 173), "56f978e0050a8dc5718faf6b0bbea04370991e4894d28caba52da71c0af4a02a"),
    0x761B10: ((33, 72, 71, 130, 26, 70, 69), "42692120a154d7bdcacc878a05b00dead681ffb7d4ff9c3c64a42c98c24dda53"),
    0x764EB0: ((66, 84, 119, 28, 233), "9f415d64b0d032866d1220bda2ee65a71de0a20dc5b844deeb3ed6922eca6e36"),
    0x767200: ((120, 81, 118, 28, 173), "75e7bd9cf595498447479e63d54e0399d7d20afb92ce9def4a32c67e7516ca43"),
    0x767410: ((120, 81, 118, 28, 173), "472766a090a11b0a44e15804df97821a5db045a6bd08c469bba1a1f34079e62f"),
    0x7776C0: ((161,), "39ca4a369f63ebb675c29e3723b34dfd869ecb0c460053616a4f68d33f51b4d0"),
}

# Wrapper, physical selector indices, offsets for parameter, fallback and
# dword store, frame-local key offset, then one tuple per scanner visit.
# Each visit gives the callback load, key address, outgoing store and call.
INEQUALITY_ROW_VISITS = (
    (0x7440B0, (10925, 11804, 11813), 25, 45, 53, 80,
     ((88, 184, 197, 214), (316, 332, 337, 342), (366, 382, 387, 392), (416, 432, 437, 442), (466, 482, 487, 492), (516, 532, 537, 542))),
    (0x7442F0, (10384, 10415), 25, 40, 48, 64,
     ((65, 83, 88, 93), (117, 133, 138, 143), (167, 183, 188, 193), (217, 233, 238, 243), (267, 283, 288, 293), (317, 333, 338, 343), (367, 383, 388, 393))),
    (0x744710, (1313, 3247, 12021), 19, 32, 48, 64,
     ((44, 70, 75, 80),)),
    (0x7447F0, (10368, 10446, 10449, 10526, 10534, 10550, 10640, 10923, 10926, 12962), 19, 32, 48, 64,
     ((44, 70, 75, 80),)),
    (0x744CD0, (8894,), 31, 54, 83, 80,
     ((64, 154, 166, 184), (253, 269, 274, 279))),
    (0x744F30, (12042, 12044), 19, 57, 77, 64,
     ((107, 97, 102, 119),)),
    (0x745050, (10516, 10850, 10967, 11460, 12231), 19, 32, 48, 64,
     ((44, 70, 75, 80),)),
    (0x7450C0, (921,), 26, 47, 51, 80,
     ((75, 94, 99, 104), (156, 248, 260, 278), (381, 397, 402, 407), (432, 448, 453, 458))),
    (0x74A8D0, (3781,), 26, 47, 81, 80,
     ((112, 184, 196, 215), (294, 310, 315, 320), (348, 364, 369, 374), (386, 390, 431, 436), (386, 441, 464, 474), (486, 490, 531, 536), (486, 541, 564, 574))),
    (0x74AC90, (113,), 19, 32, 48, 64,
     ((44, 70, 75, 80),)),
    (0x74E9D0, (11467,), 19, 32, 48, 64,
     ((44, 70, 75, 80),)),
    (0x750690, (6026, 10625), 19, 32, 48, 64,
     ((44, 70, 75, 80),)),
    (0x7521E0, (3985, 3986, 8394, 11807), 25, 45, 53, 80,
     ((88, 264, 277, 294), (396, 412, 417, 422), (446, 462, 467, 472), (496, 512, 517, 522))),
    (0x756340, (7966, 7969), 26, 39, 65, 64,
     ((43, 72, 89, 94), (43, 99, 122, 132))),
    (0x758E10, (8944, 12940), 25, 45, 53, 80,
     ((88, 184, 197, 214), (316, 332, 337, 342), (366, 382, 387, 392), (416, 432, 437, 442))),
    (0x761B10, (11550,), 26, 55, 61, 88,
     ((143, 216, 228, 246), (350, 374, 379, 384), (416, 432, 437, 442))),
    (0x764EB0, (10365, 11559), 25, 45, 53, 80,
     ((88, 184, 197, 214), (316, 332, 337, 342), (375, 386, 397, 402), (426, 442, 447, 452), (476, 492, 497, 502))),
    (0x767200, (533, 3454, 5147, 6038, 6073, 6074, 7200, 8306, 8321, 8323, 8350, 8351, 8563, 8564, 10547, 10603), 25, 45, 58, 80,
     ((142, 234, 247, 264), (366, 382, 387, 392), (416, 432, 437, 442), (466, 482, 487, 492))),
    (0x767410, (8319, 8320, 10706), 25, 45, 58, 80,
     ((142, 234, 247, 264), (366, 382, 387, 392), (416, 432, 437, 442), (466, 482, 487, 492))),
    (0x7776C0, (3157,), 26, 39, 65, 64,
     ((43, 72, 89, 94), (43, 99, 122, 132))),
)


def selection_inequality_dispatch(image):
    verify_witnesses(image, {p: KEY_CALLERS[p] for p in (0x6E9F30, 0x6EA040, 0x6E9AD0, 0x6E5620)})
    for site in (0x6E9F4B, 0x6EA057):
        require_call(image, site, 0x6E9AD0)
    for site in (0x6E9B69, 0x6E9B81):
        require_call(image, site, 0x6E5620)
    # The incoming fourth value is saved across duplicate-key resolution
    # and supplied to the primary wrapper as the full third argument.
    require(read_instruction(image, 0x6E9F42, "3B") == (0x41, 0x8B, 0xE9) and
            read_instruction(image, 0x6E9FAA, "3B") == (0x44, 0x8B, 0xC5) and
            read_instruction(image, 0x6EA04E, "3B") == (0x45, 0x8B, 0xF1) and
            read_instruction(image, 0x6EA0B9, "3B") == (0x45, 0x8B, 0xC6),
            "Wrong dword passed to primary selector")
    for base, call in ((0x6E9F92, 0x6E9FB9), (0x6EA0A7, 0x6EA0C8)):
        rex, op, mode, delta = read_instruction(image, base, "3Bi")
        require((rex, op, mode) == (0x48, 0x8D, 0x15) and base + 7 + delta == SELECTION_TABLE[0] and
                read_instruction(image, call - 8, "5B") == (0x48, 0x8B, 0x44, 0x10, 8) and
                read_instruction(image, call, "2B") == (0xFF, 0xD0), "Expected +8 selector dispatch")


def selection_inequality_entries(image):
    """Check all relocated predicate slots, their wrappers and direct address suppliers."""
    table, data, keys, sites = selection_rows(image)
    selection_inequality_dispatch(image)
    selection_inequality_suppliers(image)
    verify_witnesses(image, INEQUALITY_ROW_CALLERS)
    # Three direct address suppliers save all of R8D. Both visits from
    # selector row 5256 use the same local dword.
    full = {0x7714B0: (2708,), 0x778AF0: (3297, 5324), 0x78C780: (5256,)}
    for site in (0x7714E4, 0x778B24, 0x78C7B3):
        require(read_instruction(image, site, "5B") == (0x44, 0x89, 0x44, 0x24, 64),
                "Missing full-width selection key")
    for wrapper, expected in full.items():
        rows = [i for i in range(len(keys)) if struct.unpack_from("<Q", data, 32 * i + 8)[0] == image.base + wrapper]
        require(tuple(rows) == expected and all(table + 32 * i + 8 in sites for i in rows),
                "Changed primary key supplier")

    entry = image.base + 0x741E40
    owners = set()
    calls = []
    for wrapper, rows, param, fallback, store, local, visits in INEQUALITY_ROW_VISITS:
        size = sum(INEQUALITY_ROW_CALLERS[wrapper][0])
        for i in rows:
            # Repeated keys can have different secondary predicates. Check
            # the physical row rather than choosing an arbitrary occurrence.
            row = table + 32 * i
            primary, _, secondary = struct.unpack_from("<3Q", data, 32 * i + 8)
            require(row + 8 in sites and row + 24 in sites and primary == image.base + wrapper and
                    secondary == entry and row + 24 not in owners, "Wrong secondary predicate owner")
            owners.add(row + 24)
        require(0 < param < fallback < store < size and local in (64, 80, 88),
                "Invalid local selection key")
        require(read_instruction(image, wrapper + param, "4B") == (0x0F, 0xBF, 0x41, 4),
                "Expected signed row parameter")
        mode = 0x4C if wrapper == 0x744CD0 else 0x44
        require(read_instruction(image, wrapper + store, "4B") == (0x89, mode, 0x24, local),
                "Expected initialized dword key")
        if wrapper == 0x744F30:
            require(read_instruction(image, wrapper + fallback, "4B") == (0x0F, 0xB7, 0x41, 38),
                    "Expected the active choice fallback")
        else:
            reg = 0xC8 if wrapper == 0x744CD0 else 0xC0
            require(read_instruction(image, wrapper + fallback, "4B") == (0x41, 0x0F, 0xB7, reg),
                    "Expected a low-word input fallback")
        for load, address, outgoing, invoke in visits:
            require(0 < load < invoke < size and store < invoke and 0 < address < outgoing < invoke,
                    "Invalid key visit order")
            rex, op, mode, offset = read_instruction(image, wrapper + load, "4B")
            require(rex in (0x48, 0x49, 0x4C, 0x4D) and op == 0x8B and mode & 0xC0 == 0x40
                    and offset == 24, "Wrong secondary callback field")
            require(read_instruction(image, wrapper + address, "5B") == (0x48, 0x8D, 0x44, 0x24, local),
                    "Key address differs from initialized local")
            op, delta = read_instruction(image, wrapper + invoke, "Bi")
            scanner = wrapper + invoke + 5 + delta
            require(op == 0xE8 and scanner in KEY_SCANNER_BODIES, "Unexpected selector scanner")
            slot = 40 if scanner == 0x73FC60 else 32
            require(read_instruction(image, wrapper + outgoing, "5B") == (0x48, 0x89, 0x44, 0x24, slot),
                    "Wrong outgoing key argument")
            calls.append((wrapper, wrapper + load, wrapper + store, wrapper + address, wrapper + outgoing,
                          wrapper + invoke, scanner, local))
    require(len(owners) == 63 and len({keys[(p - table) // 32] for p in owners}) == 57 and
            len({v[5] for v in calls}) == 61, "Incomplete secondary owner or scanner inventory")
    require(sha(b"".join(struct.pack("<8I", *v) for v in sorted(calls))) ==
            "8aa17c57108c7dbcb21a4c1ba0df7773d363118874f3ee082521809ab012a74c", "Changed table visitor paths")
    actual = set()
    for site in sites:
        value, = image.unpack("Q", image.offset(site, 8))
        if entry <= value < entry + 48:
            require(value == entry, "Interior key predicate reference")
            actual.add(site)
    require(actual == owners, "Aliased or missing secondary key callback")


# Steam 27397970. The auxiliary pointer table is separate from the keyed roots.
EVENT_SEVEN_UNIT = ("acceptsOpponentEventSeven", 0x7035E0, 200)


def event_seven_flow(code):
    """Check all thirteen reviewed blocks, including the final rejection path."""
    require(len(code) == 200, "Event seven length")
    starts = (0, 11, 49, 62, 72, 82, 92, 102, 108, 131, 154, 174, 197)
    exceptions = {49: (16369, 174), 62: (17029, 154), 72: (20880, 154),
                  82: (23261, 131), 92: (23774, 108)}
    edges = {}
    for pos, end in zip(starts, (*starts[1:], 200)):
        if pos in (0, 11):
            op, disp = struct.unpack_from("<Hi", code, end - 6)
            require(op == 0x850F and end + disp == 197, "Event or side rejection")
            edges[pos] = (end, end + disp)
        elif pos in exceptions:
            op, disp = struct.unpack_from("<Bb", code, end - 2)
            key, = struct.unpack_from("<I", code, end - 9)
            require(op == 0x74 and (key, end + disp) == exceptions[pos], "Unknown event seven exception")
            edges[pos] = (end, end + disp)
        else:
            require(code[end - 1] == 0xC3, "Missing event seven return")
            edges[pos] = ()
    live, todo = set(), [0]
    while todo:
        pos = todo.pop()
        require(pos in edges, "Unexpected event seven target")
        if pos not in live:
            live.add(pos)
            todo.extend(edges[pos])
    require(live == set(starts), "Unreachable event seven code")
    for start, count in ((108, 4), (131, 8), (174, 3)):
        require(struct.unpack_from("<I", code, start + 3)[0] == 15 << 26 and
                struct.unpack_from("<I", code, start + 15)[0] == (count << 26) - 1, "Incorrect packed count")
    require((code[3], code[4], code[14], code[23]) == (6, 7, 2, 48), "Activation descriptor fields")
    require(struct.unpack_from("<I", code, 159)[0] == 31 << 21 and
            struct.unpack_from("<I", code, 166)[0] == 13 << 21, "Incorrect packed field")
    # Bind the complete reviewed instruction sequence in addition to the three-way comparison.
    require(sha(code) == "94e2fb34ce0322de67e6f6581a054424221904893c106969812c92820c11f4b9",
            "Changed event seven instruction or operand")


def event_seven_neighbours(image):
    """Check both adjacent functions, wrapper, table consumer and three dispatchers."""
    for rva, size, digest in (
        (0x7035B0, 41, "a53b132c469db3c490b95800167f9a1d9143190d58f4abac5e495679c5c112c9"),
        (0x7036B0, 779, "733c1b9c8ee94216eeecef319c4786eee0c38ff3f1418733c1f9156325a67400"),
        (0xE11350, 72, "38d433ed18a562306b2f9edc38feeb33ed5316f9bea4a9565ad4a95c3dab57bb"),
        (0x9A5340, 737, "d7136533dbc5f07addcc1f56866a921609918911c6cdace826478f546a02b08a"),
        (0x6CCC70, 102, "5cc323f8203f598219151037338b7956f85cb2304663a073662a2f0762dc5113"),
        (0x6CCD50, 182, "20ca18f6ed3a4213efe39a50fd19c3d9476af0f3c88759b976954855c7d3f69e"),
        (0x6CD060, 118, "d5f49208a8e7fc61dd69c5c96f625cc10f8f6e0bbe2956a57c85eb54a6e09ef6"),
    ):
        va = image.base + rva
        require(image.unwind.get(va) == size and
                sha(image.span(image.offset(va, size, executable=True), size)) == digest,
                "Wrong event seven neighbour or caller")
    start = image.base + EVENT_SEVEN_UNIT[1]
    require(image.span(image.offset(start - 7, 7, executable=True), 7) == bytes([0xCC]) * 7,
            "Missing event seven leading gap")
    opcode, delta = read_instruction(image, 0xE11360, "Bi")
    require(opcode == 0xE8 and 0xE11365 + delta == 0x7035E0, "Wrong event seven call")
    require(tuner_transfers(image, EVENT_SEVEN_UNIT) == ({(0xE11360, 0x7035E0)}, set()),
            "Unexpected event seven entry")


def event_seven_owners(image):
    """Recover 40 stored pointers and 40 keyed paths with different membership."""
    context_callers(image)
    sites = {a for a, n in image.relocations if n == 8}
    require(len(sites) == len(image.relocations), "Repeated or non-DIR64 relocation")
    keys, _ = context_tables(image, sites)
    target = EVENT_SEVEN_UNIT[1]

    def ptr(rva):
        va = image.base + rva
        require(va in sites, "Non-relocated event seven pointer")
        return image.unpack("Q", image.offset(va, 8))[0] - image.base

    def table(rva, size, digest):
        va = image.base + rva
        require(not any(s["exec"] and s["va"] < va + size and va < s["va"] + s["file_size"]
                        for s in image.sections), "Executable event seven table")
        off = image.offset(va, size)
        require(sha(image.span(off, size)) == digest, "Wrong event seven table")
        return off

    owners, paths = set(), {}
    for group in ("pairs", "triples", "either"):
        base, _, stride, _ = CONTEXT_TABLES[group]
        for i, cid in enumerate(keys[group]):
            for field in range(8, stride, 8):
                site = base + i * stride + field
                dest = ptr(site)
                if dest not in (target, 0xE11350):
                    continue
                require(cid not in paths and (not i or keys[group][i - 1] != cid), "Duplicate event seven row")
                require(field == (16 if cid == 21012 else 8), "Changed event seven row field")
                if dest == 0xE11350:
                    require((group, i, cid, field) == ("either", 66, 20880, 8), "Unexpected event seven wrapper")
                else:
                    owners.add(site)
                paths[cid] = CONTEXT_DISPATCH[group][0]
    require(len(owners) == 33 and len(paths) == 34 and paths.get(23777) == paths.get(20880) == 0x6CCD50,
            "Changed event seven path count")
    # The first triple for 23777 dispatches to the either table. 21012 uses its second slot.
    require(keys["triples"][1896] == 23777 and keys["triples"][1895] != 23777 and
            ptr(0x11C1178) == 0x6CCD50 and ptr(0x11C2710) == 0x6CCC70, "Lost nested event seven path")
    paths[23777] = 0x6CD060
    found = {}
    for base, count, first, digest in EVENT_FOUR_REGISTRIES:
        off = table(base, count * 48, digest)
        for i in range(first, count):
            cid, = image.unpack("H", off + 48 * i)
            value, = image.unpack("Q", off + 48 * i + 24)
            dest = value - image.base
            if dest == target or paths.get(cid) == dest:
                slot = base + 48 * i + 24
                require(cid not in found and ptr(slot) == dest, "Ambiguous event seven root")
                found[cid] = dest
                if dest == target:
                    owners.add(slot)
    require(len(owners) == 39 and len(found) == 40 and all(found.get(k) == v for k, v in paths.items()) and
            {k for k, v in found.items() if v == target} == {3779, 15913, 16369, 16773, 17676, 23938},
            "Unexpected event seven registration")
    table(0x1384C80, 48 * 8, "30d2a63165d49b645a6f65484c1c85088273578eeb0c56f3adda1168fb553ae4")
    require([i for i in range(48) if ptr(0x1384C80 + 8 * i) == target] == [16], "Wrong auxiliary pointer index")
    owners.add(0x1384D00)
    actual, wrappers = set(), set()
    for va in sites:
        value = image.unpack("Q", image.offset(va, 8))[0] - image.base
        if target - 7 <= value < 0x7036B0:
            require(value == target, "Interior event seven pointer")
            actual.add(va - image.base)
        if value == 0xE11350:
            wrappers.add(va - image.base)
    require(actual == owners and wrappers == {0x11C2698}, "Unexpected event seven owner or alias")


# Steam 27397970. The adjacent default-mode wrapper remains outside this rule.
CARD_CLASS_UNIT = ("classifyCard", 0x22FF20, 415)


def card_class_flow(code):
    """Check all arithmetic, local edges and return blocks in the observed decision tree."""
    require(len(code) == CARD_CLASS_UNIT[2], "Wrong card class length")
    pos = 0
    edges = {}

    def take(fmt):
        nonlocal pos
        size = struct.calcsize("<" + fmt)
        require(pos + size <= len(code), "Incomplete card class instruction")
        value, = struct.unpack_from("<" + fmt, code, pos)
        pos += size
        return value

    while pos < len(code):
        at = pos
        op = take("B")
        if op in (0x81, 0x83):
            require(take("B") in (0xF9, 0xE9), "Expected compare or subtract on ECX")
            take("i" if op == 0x81 else "b")
        elif op in (0x0F, 0x74, 0x7F, 0xEB, 0xE9):
            if op == 0x0F:
                require(take("B") in (0x84, 0x85, 0x8F), "Unexpected long conditional branch")
            disp = take("i" if op in (0x0F, 0xE9) else "b")
            edges[at] = (pos + disp,) if op in (0xEB, 0xE9) else (pos, pos + disp)
            continue
        elif op == 0x85:
            require(at == 0x119 and take("B") == 0xD2, "Expected full EDX test")
        elif op == 0xB8:
            require((at, take("I")) in ((0x7C, 1), (0x199, 2)), "Changed card class")
        elif op == 0x33:
            require(at == 0x196 and take("B") == 0xC0, "Unexpected default value")
        elif op == 0xC3:
            require(at in (0x81, 0x198, 0x19E), "Unexpected card class return")
            edges[at] = ()
            continue
        else:
            require(False, "Unexpected card class instruction")
        edges[at] = (pos,)
    require(len(edges) == 95, "Wrong card class instruction count")
    check_leaf_edges(edges)
    require(sha(code) == "ceb2e2652d3ca832232c1127d83471711fa3dc9ca342d89ff92d00232b841eca",
            "Changed card class operand or condition")


def card_class_bounds(image):
    lo = image.base + 0x22FF10
    hi = image.base + 0x2300C0

    def read(addr, n):
        return image.span(image.offset(addr, n, executable=True), n)

    require(sha(read(lo, 7)) == "6a2a5ddf44985fec0059be379d89cc135c7e43f569ffc1a7672dcfd45206199e" and
            read(lo + 7, 9) == bytes([0xCC]) * 9 and read(hi - 1, 1) == bytes([0xCC]),
            "Wrong classifier wrapper or gaps")
    require(image.unwind.get(hi) == 93 and
            sha(read(hi, 93)) == "22f48fe75ac70ee1f391520415e30132e4a494593b754dd8f77eee24291c40e0",
            "Wrong next classifier neighbour")
    require(not any(a < hi and a + n > lo for a, n in image.unwind.items()), "Overlapping classifier function")
    require(not any(lo <= v < hi for v in image.exports.values()), "Exported classifier or alias")
    require(len(image.relocations) == len({a for a, n in image.relocations if n == 8}) == 146608,
            "Missing, duplicate or unrecognized classifier relocation")
    for a, n in image.relocations:
        require(a >= hi or a + n <= lo, "Relocation in classifier")
        dest, = image.unpack("Q", image.offset(a, n))
        require(not lo <= dest < hi, "Relocated classifier entry or interior pointer")


def card_class_entries(image):
    wrapper = ("defaultCardClass", 0x22FF10, 7)
    sites = (0x59411E, 0x5A334F, 0xB7FA22)
    require(tuner_transfers(image, wrapper) == ({(site, wrapper[1]) for site in sites}, set()),
            "Changed classifier wrapper entries")
    far, near = tuner_transfers(image, CARD_CLASS_UNIT)
    require(not near and len(far) == 264 and all(dest == 0x22FF20 for _, dest in far),
            "Unexpected classifier target")
    require(sha(b"".join(struct.pack("<I", site) for site, _ in sorted(far))) ==
            "25b447430dd6726fa6722c97e2a4b58821a0b772ff04d76a981cf8fc6cc7fd7f",
            "Changed classifier incoming transfers")
    for site, dest in far | {(a, wrapper[1]) for a in sites}:
        op, disp = read_instruction(image, site, "Bi")
        require(op == (0xE9 if site == 0x22FF12 else 0xE8) and site + 5 + disp == dest,
                "Wrong classifier branch type")


# Two separately reviewed Steam 27397970 leaves immediately follow returns.
GRAVE_VISIT_UNIT = ("filterVisitRow7642", 0x758BF0, 51)
CHOICE_OUTPUT_UNIT = ("initializeChoiceOutput", 0x4E5A00, 229)


def grave_visit_flow(code):
    """Check all five rejection paths and the two return values."""
    require(len(code) == 51, "Graveyard filter length")
    require(code[4] == 40, "Wrong fifth argument offset")
    keys = []
    total = 0
    edges = {}
    for previous, end in zip((0, 16, 21, 26, 34), (16, 21, 26, 34, 42)):
        wide = end in (16, 34, 42)
        total += struct.unpack_from("<i" if wide else "<b", code, end - (6 if wide else 3))[0]
        keys.append(total)
        op, disp = struct.unpack_from("<Bb", code, end - 2)
        require(op == 0x74 and end + disp == 48, "Changed card exclusion")
        edges[previous] = (end, 48)
    require(keys == [20743, 20744, 20771, 23143, 23431], "Wrong card exclusion")
    edges[42] = edges[48] = ()
    check_leaf_edges(edges)
    require(code[47] == code[50] == 0xC3 and struct.unpack_from("<I", code, 43)[0] == 1,
            "Wrong graveyard filter result")
    require(sha(code) == "cc59440e43fce6c411b43d11bcea39f14e676e9032d70398286da950b5c97475",
            "Changed filter instruction")


def choice_output_flow(code):
    """Check the decision tree, including the conditional choice copy."""
    require(len(code) == 229, "Choice output length")
    edges = {}
    start = 0
    special = {17: (0x77, 125), 132: (0x77, 169), 176: (0x74, 212), 203: (0x75, 226)}
    for at in (17, 19, 32, 45, 58, 71, 84, 93, 102, 111, 120, 132, 134, 143, 152, 158, 164, 176, 185, 194, 203):
        if at == 132:
            start = 125
        if at == 176:
            start = 169
        opcode, dest = special.get(at, (0x74, 205))
        if at in (19, 32, 45, 58, 71):
            op, disp = struct.unpack_from("<Hi", code, at)
            end = at + 6
            opcode = 0x840F
        else:
            op, disp = struct.unpack_from("<Bb", code, at)
            end = at + 2
        require(op == opcode and end + disp == dest, "Changed choice decision")
        edges[start] = (end, dest)
        start = end
    for start, last in ((122, 124), (166, 168), (205, 211), (226, 228)):
        require(code[last] == 0xC3, "Missing choice return")
        edges[start] = ()
    edges[212] = (226,)
    check_leaf_edges(edges)
    require((code[3], code[4], code[210], code[217], code[221], code[225]) == (26, 1, 28, 28, 38, 32),
            "Changed choice field")
    require(sha(code) == "3047b2610185831b471107eeb378ea440e1045735c54a1b0187a80218fe85268",
            "Changed choice instruction")


def checked_unwind_range(image, rva, size, digest):
    address = image.base + rva
    data = image.span(image.offset(address, size, executable=True), size)
    require(image.unwind.get(address) == size and sha(data) == digest, "Changed anchored function or unwind record")
    return data


def grave_visit_neighbours(image):
    prior = checked_unwind_range(image, 0x758B60, 144,
                                 "37c4c3402b7d7984207426eaea13d8aaca2d5bdd2ec2cef33b705e77b12f2bf3")
    require(prior[-1] == 0xC3, "Missing return before graveyard filter")
    checked_unwind_range(image, 0x758C30, 133, "3443c424efb9673679fceceeef5dffb7509200c03811aca12d5e5514a6c93cff")
    checked_unwind_range(image, 0x740BC0, 1814, "2f4aff7841a1dd806d5be0c5a4101bce3f04d059e95ac30a54f8a2c328fc1d5a")


def leaf_and_wrapper_slots(image, start, limit, wrapper):
    sites = {a for a, n in image.relocations if n == 8}
    require(len(sites) == len(image.relocations) == 146608, "Missing or duplicate DIR64 entry")
    rows = set()
    calls = set()
    for a in sites:
        value = image.unpack("Q", image.offset(a, 8))[0] - image.base
        if start <= value < limit:
            require(value == start, "Interior or tail pointer")
            rows.add(a - image.base)
        if value == wrapper:
            calls.add(a - image.base)
    return rows, calls


def grave_visit_owners(image):
    require(leaf_and_wrapper_slots(image, 0x758BF0, 0x758C30, 0x758C30) == (set(), {0x11F58A8}),
            "Changed filter owners")
    address = image.base + 0x11F58A0
    off = image.offset(address, 32)
    require(not any(s["exec"] and s["va"] < address + 32 and address < s["va"] + s["file_size"]
                    for s in image.sections), "Executable filter record")
    require(sha(image.span(off, 32)) == "d87b084a0f49af96296d022c29f7fdd9cd68a6d3e7b7e34e2b23172b77dab12d"
            and sha(image.span(off, 24)) == "d16126646639341d259f7dc27b69677f7e6207b433df88667dda428c9f9fa876"
            and image.unpack("Hh", off) == (7642, 42) and image.unpack("I", off + 16)[0] == 0x8002,
            "Wrong filter owner row")
    far, near = tuner_transfers(image, GRAVE_VISIT_UNIT)
    # The conservative scan starts at the 8D after each REX prefix. All three
    # apparent short transfers lie inside the prior function's two stack moves.
    require(far == {(0x758C49, 0x758BF0), (0x758C81, 0x758BF0)}
            and near == {(0x758BCF, 0x758BF5), (0x758BE3, 0x758C09), (0x758BE5, 0x758C2F)},
            "Unexpected filter transfer")
    for start, call, mode, flag in ((0x758C48, 0x758C73, 0x758C5A, 0x1001), (0x758C80, 0x758C9B, 0x758C78, 0x1000)):
        rex, lea, reg, disp = read_instruction(image, start, "3Bi")
        require((rex, lea, reg) == (0x4C, 0x8D, 0x0D) and start + 7 + disp == 0x758BF0, "Wrong filter address")
        op, disp = read_instruction(image, call, "Bi")
        require(op == 0xE8 and call + 5 + disp == 0x740BC0 and read_instruction(image, mode + 4, "I")[0] == flag,
                "Changed graveyard scan mode or target")
    require(read_instruction(image, 0x741200, "H")[0] == 0xD0FF, "Missing scan predicate call")


def choice_output_neighbours(image):
    prior = checked_unwind_range(image, 0x4E4610, 5104,
                                 "2ece0fdf0cb7fa92e3772bba3610305184c831fd42aa8c59fe1416c2d2c61114")
    require(prior[-1] == 0xC3, "Missing return before choice output")
    checked_unwind_range(image, 0x4E5AF0, 118, "137d940018ed909605c16d35f979f851942f61e58c9af1178ccbc03570ecd40f")
    checked_unwind_range(image, 0x676480, 429, "3f708c7b9d6df2878876d3a7a59ad3ae5219634ea17431788ab0d4c59be292ec")
    off = image.offset(image.base + 0x58DFE0, 136, executable=True)
    records = {a - image.base: n for a, n in image.unwind.items() if 0x58DFE0 <= a - image.base < 0x58E068}
    require(sha(image.span(off, 136)) == "0290bdb4c5859605c2bde8a9c9366e566567f2287d521eeb5dbfdc1f3119257b"
            and records == {0x58DFE0: 47, 0x58E00F: 71, 0x58E056: 18}, "Changed three-part choice dispatch")
    expected = set()
    for rva, size, site, digest in (
        (0x367A40, 2364, 0x3682E6, "42d9c70c62f71cd6bf60ad0874a81cd1718d680bb4eb9312b2ec5c3a8ac38e9d"),
        (0x4E3740, 3757, 0x4E3DCE, "e7a1589ce1616821ab5650fbddd9e3c7806bb2d96d395300837fa95a439836a1"),
        (0x575890, 4353, 0x575EA9, "834d174723a98300475c6241d7f07e8a6ecccb020689154537780104c644719c"),
        (0x67AFA0, 4571, 0x67B523, "308b7ac0257bc990180f178f5d96b972dc979c701fee325865abd8c73b24ab36"),
        (0xDCBBB0, 156, 0xDCBC40, "b3b7322153fc249a561aea497868b6d65ec05a30f639760dd629890383b77f97"),
    ):
        checked_unwind_range(image, rva, size, digest)
        op, disp = read_instruction(image, site, "Bi")
        require(op == 0xE8 and site + 5 + disp == 0x4E5A00, "Changed output call")
        expected.add((site, 0x4E5A00))
    require(tuner_transfers(image, CHOICE_OUTPUT_UNIT) == (expected, set()), "Unexpected output entry")


def choice_output_owners(image):
    expected = {4826, 5486, 5543, 5547, 6517, 6543, 7324, 8216, 10665, 12665, 13791, 17639, 21490, 24063,
                8935, 12114, 13475, 13564, 14816, 16556, 11078, 12625, 13825, 14781, 17988, 19458, 20037,
                20492, 21444, 21600, 24365, 25646}
    rows = {}
    for base, count, first, digest in EVENT_FOUR_REGISTRIES:
        addr = image.base + base
        require(not any(s["exec"] and s["va"] < addr + count * 48 and addr < s["va"] + s["file_size"]
                        for s in image.sections), "Executable choice table")
        off = image.offset(addr, count * 48)
        require(sha(image.span(off, count * 48)) == digest, "Wrong choice table")
        for i in range(first, count):
            key, = image.unpack("H", off + 48 * i)
            value = image.unpack("Q", off + 48 * i + 8)[0] - image.base
            if value == 0x4E5A00:
                require(key not in rows, "Duplicate choice owner")
                rows[key] = base + 48 * i + 8
            if value == 0xDCBBB0:
                require(key == 22352 and base + 48 * i + 8 == 0x13618D8, "Wrong choice wrapper")
    require(set(rows) == expected
            and leaf_and_wrapper_slots(image, 0x4E5A00, 0x4E5AF0, 0xDCBBB0) == (set(rows.values()), {0x13618D8}),
            "Wrong choice ownership")


def reviewed_leaf_flow(unit, code):
    """Recognize each complete predicate and its exact operand widths."""
    name, _, size = unit
    require(len(code) == size, "Changed callback extent")
    if unit == EVENT_SEVEN_UNIT:
        event_seven_flow(code)
        return
    if unit == CARD_CLASS_UNIT:
        card_class_flow(code)
        return
    if unit == GRAVE_VISIT_UNIT:
        grave_visit_flow(code)
        return
    if unit == CHOICE_OUTPUT_UNIT:
        choice_output_flow(code)
        return
    if name == "differentSelectionKey":
        check_selection_key_flow(code)
        require(size == 33 and code[13] == 1 and code[16] == 8 and code[-3] == 0x95,
                "Expected instance inequality with a live dword key")
        return
    check_activation_flow(code)
    require(code[-1] == 0xC3, "Missing final return")
    if name == "admissionCode":
        require(size == 6 and code[0] == 0xB8 and struct.unpack_from("<I", code, 1)[0] == 2,
                "Expected immediate two in EAX")
        return
    require(code[:2] == bytes((0x33, 0xC0)), "Expected zeroed EAX")
    if name == "zeroAdmission":
        require(size == 3, "Unexpected zero predicate instruction")
        return
    require(name == "matchesEventFour" and size == 11, "Unknown callback")
    prefix, op, field, offset, event = struct.unpack_from("<5B", code, 2)
    require((prefix, op, field) == (0x66, 0x83, 0x79) and (offset, event) == (6, 4),
            "Expected 16-bit event comparison at context offset six")
    require(struct.unpack_from("<HB", code, 7) == (0x940F, 0xC0), "Expected equality result in AL")


def reviewed_leaf_neighbours(image, unit, proof):
    """Bind the preceding and following functions independently of the leaf size."""
    _, start, size = unit
    limit = (start + size + 15) & ~15
    before, after = proof["neighbours"]
    require(before[0] + before[1] <= start and after[0] == limit, "Changed adjacent functions")
    for address, length, digest in (before, after):
        offset = image.offset(image.base + address, length, executable=True)
        require(sha(image.span(offset, length)) == digest, "Changed neighbouring function")
    gap = start - before[0] - before[1]
    require(gap < 16, "Unexplained space before callback")
    if gap:
        pos = image.offset(image.base + start - gap, gap, executable=True)
        require(image.span(pos, gap) == bytes([0xCC]) * gap, "Unexpected leading padding")
    if start in (0x585F00, 0x29AE60, 0xDBA3D0):
        spans = {0x585F00: (2504,), 0x29AE60: (122, 131, 32),
                 0xDBA3D0: (1055, 47, 135, 14, 1165)}[start]
        require(sum(spans) == before[1], "Wrong predecessor span")
        verify_witnesses(image, {before[0]: (spans, before[2])})
    if start in (0x585F00, 0x29AE60):
        require(image.unwind.get(image.base + limit) == (422 if start == 0x585F00 else 245),
                "Missing next runtime entry")
    if start == 0xDBA3D0:
        # The previous function ends with an unconditional jump back into itself.
        op, delta = read_instruction(image, start - 5, "Bi")
        require(gap == 0 and op == 0xE9 and start + delta == 0xDB9D5A,
                "Predecessor falls through into event predicate")
    if start in (0xDBA3D0, 0x741E40):
        neighbour, witness = ((limit, 0x11B6B78) if start == 0xDBA3D0 else (before[0], 0x11F1038))
        slot = image.base + witness
        require((slot, 8) in image.relocations and image.unpack("Q", image.offset(slot, 8)) == (image.base + neighbour,),
                "Missing independent entry in the adjacent table")
    # Scan all executable sections including operands resembling jumps. The single
    # apparent short transfer is inside the independently pinned neighbour.
    far, near = tuner_transfers(image, unit)
    require(near == {proof["apparent_branch"]}, "Unexpected short transfer into leaf or padding")
    for site, target in far:
        rex, op, mode, delta = read_instruction(image, site - 1, "BBBi")
        require(rex in (0x48, 0x4C) and op == 0x8D and mode & 0xC7 == 5 and
                site + 6 + delta == target == start, "Unexpected call, jump or interior address")
    count, digest = proof["address_loads"]
    require(len(far) == count and sha(b"".join(struct.pack("<I", site - 1) for site, _ in sorted(far))) == digest,
            "Unexpected address-load sites")


def reviewed_leaf_manifest(policy):
    return singleton_manifest(REVIEWED_LEAVES[policy]["unit"], policy)


def reviewed_leaf_readers(policy):
    proof = REVIEWED_LEAVES[policy]
    unit = proof["unit"]

    def flow(code):
        reviewed_leaf_flow(unit, code)

    def inspect(image):
        require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256, "Steam target identity")
        check_activation_image(image)
        if unit == EVENT_SEVEN_UNIT:
            event_seven_neighbours(image)
        elif unit == CARD_CLASS_UNIT:
            card_class_bounds(image)
        elif unit == GRAVE_VISIT_UNIT:
            grave_visit_neighbours(image)
        elif unit == CHOICE_OUTPUT_UNIT:
            choice_output_neighbours(image)
        else:
            reviewed_leaf_neighbours(image, unit, proof)
        proof["validate_owners"](image)
        name, rva, size = unit
        start = image.base + rva
        if name != "matchesEventFour" and unit not in (GRAVE_VISIT_UNIT, CHOICE_OUTPUT_UNIT):
            return {name: singleton_body(image, start, unit, policy, proof["anchor"], flow, original=True)}
        # Only these three entries have a separately checked unpadded join.
        # Event four follows a terminal jump. The other two follow returns.
        limit = (start + size + 15) & ~15
        offset = image.offset(start, limit - start, executable=True)
        require(not any(a < limit and start < a + w for a, w in image.unwind.items()), "Unpadded leaf unwind overlap")
        require(not any(a < limit and start < a + w for a, w in image.relocations), "Unpadded leaf fixup overlap")
        require(not any(start <= a < limit for a in image.exports.values()), "Competing unpadded leaf entry")
        require(image.span(offset + size, limit - start - size) == bytes([0xCC]) * (limit - start - size),
                "Unexpected unpadded leaf tail")
        body = image.span(offset, size)
        flow(body)
        return {name: {"va": hex(start), "rva": hex(rva), "fileOffset": offset, "size": size,
                       "boundary": policy, "entryAnchor": proof["anchor"], "sha256": sha(body), "hex": body.hex()}}

    def compare(originals, output, obj):
        return compare_singleton(originals, output, obj, unit, policy, flow)

    return inspect, compare


# Fixed Steam x64 leaves with independent registry or selection ownership.
# The digests bind each translation unit and every shared header.
REVIEWED_LEAVES = {
    "grave-visit-filter-7642-x64-v1": {
        "unit": GRAVE_VISIT_UNIT,
        "anchor": "pe-visit-row-7642", "validate_owners": grave_visit_owners,
        "inputs": ["Source/steam_27397970/filter_visit_row7642.cpp",
                   "include/duel_selection.h"],
        "digests": ("574bf5a10605c907baa79a8454083137c2ed6194961d317553fa47fa86d30c7e",
                    "8810b5dc492305a640a9acd850a5233fcdbf2977d86c99af7dee6eabe4e4baed"),
    },
    "choice-output-x64-v1": {
        "unit": CHOICE_OUTPUT_UNIT,
        "anchor": "pe-choice-output", "validate_owners": choice_output_owners,
        "inputs": ["Source/steam_27397970/initialize_choice_output.cpp",
                   "include/duel_activation.h",
                   "include/duel_choice_output.h"],
        "digests": ("b0337b084bd7bfa4d0e5e0edcbaaa3a33af8af52dca75a7c2c202bef513dfb48",
                    "c8ff6fd19895ab34e9b46e579cd5cddf6adebd887a072d7344b35d2c305b2573",
                    "bfb07043e90b0d661c9647afc2678b7f7f84970d0388665710c7cdbfcdab614c"),
    },
    "card-class-x64-v1": {
        "unit": CARD_CLASS_UNIT,
        "anchor": "pe-card-class", "validate_owners": card_class_entries,
        "inputs": ["Source/steam_27397970/classify_card.cpp", "include/duel_card_class.h"],
        "digests": ("28b763c58229cdd82f693c304a509306658ff6e019de7074aac62dc6caf4d472",
                    "7bbdf987c687b86400ea3384b96ec3b98d37a36f2361f6f2fd4fda9c4638f11e"),
    },
    "opponent-event-seven-x64-v1": {
        "unit": EVENT_SEVEN_UNIT,
        "anchor": "pe-opponent-event-seven", "validate_owners": event_seven_owners,
        "inputs": ["Source/steam_27397970/accepts_opponent_event_seven.cpp", "include/duel_activation.h"],
        "digests": ("c07dc10103c14fa5d6a3ad5fc8652d567173ae488e548666ec0ccdde4e45eee0",
                    "c8ff6fd19895ab34e9b46e579cd5cddf6adebd887a072d7344b35d2c305b2573"),
    },
    "admission-code-x64-v1": {
        "unit": ("admissionCode", 0x585F00, 6),
        "anchor": "pe-admission-code-owners", "validate_owners": constant_entries,
        "inputs": ["Source/steam_27397970/admission_code.cpp", "include/duel_activation.h"],
        "digests": ("48e60861f91fe95a9f3f2243ad6197dc5af4e6c526509354e3e69f8f5c844b1c",
                    "c8ff6fd19895ab34e9b46e579cd5cddf6adebd887a072d7344b35d2c305b2573"),
        "neighbours": (
            (0x585530, 2504, "13bb691f3eba5b0873b5837c256241d36c985cf945d5a8adb38121ff704c170f"),
            (0x585F10, 15366, "571ad79a790e9ca3dbdba194d61e2d8ff1b23855fac5a8eda949b3e8155e93c0"),
        ),
        "apparent_branch": (0x585F79, 0x585F07),
        "address_loads": (0, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"),
    },
    "zero-admission-x64-v1": {
        "unit": ("zeroAdmission", 0x29AE60, 3),
        "anchor": "pe-zero-admission-owners", "validate_owners": constant_entries,
        "inputs": ["Source/steam_27397970/zero_admission.cpp", "include/duel_activation.h"],
        "digests": ("7d9fd55ef1ddc4081c1977a574e8ff9dd7466d2005adf8f927db39f5da88b38e",
                    "c8ff6fd19895ab34e9b46e579cd5cddf6adebd887a072d7344b35d2c305b2573"),
        "neighbours": (
            (0x29AD40, 285, "7e009e5b601ca1e340045964a45159bdaf61d052caff3e1cd22c36ff0d08f523"),
            (0x29AE70, 245, "76ed26b454fba75df301c18fd61c3f2926abf9b9fa95665b4994131a9734ac8f"),
        ),
        "apparent_branch": (0x29AE3A, 0x29AE60),
        "address_loads": (8, "6348a13778bcc4798b91c72ca8427c4c06c88f2c3e979ace0631c46658621358"),
    },
    "matches-event-four-x64-v1": {
        "unit": ("matchesEventFour", 0xDBA3D0, 11),
        "anchor": "pe-matches-event-four-owners", "validate_owners": event_four_entries,
        "inputs": ["Source/steam_27397970/matches_event_four.cpp", "include/duel_activation.h"],
        "digests": ("c6bbd8c9b7c8d5a4737ca1355bae0aad4f283384103a95dc136e0e7c55ee7e49",
                    "c8ff6fd19895ab34e9b46e579cd5cddf6adebd887a072d7344b35d2c305b2573"),
        "neighbours": (
            (0xDB9A60, 2416, "e0645a443a774a66fc6672e17e3aa843786f0b537d50a334fe3651cd3e891753"),
            (0xDBA3E0, 33, "2dcabb79f2622a1b4290be6ef7cfe5e7a6de7216035a9d0199aeeec97fa15444"),
        ),
        "apparent_branch": (0xDBA38E, 0xDBA3D8),
        "address_loads": (2, "2f976a7a2316ccabce4e228aba5bcf71d4bb87698b906f9c1482729b1c5fcf97"),
    },
    "different-selection-key-x64-v1": {
        "unit": ("differentSelectionKey", 0x741E40, 33),
        "anchor": "pe-different-selection-key-owners", "validate_owners": selection_inequality_entries,
        "inputs": ["Source/steam_27397970/different_selection_key.cpp", "include/duel_selection.h"],
        "digests": ("86220ef9468e6a99bb7e6e2ec8a61c84df22c2a5b5d6a199c3e361928156be64",
                    "8810b5dc492305a640a9acd850a5233fcdbf2977d86c99af7dee6eabe4e4baed"),
        "neighbours": (
            (0x741DE0, 90, "7e0440ed7d1673975482388e54b662879955d815aca4773f848fac502a95abe8"),
            (0x741E70, 59, "fe644bcfa1359d124fb21a0afb970588b38ab9f4115e24c66d48b467f10a4154"),
        ),
        "apparent_branch": (0x741E1E, 0x741E5F),
        "address_loads": (127, "4536d6802dcb27145306351df8eb8e48dc949b15c6f27fe1226b5373e5c45570"),
    },
}


def tuner_mode_manifest():
    return singleton_manifest(TUNER_MODE_UNIT, TUNER_MODE_POLICY)


def tuner_mode_originals(image):
    return singleton_original(image, TUNER_MODE_UNIT, TUNER_MODE_POLICY,
                              "pe-tuner-mode-direct", tuner_mode_flow, tuner_mode_callers)


def compare_tuner_mode(originals, output, obj):
    return compare_singleton(originals, output, obj, TUNER_MODE_UNIT, TUNER_MODE_POLICY, tuner_mode_flow)


# One pair of searches with a shared two-save unwind description.
CARD_SEARCH_POLICY = "card-search-x64-v1"
CARD_SEARCH_SOURCE = "Source/steam_27397970/card_search.cpp"
CARD_SEARCHES = {"containsCardId": (0x22D7E0, 95), "findCardRecord": (0x22D840, 107)}
CARD_SEARCH_DIGESTS = {
    "containsCardId": "d3b292bb17362a35486874b2d33c0d9029a4ade41af99e985159072805beafa5",
    "findCardRecord": "726edfac2f1240400f4b715f11cef2f602b5867c211c01830601f8917818f1f1",
}
# Independent setter, consumer, exporter and complete wrapper anchors.
CARD_SEARCH_WITNESSES = {
    "DLL_SetCardNamed": (0x2120, 8, "bff34f952075cfca2206b73eadef7a7eb93859fac1b2e713447681e2201b5b50"),
    "DLL_CardCheckName": (0x36A0, 77, "5dc97e20b023a60664c514305102e8ff93f57927ea38ebd336c832a1e194cc01"),
    "DLL_SetCardSame": (0x20F0, 34, "6333ef71159a4cdd1a6ce7e05ada1d56005dccb442dc9a4f7d5f4b9cc6b4a2f7"),
    "DLL_CardIsThisSameCard": (0x3570, 5, "5e66f626e0043957c70ec116f2b83dda3ca4c7bb85c3bbca1ec33aaa77ae4ef2"),
    "same": (0x1610, 225, "99ddaf480f650467c8541d384805e0f0f4b57c986372055b23d1ad1cb2d27ec7"),
}


def card_search_manifest():
    return [
        {"name": name, "original": {"rva": hex(rva), "size": size, "boundary": CARD_SEARCH_POLICY},
         "rebuilt": {"export": name, "boundary": CARD_SEARCH_POLICY}}
        for name, (rva, size) in CARD_SEARCHES.items()
    ]


def card_search_span(image, rva, n, executable=True):
    return image.span(image.offset(image.base + rva, n, executable=executable), n)


def card_search_signed_target(code, start, end):
    return start + end + struct.unpack_from("<i", code, end - 4)[0]


def card_search_check_owners(image):
    witnesses = {}
    for name, (rva, length, expected_hash) in CARD_SEARCH_WITNESSES.items():
        if name != "same":
            require(image.exports.get(name) == image.base + rva, "Wrong search witness export")
        else:
            require(image.unwind.get(image.base + rva) == length, "Wrong record consumer extent")
        data = card_search_span(image, rva, length)
        require(sha(data) == expected_hash, "Changed search witness")
        witnesses[name] = data
    # The first argument to CheckName is retained. The second selects a list.
    # A signed word count and the list pointer reach a direct tail transfer.
    caller = witnesses["DLL_CardCheckName"]
    require(caller[72] == 0xE9 and card_search_signed_target(caller, 0x36A0, 77) == CARD_SEARCHES["containsCardId"][0],
            "Wrong word search transfer")
    require(card_search_signed_target(caller, 0x36A0, 7) == card_search_signed_target(witnesses["DLL_SetCardNamed"], 0x2120, 7)
            == 0x14DE8D0, "Wrong word table")
    # Same-card records have 6-byte stride and two independently searched IDs.
    thunk, same = witnesses["DLL_CardIsThisSameCard"], witnesses["same"]
    require(thunk[0] == 0xE9 and card_search_signed_target(thunk, 0x3570, 5) == 0x1610, "Wrong same-card thunk")
    setter = witnesses["DLL_SetCardSame"]
    require(card_search_signed_target(same, 0x1610, 33) == card_search_signed_target(setter, 0x20F0, 7) == 0x14DE8C0
            and card_search_signed_target(same, 0x1610, 41) == card_search_signed_target(setter, 0x20F0, 33) == 0x14DE84C,
            "Wrong record table or count")
    for pos in (46, 121):
        require(struct.unpack_from("<I", same, pos)[0] == 6, "Wrong record stride")
    for pos in (55, 98, 133, 170):
        require(same[pos] == 0xE8 and card_search_signed_target(same, 0x1610, pos + 5) == CARD_SEARCHES["findCardRecord"][0],
                "Wrong record search call")
    begin, limit = 0x22D7E0, 0x22D8B0
    for site, width in image.relocations:
        require(width == 8, "Unsupported base relocation")
        target, = image.unpack("Q", image.offset(site, 8))
        require(not begin <= target - image.base < limit, "Unexpected relocated search owner")
    # Count the raw E8/E9 and LEA references only on this fixed original target.
    # These are exclusion checks. The independent decoded witnesses prove use.
    counts = {(0x22D7E0, 0xE8): 0, (0x22D7E0, 0xE9): 0, (0x22D840, 0xE8): 0}
    for sec in image.sections:
        if not sec["exec"]:
            continue
        data = image.span(sec["offset"], sec["file_size"])
        base = sec["va"] - image.base
        for match in re.finditer(rb"[\xe8\xe9]", data):
            pos = match.start()
            if pos + 5 > len(data):
                continue
            target = card_search_signed_target(data, base, pos + 5)
            if begin <= target < limit:
                key = (target, data[pos])
                require(key in counts, "Unexpected search entry offset or transfer")
                counts[key] += 1
        for match in re.finditer(rb"[\x48-\x4f]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]", data):
            end = match.start() + 7
            require(end > len(data) or not begin <= card_search_signed_target(data, base, end) < limit,
                    "Unexpected search address taken")
    require(list(counts.values()) == [5599, 498, 291], "Unexpected search reference inventory")


def card_search_check_flow(name, code):
    # The reviewed bodies have two short conditional transfers, no calls,
    # no RIP-relative loads, no indirect control flow and one final return.
    # Pin every operand with the whole-body digest after checking both edges.
    compact = name == "containsCardId"
    require(name in CARD_SEARCHES and len(code) == CARD_SEARCHES[name][1], "Card search extent")
    test, repeat = (27, 67) if compact else (23, 72)
    require(code[test] == 0x7E and test + 2 + struct.unpack_from("<b", code, test + 1)[0] == repeat + 2,
            "Wrong empty-loop destination")
    require(code[repeat] == 0x7C and repeat + 2 + struct.unpack_from("<b", code, repeat + 1)[0] == 32,
            "Wrong search loop back edge")
    require(code[-1] == 0xC3, "Missing search return")
    require(sha(code) == CARD_SEARCH_DIGESTS[name], "Unreviewed search instruction or operand")


def card_search_check_unwind(info):
    require(len(info) == 12, "Unwind record extent")
    version_flags, prolog, slots, frame = struct.unpack_from("<4B", info)
    require((version_flags, prolog, slots, frame) == (1, 10, 4, 0), "Unreviewed unwind header")
    # Two UWOP_SAVE_NONVOL entries, no frame allocation, handler or chain.
    for i, (pc, register, offset) in enumerate(((10, 7, 16), (5, 3, 8))):
        end, op, scaled = struct.unpack_from("<BBH", info, 4 + 4*i)
        require(end == pc and op & 15 == 4 and op >> 4 == register and scaled * 8 == offset,
                "Unreviewed nonvolatile register save")


def card_search_read_bodies(image, original):
    check_activation_image(image)
    opt = image.unpack("I", 60)[0] + 24
    directory = opt + 112
    pdata, size = image.unpack("II", directory + 8*3)
    require(pdata and size, "Missing exception table")
    for section, address, count in ((".pdata", pdata, size),):
        require(any(s["name"] == section and not s["exec"] and s["va"] == image.base + address
                    and s["file_size"] == count for s in image.sections), "Unexpected exception table extent")
    funcs = list(struct.iter_unpack("<III", card_search_span(image, pdata, size, False)))
    require(all(a < b and u % 4 == 0 for a, b, u in funcs)
            and all(a[1] <= b[0] for a, b in zip(funcs, funcs[1:])), "Unsorted or overlapping runtime functions")
    text = [s for s in image.sections if s["exec"]]
    require(len(text) == 1, "Expected one executable section")
    first = text[0]["va"] - image.base
    end = first + text[0]["file_size"]
    if not original:
        require(not (image.relocations or image.imports or image.delay_imports), "Unexpected linked dependencies")
        require(set(image.exports) == set(CARD_SEARCHES) and len(funcs) == 2, "Additional linked search body")
        require(image.unpack("I", opt + 16) == (0,), "Unexpected DLL entry point")
        for idx in set(range(1, 16)) - {3, 6}:
            require(image.unpack("II", directory + idx * 8) == (0, 0), "Unexpected linked directory")
    bodies, unwind, cursor = {}, set(), first
    for name, (rva, length) in CARD_SEARCHES.items():
        start = rva if original else image.exports[name] - image.base
        require(start % 16 == 0 and (original or start == (cursor + 15) & ~15), "Unexpected search alignment")
        cursor = start + length
        limit = end if cursor == end else (cursor + 15) & ~15
        require(first <= start and limit <= end, "Unmapped search body")
        require(start == first or card_search_span(image, start-1, 1) == bytes([0xCC]), "Unexpected preceding boundary")
        require(card_search_span(image, cursor, limit-cursor) == bytes([0xCC]) * (limit-cursor), "Unexpected trailing bytes")
        entries = [v for v in image.exports.values() if start <= v-image.base < limit]
        require(entries == ([] if original else [image.base + start]), "Alternate entry")
        require(not any(a < image.base+limit and image.base+start < a+w for a, w in image.relocations),
                "Relocation in search")
        matches = [f for f in funcs if f[0] < limit and start < f[1]]
        require(len(matches) == 1 and matches[0][:2] == (start, cursor)
                and image.unwind.get(image.base+start) == length, "Search is fragmented or incorrectly sized")
        address = matches[0][2]
        require(any(s["name"] == ".rdata" and not s["exec"] and s["va"] <= image.base + address
                    and image.base + address + 12 <= s["va"] + s["file_size"] for s in image.sections),
                "Unexpected unwind section")
        info = card_search_span(image, address, 12, False)
        card_search_check_unwind(info)
        unwind.add(address)
        code = card_search_span(image, start, length)
        if original:
            card_search_check_flow(name, code)
        bodies[name] = dict(va=hex(image.base+start), rva=hex(start),
                            fileOffset=image.offset(image.base+start, length, executable=True),
                            size=length, boundary=CARD_SEARCH_POLICY, entryAnchor="pe-card-search" if original else "pe-export",
                            sha256=sha(code), hex=code.hex(), unwindSha256=sha(info))
    require(len(unwind) == 1 and (not original or unwind == {0x147BC34}), "Unexpected unwind sharing")
    require(original or cursor == end, "Unexpected code after linked searches")
    return bodies


def card_search_originals(image):
    require(len(image.data) == ACTIVATION_BYTES and sha(image.data) == ACTIVATION_SHA256,
            "Steam target identity")
    card_search_check_owners(image)
    return card_search_read_bodies(image, True)


def card_search_read_object(raw):
    """Two compiler code sections, their associated xdata/pdata and nothing executable elsewhere."""
    def unpack(fmt, pos):
        require(pos >= 0 and pos + struct.calcsize("<"+fmt) <= len(raw), "Short search object")
        return struct.unpack_from("<"+fmt, raw, pos)

    header = unpack("HHIIIHH", 0)
    machine, count, _, symbols, num, optional, flags = header
    require(machine == 0x8664 and count == 9 and optional == flags == 0, "Search COFF header")
    strings = symbols + 18*num
    length, = unpack("I", strings)
    require(length >= 4 and strings + length == len(raw), "COFF string extent")
    sections = [(b".drectve", 0x100A00), (b".debug$S", 0x42100040)]
    sections += [(b".text$mn", 0x60501020)] * 2
    sections += [(b".xdata", 0x40301040), (b".pdata", 0x40301040)] * 2
    sections += [(b".chks64", 0xA00)]
    cursor = 20 + 40*count
    bodies, links = {}, {}
    for i, (name, attr) in enumerate(sections, 1):
        field = 20 + (i-1)*40
        tag, vs, va, size, pos, reloc, line, fixes, lines, actual = unpack("8sIIIIIIHHI", field)
        require(tag.rstrip(b"\0") == name and actual == attr and not any((vs, va, line, lines)),
                "Unreviewed search COFF section")
        require(size > 0 and pos == cursor and pos+size <= symbols, "COFF section extent")
        bodies[i] = raw[pos:pos+size]
        cursor = pos+size
        if name == b".pdata":
            require(size == 12 and fixes == 3 and reloc == cursor, "Malformed COFF runtime function")
            links[i] = [unpack("IIH", reloc+j*10) for j in range(3)]
            cursor += 30
        else:
            require(not (fixes or reloc), "Unexpected search COFF relocation")
        if name == b".xdata":
            card_search_check_unwind(bodies[i])
    require(cursor == symbols, "Unaccounted COFF section bytes")
    require(sorted(bodies[1].split()) == sorted(b"/EXPORT:"+s.encode() for s in CARD_SEARCHES),
            "Unexpected search object directive")
    definitions, functions, labels, statics = set(), {}, {}, {}
    i = 0
    while i < num:
        at = symbols + 18*i
        key, value, section, kind, storage, aux = unpack("8sIhHBB", at)
        if key[:4] == bytes(4):
            offset, = struct.unpack_from("<I", key, 4)
            end = raw.find(b"\0", strings+offset)
            require(offset >= 4 and end > strings+offset, "Bad COFF symbol name")
            key = raw[strings+offset:end]
        key = key.rstrip(b"\0")
        if section == -1:
            require(storage == 3 and not (kind or aux), "Bad absolute symbol")
        else:
            require(section in bodies and value == 0, "Unknown COFF definition or alias")
            name = sections[section-1][0]
            if storage == 3 and aux:
                require(aux == 1 and not kind and section not in definitions and key == name,
                        "Duplicate or malformed COFF section symbol")
                n, fixes, lines, _, parent, selection, reserved, high = unpack("IHHIhBBH", at+18)
                associative = name in (b".xdata", b".pdata")
                require(n == len(bodies[section]) and fixes == len(links.get(section, []))
                        and not (lines or reserved or high)
                        and parent == ((section-5)//2 + 3 if associative else 0)
                        and selection == (5 if associative else int(name == b".text$mn")),
                        "Bad COMDAT association or auxiliary length")
                definitions.add(section)
            elif storage == 2:
                require(kind == 32 and not aux and name == b".text$mn" and section not in functions,
                        "Unexpected search code symbol")
                functions[section] = key
            elif storage == 6:
                require(not (kind or aux) and name == b".text$mn" and re.fullmatch(rb"\$LN\d+", key)
                        and section not in labels, "Unexpected local label")
                labels[section] = i
            else:
                require(storage == 3 and not (kind or aux) and name in (b".xdata", b".pdata")
                        and section not in statics, "Unknown search metadata")
                statics[section] = (key, i)
        i += 1+aux
    require(i == num and definitions == set(bodies) and set(functions) == set(labels) == {3, 4}
            and set(statics) == {5, 6, 7, 8}, "Incomplete search object")
    result = {}
    for section, (symbol, (_, size)) in enumerate(CARD_SEARCHES.items(), 3):
        x = 5 + (section-3)*2
        p = x+1
        require(functions[section] == symbol.encode() and len(bodies[section]) == size,
                "Invalid search object name or length")
        require(statics[x][0] == b"$unwind$"+symbol.encode() and statics[p][0] == b"$pdata$"+symbol.encode(),
                "Wrong associated metadata names")
        require(struct.unpack("<III", bodies[p]) == (0, size, 0), "Wrong COFF runtime addends")
        require(links[p] == [(0, labels[section], 3), (4, labels[section], 3), (8, statics[x][1], 3)],
                "Wrong runtime function fixups")
        result[symbol] = bodies[section]
    return result


def compare_card_search(originals, rebuilt, obj_bytes):
    bodies = card_search_read_object(obj_bytes)
    linked = card_search_read_bodies(rebuilt, False)
    require(set(originals) == set(CARD_SEARCHES), "Incomplete card search input")
    for name in CARD_SEARCHES:
        left, right = originals[name], linked[name]
        require(left["boundary"] == CARD_SEARCH_POLICY and left["entryAnchor"] == "pe-card-search"
                and left["rva"] == hex(CARD_SEARCHES[name][0]) and left["size"] == CARD_SEARCHES[name][1]
                and left["sha256"] == CARD_SEARCH_DIGESTS[name] and left["unwindSha256"] == right["unwindSha256"],
                "Unexpected card search provenance")
        card_search_check_flow(name, bytes.fromhex(left["hex"]))
        require(bodies[name].hex() == right["hex"], "Object and linked search bodies disagree")
        card_search_check_flow(name, bodies[name])
    return [comparison_result(name, originals[name], linked[name]) for name in CARD_SEARCHES]


def load_targets(path: Path) -> dict:
    config = json.loads(path.read_text(encoding="utf-8"))
    if config.get("schemaVersion") != 1:
        raise GateError("Unsupported target schema")
    return config["targets"]


def pinned_target(targets: dict, name: str) -> tuple[Path, Image, dict]:
    target = targets[name]
    path = (ROOT / target["path"]).resolve()
    actual = identity(path)
    if actual["sha256"] != target["sha256"] or actual["bytes"] != target["bytes"]:
        raise GateError(f"Target identity mismatch: {name}; update deliberately after auditing the new build")
    image = Image(path.read_bytes())
    if image.arch != target["architecture"] or image.kind != target["format"]:
        raise GateError("Target architecture/format mismatch")
    return path, image, actual


def compare_functions(original: Image, rebuilt: Image, spec: dict) -> dict:
    if (original.kind, original.arch) != (rebuilt.kind, rebuilt.arch):
        raise GateError("Rebuilt image format/architecture differs from target")
    left, right = original.function(spec["original"]), rebuilt.function(spec["rebuilt"])
    return comparison_result(spec["name"], left, right)


def comparison_result(name: str, left: dict, right: dict) -> dict:
    matched = left["size"] == right["size"] and left["hex"] == right["hex"]
    return {"name": name, "status": "matched" if matched else "mismatch", "original": left, "rebuilt": right,
            "firstDifferentByte": next((i for i, (a, b) in enumerate(zip(bytes.fromhex(left["hex"]), bytes.fromhex(right["hex"]))) if a != b), None)}


def readable_source_policy(inputs: list[dict]) -> dict:
    """Review aid, NOT a C++ parser or proof against obfuscated byte emission."""
    forbidden = [
        (r"\b(?:asm|__asm|__asm__|_asm|_emit|__emit|__emitbyte|__emitword)\b", "inline assembly or byte emission"),
        (r"\b(?:__pragma|_Pragma)\s*\(", "computed pragma"),
        (r"\b__declspec\s*\(\s*(?:naked|allocate)\b", "naked function or explicit section allocation"),
        (r"\b__attribute__\s*\(.*?\b(?:naked|section)\b", "explicit executable allocation"),
        (r"#\s*pragma\s+(?:section|code_seg|data_seg|const_seg|comment)\b", "section or linker directive pragma"),
        (r"#\s*(?:embed|include_next|import|using)\b", "untracked binary/preprocessor/type-library input"),
        (r"##|%:|\?\?", "preprocessor token synthesis"),
        (r"\b(?:unsigned\s+char|u?int8_t|std\s*::\s*byte)\s+\w+\s*\[[^]]*\]\s*=", "initialized byte array requiring manual review"),
    ]
    for item in inputs:
        path = Path(item["path"])
        if path.suffix.lower() not in TEXT_EXTENSIONS:
            raise GateError(f"Only readable C/C++ source/header inputs are supported: {path}")
        source = path.read_text(encoding="utf-8-sig")
        if "\0" in source:
            raise GateError(f"NUL/binary data in declared C/C++ input: {path}")
        source = re.sub(r"\\\r?\n", "", source)
        # Preserve string literals while removing comments, to avoid hiding tokens
        # with // embedded in a string. Raw strings may over-reject: fail closed.
        source = re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|/\*.*?\*/|//[^\n]*',
                        lambda m: " " if m.group().startswith(("/*", "//")) else m.group(), source, flags=re.S)
        for pattern, reason in forbidden:
            if re.search(pattern, source, flags=re.I | re.S):
                raise GateError(f"Readable-source heuristic rejected {reason}: {path}")
    return {"policy": "readable-cpp-heuristic-v1", "status": "passed", "inputCount": len(inputs),
            "limit": "Conservative textual heuristics, not a C++ parser or proof against obfuscation; human source review remains required."}


def source_arguments(argv: list[str]) -> set[Path]:
    # Do not discard slash-prefixed strings: /tmp/file.cpp is a valid Unix path.
    return {Path(arg).resolve() for arg in argv[1:] if Path(arg).suffix.lower() in SOURCE_EXTENSIONS}


def discover_msvc_dependencies(tool_directory: Path, suffixes: set[str]) -> tuple[list[Path], list[str], list[str]]:
    """Static/delay imports plus explicit dynamically loaded compiler backends.

    This is a bounded dependency model for the allowlisted profile below; it is
    not runtime DLL-load tracing. OS DLLs remain a stated trusted boundary.
    """
    pending = [tool_directory / name for name in ("cl.exe", "link.exe", "c2.dll", "msobj140.dll", "mspdb140.dll", "mspdbcore.dll")]
    pending += [tool_directory / ("c1.dll" if ext == ".c" else "c1xx.dll") for ext in suffixes]
    local, system, inactive = set(), set(), set()
    while pending:
        path = pending.pop().resolve()
        if path in local:
            continue
        if not path.is_file():
            raise GateError(f"Missing compiler dependency: {path}")
        local.add(path)
        image = Image(path.read_bytes())
        if (image.kind, image.arch) != ("pe", "amd64"):
            raise GateError(f"Expected an AMD64 MSVC tool/dependency: {path}")
        for name in image.imports:
            if not re.fullmatch(r"[a-z0-9_.-]+\.dll", name):
                raise GateError(f"Unsupported tool import name: {name}")
            sibling = tool_directory / name
            if sibling.is_file():
                pending.append(sibling)
            elif name.startswith(("api-ms-win-", "ext-ms-win-")):
                system.add(name)
            elif (Path(os.environ.get("SystemRoot", "C:/Windows")) / "System32" / name).is_file():
                system.add(name)
            elif name == "tlbref.dll" and name in image.delay_imports:
                # Optional COM type-library service; #import/#using and /clr
                # are rejected by this profile. Do not call it a pinned DLL.
                inactive.add(name)
            else:
                raise GateError(f"Unresolved compiler DLL dependency: {name}")
    for name in ("cl.exe.config", "link.exe.config"):
        companion = tool_directory / name
        if companion.is_file():
            local.add(companion.resolve())
    return sorted(local, key=str), sorted(system), sorted(inactive)


def validate_tool_dependencies(tools: dict, toolchain_files: list[dict], source_paths: set[Path]) -> dict:
    if set(tools) != {"cc", "link"}:
        raise GateError("Closed MSVC profile requires exactly the pinned tools cc and link")
    cc, linker = Path(tools["cc"]["path"]), Path(tools["link"]["path"])
    if cc.name.lower() != "cl.exe" or linker.name.lower() != "link.exe" or cc.parent != linker.parent:
        raise GateError("Closed MSVC profile requires cl.exe and link.exe from one tool directory")
    required, system, inactive = discover_msvc_dependencies(cc.parent, {p.suffix.lower() for p in source_paths})
    declared = {Path(item["path"]) for item in list(tools.values()) + toolchain_files}
    if len(declared) != len(tools) + len(toolchain_files):
        raise GateError("Duplicate declared compiler dependency")
    if declared != set(required):
        missing, extra = set(required) - declared, declared - set(required)
        raise GateError(f"Compiler dependency set differs; undeclared: {sorted(map(str, missing))}; unused: {sorted(map(str, extra))}")
    return {"policy": "msvc-static-delay-and-known-backends-v1", "localFileCount": len(required), "systemImports": system,
            "inactiveOptionalImports": inactive,
            "limit": "Hashes cover declared compiler/linker, local static/delay imports and known dynamically loaded backends. Windows loader/system DLLs and unobserved dynamic loads are trusted, not hermetically traced."}


def parse_source_dependencies(path: Path, source: Path, declared: set[Path]) -> tuple[dict, set[Path]]:
    record = json.loads(path.read_text(encoding="utf-8-sig"))
    if set(record) != {"Version", "Data"} or record["Version"] not in ("1.0", "1.1", "1.2"):
        raise GateError("Unsupported compiler sourceDependencies schema")
    data = record["Data"]
    if not isinstance(data, dict) or not {"Source", "Includes"} <= set(data):
        raise GateError("Compiler dependency record lacks Source/Includes")
    if set(data) - {"Source", "Includes", "PCH", "ProvidedModule", "ImportedModules", "ImportedHeaderUnits"}:
        raise GateError("Unknown compiler dependency fields; closure cannot be established")
    if any(data.get(key) for key in ("PCH", "ProvidedModule", "ImportedModules", "ImportedHeaderUnits")):
        raise GateError("PCH/modules/header units are unsupported compiled dependencies")
    if not isinstance(data["Source"], str) or not isinstance(data["Includes"], list) or not all(isinstance(x, str) for x in data["Includes"]):
        raise GateError("Malformed compiler dependency paths")
    names = [data["Source"], *data["Includes"]]
    if not all(Path(name).is_absolute() for name in names):
        raise GateError("Compiler dependency paths must be absolute")
    if Path(data["Source"]).resolve() != source:
        raise GateError("Compiler dependency Source differs from actual command source")
    observed = {Path(name).resolve() for name in names}
    if not observed <= declared:
        raise GateError(f"Undeclared compiler source/header dependencies: {sorted(map(str, observed - declared))}")
    return {"record": identity(path), "version": record["Version"], "source": str(source),
            "observedInputs": sorted(map(str, observed))}, observed


def require_closed_inputs(declared: set[Path], observed: set[Path]):
    if declared != observed:
        raise GateError(f"Declared inputs were not consumed by the compiler: {sorted(map(str, declared - observed))}")


def validate_coff(path: Path) -> dict:
    """Require a fresh ordinary AMD64 compiler object, with no linker injection."""
    data = path.read_bytes()
    if len(data) < 20:
        raise GateError("Compiler did not produce a COFF object")
    machine, count, _, symptr, symcount, optional, _ = struct.unpack_from("<HHIIIHH", data)
    if machine != 0x8664 or optional or not count or len(data) < 20 + 40 * count:
        raise GateError("Expected ordinary AMD64 COFF compiler output; LTCG/bigobj unsupported")
    if not symcount or symptr < 20 + count * 40 or symptr + symcount * 18 + 4 > len(data):
        raise GateError("COFF compiler output lacks a valid symbol table")
    code = False
    for i in range(count):
        name, _, _, size, off, _, _, _, _, flags = struct.unpack_from("<8sIIIIIIHHI", data, 20 + i * 40)
        if size and off and off + size > len(data):
            raise GateError("Truncated COFF section")
        if flags & 0x20000000 and size:
            code = True
        if name.rstrip(b"\0") == b".drectve":
            directives = data[off:off + size].decode("ascii")
            for directive in shlex.split(directives, posix=False):
                if not re.fullmatch(r"[-/]EXPORT:[A-Za-z_?@$][A-Za-z0-9_?@$]*", directive, flags=re.I):
                    raise GateError(f"Unsupported compiler-object linker directive: {directive}")
    if not code:
        raise GateError("Compiler object contains no executable code")
    return identity(path)


COMPILE_FLAGS = {"/nologo", "/c", "/o1", "/o2", "/od", "/os", "/ot", "/oi", "/oi-", "/oy", "/oy-", "/gs", "/gs-",
                 "/gr", "/gr-", "/ehsc", "/ehs", "/ehc", "/zl", "/gy", "/gy-", "/gw", "/gw-", "/gf", "/gf-", "/utf-8", "/permissive-",
                 "/wx", "/wx-", "/w0", "/w1", "/w2", "/w3", "/w4", "/wall", "/ob0", "/ob1", "/ob2", "/ob3",
                 "/std:c++14", "/std:c++17", "/std:c++20", "/std:c++latest", "/fp:precise", "/fp:strict", "/fp:fast"}
LINK_FLAGS = {"/nologo", "/dll", "/noentry", "/nodefaultlib", "/machine:x64", "/opt:ref", "/opt:noref", "/opt:icf", "/opt:noicf", "/incremental:no", "/manifest:no"}


def build_output_path(arg: str, prefix: str, build: Path) -> Path:
    path = Path(arg[len(prefix):]).resolve()
    if not path.is_relative_to(build) or path.parent != build:
        raise GateError("Build outputs must be direct children of the fresh build directory")
    return path


def closed_build_plan(commands: list[list[str]], tools: dict, sources: set[Path], build: Path, output: Path) -> list[dict]:
    if len(commands) < 2:
        raise GateError("Closed profile requires compiler command(s), then one linker command")
    compiled, objects, plan = set(), set(), []
    for index, argv in enumerate(commands):
        if not argv or not all(isinstance(x, str) and x for x in argv):
            raise GateError("Invalid build command")
        is_compile = index < len(commands) - 1
        tool = tools["cc" if is_compile else "link"]["path"]
        if Path(argv[0]).resolve() != Path(tool):
            raise GateError("Expected pinned compiler command(s) followed by the pinned linker")
        if is_compile:
            direct = source_arguments(argv)
            if len(direct) != 1 or not direct <= sources or direct & compiled:
                raise GateError("Each compiler command must consume one declared source exactly once")
            source = next(iter(direct))
            if sum(Path(arg).resolve() == source for arg in argv[1:]) != 1:
                raise GateError("Duplicate compiler source argument")
            flags, object_paths = set(), []
            for arg in argv[1:]:
                if Path(arg).resolve() == source:
                    continue
                lower = arg.lower()
                if lower in COMPILE_FLAGS:
                    flags.add(lower)
                elif lower.startswith("/fo"):
                    object_paths.append(build_output_path(arg, "/Fo", build))
                elif arg.startswith("/I") and len(arg) > 2 and Path(arg[2:]).is_dir():
                    pass  # Actual includes must still appear in the dependency record.
                else:
                    raise GateError(f"Unsupported compiler argument in closed profile: {arg}")
            if not {"/c", "/zl"} <= flags or len(object_paths) != 1 or object_paths[0].suffix.lower() != ".obj" or object_paths[0] in objects:
                raise GateError("Compiler needs /c, /Zl and one unique /Fo object output")
            dependency = build / f"source-dependencies-{index}.json"
            plan.append({"kind": "compile", "argv": argv + ["/sourceDependencies", str(dependency)], "source": source,
                         "object": object_paths[0], "dependency": dependency})
            compiled |= direct
            objects.add(object_paths[0])
        else:
            inputs, outputs, flags = [], [], set()
            for arg in argv[1:]:
                lower = arg.lower()
                if lower in LINK_FLAGS:
                    flags.add(lower)
                elif lower.startswith(("/out:", "/implib:")):
                    prefix = "/out:" if lower.startswith("/out:") else "/implib:"
                    outputs.append((prefix, build_output_path(arg, prefix, build)))
                elif Path(arg).resolve() in objects:
                    inputs.append(Path(arg).resolve())
                else:
                    raise GateError(f"Unsupported linker argument/prebuilt input in closed profile: {arg}")
            if not {"/dll", "/noentry", "/nodefaultlib", "/machine:x64"} <= flags or set(inputs) != objects or len(inputs) != len(objects):
                raise GateError("Linker must consume exactly the newly compiled objects without default libraries")
            if [p for key, p in outputs if key == "/out:"] != [output] or len(outputs) != len({key for key, p in outputs}) or any(p in objects for key, p in outputs):
                raise GateError("Linker /OUT must name the recipe output and must not overwrite an object")
            plan.append({"kind": "link", "argv": argv, "outputs": [p for key, p in outputs]})
    if compiled != sources:
        raise GateError("Every declared C/C++ source must appear as a direct compiler argument")
    return plan


def run_recipe(recipe_path: Path, targets: dict) -> dict:
    recipe_bytes = recipe_path.read_bytes()
    recipe = json.loads(recipe_bytes)
    if recipe.get("schemaVersion") != 1 or not recipe.get("functions"):
        raise GateError("Recipe needs schemaVersion 1 and at least one function")
    if recipe.get("buildProfile") != BUILD_PROFILE:
        raise GateError(f"Recipe requires buildProfile {BUILD_PROFILE}; other compiler adapters are not implemented")
    policy = recipe_policy(recipe)
    target_path, original, original_id = pinned_target(targets, recipe["target"])
    if (original.kind, original.arch) != ("pe", "amd64"):
        raise GateError("The closed MSVC build profile supports only PE32+/AMD64 targets")
    inputs = [identity((DECOMP / name).resolve()) for name in recipe["inputs"]]
    if policy in REVIEWED_LEAVES:
        require(tuple(item["sha256"] for item in inputs) == REVIEWED_LEAVES[policy]["digests"],
                "Changed Steam leaf source or prefix")
    if policy == MASK_POLICY:
        require(inputs[0]["sha256"] == "f38dd95d1d610376d8cfa63473645890e673a5d4a831284d5e7f0fbde48f73ec",
                "Changed Steam mask query source")
    if policy == TUNER_MODE_POLICY:
        require(inputs[0]["sha256"] == TUNER_MODE_SOURCE_SHA256, "Changed tuner mode source")
    if policy == TUNER_POLICY:
        require(inputs[0]["sha256"] == "eac50b54397b62a3aa8e0b84e6e78fc115e3cd7717f4c22f455331a208682848", "Changed tuner source")
    if policy == CARD_SEARCH_POLICY:
        require(inputs[0]["sha256"] == "0494cb35ce7ad4556335c10492ffc0b9628e8a351204456b832e34b6d79e6736", "Changed card_search source")
    if policy == SIDE_POSITION_POLICY:
        require(inputs[1]["sha256"] == SIDE_POSITION_HEADER_SHA256, "Changed position context")
    if policy == OPTION_VALUE_POLICY:
        require(inputs[1]["sha256"] == OPTION_VALUE_HEADER_SHA256, "Changed option value header")
    if policy == OPTION_LINKED_POLICY:
        require(inputs[1]["sha256"] == OPTION_LINKED_HEADER_SHA256, "Changed linked option header")
    if policy == SELECTION_KEY_POLICY:
        require(inputs[1]["sha256"] == SELECTION_KEY_HEADER_SHA256, "Changed selection key descriptor")
    if policy == CONTEXT_POLICY:
        require(inputs[1]["sha256"] == CONTEXT_HEADER_SHA256, "Changed activation descriptor")
    declared = {Path(item["path"]) for item in inputs}
    source_paths = {path for path in declared if path.suffix.lower() in SOURCE_EXTENSIONS}
    if not source_paths or len(declared) != len(inputs):
        raise GateError("Recipe must declare C/C++ source inputs")
    if any(Path(x["path"]) == target_path for x in inputs):
        raise GateError("Original binary is not a source input")
    source_policy = readable_source_policy(inputs)
    # Prove original boundaries before running any compiler. Duplicate entries
    # cannot inflate a receipt's matched count/bytes.
    callbacks = None
    callbacks_by_policy = {
        ACTIVATION_POLICY: (activation_originals, compare_activation),
        POSITION_POLICY: (position_originals, compare_positions),
        REGISTRY_POLICY: (registry_originals, compare_registry),
        SELECTION_POLICY: (selection_originals, compare_selection),
        CONTEXT_POLICY: (context_originals, compare_contexts),
        SELECTION_KEY_POLICY: (selection_key_originals, compare_selection_keys),
        CHAIN_POLICY: (chain_originals, compare_chain),
        COLUMN_POLICY: (column_originals, compare_column),
        COLUMN_HELPER_POLICY: (column_helper_originals, compare_column_helper),
        SCORE_COMPLEMENT_POLICY: (score_complement_originals, compare_score_complement),
        TUNER_POLICY: (tuner_originals, compare_tuner),
        TUNER_MODE_POLICY: (tuner_mode_originals, compare_tuner_mode),
        CARD_SEARCH_POLICY: (card_search_originals, compare_card_search),
        RECURSIVE_FILTER_POLICY: (recursive_filter_originals, compare_recursive_filters),
        SIDE_POSITION_POLICY: (side_position_originals, compare_side_positions),
        OPTION_LINKED_POLICY: (option_linked_originals, compare_linked_options),
        OPTION_VALUE_POLICY: (option_value_originals, compare_option_values),
        MASK_POLICY: (mask_originals, compare_masks),
        PROPERTY_POLICY: (property_originals, compare_properties),
        FLAG_POLICY: (flag_originals, compare_flags),
        FLAG_INDEX_POLICY: (flag_index_originals, compare_flag_index),
        GROUP_POLICY: (group_originals, compare_groups),
        FIELD_ID_POLICY: (field_id_originals, compare_field_ids),
        OPTION_SEVENTH_POLICY: (option_seventh_originals, compare_option_seventh),
        POSITION_SCORE_POLICY: (position_score_originals, compare_position_score),
        SKILL_RANGE_POLICY: (skill_range_originals, compare_skill_range),
    }
    if policy in REVIEWED_LEAVES:
        callbacks_by_policy[policy] = reviewed_leaf_readers(policy)
    if policy in callbacks_by_policy:
        require(len(source_paths) == 1, "Table callback build needs one compiler object")
        inspect, compare = callbacks_by_policy[policy]
        callbacks = inspect(original)
    originals, names = set(), set()
    for function in recipe["functions"]:
        body = callbacks[function["name"]] if callbacks is not None else original.function(function["original"])
        span = (number(body["va"]), number(body["va"]) + body["size"])
        if function["name"] in names or any(start < span[1] and span[0] < end for start, end in originals):
            raise GateError("Duplicate names/overlapping original function ranges are not independent matches")
        originals.add(span)
        names.add(function["name"])
    tools = {}
    for name, tool in recipe["tools"].items():
        found = identity(Path(tool["path"]))
        if found["sha256"] != tool["sha256"]:
            raise GateError(f"Compiler/tool digest mismatch: {name}")
        tools[name] = found
    toolchain_files = []
    for expected in recipe.get("toolchainFiles", []):
        found = identity(Path(expected["path"]))
        if found["sha256"] != expected["sha256"]:
            raise GateError(f"Toolchain component digest mismatch: {expected['path']}")
        toolchain_files.append(found)
    tool_dependencies = validate_tool_dependencies(tools, toolchain_files, source_paths)
    (DECOMP / "Build").mkdir(exist_ok=True)
    build = Path(tempfile.mkdtemp(prefix=recipe_path.stem + "-", dir=DECOMP / "Build"))
    replacements = {"root": str(ROOT), "decomp": str(DECOMP), "build": str(build), **{k: v["path"] for k, v in tools.items()}}
    expanded = [[arg.format_map(replacements) for arg in command] for command in recipe["commands"]]
    output = Path(recipe["output"].format_map(replacements)).resolve()
    if not output.is_relative_to(build) or output.suffix.lower() != ".dll":
        raise GateError("Output must be a fresh DLL inside this attempt's build directory")
    plan = closed_build_plan(expanded, tools, source_paths, build, output)
    environment = dict(os.environ)
    # Prevent invisible command-line, header or library injection through MSVC env vars.
    for key in list(environment):
        if key.upper() in ("CL", "_CL_", "LINK", "_LINK_", "INCLUDE", "LIB", "LIBPATH", "PATH", "DEVPATH", "COMPILER_PATH", "GCC_EXEC_PREFIX"):
            environment.pop(key)
    system = Path(os.environ.get("SystemRoot", "C:/Windows"))
    environment["PATH"] = os.pathsep.join((str(Path(tools["cc"]["path"]).parent), str(system / "System32"), str(system)))
    environment["VSCMD_SKIP_SENDTELEMETRY"] = "1"
    commands, dependencies, objects, observed = [], [], [], set()
    base_receipt = {"schemaVersion": 1, "acceptancePolicy": policy, "buildProfile": BUILD_PROFILE,
                    "targetName": recipe["target"], "target": original_id, "recipe": {"path": str(recipe_path.resolve()), "sha256": sha(recipe_bytes)},
                    "matchingGate": identity(Path(__file__)), "inputs": inputs, "tools": tools, "toolchainFiles": toolchain_files,
                    "toolDependencies": tool_dependencies, "sourcePolicy": source_policy, "buildDirectory": str(build)}
    for step in plan:
        argv = step["argv"]
        if step["kind"] == "compile":
            if step["object"].exists() or step["dependency"].exists():
                raise GateError("Compiler outputs already exist; freshness cannot be established")
        else:
            require_closed_inputs(declared, observed)
            if any(path.exists() for path in step["outputs"]):
                raise GateError("Linker outputs already exist; freshness cannot be established")
        result = subprocess.run(argv, cwd=build, env=environment, capture_output=True, text=True, errors="replace", timeout=120, shell=False)
        commands.append({"argv": argv, "exitCode": result.returncode, "stdout": result.stdout, "stderr": result.stderr})
        if result.returncode:
            return {**base_receipt, "status": "build-failed", "commands": commands, "dependencies": dependencies,
                    "functions": [], "matchedFunctionCount": 0, "matchedBodyBytes": 0}
        if step["kind"] == "compile":
            record, consumed = parse_source_dependencies(step["dependency"], step["source"], declared)
            dependencies.append(record)
            observed |= consumed
            objects.append(validate_coff(step["object"]))
    if not output.is_relative_to(build) or not output.is_file():
        raise GateError("Output must be freshly built inside this attempt's build directory")
    for item in inputs + list(tools.values()) + toolchain_files + [original_id] + objects + [x["record"] for x in dependencies]:
        if identity(Path(item["path"])) != item:
            raise GateError("A declared input/tool/target changed during the build")
    if recipe_path.read_bytes() != recipe_bytes:
        raise GateError("Recipe changed during the build")
    validate_tool_dependencies(tools, toolchain_files, source_paths)
    rebuilt = Image(output.read_bytes())
    if callbacks is None:
        results = [compare_functions(original, rebuilt, item) for item in recipe["functions"]]
    else:
        require(len(objects) == 1, "Expected one callback object")
        obj = Path(objects[0]["path"]).read_bytes()
        require(sha(obj) == objects[0]["sha256"], "Callback compiler object changed")
        results = compare(callbacks, rebuilt, obj)
    rebuilt_id = identity(output)
    if rebuilt_id["sha256"] != sha(rebuilt.data) or identity(Path(__file__)) != base_receipt["matchingGate"]:
        raise GateError("Output or matching gate changed during verification")
    return {**base_receipt, "status": "matched" if all(x["status"] == "matched" for x in results) else "mismatch",
            "commands": commands, "rebuilt": rebuilt_id, "dependencies": dependencies, "compilerObjects": objects,
            "declaredInputsClosed": True,
            "functions": results, "matchedFunctionCount": sum(x["status"] == "matched" for x in results),
            "matchedBodyBytes": sum(x["original"]["size"] for x in results if x["status"] == "matched"),
            "limit": "Exact bytes only for complete bodies under the selected acceptance policy. General unwind/symbol ranges, decoded references and relocation reconstruction are unsupported. Not whole-image equality, original source identity, runtime validation, or recovered engine percentage."}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--targets", type=Path, default=DECOMP / "config/targets.json")
    commands = parser.add_subparsers(dest="action", required=True)
    commands.add_parser("verify-targets")
    inspect = commands.add_parser("inspect")
    inspect.add_argument("binary", type=Path)
    run = commands.add_parser("run")
    run.add_argument("recipe", type=Path)
    run.add_argument("--report", type=Path, required=True)
    args = parser.parse_args(argv)
    try:
        if args.action == "inspect":
            image = Image(args.binary.read_bytes())
            result = {"artifact": identity(args.binary), "format": image.kind, "architecture": image.arch,
                      "exportCount": len(image.exports), "toolchainClues": image.clues, "unresolvedRelocationKinds": sorted(set(image.relocation_unknowns))}
        elif args.action == "verify-targets":
            targets = load_targets(args.targets)
            result = {"status": "verified", "targets": [pinned_target(targets, key)[2] for key in targets]}
        else:
            result = run_recipe(args.recipe, load_targets(args.targets))
    except (GateError, OSError, ValueError, KeyError, struct.error, subprocess.TimeoutExpired) as error:
        result = {"status": "rejected", "reason": str(error)}
    if args.action == "run":
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(result, indent=2))
    return 0 if result.get("status") not in ("rejected", "mismatch", "build-failed") else 1


if __name__ == "__main__":
    sys.exit(main())
