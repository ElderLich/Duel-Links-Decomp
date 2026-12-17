#!/usr/bin/env python3
"""Cross-check the New64 selector inventory against Steam 27397970.

Private static analysis only. Requires Capstone 5 and the sibling Compare
CNRecovery exports. This does not assign source names, prove private function
boundaries or provide compiler match credit. All output stays under Work.
"""
from __future__ import annotations

from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import hashlib
import io
import json
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
RECOVERY = ROOT.parent / "Compare" / "Work" / "CNRecovery"
OUT = ROOT / "Work" / "CNMapping" / "layouts"
STEAM = "steam-27397970"
CN = "cn-arm64-10.10.1032"
TARGETS = {
    STEAM: "08a49181719b3596b819a22644338b0fcb364ad940ea9d8a2aaaff84b040ee1a",
    CN: "b3a348dbf1e2be1bbbd243bbf1dcf4287abf611688c831e86a5bbf75ca501621",
}
# Pin the inputs independently of the local export timestamps.
INPUTS = {
    "native/Selectors.csv": "c75df2f2a737699313a0fa38bbd762561372de4fa13e12c7a27c1dd2212fd769",
    "native/New64/Frames.csv": "aba89c9dd7119138aa8e4bbe4390b228fe0d85b413ea6168be4592b844478a01",
    "native/New64/Hosts.csv": "7af72a3d935bd4c47e2ce62d6d36aca5440f4ef53bf95888563addfb8803dd7c",
    "native/New64/FieldCandidates.csv": "3c9debea0bb3ddf8266fa61216e5385ef80b3d9eab0780b65a0dde04d21b0dd3",
    "wasm/Structs.csv": "cb68971e000fead01507b9280bf3c1d6baaa02ed3b0885477b4327b28be49ad5",
}


def require(ok, message):
    if not ok:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def read_table(key):
    data = (RECOVERY / key).read_bytes()
    require(digest(data) == INPUTS[key], f"{key} changed, review before mapping")
    return csv.DictReader(io.StringIO(data.decode("utf-8-sig")))


def write(name, columns, rows):
    with (OUT / name).open("w", newline="", encoding="utf-8") as file:
        writer = csv.DictWriter(file, fieldnames=columns.split())
        writer.writeheader()
        writer.writerows(rows)


def decode(image, md, address, length):
    pos = image.offset(image.base + address, length, executable=True)
    return list(md.disasm_lite(image.span(pos, length), address))


RIP = re.compile(r"\[rip ([+-]) (0x[\da-f]+|\d+)\]")


def rip(ins):
    a, size, _, args = ins
    match = RIP.search(args)
    return a + size + int(match[1] + match[2], 0) if match else None


def allocation(seq):
    """Recover the work-buffer partition from the size and non-null paths."""
    require(len(seq) >= 31, "Incomplete allocation")
    _, _, test, arg = seq[0]
    require((test, arg) == ("test", "rcx, rcx") and seq[1][2] == "jne"
            and int(seq[1][3], 0) == seq[4][0] and seq[3][2] == "ret",
            "Unrecognized null path")
    require(seq[2][2] == "mov" and seq[2][3].startswith("eax, "), "Missing total")
    total = int(seq[2][3].split(", ")[1], 0)
    first = re.fullmatch(r"rax, \[rcx \+ (\w+)\]", seq[4][3])
    require(seq[4][2] == "lea" and first, "Missing first boundary")
    sizes = {2: int(first[1], 0)}
    slots = {}
    i = 5
    for sel in range(2, 15):
        if sel > 3:
            require(seq[i][2] == "add" and seq[i][3].startswith("rax, "), "Missing increment")
            sizes[sel - 1] = int(seq[i][3].split(", ")[1], 0)
            i += 1
        reg = "rcx" if sel == 2 else "rax"
        require(seq[i][2] == "mov" and seq[i][3].startswith("qword ptr [rip ")
                and seq[i][3].endswith("], " + reg) and rip(seq[i]) is not None, "Missing slot")
        slots[sel] = rip(seq[i])
        i += 1
    sizes[14] = total - sum(sizes.values())
    require(len(set(slots.values())) == 13 and min(sizes.values()) > 0
            and seq[i][2:] == ("xor", "eax, eax") and seq[i + 1][2] == "ret",
            "Ambiguous slots or total")
    return slots, sizes


