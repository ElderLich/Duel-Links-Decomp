"""Static name-lookup cross-references for Steam 27397970. No reconstruction credit.

Run from Decomp with python Tools/Native/cn_predicates.py. Requires Capstone 5.
Re-checks the hash-pinned registration list and recovered New64 hosts and frames.
"""

from __future__ import annotations

import bisect
from collections import Counter, defaultdict
import csv
from dataclasses import dataclass
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "Work/CNMapping/predicates"
BINDINGS = ROOT / "Evidence/CN_10.10.1032/Wasm3Bindings.csv"
BINDING_SHA = "e42e2346693621a6a9d122675f81db76187d166a3acf97b555a2778a11990714"
NEW64 = ROOT.parent / "Compare/Work/CNRecovery/native/New64"
RECOVERED = {
    "Hosts.csv": "7af72a3d935bd4c47e2ce62d6d36aca5440f4ef53bf95888563addfb8803dd7c",
    "Frames.csv": "aba89c9dd7119138aa8e4bbe4390b228fe0d85b413ea6168be4592b844478a01",
}
STEAM = "steam-27397970"
CN = "cn-arm64-10.10.1032"
GUARD = "CARD_IsNamedSixSamuraiMonster"
CHANGE = "DUEL_ChangeCheckNameProc"
GET = "DUEL_GetCheckNameProc"
ID1, ID2 = "DUEL_GetThisCardNameID", "DUEL_GetThisCardNameID2"


def check(ok, reason):
    if not ok:
        raise ValueError(reason)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def load(targets, label):
    from Tools.Matching.build_and_match import Image
    item = targets[label]
    data = (ROOT.parent / item["path"]).read_bytes()
    check(len(data) == item["bytes"] and digest(data) == item["sha256"], f"Wrong target {label}")
    image = Image(data)
    check(image.kind == item["format"] and image.arch == item["architecture"], label)
    return image


def code(image, va, length):
    return image.span(image.offset(va, length, executable=True), length)


def decode(md, image, va, length):
    ins = list(md.disasm(code(image, va, length), va))
    check(ins and ins[-1].address + ins[-1].size == va + length, f"Decode gap at {va:#x}")
    return ins


def rip(i):
    mem = i.operands[-1].mem
    check(i.reg_name(mem.base) == "rip" and not mem.index, "Not a direct RIP address")
    return i.address + i.size + mem.disp


def dest(i):
    check(i.operands[-1].type == 2, "Expected immediate")
    return i.operands[-1].imm


def reg(i, n=0):
    return i.reg_name(i.operands[n].reg) if i.operands[n].type == 1 else None


def ops(seq):
    return tuple(i.mnemonic for i in seq)


def field(i):
    m = i.operands[-1]
    check(m.type == 3, "Expected memory operand")
    return (i.reg_name(m.mem.base), i.reg_name(m.mem.index) if m.mem.index else None,
            m.mem.scale, m.mem.disp, m.size)


def recovered_rows(filename):
    data = (NEW64 / filename).read_bytes()
    check(digest(data) == RECOVERED[filename], f"Unreviewed CN input {filename}")
    return csv.DictReader(io.StringIO(data.decode("utf-8-sig")))