def check_copies(seq, slots, sizes, restore):
    """Validate order and per-block byte counts in both copy directions."""
    reverse = {slot: sel for sel, slot in slots.items() if sel != 1}
    found, static = {}, []
    for i, ins in enumerate(seq):
        addr, _, op, args = ins
        target = rip(ins)
        if target is None:
            continue
        if op == "lea":
            static.append((i, target))
        if target not in reverse or op != "mov":
            continue
        sel = reverse[target]
        require(sel not in found and ", qword ptr [rip " in args, "Duplicate or invalid slot")
        ends = [x[3] for x in seq[i + 1:i + 9] if x[2] == "lea"]
        src = ("rdx" if sel == 3 else "rcx") if restore else args.split(",")[0]
        dest = ("rdx" if sel == 2 else "r8") if restore else ("rdx" if sel == 14 else "r9")
        require(f"{dest}, [{src} + {sizes[sel]:#x}]" in ends, f"Size mismatch in selector {sel}")
        found[sel] = addr
    require(list(found) == list(range(2, 15)), "Copy order changed")
    if restore:
        candidates = [i for i, target in static if target == slots[1]
                      and any(x[2:] == ("lea", f"r8, [rcx + {sizes[1]:#x}]") for x in seq[i:i + 8])]
    else:
        blocks = [(i, end - start) for i, start in static for j, end in static
                  if 0 < j - i <= 5 and end > start
                  and seq[i][3].startswith("rcx, ") and seq[j][3].startswith("r9, ")]
        require(len(blocks) == 1, "Ambiguous static block bounds")
        candidates = [blocks[0][0]]
        sizes[1] = blocks[0][1]
    require(len(candidates) == 1, "Missing static block")
    i = candidates[0]
    slots[1] = rip(seq[i])
    found[1] = seq[i][0]
    require(found[13] < found[1] < found[14], "Static block out of order")
    return found


def got_pair(page, load):
    if page[2] != "adrp" or load[2] != "ldr":
        return None
    reg, base = page[3].split(", #")
    m = re.fullmatch(r"x\d+, \[(x\d+)(?:, #(\w+))?\]", load[3])
    if m and m[1] == reg:
        return int(base, 0) + int(m[2] or "0", 0)


def cn_copies(seq, got, sizes):
    """Tie adjacent equal-size blocks to specific CN GOT slots by copy order."""
    copied, fragment = {}, []
    target = None
    for a, length, op, args in seq:
        if op != "bl":
            fragment.append((a, length, op, args))
            continue
        target = target or args
        if len(copied) == 13 and target != args:
            fragment = []
            continue
        require(target == args, "Inconsistent CN copy primitive")
        size = 0
        hits = []
        for i, ins in enumerate(fragment):
            if ins[2] == "mov" and ins[3].startswith("w2, #"):
                size = int(ins[3][5:], 0)
            elif ins[2] == "movk" and ins[3].startswith("w2, #") and ins[3].endswith("lsl #16"):
                size |= int(ins[3][5:].split(",")[0], 0) << 16
            elif ins[2] == "ldr":
                for page in fragment[:i]:
                    slot = got_pair(page, ins)
                    reg = ins[3].split(",")[0]
                    if slot in got and any(x[2:] == ("ldr", f"x1, [{reg}]") for x in fragment[i + 1:]):
                        hits.append(got[slot])
        # A few scalar copies separate the static block from the final extension.
        if len(copied) == 13 and 14 not in hits:
            fragment = []
            continue
        require(len(hits) == 1 and hits[0] not in copied and size == sizes[hits[0]],
                f"Ambiguous CN copy at {a:#x}")
        copied[hits[0]] = a
        if len(copied) == 14:
            break
        fragment = []
    require(list(copied) == list(range(2, 14)) + [1, 14], "CN copy order changed")
    return copied


def layouts(pe, md, cn, arm):
    selectors = {int(r["selector"]): r for r in read_table("native/Selectors.csv")
                 if r["revision"] == "New" and r["bits"] == "64" and r["selector"] != "0"}
    structs = {int(r["selector"]): r for r in read_table("wasm/Structs.csv")
               if r["revision"] == "302634" and r["bits"] == "64" and r["selector"] != "0"}
    require(set(selectors) == set(structs) == set(range(1, 15)), "Incomplete selector inventory")
    got = {int(r["gotSlotVA"], 0): sel for sel, r in selectors.items()}
    cn_sizes = {sel: int(r["sizeBytes"]) for sel, r in selectors.items()}
    for sel, r in selectors.items():
        cell = int(r["sizeCellVA"], 0)
        require(cn.unpack("I", cn.offset(cell, 4))[0] == cn_sizes[sel] == int(structs[sel]["size"])
                and int(structs[sel]["NewPointerVA"], 0) == int(r["pointerVariableVA"], 0),
                f"Inconsistent selector {sel}")
    cn_sites = cn_copies(decode(cn, arm, cn.exports["DLL_DuelBackupDuel"], 1024), got, cn_sizes)
    slots, sizes = allocation(decode(pe, md, pe.exports["DLL_SetWorkMemory"] - pe.base, 224))
    # Even the static skill block is measured independently in both binaries.
    sites = []
    for export in ("DLL_DuelBackupDuel", "DLL_DuelRestoreDuel"):
        va = pe.exports[export]
        seq = decode(pe, md, va - pe.base, pe.unwind[va])
        sites.append(check_copies(seq, slots, sizes, len(sites) == 1))
    require({k for k in sizes if sizes[k] != cn_sizes[k]} == {10}, "Review layout drift")
    records = []
    for sel, r in sorted(selectors.items()):
        records.append(dict(selector=sel, name=structs[sel]["name"], cnSize=cn_sizes[sel],
                            steamSize=sizes[sel], delta=sizes[sel] - cn_sizes[sel],
                            cnSlotVA=r["gotSlotVA"], cnPointerVA=r["pointerVariableVA"],
                            cnBackupCallVA=hex(cn_sites[sel]),
                            steamRVA=hex(slots[sel]), kind="static" if sel == 1 else "pointer",
                            backupSiteRVA=hex(sites[0][sel]), restoreSiteRVA=hex(sites[1][sel])))
    return records, got, slots, sizes


def reachable(seq):
    """Keep instructions reachable from the entry without guessing switch edges."""
    if not seq:
        return []
    by_pc = {x[0]: x for x in seq}
    todo, seen = [seq[0][0]], set()
    while todo:
        pc = todo.pop()
        while pc in by_pc and pc not in seen:
            seen.add(pc)
            _, length, op, args = by_pc[pc]
            if op.startswith("j") and args.startswith("0x"):
                todo.append(int(args, 0))
            if op in ("ret", "jmp", "int3", "ud2"):
                break
            pc += length
    return [x for x in seq if x[0] in seen]


def entries(pe, md, slots, sizes):
    """Inventory unwind regions and referenced leaf starts, without assigning sizes."""
    refs = defaultdict(list)
    ranges = {a - pe.base: n for a, n in pe.unwind.items()}
    unwind = sorted(ranges)
    code, = [s for s in pe.sections if s["exec"]]
    start = code["va"] - pe.base
    end = start + code["file_size"]
    interesting = {}
    globals_ = set(slots.values())

    def ref(target, kind, site):
        if start <= target < end and target % 16 == 0:
            refs[target].append((kind, site))

    def visit(rva, length):
        raw = decode(pe, md, rva, length)
        seq = reachable(raw)
        if rva in ranges and len(raw) != len(seq):
            # A switch can hide genuine calls. Keep these leads separate from
            # reachable edges, and require independent full accessor evidence.
            visible = {x[0] for x in seq}
            for pc, _, op, args in raw:
                if pc not in visible and op == "call" and args.startswith("0x"):
                    ref(int(args, 0), "linear-call", pc)
        touches = False
        for ins in seq:
            pc, _, op, args = ins
            if op in ("jmp", "call") and args.startswith("0x"):
                dst = int(args, 0)
                if dst < rva or dst >= rva + length:
                    ref(dst, op, pc)
            if "[rip " in args:
                addr = rip(ins)
                if addr is None:
                    continue
                if addr in globals_ or slots[1] <= addr < slots[1] + sizes[1]:
                    touches = True
                if op == "lea":
                    ref(addr, op, pc)
        if touches:
            interesting[rva] = seq

    for name, va in pe.exports.items():
        ref(va - pe.base, "export", name)
    for va, width in pe.relocations:
        if width == 8:
            ref(pe.unpack("Q", pe.offset(va, 8))[0] - pe.base, "pointer", va - pe.base)
    for rva in unwind:
        visit(rva, ranges[rva])
    visited = set(unwind)
    while pending := refs.keys() - visited:
        for rva in sorted(pending):
            visited.add(rva)
            i = bisect_right(unwind, rva)
            if i and rva < unwind[i - 1] + ranges[unwind[i - 1]]:
                continue
            # A decode window is only a search limit. It is not a function boundary.
            visit(rva, min(512, (unwind[i] if i < len(unwind) else end) - rva))
    return interesting, refs, ranges


MEM = re.compile(r"(byte|word|dword|qword) ptr \[([^]]+)\]")
WIDTH = {"byte": 8, "word": 16, "dword": 32, "qword": 64}
READ = {"cmp", "test", "bt"}
MOV = {"mov", "movsx", "movzx", "movsxd"}
UPDATE = {"inc", "dec", "and", "or", "xor", "add", "sub", "btr", "bts"}
SIMPLE = READ | MOV | UPDATE | {"lea", "imul", "shr", "sar", "shl", "neg", "not"}