def extract_arm(cn, md):
    """Anchor names to registered callbacks and re-decode the path to the common checker."""
    check(digest(BINDINGS.read_bytes()) == BINDING_SHA, "Unreviewed registration list")
    keep = {GUARD, CHANGE, GET, ID1, ID2, "CARD_CheckName", "CARD_IsMonster", "CARD_GetKind",
            "CARD_IsMagic", "CARD_IsTrap", "CARD_BinarySearch", "CARD_BinarySearchTable"}
    keep.update(KIND_NAMES)
    targets, callbacks, literals = {}, {}, {}
    hosts = {r["name"]: r for r in recovered_rows("Hosts.csv")}
    frames = {int(r["startVA"], 0): r for r in recovered_rows("Frames.csv")}
    lengths, hashes = {}, {}
    with BINDINGS.open(encoding="utf-8", newline="") as stream:
        for row in csv.DictReader(stream):
            name = row["name"]
            if name not in keep and not name.startswith(("CARD_IsNamed", "DUEL_IsNamed")):
                continue
            check(name not in targets and cn.cstring(int(row["nameFileOffset"])) == name, name)
            callback = int(row["callbackVA"])
            reloc = cn.unpack("QQq", int(row["relocationFileOffset"]))
            check(reloc == (int(row["pointerSlotVA"]), 1027, callback), "CN callback relocation")
            calls = []
            for ins in decode(md, cn, callback, 40):
                if ins.mnemonic == "bl":
                    calls.append(dest(ins))
                    if len(calls) == (2 if name == CHANGE else 1):
                        break
                else:
                    check(not ins.mnemonic.startswith(("b", "cb", "tb", "ret")), name)
            check(len(calls) == (2 if name == CHANGE else 1), name)
            retained = row["singleCallTargetCandidateVA"]
            check(not retained or calls[-1] == int(retained), name)
            targets[name], callbacks[name] = calls[-1], callback
            host = hosts[name]
            check(int(host["targetVA"], 0) == targets[name] and int(host["callbackVA"]) == callback
                  and int(host["callSiteVA"], 0) == ins.address and host["signature"] == row["signature"],
                  f"Recovered host disagrees at {name}")
            for start, expected in ((callback, host["callbackBytes"]),
                                    (targets[name], host["targetFdeBytes"])):
                frame = frames[start]
                check(int(expected) == int(frame["byteCount"]) and
                      digest(code(cn, start, int(expected))) == frame["sha256"],
                      f"Recovered frame disagrees at {name}")
            lengths[name] = int(host["targetFdeBytes"])
            hashes[name] = frames[targets[name]]["sha256"]

    def thunk(name):
        jump = decode(md, cn, cn.exports[name], 4)[0]
        check(jump.mnemonic == "b", name)
        return dest(jump)

    checker = targets["CARD_CheckName"]
    check(thunk("DLL_CardCheckName") == checker, "CN check thunk")
    setter = decode(md, cn, thunk("DLL_SetCardNamed"), 12)
    body = decode(md, cn, checker, 76)
    check(ops(setter) == ("adrp", "str", "ret") and reg(setter[1]) == "x0", "CN setter")
    check(ops(body[2:4]) == ("adrp", "ldr") and
          dest(setter[0]) + setter[1].operands[1].mem.disp ==
          dest(body[2]) + body[3].operands[1].mem.disp, "CN name table")
    check(body[16].mnemonic == "b" and dest(body[16]) == targets["CARD_BinarySearch"], "CN search")
    check([i.operands[1].mem.disp for i in body if i.mnemonic == "ldrsh"] == [0, 6, 4], "CN shape")
    for name, va in targets.items():
        if not name.startswith("CARD_IsNamed") or name == GUARD:
            continue
        move, jump = decode(md, cn, va, 8)
        check(move.mnemonic == "mov" and reg(move) == "w1" and jump.mnemonic == "b"
              and dest(jump) == checker, name)
        n = dest(move)
        check(n not in literals, "Ambiguous literal specialization")
        literals[n] = name
    check(sorted(literals) == list(range(1, dest(body[0])+1)), "CN index coverage")
    guard = decode(md, cn, targets[GUARD], 56)
    check(ops(guard[4:9]) == ("bl", "cbz", "mov", "mov", "bl") and
          dest(guard[4]) == targets["CARD_IsMonster"] and dest(guard[5]) == guard[11].address
          and reg(guard[7]) == "w1" and dest(guard[7]) == 31 and dest(guard[8]) == checker,
          "CN conditional predicate")
    kind = thunk("DLL_CardGetKind")
    check(kind == targets["CARD_GetKind"], "CN kind thunk")
    for name, value in (("CARD_IsMagic", 13), ("CARD_IsTrap", 14)):
        q = decode(md, cn, targets[name], 28)
        check(q[2].mnemonic == "bl" and dest(q[2]) == kind and q[3].mnemonic == "cmp"
              and dest(q[3]) == value and q[4].mnemonic == "cset", name)
    monster = decode(md, cn, targets["CARD_IsMonster"], 36)
    check(monster[0].mnemonic == "cbz" and dest(monster[3]) == kind and
          ops(monster[4:7]) == ("sub", "cmn", "cset") and dest(monster[4]) == 15
          and dest(monster[5]) == 2, "CN kind exclusion")
    name_id = decode(md, cn, targets[ID1], 8)
    check(ops(name_id) == ("mov", "b") and reg(name_id[0]) == "w2" and reg(name_id[0], 1) == "wzr"
          and dest(name_id[1]) == targets[ID2], "CN default name ID")
    # The 11 conditional variants tail-call *different* fixed CARD predicates.
    reverse = {targets[name]: n for n, name in literals.items()}
    duel = {}
    for name, va in targets.items():
        if name.startswith("DUEL_IsNamed"):
            seq = decode(md, cn, va, lengths[name])
            jump = next(j for j, i in enumerate(seq) if i.mnemonic == "b")
            n = reverse[dest(seq[jump])]
            check(n not in duel and any(i.mnemonic == "bl" and dest(i) == targets[ID2]
                                        for i in seq[:jump]), name)
            duel[n] = name
    check(len(duel) == 11, "CN conditional family size")
    return targets, callbacks, literals, duel, lengths, hashes


@dataclass(frozen=True)
class Body:
    va: int
    size: int
    rule: str
    index: int | None = None
    test: str = ""