def field_operand(ins, bases, slots, sizes):
    pc, _, op, args = ins
    m = MEM.search(args)
    if not m or op not in READ | MOV | UPDATE:
        return
    bits = WIDTH[m[1]]
    indexed = 0
    if m[2].startswith("rip "):
        target = rip(ins)
        if target is None:
            return
        sel, origin, offset = 1, pc, target - slots[1]
    else:
        terms = m[2].split(" + ")
        matches = [t for t in terms if t in bases]
        if len(matches) != 1:
            return
        sel, origin, offset = bases[matches[0]]
        for term in terms:
            if term == matches[0]:
                continue
            if term.startswith("r"):
                indexed = 1
            elif term[0].isdigit():
                offset += int(term, 0)
            else:
                return
    if offset < 0 or offset + bits // 8 > sizes[sel]:
        return
    if m.start() or op in READ or op in UPDATE:
        yield sel, offset, bits, "read", indexed, origin
    if not m.start() and op in MOV | UPDATE:
        yield sel, offset, bits, "write", indexed, origin


def steam_fields(seq, slots, sizes):
    """Track only straight-line qword pointer loads, copies and direct static LEAs."""
    bases = {}
    reverse = {v: k for k, v in slots.items() if k != 1}
    joins = {int(t, 0) for _, _, m, t in seq if m.startswith("j") and t.startswith("0x")}
    prev_end = None
    for ins in seq:
        pc, length, op, args = ins
        if prev_end != pc or pc in joins:
            bases.clear()
        prev_end = pc + length
        if op not in SIMPLE:
            bases.clear()
            continue
        yield from ((pc, *field) for field in field_operand(ins, bases, slots, sizes))
        if op in READ or MEM.match(args):
            continue
        dst, _, src = args.partition(", ")
        if op == "imul" and not src:
            bases.clear()
            continue
        old = bases.get(src)
        if not re.fullmatch(r"r(?:[a-z]{2}|1?\d)", dst):
            # A partial register definition also kills its enclosing pointer.
            for reg in tuple(bases):
                if dst.startswith(reg) or (reg[1].isalpha() and dst in (
                        "e" + reg[1:], reg[1:], reg[1] + "l", reg[1] + "h", reg[1:] + "l")):
                    del bases[reg]
            continue
        bases.pop(dst, None)
        target = rip(ins)
        if op == "mov" and src.startswith("qword ptr ") and target in reverse:
            bases[dst] = reverse[target], pc, 0
        elif op == "lea" and target is not None and slots[1] <= target < slots[1] + sizes[1]:
            bases[dst] = 1, pc, target - slots[1]
        elif op == "mov" and old:
            bases[dst] = old


def normalize_offset(offset, index):
    m = re.fullmatch(r"\(#(\w+)@0x[0-9a-f]+ lsl #12\)", index)
    return (offset + (int(m[1], 0) << 12), 0) if m else (offset, int(bool(index)))


def inventory(seq_by_rva, ranges, slots, sizes, cn_sizes, frames, got):
    steam, cn = [], []
    for rva, seq in sorted(seq_by_rva.items()):
        for pc, sel, offset, bits, op, indexed, origin in steam_fields(seq, slots, sizes):
            steam.append(dict(steamRVA=hex(rva), selector=sel, offset=offset, bits=bits,
                              op=op, indexed=indexed, siteRVA=hex(pc), originRVA=hex(origin),
                              region="unwind" if rva in ranges else "referenced"))
    for row in read_table("native/New64/FieldCandidates.csv"):
        sel = int(row["selector"])
        va, site = int(row["ownerVA"], 0), int(row["accessVA"], 0)
        bits = int(row["bits"])
        offset, indexed = normalize_offset(int(row["fixedOffset"]), row["indexTerms"])
        require(got[int(row["gotSlotVA"], 0)] == sel and va <= site < va + frames[va],
                "CN field owner or GOT mismatch")
        if offset < 0 or offset + bits // 8 > cn_sizes[sel]:
            continue
        cn.append(dict(cnVA=hex(va), selector=sel, offset=offset, bits=bits,
                       op="read" if row["operation"].startswith("ld") else "write",
                       indexed=indexed, siteVA=hex(site), originVA=row["adrpVA"], label=row["label"]))
    return steam, cn


def immediates(seq, opcode):
    return [int(m[1], 0) for _, _, op, args in seq if op == opcode
            and (m := re.search(r", #?(0x[\da-f]+|\d+)$", args))]


def complete(seq):
    return bool(seq and seq[-1][2] == "ret"
                and all(a + n == b[0] for (a, n, _, _), b in zip(seq, seq[1:])))


def item_slice(seq, arm):
    """Normalize UBFX or zero-extended halfword followed by shift and mask."""
    if arm:
        if len(seq) != 1:
            return
        _, _, op, args = seq[0]
        if not args.startswith("w0, w8, #"):
            return
        values = [int(x, 0) for x in args[9:].split(", #")]
        if op == "ubfx" and len(values) == 2:
            shift, width = values
            if 0 < width <= 16 - shift:
                return shift, (1 << width) - 1
        if op == "lsr" and len(values) == 1 and values[0] < 16:
            return values[0], 65535 >> values[0]
        if op == "and" and len(values) == 1:
            return 0, values[0]
        return
    shift = 0
    if seq and seq[0][2] == "shr" and seq[0][3].startswith("eax, "):
        shift, = immediates(seq[:1], "shr")
        seq = seq[1:]
    if shift >= 16:
        return
    if not seq:
        return shift, 65535 >> shift
    if len(seq) == 1 and seq[0][2] == "and" and seq[0][3].startswith("eax, "):
        mask, = immediates(seq, "and")
        return shift, mask


def accessor(seq, lookup, arm):
    """Return a semantic key for a bounded, single-selector accessor."""
    if len(seq) < 4 or len(seq) > 12 or not complete(seq):
        return
    if arm:
        sel = lookup.get(got_pair(seq[0], seq[1]))
        if (not seq[0][3].startswith("x8, ") or not seq[1][3].startswith("x8, ")
                or seq[2][2:] != ("ldr", "x8, [x8]")):
            return
        body = seq[3:-1]
    else:
        sel = lookup.get(rip(seq[0]))
        if seq[0][2] != "mov" or ", qword ptr [rip " not in seq[0][3]:
            return
        body = seq[1:-1]
    if not body or sel not in (2, 3):
        return
    ops = [x[2] for x in body]
    args = [x[3] for x in body]
    if sel == 2:
        if immediates(body, "and") != [0xfffffffb, 0xfffffffb]:
            return
        if arm:
            if ops != ["ldr"] * 2 + ["and"] * 2 + ["str"] * 2 or args[:2] != args[4:]:
                return
            for i, reg in enumerate(("w9", "w10")):
                if not args[i].startswith(reg + ", [x8, #") or not args[i + 2].startswith(f"{reg}, {reg}, "):
                    return
            offsets = [int(x.split("#")[1][:-1], 0) for x in args[:2]]
        else:
            if ops != ["and", "and"] or not seq[0][3].startswith("rax, "):
                return
            if not all(x.startswith("dword ptr [rax + ") for x in args):
                return
            offsets = [int(x.split(" + ")[1].split("]")[0], 0) for x in args]
        return sel, "clear bit 2", *offsets

    # Reset a cursor when it reaches the limit, then return a record pointer.
    if arm and len(body) == 8 and ops[3] == "b.lt" and int(args[3][1:], 0) == body[6][0]:
        if (ops[:3] == ["ldrh", "ldrsh", "cmp"] and args[:3] == ["w9, [x8, #8]", "w10, [x8, #0xa]", "w9, w10"]
                and body[4][2:] == ("mov", "w9, wzr") and body[5][2:] == ("strh", "wzr, [x8, #8]")
                and ops[6:] == ["add", "add"] and args[6:] == ["x8, x8, w9, sxth #2", "x0, x8, #0x18"]):
            return sel, "cursor with reset", 8, 10, 24, 4
    if not arm and len(body) == 9 and ops[3] == "jl" and int(args[3], 0) == body[6][0]:
        if (seq[0][3].startswith("rcx, ") and ops[:3] == ["movzx", "movsx", "cmp"]
                and args[:3] == ["edx, word ptr [rcx + 8]", "eax, word ptr [rcx + 0xa]", "edx, eax"]
                and body[4][2:] == ("xor", "edx, edx") and body[5][2:] == ("mov", "word ptr [rcx + 8], dx")
                and body[6][2:] == ("movsx", "rax, dx") and body[7][2:] == ("add", "rax, 6")
                and body[8][2:] == ("lea", "rax, [rcx + rax*4]")):
            return sel, "cursor with reset", 8, 10, 24, 4
    # Distinguish the caller-provided item index from the current cursor.
    if arm:
        if body[0][2:] == ("add", "x8, x8, w0, sxtw #2"):
            source, rem = "argument", body[1:]
        elif (len(body) >= 2 and body[0][2:] == ("ldrsh", "x9, [x8, #8]")
              and body[1][2:] == ("add", "x8, x8, x9, lsl #2")):
            source, rem = "cursor+8", body[2:]
        else:
            return
        if len(rem) == 1 and rem[0][2:] == ("add", "x0, x8, #0x18"):
            return sel, "record pointer", source, 24, 4
        if (len(rem) == 3 and rem[0][2:] == ("ldrh", "w9, [x8, #0xaa4]")
                and rem[1][2:] == ("bfi", "w9, w1, #0xf, #0x11")
                and rem[2][2:] == ("strh", rem[0][3])):
            return sel, "replace bit 15", source, 2724, 4
        if not rem or rem[0][2:] != ("ldrh", "w8, [x8, #0xaa4]"):
            return
    else:
        reg = seq[0][3].split(",")[0]
        if reg == "rax" and body[0][2:] == ("movsxd", "rdx, ecx"):
            source, index = "argument", "rax + rdx*4"
        elif reg == "rcx" and body[0][2:] == ("movsx", "rax, word ptr [rcx + 8]"):
            source, index = "cursor+8", "rcx + rax*4"
        elif (reg == "rax" and len(body) == 5 and body[0][2:] == ("movsxd", "r8, ecx")
              and body[1][2:] == ("mov", "ecx, 0x7fff") and body[2][2:] == ("shl", "dx, 0xf")
              and ops[3:] == ["and", "or"]
              and args[3:] == ["word ptr [rax + r8*4 + 0xaa4], " + r for r in ("cx", "dx")]):
            return sel, "replace bit 15", "argument", 2724, 4
        else:
            return
        rem = body[1:]
        if (len(rem) == 2 and rem[0][2:] == ("lea", f"rax, [{index}]")
                and rem[1][2:] == ("add", "rax, 0x18")):
            return sel, "record pointer", source, 24, 4
        if not rem or rem[0][2:] != ("movzx", f"eax, word ptr [{index} + 0xaa4]"):
            return
    part = item_slice(rem[1:], arm)
    if part is not None:
        return sel, "read u16 slice", source, 2724, 4, *part