def fixed_shape(seq, table, search, limit):
    """Validate both exits, the preserved card argument and exact list arithmetic."""
    check(ops(seq) == ("mov", "movsx", "cmp", "jg", "xor", "ret", "movsx", "test",
                       "je", "movsx", "lea", "add", "cdqe", "lea", "jmp"), "Unrecognized leaf")
    check(reg(seq[0]) == "rdx" and rip(seq[0]) == table and field(seq[0])[-1] == 8,
          "Wrong table load")
    check(reg(seq[1]) == reg(seq[2]) == "r9d" and field(seq[1]) == ("rdx", None, 1, 0, 2),
          "Wrong row count")
    n = dest(seq[2])
    check(0 < n < limit and dest(seq[3]) == seq[6].address and dest(seq[8]) == seq[4].address
          and reg(seq[4]) == reg(seq[4], 1) == "eax", "Wrong index or exit")
    check(reg(seq[6]) == reg(seq[7]) == reg(seq[7], 1) == "r8d"
          and field(seq[6]) == ("rdx", None, 1, 4*n+6, 2), "Wrong length")
    check(reg(seq[9]) == reg(seq[10]) == reg(seq[11]) == "eax"
          and field(seq[9]) == ("rdx", None, 1, 4*n+4, 2)
          and field(seq[10])[:4] == ("rax", "r9", 2, 0) and dest(seq[11]) == 2,
          "Wrong list offset")
    check(reg(seq[13]) == "rdx" and field(seq[13])[:4] == ("rdx", "rax", 2, 0)
          and dest(seq[14]) == search, "Wrong tail search")
    return n


def steam_anchors(pe, md):
    put = decode(md, pe, pe.exports["DLL_SetCardNamed"], 8)
    check(ops(put) == ("mov", "ret") and reg(put[0], 1) == "rcx", "Steam setter")
    target = put[0].address + put[0].size + put[0].operands[0].mem.disp
    check(put[0].reg_name(put[0].operands[0].mem.base) == "rip", "Steam setter address")
    get = decode(md, pe, pe.exports["DLL_CardCheckName"], 77)
    check(rip(get[0]) == target and reg(get[3]) == "edx" and get[3].mnemonic == "cmp"
          and get[-1].mnemonic == "jmp" and field(get[11])[:4] == ("r8", "rcx", 2, 6)
          and field(get[14])[:4] == ("r8", "rcx", 2, 4), "Steam checker")
    return target, dest(get[-1]), dest(get[3])


def rip_loads(pe, table):
    """Prefilter possible x64 RIP-relative MOVs, never accept by byte location alone."""
    for section in pe.sections:
        if not section["exec"]:
            continue
        buf = code(pe, section["va"], section["file_size"])
        for m in re.finditer(rb"[\x48-\x4f]\x8b[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]", buf):
            off = m.start()
            addr = section["va"] + off
            if off+7 <= len(buf) and addr+7 + struct.unpack_from("<i", buf, off+3)[0] == table:
                yield addr


def steam_predicates(pe, md, table, search, limit):
    fixed, bodies = {}, {}
    for va in rip_loads(pe, table):
        if va % 16 == 0 and code(pe, va-1, 1) == b"\xcc":
            if va == pe.exports["DLL_CardCheckName"]:
                continue
            seq = list(md.disasm(code(pe, va, 68), va))
            if reg(seq[0]) == "rdx":
                n = fixed_shape(seq[:15], table, search, limit)
                check(n not in fixed, f"Duplicate specialization {n}")
                fixed[n] = Body(va, seq[14].address + seq[14].size - va, "named-literal", n)
            elif reg(seq[0]) == "r9":
                check(reg(seq[2]) == "edx" and dest(seq[2]) == limit and
                      [field(i)[:4] for i in seq if i.mnemonic == "movsx"] ==
                      [("r9", None, 1, 0), ("r9", "rdx", 2, 6), ("r9", "rdx", 2, 4)]
                      and seq[-3].mnemonic == "jmp" and dest(seq[-3]) == search
                      and ops(seq[-2:]) == ("xor", "ret"), "Dynamic name check")
                check("CARD_CheckName" not in bodies, "Ambiguous dynamic checker")
                bodies["CARD_CheckName"] = Body(va, 68, "dynamic-name")
        elif pe.unwind.get(va-17) == 97:
            guard = decode(md, pe, va-17, 97)
            if (guard[8].mnemonic != "cmp" or guard[8].operands[-1].type != 2
                    or dest(guard[8]) != 31):
                continue
            check(guard[3].mnemonic == "call" and guard[5].mnemonic == "je"
                  and dest(guard[5]) == guard[-4].address and
                  [field(i)[3] for i in guard if i.mnemonic == "movsx"] == [0, 130, 128]
                  and [dest(i) for i in guard if i.mnemonic == "call"][1:] == [search],
                  "Monster-gated specialization")
            check(GUARD not in bodies, "Duplicate conditional predicate")
            bodies[GUARD] = Body(va-17, 97, "monster-gated-name", 31)
            bodies["CARD_IsMonster"] = Body(dest(guard[3]), 88, "kind-exclusion")
    check(GUARD in bodies and "CARD_CheckName" in bodies, "Missing anchor")
    return fixed, bodies