def feature_map(rows, key):
    result = defaultdict(set)
    for row in rows:
        result[int(row[key], 0)].add(tuple(row[k] for k in ("selector", "offset", "bits", "op", "indexed")))
    return result


def shared_exports(pe, cn, arm, frames, steam_fields, cn_fields):
    """Report only the intersection of observed fields, even in shared exports."""
    results = []
    for name in sorted(pe.exports.keys() & cn.exports.keys()):
        rva, va = pe.exports[name] - pe.base, cn.exports[name]
        owner = va
        if frames.get(va) == 4:
            ins, = decode(cn, arm, va, 4)
            if ins[2] == "b":
                owner = int(ins[3][1:], 0)
        for sel, offset, bits, op, indexed in sorted(steam_fields[rva] & cn_fields[owner]):
            results.append(dict(export=name, steamRVA=hex(rva), cnExportVA=hex(va),
                                cnOwnerVA=hex(owner), selector=sel, offset=offset,
                                bits=bits, op=op, indexed=indexed))
    return results


def paired_keys(left, right):
    """Reject collisions in either inventory, including unnamed CN functions."""
    def grouped(mapping):
        keys = defaultdict(list)
        for addr, key in mapping.items():
            if key is not None:
                keys[key].append(addr)
        return keys
    a, b = grouped(left), grouped(right)
    for key in sorted(a.keys() & b.keys(), key=repr):
        if len(a[key]) == len(b[key]) == 1:
            yield a[key][0], b[key][0], key


def dual_reader(seq, fields, arm):
    """Selector 2 vs 12, selected by one direct call on player & 3."""
    if len(seq) != (27 if arm else 17) or len(fields) != 2 or not complete(seq):
        return
    first, second = sorted(fields)
    if first[0] != 2 or second[0] != 12 or first[2:] != (32, "read", 1) or second[2:] != (16, "read", 1):
        return
    if immediates(seq, "and") != ([3, 1, 1] if arm else [3, 1]):
        return
    if arm:
        if sum(x[2] == "umaddl" for x in seq) != 2 or seq[6][2] != "cbz" or seq[5][2] != "bl":
            return
        strides = immediates(seq, "mov")
    else:
        if seq[4][2] != "call" or seq[6][2] != "je":
            return
        strides = immediates(seq, "imul")
    if strides == [5076, 452]:
        return "paired indexed reads", first, second, tuple(strides)


def command_caller(seq, lookup, arm):
    """Resolve the guarded command validation edge and all three field reads."""
    if len(seq) != (13 if arm else 16) or not complete(seq):
        return
    if arm:
        if lookup.get(got_pair(*seq[:2])) != 2 or seq[2][2:] != ("ldr", "x8, [x8]"):
            return
        if seq[3][2:] != ("add", "x8, x8, #4, lsl #12") or seq[7][2:] != ("cmp", "w9, #0xc"):
            return
        for i, offset, reg in ((4, 0x8d4, "w9"), (6, 0x8e8, "w9"), (9, 0x8d0, "w0")):
            if seq[i][2:] != ("ldr", f"{reg}, [x8, #{offset:#x}]"):
                return
        if (seq[5][2:] == ("cbz", f"w9, #{seq[11][0]:#x}") and seq[8][2:] == ("b.ne", f"#{seq[11][0]:#x}")
                and seq[10][2] == "b"):
            return int(seq[10][3][1:], 0)
    elif (lookup.get(rip(seq[1])) == 2 and seq[1][3].startswith("rcx, qword ptr ")
          and seq[2][2:] == ("cmp", "dword ptr [rcx + 0x48d4], 0")
          and seq[4][2:] == ("cmp", "dword ptr [rcx + 0x48e8], 0xc")
          and seq[6][2:] == ("mov", "ecx, dword ptr [rcx + 0x48d0]")
          and seq[3][2:] == ("je", hex(seq[13][0])) and seq[5][2:] == ("jne", hex(seq[13][0]))
          and seq[7][2] == "call" and seq[7][3].startswith("0x")):
        return int(seq[7][3], 0)


def coupled_pairs(steam, native, sx, cx, slots, got):
    """Require independent callee fields on each side as well as a unique caller pair."""
    steam_keys = {a: dual_reader(seq, sx[a], False) for a, seq in steam.items()}
    cn_keys = {a: dual_reader(seq, cx[a], True) for a, seq in native.items()}
    groups = defaultdict(list)
    for rva, va, key in paired_keys(steam_keys, cn_keys):
        targets = int(steam[rva][4][3], 0), int(native[va][5][3][1:], 0)
        groups[targets].append((rva, va, key))
    for (rva, va), pairs in groups.items():
        if len(pairs) < 2:
            continue
        f, g = steam.get(rva, []), native.get(va, [])
        expected = {(13, 1212, 32, "read", 0), (2, 18476, 32, "read", 0), (12, 0, 16, "read", 1)}
        if not expected <= sx[rva] or len(g) < 39 or 0xff0f not in immediates(f, "and"):
            continue
        if (0xff0f not in immediates(g, "mov") or 18476 not in immediates(g, "mov")
                or got.get(got_pair(g[0], g[3])) != 13 or got.get(got_pair(g[30], g[33])) != 2
                or got.get(got_pair(g[31], g[35])) != 12 or g[5][2:] != ("ldr", "w8, [x8, #0x4bc]")
                or g[37][2:] != ("ldr", "w9, [x9, x11]") or g[38][2:] != ("ldrh", "w8, [x10, x8, lsl #1]")):
            continue
        for a, b, key in pairs:
            yield a, b, key, rva, va
        yield rva, va, ("common player lookup", 0xff0f, *sorted(expected)), pairs[0][0], pairs[0][1]

    sc = [(a, dst) for a, seq in steam.items() if (dst := command_caller(seq, slots, False))]
    cc = [(a, dst) for a, seq in native.items() if (dst := command_caller(seq, got, True))]
    if len(sc) == len(cc) == 1:
        (rva, dst), (va, target) = sc[0], cc[0]
        expected = {(2, off, 32, op, 0) for off in (18636, 18624) for op in ("read", "write")}
        expected.add((2, 18688, 32, "read", 0))
        f, g = steam.get(dst, []), native.get(target, [])
        if (not expected <= sx[dst] or len(g) < 15 or got.get(got_pair(g[4], g[6])) != 2
                or g[8][2:] != ("add", "x9, x8, #4, lsl #12")
                or 7 not in immediates(f, "cmp") or 7 not in immediates(g, "cmp")):
            return
        for i, op, off in ((9, "ldr", 0x8cc), (10, "ldr", 0x8c0), (11, "str", 0x8cc),
                           (12, "str", 0x8c0), (14, "ldr", 0x900)):
            if g[i][2] != op or not g[i][3].endswith(f"[x9, #{off:#x}]"):
                return
        yield rva, va, ("command guards", 2, 18644, 18664, 18640, 12), dst, target
        yield dst, target, ("command save and replace", 7, *sorted(expected)), rva, va