def dispatch(seq, key, got=None):
    """Interpret just the signed selector tree. Resolve every result via the GOT or RIP."""
    by_va = {i.address: i for i in seq}
    addr = seq[0].address
    result = diff = None
    for _ in seq:
        i = by_va[addr]
        addr += i.size
        op = i.mnemonic
        if op in ("cmp", "sub"):
            check(reg(i) == ("w0" if got is not None else "ecx"), "Selector input")
            diff = key - dest(i)
            if op == "sub":
                key = diff
        elif op == "lea":
            check(reg(i) == "rax", "Selector output")
            result = rip(i)
        elif op == "adrp":
            check(reg(i) == "x0", "Selector GOT page")
            result = dest(i)
        elif op == "ldr":
            check(reg(i) == "x0" and i.reg_name(i.operands[1].mem.base) == "x0", "Selector GOT")
            result = got[result + i.operands[1].mem.disp]
        elif op in ("mov", "xor"):
            check((reg(i), reg(i, 1)) == (("x0", "xzr") if op == "mov" else ("eax", "eax")),
                  "Selector fallback")
            result = 0
        elif op == "ret":
            check(result is not None, "Uninitialized result")
            return result
        else:
            check(diff is not None, "Selector flags")
            if {"je": diff == 0, "jne": diff != 0, "jg": diff > 0, "b.eq": diff == 0,
                    "b.ne": diff != 0, "b.gt": diff > 0, "b.le": diff <= 0}[op]:
                addr = dest(i)
    raise ValueError("Selector cycle")


def arm_helpers(cn, md, targets, literals, duel):
    for name, length, last in (("CARD_BinarySearch", 76, "cset"),
                               ("CARD_BinarySearchTable", 80, "csel")):
        seq = decode(md, cn, targets[name], length)
        check(ops(seq).count("ldrh") == 2 and ops(seq).count("b.lt") == 2
              and ops(seq[4:6]) == ("add", "asr") and ops(seq[-3:]) == ("cmp", last, "ret")
              and any(i.mnemonic == "b.lt" and dest(i) == seq[4].address for i in seq), name)
        if last == "csel":
            check([i.mnemonic for i in seq if i.mnemonic.startswith("sm") and reg(i, 2) == "w3"]
                  == ["smull", "smaddl"], name)
    section = next(s for s in cn.sections if s["name"] == ".rela.dyn")
    got = {slot: addend for slot, typ, addend in struct.iter_unpack(
        "<QQq", cn.span(section["offset"], section["file_size"])) if typ == 1027}

    def resolve(page, read):
        check(page.mnemonic == "adrp" and read.mnemonic == "ldr"
              and reg(page) == reg(read) == read.reg_name(read.operands[1].mem.base), "GOT load")
        return got[dest(page) + read.operands[1].mem.disp]

    selector = decode(md, cn, targets[GET], 252)
    expected = {n: targets[name] for n, name in duel.items()}
    for n in range(-1, max(literals)+2):
        check(dispatch(selector, n, got) == expected.get(n, 0), "CN selector")
    seq = decode(md, cn, targets[CHANGE], 308)
    pairs = []
    for j in range(0, 40, 4):
        check(ops(seq[j+2:j+4]) == ("cmp", "b.eq"), "CN input pointer")
        k = (dest(seq[j+3]) - targets[CHANGE]) // 4
        check(k >= 47 and seq[k+2].mnemonic == "ret", "CN return pointer")
        pairs.append((resolve(seq[j], seq[j+1]), resolve(seq[k], seq[k+1])))
    check(ops(seq[44:47]) == ("cmp", "csel", "ret"), "CN last pair")
    pairs.append((resolve(seq[40], seq[42]), resolve(seq[41], seq[43])))
    check(dict(pairs) == {targets[literals[n]]: out for n, out in expected.items()}, "CN pair set")