def mappings(pe, cn, arm, frames, steam, refs, ranges, sx, cx, slots, got):
    reverse = {slot: sel for sel, slot in slots.items() if sel != 1}
    native = {a: decode(cn, arm, a, n) for a, n in frames.items() if n <= 256}
    hosts = defaultdict(list)
    for row in read_table("native/New64/Hosts.csv"):
        if row["kind"] == "direct" and row["targetVA"]:
            hosts[int(row["targetVA"], 0)].append(row)
    steam_keys = {a: accessor(f, reverse, False) for a, f in steam.items()}
    cn_keys = {a: accessor(f, got, True) for a, f in native.items()}
    pairs = [(r, a, key, None, None) for r, a, key in paired_keys(steam_keys, cn_keys)]
    pairs.extend(coupled_pairs(steam, native, sx, cx, reverse, got))
    exported = {va - pe.base for va in pe.exports.values()}
    rows = []
    for rva, va, key, related, other in sorted(pairs):
        if rva in exported or len(hosts[va]) != 1:
            continue
        row, = hosts[va]
        callback, site = int(row["callbackVA"]), int(row["callSiteVA"], 0)
        require(callback <= site < callback + frames[callback] and frames[va] == int(row["targetFdeBytes"])
                and decode(cn, arm, site, 4)[0][2:] == ("bl", f"#{va:#x}"), "Unverified host edge")
        calls = sorted((kind, pc) for kind, pc in refs.get(rva, []) if kind in ("call", "linear-call"))
        if rva not in ranges and not calls:
            continue
        if row["name"].upper().startswith("SKILL"):
            continue
        rows.append(dict(steamRVA=hex(rva), cnVA=hex(va), name=row["name"],
                         rule="paired-selector-edge" if related else "selector-accessor",
                         confidence="verified-layout", signature=row["signature"],
                         cnCallbackVA=hex(callback), cnCallSiteVA=hex(site),
                         steamEntry="unwind" if rva in ranges else calls[0][0],
                         steamCallSiteRVA=hex(calls[0][1]) if calls else "",
                         relatedSteamRVA=hex(related) if related else "",
                         relatedCnVA=hex(other) if other else "",
                         evidence=json.dumps(key, separators=(",", ":"))))
    require(len(rows) == len({r["steamRVA"] for r in rows}) == len({r["cnVA"] for r in rows}),
            "Ambiguous accessor transfer")
    return rows


def main():
    import capstone
    sys.path.insert(0, str(ROOT / "Tools" / "Matching"))
    from build_and_match import Image

    targets = json.loads((ROOT / "config" / "targets.json").read_text(encoding="utf-8"))["targets"]
    hashes = {}

    def image(target):
        meta = targets[target]
        data = (ROOT.parent / meta["path"]).read_bytes()
        hashes[target] = digest(data)
        require(len(data) == meta["bytes"] and hashes[target] == meta["sha256"] == TARGETS[target],
                "Wrong target " + target)
        return Image(data)

    pe, cn = image(STEAM), image(CN)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    arm = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    records, got, slots, sizes = layouts(pe, md, cn, arm)
    frames = {int(r["startVA"], 0): int(r["byteCount"]) for r in read_table("native/New64/Frames.csv")}
    steam, refs, ranges = entries(pe, md, slots, sizes)
    cn_sizes = {r["selector"]: r["cnSize"] for r in records}
    sw, cw = inventory(steam, ranges, slots, sizes, cn_sizes, frames, got)
    sx, cx = feature_map(sw, "steamRVA"), feature_map(cw, "cnVA")
    exports = shared_exports(pe, cn, arm, frames, sx, cx)
    rows = mappings(pe, cn, arm, frames, steam, refs, ranges, sx, cx, slots, got)
    OUT.mkdir(exist_ok=True, parents=True)
    outputs = {}
    for name, items in (("Layouts", records), ("SteamFields", sw), ("CNFields", cw),
                        ("ExportFields", exports), ("Mappings", rows)):
        require(items, "No evidence for " + name)
        file = name + ".csv"
        write(file, " ".join(items[0]), items)
        outputs[file] = {"rows": len(items), "sha256": digest((OUT / file).read_bytes())}
    summary = dict(targets=hashes, recovery=INPUTS, files=outputs, capstone=capstone.__version__,
                   rules=dict(Counter(r["rule"] for r in rows)), mapped=len(rows),
                   sharedExports=len({r["export"] for r in exports}),
                   sizeChanges=[r for r in records if r["delta"]],
                   limitations=[
                       "Verified layout correspondence only. Internal names are inferred from direct CN hosts.",
                       "Fields are observations within basic blocks. Indexed offsets exclude variable terms.",
                       "Unwind entries can be fragments. Referenced starts do not prove complete function bounds.",
                       "A linear-call lead may originate beyond an indirect edge. No reachability is assumed.",
                       "Skill storage sizes are independent. Shared storage gives no skill behavior or identity.",
                       "No source match or recipe acceptance credit."])
    (OUT / "Summary.json").write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    print(f"{len(rows)} internal mappings, {summary['sharedExports']} shared exports with field evidence")


if __name__ == "__main__":
    main()