def steam_helpers(pe, md, bodies, search):
    for name, va, length, last in (("CARD_BinarySearch", search, 95, "sete"),
                                   ("CARD_BinarySearchTable", search+96, 107, "cmove")):
        seq = decode(md, pe, va, length)
        check(pe.unwind[va] == length and ops(seq).count("sar") == 1
              and ops(seq).count("cmovge") == 2 and last in ops(seq)
              and [field(i)[-1] for i in seq if i.mnemonic == "movzx"] == [2, 2]
              and any(i.mnemonic == "jl" and dest(i) == seq[ops(seq).index("sar")-1].address
                      for i in seq) and [reg(i, 1) for i in seq if i.mnemonic == "imul"]
              == (["r9d", "r9d"] if last == "cmove" else []), name)
        bodies[name] = Body(va, length, "strided-word-search" if last == "cmove" else "word-search")

    def globals_read(seq):
        return {rip(i) for i in seq if i.mnemonic in ("mov", "cmp") and
                i.operands[-1].type == 3 and field(i)[0] == "rip"}

    kind = decode(md, pe, pe.exports["DLL_CardGetKind"], 68)
    pointers = globals_read(kind)
    check(len(pointers) == 4 and dest(kind[-2]) == 63, "Card kind export")
    va = bodies["CARD_IsMonster"].va
    seq = decode(md, pe, va, bodies["CARD_IsMonster"].size)
    check(globals_read(seq) == pointers and ops(seq[:2]) == ("test", "je")
          and dest(seq[1]) == dest(seq[21]) == seq[-2].address and dest(seq[17]) == 63
          and field(seq[16])[-3:] == (8, 2, 2) and field(seq[18])[:4] == ("rcx", "rcx", 2, 0)
          and seq[20].operands[0].mem.scale == 4 and dest(seq[20]) == 0, "Kind exclusion")
    table = rip(seq[19])
    check([k for k in range(KIND_COUNT) if pe.unpack("H", pe.offset(table+12*k, 2))[0] == 0]
          == [13, 14], "Monster kind flags")
    for name, start, value in (("CARD_IsMagic", va+96, 13), ("CARD_IsTrap", va+176, 14)):
        seq = decode(md, pe, start, 67)
        check(globals_read(seq) == pointers and ops(seq[-4:]) == ("and", "cmp", "sete", "ret")
              and field(seq[-5])[-3:] == (8, 0, 4)
              and dest(seq[-4]) == 63 << 16 and dest(seq[-3]) == value << 16, name)
        bodies[name] = Body(start, 67, "kind-equality", test=f"equals_{value}")


def edges(pe, wanted, *, lea_only=False):
    """Cheap target prefilter for references. Each selected site still needs validation."""
    refs = defaultdict(list)
    if not lea_only:
        for slot, width in pe.relocations:
            if width == 8:
                target = pe.unpack("Q", pe.offset(slot, 8))[0]
                if target in wanted:
                    refs[target].append(("relocation", slot))
    for section in pe.sections:
        if not section["exec"]:
            continue
        buf = code(pe, section["va"], section["file_size"])
        for hit in re.finditer(rb"[\x48-\x4f]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]", buf):
            i = hit.start()
            if i+7 <= len(buf):
                va = section["va"] + i
                target = va + 7 + struct.unpack_from("<i", buf, i+3)[0]
                if target in wanted:
                    refs[target].append(("lea", va))
        if lea_only:
            continue
        for hit in re.finditer(rb"[\xe8\xe9]", buf):
            i = hit.start()
            if i+5 <= len(buf):
                va = section["va"] + i
                target = va + 5 + struct.unpack_from("<i", buf, i+1)[0]
                if target in wanted:
                    refs[target].append(("call" if buf[i] == 232 else "jmp", va))
    return refs


def steam_dispatch(pe, md, fixed, bodies, duel, table, search, limit):
    first = fixed[min(duel)].va
    starts = [v for _, v in edges(pe, {first}, lea_only=True)[first]
              if v % 16 == 0 and code(pe, v-1, 1) == b"\xcc"]
    check(len(starts) == 1, "Ambiguous change dispatcher")
    va = starts[0]
    seq = decode(md, pe, va, 224)
    pairs = {}
    for j in range(0, 50, 5):
        check(ops(seq[j:j+5]) == ("lea", "cmp", "jne", "lea", "ret")
              and reg(seq[j]) == reg(seq[j+1], 1) == reg(seq[j+3]) == "rax"
              and reg(seq[j+1]) == "rcx" and dest(seq[j+2]) == seq[j+5].address,
              "Change dispatcher pair")
        pairs[rip(seq[j])] = rip(seq[j+3])
    check(ops(seq[50:]) == ("xor", "lea", "cmp", "lea", "cmove", "ret")
          and reg(seq[51]) == reg(seq[52], 1) == "rdx" and reg(seq[52]) == "rcx"
          and reg(seq[53]) == reg(seq[54], 1) == "r8", "Final dispatcher pair")
    pairs[rip(seq[51])] = rip(seq[53])
    check(set(pairs) == {fixed[n].va for n in duel} and len(set(pairs.values())) == len(duel),
          "Dispatcher pairing")
    expected = {n: pairs[fixed[n].va] for n in duel}
    selector = decode(md, pe, va-160, 157)
    for n in range(-1, limit+1):
        check(dispatch(selector, n) == expected.get(n, 0), "Steam selector")
    bodies[GET] = Body(va-160, 157, "index-dispatch")
    bodies[CHANGE] = Body(va, 224, "pointer-dispatch")
    defaults = set()
    for n, start in expected.items():
        wrapper = decode(md, pe, start, pe.unwind[start])
        hits = [j for j, i in enumerate(wrapper) if i.mnemonic == "mov" and
                i.operands[-1].type == 3 and field(i)[0] == "rip" and rip(i) == table]
        check(len(hits) == 1, "Missing wrapper lookup")
        j = hits[0]
        check(wrapper[j-1].mnemonic == "call" and wrapper[j+3].mnemonic == "cmp"
              and reg(wrapper[j+3]) == "ecx" and dest(wrapper[j+3]) == n and
              [field(i) for i in wrapper[j:] if i.mnemonic == "movsx"] ==
              [("rdx", None, 1, d, 2) for d in (0, 4*n+6, 4*n+4)]
              and any(i.mnemonic in ("call", "jmp") and i.operands[0].type == 2
                      and dest(i) == search for i in wrapper[j:]), duel[n])
        defaults.add(dest(wrapper[j-1]))
        bodies[duel[n]] = Body(start, pe.unwind[start], "duel-conditional-name", n)
    check(len(defaults) == 1, "Inconsistent name getter")
    start = defaults.pop()
    clear, jump = decode(md, pe, start, 8)
    check(ops([clear, jump]) == ("xor", "jmp") and reg(clear) == reg(clear, 1) == "r8d",
          "Default name ID")
    impl = dest(jump)
    seq = decode(md, pe, impl, pe.unwind[impl])
    strides = Counter(dest(i) for i in seq if i.mnemonic == "imul" and i.operands[-1].type == 2)
    check(strides[5076] >= 3 and strides[28] >= 3, "Card name layout")
    bodies[ID1] = Body(start, 8, "default-name-id")
    bodies[ID2] = Body(impl, pe.unwind[impl], "name-id-implementation")


def witnesses(pe, md, bodies):
    """Find one relocation or exact transfer decoded from a known function entry."""
    entries = {b.va: b.size for b in bodies.values()}
    check(len(entries) == len(bodies), "Two names at one start")
    refs = edges(pe, entries)
    starts = sorted(pe.unwind)
    known = {**pe.unwind, **entries}
    bounds = sorted(known)
    cache = {}

    def trusted(kind, addr):
        if kind == "relocation":
            return True
        base = bounds[bisect.bisect_right(bounds, addr)-1]
        if not base <= addr < base + known[base]:
            return False
        if base not in cache:
            cache[base] = {v: (mn, n) for v, n, mn, _ in
                           md.disasm_lite(code(pe, base, known[base]), base)}
        return cache[base].get(addr) == (kind, 7 if kind == "lea" else 5)

    result = {}
    for name, body in bodies.items():
        va = body.va
        j = bisect.bisect_right(starts, va)
        if va in pe.unwind:
            check(pe.unwind[va] == body.size, f"Unwind mismatch {name}")
        else:
            check(va % 16 == 0 and code(pe, va-1, 1) == b"\xcc", f"Leaf boundary {name}")
            check((not j or starts[j-1]+pe.unwind[starts[j-1]] <= va)
                  and (j >= len(starts) or starts[j] >= va+body.size), f"Embedded label {name}")
        for kind, addr in refs[va]:
            if trusted(kind, addr):
                result[name] = (kind, addr)
                break
    return result


# Shared 12-byte rows end before the first differing CN/Steam record.
# The six-bit kind property alone does not establish a 64-row table.
KIND_COUNT = 57
KIND_NAMES = {"CARD_IsThis"+key for key in (
    "NormalMonster", "EffectiveMonster", "FusionMonster", "SyncMonster", "DarkSyncMonster",
    "XyzMonster", "ExtraMonster", "RitualMonster", "Token", "ToonMonster", "SpiritMonster",
    "DualMonster", "TunerMonster", "LinkMonster", "MaxMonster", "PendMonster")}


def arm_kind_masks(cn, md, targets, lengths):
    """Recover the set of kinds accepted by each independent ARM predicate."""
    masks = {}
    kind_table = None
    for name in sorted(KIND_NAMES):
        body = decode(md, cn, targets[name], lengths[name])
        check(ops(body[:3]) == ("stp", "mov", "bl") and dest(body[2]) == targets["CARD_GetKind"]
              and ops(body[-2:]) == ("ldp", "ret"), name)
        seq = body[3:-2]
        if seq[-1].mnemonic == "and":
            check(ops(seq[-2:]) == ("lsr", "and") and reg(seq[-2], 2) == "x0"
                  and reg(seq[-2]) == reg(seq[-2], 1) == reg(seq[0]) == "x8"
                  and reg(seq[-1], 1) == "w8" and dest(seq[-1]) == 1
                  and seq[0].mnemonic == "mov", name)
            value = dest(seq[0])
            for i in seq[1:-2]:
                check(i.mnemonic == "movk" and reg(i) == "x8", name)
                shift = i.operands[1].shift.value
                value = (value & ~(65535 << shift)) | (dest(i) << shift)
            mask = {k for k in range(KIND_COUNT) if value & (1 << k)}
        else:
            check(seq[-1].mnemonic == "cset" and seq[-1].cc == 1, name)
            if ops(seq) == ("cmp", "cset") and reg(seq[0]) == "w0":
                mask = {dest(seq[0])}
            elif ops(seq) == ("and", "cmp", "cset"):
                check(reg(seq[0], 1) == "w0" and reg(seq[0]) == reg(seq[1]), name)
                mask = {k for k in range(KIND_COUNT) if k & dest(seq[0]) == dest(seq[1])}
            elif ops(seq) == ("mov", "cmp", "ccmp", "cset"):
                check(reg(seq[1]) == reg(seq[2]) == "w0" and reg(seq[0]) == reg(seq[2], 1)
                      and dest(seq[2]) == 4 and seq[2].cc == 2, name)
                mask = {dest(seq[0]), dest(seq[1])}
            else:
                check(ops(seq) == ("mov", "adrp", "add", "smull", "ldrh", "cmp", "cset")
                      and reg(seq[3], 1) == "w0" and dest(seq[0]) == 12, name)
                kind_table = dest(seq[1]) + dest(seq[2])
                mask = {k for k in range(KIND_COUNT)
                        if cn.unpack("H", cn.offset(kind_table+12*k, 2))[0] == dest(seq[5])}
        check(mask and frozenset(mask) not in masks, f"Ambiguous kind predicate {name}")
        masks[frozenset(mask)] = name
    check(kind_table is not None, "Missing kind table")
    return masks, cn.span(cn.offset(kind_table, 12*KIND_COUNT), 12*KIND_COUNT)


def kind_mask(data, offset, op, threshold):
    """Signed 16-bit field comparison for each of the common kind records."""
    check(offset in range(0, 12, 2) and len(data) == KIND_COUNT*12, "Invalid kind field")
    accepted = set()
    for k in range(KIND_COUNT):
        value = struct.unpack_from("<h", data, offset+12*k)[0]
        if {"sete": value == threshold, "setge": value >= threshold, "setg": value > threshold}[op]:
            accepted.add(k)
    return frozenset(accepted)


def steam_kind_masks(pe, md, bodies, masks, data):
    monster = bodies["CARD_IsMonster"]
    base = rip(decode(md, pe, monster.va, monster.size)[19]) - 4
    check(pe.span(pe.offset(base, len(data)), len(data)) == data, "Card kind layout mismatch")
    sites = edges(pe, {base+j for j in range(0, 12, 2)}, lea_only=True)
    reference = decode(md, pe, bodies["CARD_IsMagic"].va, 67)
    found = {}
    for address, refs in sites.items():
        for _, va in refs:
            start = va-60
            if start % 16 or code(pe, start-1, 1) != b"\xcc":
                continue
            seq = list(md.disasm(code(pe, start, 76), start, count=20))
            if (ops(seq[:13]) != ops(reference[:13]) or ops(seq[13:18]) !=
                    ("movzx", "and", "lea", "lea", "cmp") or seq[-1].mnemonic != "ret"):
                continue
            check(all(rip(seq[j]) == rip(reference[j]) for j in (0, 6, 10, 12))
                  and field(seq[13]) == ("rcx", "rdx", 8, 2, 2) and dest(seq[14]) == 63
                  and field(seq[15])[:4] == ("rdx", "rdx", 2, 0) and rip(seq[16]) == address,
                  "Kind extraction")
            cmp, op = seq[17], seq[18].mnemonic
            operand = cmp.operands[0]
            check(operand.size == 2 and cmp.reg_name(operand.mem.base) == "rdx"
                  and cmp.reg_name(operand.mem.index) == "rcx" and operand.mem.scale == 4
                  and operand.mem.disp == 0, "Kind field")
            if op == "setg" and reg(cmp, 1) == "ax":
                check(reg(seq[1]) == reg(seq[1], 1) == "eax", "Zero kind comparison")
                threshold = 0
            elif op in ("sete", "setge") and cmp.operands[1].type == 2:
                threshold = dest(cmp)
            else:
                continue
            mask = kind_mask(data, address-base, op, threshold)
            if mask in masks:
                name = masks[mask]
                check(name not in found, f"Ambiguous Steam kind {name}")
                test = f"field_{address-base}_{op[3:]}_{threshold}"
                found[name] = Body(start, seq[-1].address+seq[-1].size-start, "kind-truth-table", test=test)
    check(set(found) == KIND_NAMES, f"Missing kinds {KIND_NAMES-set(found)}")
    bodies.update(found)


def analyze(pe, md, literals, duel, kinds):
    table, search, limit = steam_anchors(pe, md)
    fixed, bodies = steam_predicates(pe, md, table, search, limit)
    steam_helpers(pe, md, bodies, search)
    steam_kind_masks(pe, md, bodies, *kinds)
    steam_dispatch(pe, md, fixed, bodies, duel, table, search, limit)
    bodies.update({literals[n]: body for n, body in fixed.items() if n in literals})
    return bodies, fixed, dict(tableRVA=hex(table-pe.base), binarySearchRVA=hex(search-pe.base),
                               upperExclusive=limit, fixedBodies=len(fixed), identified=len(bodies))


def write_csv(name, rows):
    with (OUT/name).open("w", encoding="utf-8", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=rows[0], lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def main():
    import capstone

    sys.path.insert(0, str(ROOT))
    config = json.loads((ROOT / "config/targets.json").read_text(encoding="utf-8"))["targets"]
    pins = {
        STEAM: "08a49181719b3596b819a22644338b0fcb364ad940ea9d8a2aaaff84b040ee1a",
        CN: "b3a348dbf1e2be1bbbd243bbf1dcf4287abf611688c831e86a5bbf75ca501621",
        "steam-current": "66193d0d12f5fb5ef2fb9f5df1dfd6defae1432c9336ce6880e44190f7eb1ca7",
        "steam-previous": "c42d35d34ceb543b159c9b8c3d4e9a55243a5898d75a09efc0bf7d73b3cb5b26",
    }
    check(all(config[k]["sha256"] == value for k, value in pins.items()), "Target changed")
    arm = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    x64 = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    arm.detail = x64.detail = True
    cn = load(config, CN)
    targets, callbacks, literals, duel, lengths, hashes = extract_arm(cn, arm)
    arm_helpers(cn, arm, targets, literals, duel)
    kinds = arm_kind_masks(cn, arm, targets, lengths)
    stats, history = {}, {}
    for label in ("steam-current", "steam-previous"):
        old = load(config, label)
        other, historical_fixed, stats[label] = analyze(old, x64, literals, duel, kinds)
        history[label] = {name: hex(b.va-old.base) for name, b in other.items()}
        history[label].update({n: hex(b.va-old.base) for n, b in historical_fixed.items()
                               if n not in literals})
    active = load(config, STEAM)
    bodies, fixed, stats[STEAM] = analyze(active, x64, literals, duel, kinds)
    extra = sorted(fixed.keys() - literals.keys())
    all_bodies = {**bodies, **{n: fixed[n] for n in extra}}
    refs = witnesses(active, x64, all_bodies)
    check(refs.keys() == all_bodies.keys(), f"Missing incoming edges {set(all_bodies)-set(refs)}")
    check(len({targets[name] for name in bodies}) == len(bodies), "CN address collision")

    def evidence(key):
        body = all_bodies[key]
        kind, addr = refs[key]
        return dict(steamRVA=hex(body.va-active.base), nameId=body.index, rule=body.rule, steamTest=body.test,
                    confidence="verified-structure", steamBytes=body.size,
                    steamSha256=digest(code(active, body.va, body.size)),
                    incomingKind=kind, incomingSiteRVA=hex(addr-active.base),
                    steamCurrentRVA=history["steam-current"].get(key, ""),
                    steamPreviousRVA=history["steam-previous"].get(key, ""))

    rows = [dict(steamRVA=hex(b.va-active.base), cnVA=hex(targets[name]), name=name,
                 cnCallbackVA=hex(callbacks[name]), cnBytes=lengths[name], cnSha256=hashes[name])
            | evidence(name) for name, b in sorted(bodies.items(), key=lambda item: item[1].va)]
    absent = sorted(literals.keys() - fixed.keys())
    omissions = [dict(nameId=n, steamRVA=hex(fixed[n].va-active.base), cnVA="", name="",
                      reason="no-cn-literal") for n in extra]
    omissions.extend(dict(nameId=n, steamRVA="", name=literals[n], cnVA=hex(targets[literals[n]]),
                          reason="no-steam-literal") for n in absent)
    summary = dict(steamTarget=STEAM, cnTarget=CN, sha256=pins, bindingSha256=BINDING_SHA,
                   recoveredSha256=RECOVERED, capstone=capstone.__version__,
                   mappings=len(rows), builds=stats, commonKindRows=KIND_COUNT,
                   kindTableSha256=digest(kinds[1]),
                   cnLiterals=len(literals), steamOnlyIds=extra, cnOnlyLiteralCount=len(absent),
                   rules=Counter(row["rule"] for row in rows),
                   incoming=Counter(row["incomingKind"] for row in rows),
                   historicalOverlap={k: len(v.keys() & bodies.keys()) for k, v in history.items()},
                   scope="Inferred structural counterparts only. No binary or source match credit.")
    OUT.mkdir(exist_ok=True, parents=True)
    write_csv("Mappings.csv", rows)
    write_csv("SteamOnly.csv", [evidence(n) for n in extra])
    write_csv("Unmapped.csv", omissions)
    report = json.dumps(summary, indent=2, sort_keys=True) + "\n"
    (OUT / "Summary.json").write_bytes(report.encode("utf-8"))
    print(report, end="")


if __name__ == "__main__":
    main()
