"""Static CN host correspondences for the pinned Steam and New64 binaries.

Run from Decomp with python Tools/Native/cn_calls.py (Capstone 5.0.7).
Everything written is private research. Even a verified correspondence is
neither an original Steam symbol nor evidence of a compiler match.
"""
from __future__ import annotations

import csv
import hashlib
import io
import json
from collections import Counter, defaultdict
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT.parent))
from Decomp.Tools.Matching.build_and_match import Image
from Decomp.Tools.Native.NativeCardRecords import load_image

NEW64 = ROOT.parent / "Compare/Work/CNRecovery/native/New64"
BOUNDARIES = ROOT / "Work/CNMapping/Boundaries.json"
ARCHIVE = ROOT / "Evidence/CardResearch/2026-12-16-steam-27397970/Native3/Boundaries.json"
OUTPUT = ROOT / "Work/CNMapping/calls"
HASHES = {
    "steam-27397970": "08a49181719b3596b819a22644338b0fcb364ad940ea9d8a2aaaff84b040ee1a",
    "cn-arm64-10.10.1032": "b3a348dbf1e2be1bbbd243bbf1dcf4287abf611688c831e86a5bbf75ca501621",
    "Boundaries.json": "c290986ef45bcb41e26766e237c7a322aac056c44ef5c3c25fbecbef28aab582",
    "Hosts.csv": "7af72a3d935bd4c47e2ce62d6d36aca5440f4ef53bf95888563addfb8803dd7c",
    "Frames.csv": "aba89c9dd7119138aa8e4bbe4390b228fe0d85b413ea6168be4592b844478a01",
}


def require(test, message):
    if not test:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def checked(path):
    data = path.read_bytes()
    require(digest(data) == HASHES[path.name], f"Unexpected evidence digest for {path.name}")
    return data.decode("utf-8-sig")


def target(config, key):
    spec = config[key]
    data, image, _, relocs = load_image(ROOT.parent / spec["path"])
    require(len(data) == spec["bytes"] and digest(data) == spec["sha256"] == HASHES[key],
            f"Wrong target for {key}")
    return image, {k: v["value"] for k, v in relocs.items()}


def section(image, name):
    return next(s for s in image.sections if s["name"] == name)


def within_text(image, start, size):
    text = section(image, ".text")
    return (text["address"] <= start + image.base < start + image.base + size
            <= text["address"] + min(text["size"], text.get("fileSize", text["size"])))


def boundaries(x, y):
    # Never fall back after a checksum failure on a fresh inventory.
    path = BOUNDARIES if BOUNDARIES.exists() else ARCHIVE
    steam = {int(k, 0): v for k, v in json.loads(checked(path)).items()}
    for entry, ranges in steam.items():
        require(ranges[0][0] == entry and all(within_text(x, a, n) for a, n in ranges),
                f"Bad Steam function at {entry:#x}")
    cn = {}
    require(section(y, ".text")["address"] == section(y, ".text")["offset"], "CN offset mismatch")
    for row in csv.DictReader(io.StringIO(checked(NEW64 / "Frames.csv"))):
        a, n = int(row["startVA"], 0), int(row["byteCount"])
        require(a not in cn and a % 4 == n % 4 == 0 and within_text(y, a, n)
                and digest(y.data[a:a+n]) == row["sha256"], f"Bad CN extent at {a:#x}")
        cn[a] = n
    return steam, cn


def branch_target(word, pc):
    # A64 B / BL share a signed 26-bit PC-relative displacement.
    if word & 0x7C000000 == 0x14000000:
        return pc + (((word & 0x3FFFFFF) ^ 0x2000000) - 0x2000000) * 4
    return None


def host_names(y, frames, relocs):
    names = {}
    for row in csv.DictReader(io.StringIO(checked(NEW64 / "Hosts.csv"))):
        if not row["targetFdeBytes"]:
            continue
        name = row["name"].encode() + b"\0"
        offset, callback = int(row["nameFileOffset"]), int(row["callbackVA"])
        pc, dest = int(row["callSiteVA"], 0), int(row["targetVA"], 0)
        word = struct.unpack_from("<I", y.data, pc)[0]
        require(y.data[offset:offset+len(name)] == name
                and relocs.get(int(row["pointerSlotVA"])) == callback
                and callback <= pc < callback + frames[callback] and pc % 4 == 0
                and word >> 31 and branch_target(word, pc) == dest
                and frames[dest] == int(row["targetFdeBytes"]) and dest not in names,
                f"Unverified CN callback for {row['name']}")
        names[dest] = row
    return names


def steam_code(image, decoder, start, length):
    offset = image.file_offset(image.base + start)
    return list(decoder.disasm_lite(image.data[offset:offset+length], start))


def steam_edges(steam, image, decoder):
    graph = defaultdict(list)
    partial = 0
    for entry, ranges in steam.items():
        for start, n in ranges:
            code = steam_code(image, decoder, start, n)
            if not code or code[-1][0] + code[-1][1] != start + n:
                partial += 1
                continue
            for pc, size, op, args in code:
                if op in ("jmp", "call") and args.startswith("0x"):
                    dest = int(args, 16)
                elif op == "lea" and "[rip " in args and args.endswith("]"):
                    delta = args.split("[rip ", 1)[1][:-1].replace(" ", "")
                    if not delta.startswith(("+0x", "-0x")):
                        continue
                    dest = pc + size + int(delta, 16)
                else:
                    continue
                if dest != entry and dest in steam:
                    graph[entry].append((pc, "address" if op == "lea" else "call", dest))
    return graph, partial


def cn_edges(cn, data, relocs):
    # Restrict materialized pointers to adjacent ADRP and a same-base
    # unsigned 64-bit load from a relocation, or an unshifted ADD immediate.
    graph = defaultdict(list)
    for entry, n in cn.items():
        page = None
        for i, (word,) in enumerate(struct.iter_unpack("<I", memoryview(data)[entry:entry+n])):
            pc = entry + 4*i
            dest = branch_target(word, pc)
            if dest != entry and dest in cn:
                graph[entry].append((pc, "call", dest))
            if page is not None and (word >> 5) & 31 == register:
                imm = (word >> 10) & 4095
                op = word >> 22
                addr = relocs.get(page + imm*8) if op == 0x3E5 else page + imm if op == 0x244 else None
                if addr != entry and addr in cn:
                    graph[entry].append((pc, "address", addr))
            page = None
            if word & 0x9F000000 == 0x90000000 and word & 31 != 31:
                arg = ((word >> 5 & 0x7FFFF) << 2) | ((word >> 29) & 3)
                page = (pc & ~4095) + (((arg ^ 0x100000) - 0x100000) << 12)
                register = word & 31
    return graph


def export_tail(xcode, ycode):
    """Direct tail, or constant assignments to the same ABI argument slots."""
    if len(xcode) != len(ycode) or len(xcode) not in (1, 2, 3):
        return None
    if xcode[-1][2] != "jmp" or ycode[-1][2] != "b":
        return None
    if not xcode[-1][3].startswith("0x") or not ycode[-1][3].startswith("#0x"):
        return None
    assignments = None
    if len(xcode) == 2:
        if xcode[0][2:] == ("xor", "edx, edx") and ycode[0][2:] == ("mov", "w1, wzr"):
            assignments = "arg2=0"
        elif (xcode[0][2] == ycode[0][2] == "mov" and xcode[0][3].startswith("edx, 0x")
              and ycode[0][3].startswith("w1, #0x")):
            literal = int(xcode[0][3][5:], 16)
            if int(ycode[0][3][5:], 16) != literal:
                return None
            assignments = f"arg2={literal}"
        else:
            return None
    if len(xcode) == 3:
        # A 32-bit x64 zeroing write also clears the upper half.
        if not (xcode[0][2:] == ("xor", "r9d, r9d") and xcode[1][2:] == ("mov", "r8d, 1")
                and ycode[0][2:] == ("mov", "w2, #1") and ycode[1][2:] == ("mov", "x3, xzr")):
            return None
        assignments = "arg3=1,arg4=0"
    return int(xcode[-1][3], 16), int(ycode[-1][3][1:], 16), assignments


def exports(x, y, steam, cn, dx, dy):
    xe, ye = Image(x.data).exports, Image(y.data).exports
    roots, tails = {}, defaultdict(list)
    for name in sorted(xe.keys() & ye.keys()):
        u, v = xe[name] - x.base, ye[name]
        require(u in steam and v in cn and (u, v) not in roots, "Invalid shared export")
        roots[u, v] = name
        if len(steam[u]) != 1 or cn[v] > 12:
            continue
        xcode = steam_code(x, dx, u, steam[u][0][1])
        ycode = list(dy.disasm_lite(y.data[v:v+cn[v]], v))
        if sum(i[1] for i in xcode) != steam[u][0][1] or len(ycode)*4 != cn[v]:
            continue
        pair = export_tail(xcode, ycode)
        if (len(xcode) == 3 and len(ycode) == 1 and ycode[0][2] == "b"
                and ycode[0][3].startswith("#0x")):
            # CN can retain a separate wrapper around a constant adapter.
            wrapper = int(ycode[0][3][1:], 16)
            if cn.get(wrapper) == 12:
                nested = list(dy.disasm_lite(y.data[wrapper:wrapper+12], wrapper))
                pair = export_tail(xcode, nested)
                name = f"{name}@{wrapper:#x}"
        if pair and pair[0] in steam and pair[1] in cn:
            tails[pair[:2]].append((name, pair[2]))
    return roots, tails


def reciprocal(pairs):
    """Collapse repeat witnesses but discard ALL endpoints of a conflict."""
    xc, yc = Counter(a for a, b in pairs), Counter(b for a, b in pairs)
    return {p: witnesses for p, witnesses in pairs.items() if xc[p[0]] == yc[p[1]] == 1}


def slot_windows(image, relocs, side=14):
    text = section(image, ".text")
    data = section(image, ".rdata" if image.base else ".data.rel.ro")
    size = min(data["size"], data.get("fileSize", data["size"]))
    raw = memoryview(image.data)[data["offset"]:data["offset"]+size//8*8]
    words = [v for (v,) in struct.iter_unpack("<Q", raw)]
    targets = {}
    for slot, value in relocs.items():
        index, tail = divmod(slot - data["address"], 8)
        if tail or not 0 <= index < len(words):
            continue
        if text["address"] <= value < text["address"] + text["size"]:
            words[index] = -1
            targets[index] = (value - image.base, slot - image.base)
        else:
            words[index] = -2
    counts, windows = Counter(words), defaultdict(list)
    for i, target in targets.items():
        if side <= i < len(words) - side:
            key = tuple(words[i-side:i+side+1])
            if len({v for v in key if v > 255 and counts[v] <= 100}) >= 3:
                windows[key].append(target)
    return windows


def common_windows(xw, yw):
    slots = defaultdict(list)
    for w in xw.keys() & yw.keys():
        if len(xw[w]) == len(yw[w]) == 1:
            (a, pa), (b, pb) = xw[w][0], yw[w][0]
            slots[a, b].append((pa, pb))
    return slots


def skills(x, y, xr, yr, steam, cn, dx, dy, tails):
    """Trace both indexed dispatch tables from the same public entry.

    On CN the runtime table is in BSS. Recover the initialized source and
    original row count from its copy loop. The load and store each transfer
    two full vector registers. Never equate a null slot to a function.
    """
    require(("DLL_DuelSkillIsActivatable", None) in tails.get((0xCEB0, 0x3C8220), ()),
            "No shared skill dispatch tail")
    dx.detail = dy.detail = True
    offset = x.file_offset(x.base + 0xCEB0)
    sc = {i.address: i for i in dx.disasm(x.data[offset:offset+steam[0xCEB0][0][1]], 0xCEB0)}
    ac = {i.address: i for entry in (0x3C8220, 0x409B5C)
          for i in dy.disasm(y.data[entry:entry+cn[entry]], entry)}

    def reg(i, n):
        return i.reg_name(i.operands[n].reg)

    def got(page, load):
        a, b = ac[page], ac[load]
        mem = b.operands[1].mem
        require(a.mnemonic == "adrp" and b.mnemonic == "ldr"
                and reg(a, 0) == b.reg_name(mem.base) == reg(b, 0), "Unverified GOT load")
        return yr[a.operands[1].imm + mem.disp]

    base, shift, read = (sc[pc] for pc in (0xCEDA, 0xCEF5, 0xCEF9))
    mem = read.operands[1].mem
    require(base.mnemonic == "lea" and base.reg_name(base.operands[1].mem.base) == "rip"
            and base.address + base.size + base.operands[1].mem.disp == 0
            and shift.mnemonic == "shl" and shift.operands[1].imm == 5
            and read.mnemonic == "mov" and mem.scale == 1
            and {reg(shift, 0), reg(base, 0)} == {read.reg_name(mem.index), read.reg_name(mem.base)},
            "Unexpected Steam skill dispatch")
    steam_base = mem.disp
    runtime = got(0x3C8278, 0x3C827C)
    cn_base = got(0x409C94, 0x409CA4)
    count_address = got(0x409C88, 0x409C8C)
    count = y.unpack("I", y.file_offset(count_address))[0]
    bound, compare, branch = (ac[pc] for pc in (0x409C9C, 0x409CAC, 0x409CB0))
    require(bound.mnemonic == "ldrsw" and bound.reg_name(bound.operands[1].mem.base) == reg(ac[0x409C8C], 0)
            and compare.mnemonic == "cmp" and reg(compare, 1) == reg(bound, 0)
            and branch.mnemonic == "b.ge" and branch.operands[0].imm > 0x409CC4,
            "Unexpected CN skill row limit")
    scale, load, copy, store, step = (ac[pc] for pc in (0x3C8280, 0x3C8284, 0x409CB4, 0x409CBC, 0x409CC4))
    require(runtime == got(0x409C90, 0x409CA0)
            and scale.mnemonic == "lsl" and scale.operands[2].imm == 5
            and load.mnemonic == "ldr" and load.reg_name(load.operands[1].mem.base) == reg(ac[0x3C827C], 0)
            and load.reg_name(load.operands[1].mem.index) == reg(scale, 0)
            and copy.mnemonic == "ldp" and store.mnemonic == "stp"
            and all(reg(copy, i) == reg(store, i) and reg(copy, i).startswith("q") for i in (0, 1))
            and copy.reg_name(copy.operands[2].mem.base) == reg(ac[0x409CA4], 0)
            and store.reg_name(store.operands[2].mem.base) == reg(ac[0x409CA0], 0)
            and store.operands[3].imm == 32 and step.mnemonic == "add"
            and reg(step, 0) == reg(step, 1) == reg(ac[0x409CA4], 0)
            and step.operands[2].imm == 32 and count == 2051, "Unexpected CN skill table")
    dx.detail = dy.detail = False
    pairs, populations = defaultdict(list), Counter()
    for row in range(count):
        for field in range(0, 32, 8):
            pos = row*32 + field
            a = xr.get(x.base + steam_base + pos, x.base) - x.base
            b = yr.get(cn_base + pos)
            populations[("both" if b in cn else "steam") if a in steam else
                        ("cn" if b in cn else "neither")] += 1
            if a in steam and b in cn:
                pairs[a, b].append((row, field))
    return pairs, dict(steamRVA=hex(steam_base), cnVA=hex(cn_base), cnRuntimeVA=hex(runtime),
                       rowCount=count, rowBytes=32, slotCounts=populations)


def predicate(x, y, steam, cn, dx, dy, names, skill_pairs, cg):
    # Both reviewed complete predicates compute
    # (uint32_t)(id - 11189) < 4 || id == 10457. Pin decoded operands,
    # condition codes and both result paths, not just the two literals.
    a, b = 0x288F0, 0x3DF0A8
    require(names[b]["name"] == "SKILL_Is1127" and len(steam[a]) == 1, "Unexpected predicate")
    xcode = steam_code(x, dx, a, steam[a][0][1])
    ycode = list(dy.disasm_lite(y.data[b:b+cn[b]], b))
    for code, expected in (
        (xcode, "98d35e2418685905338a1fa54206c24da0913d5b4a8ef9d13c642a739462e143"),
        (ycode, "c67b5a08e4f6b99786669bd754a3ddf2e072ffc0a8f6d450a7c40642132ebbb6"),
    ):
        require(digest(repr([(m, op) for _, _, m, op in code]).encode()) == expected,
                "Unexpected predicate semantics or decoder version")
    evidence = []
    for u, v, site, other, slot in (
        (0x1F3B20, 0x3B6824, 0x1F3B7E, 0x3B68A0, (1129, 0)),
        (0x53940, 0x434B80, 0x53BE7, 0x434D14, (1130, 8)),
    ):
        # Second owner contains an inline table later in the chunk.
        # Require a full decode up to and including each reference only.
        require(slot in skill_pairs.get((u, v), ()) and (other, "address", b) in cg[v],
                "Missing skill owner")
        refs = [i for i in steam_code(x, dx, u, steam[u][0][1]) if i[0] == site]
        require(refs and refs[0][2] == "lea" and "[rip - " in refs[0][3]
                and site + refs[0][1] - int(refs[0][3].split(" - ")[1][:-1], 16) == a,
                "Missing predicate reference")
        evidence.append((site, other))
    return (a, b), evidence


def graph_pairs(anchors, sg, cg):
    """Single pass. Never feed an inferred link back into the anchor set.

    Each origin counts once even if it takes the address and calls the same
    target repeatedly. Score all rivals (including occupied destinations)
    before filtering by margin or excluding already anchored functions.
    """
    left, right, shared = defaultdict(set), defaultdict(set), defaultdict(set)
    for u, v in anchors.items():
        xs, ys = defaultdict(set), defaultdict(set)
        for _, kind, a in sg.get(u, ()):
            xs[kind].add(a)
            left[a].add(u)
        for _, kind, b in cg.get(v, ()):
            ys[kind].add(b)
            right[b].add(u)
        for kind in xs.keys() & ys.keys():
            for a in xs[kind]:
                for b in ys[kind]:
                    shared[a, b].add(u)
    best_x, best_y = defaultdict(list), defaultdict(list)
    for (a, b), origins in shared.items():
        dice = 2 * len(origins) / (len(left[a]) + len(right[b]))
        best_x[a].append((dice, b))
        best_y[b].append((dice, a))
    for rivals in (best_x, best_y):
        for options in rivals.values():
            options.append((0.0, None))
            options.sort(reverse=True)
    occupied = set(anchors.values())
    for a, xs in best_x.items():
        score, b = xs[0]
        ys = best_y[b]
        if a in anchors or b in occupied or ys[0][1] != a:
            continue
        runner = max(xs[1][0], ys[1][0])
        owners = shared[a, b]
        gap = score - runner
        if len(owners) < 2 or gap < 0.1 or score < 0.45:
            continue
        yield (a, b), dict(commonOwners=len(owners), steamOwners=len(left[a]),
                                 cnOwners=len(right[b]), dice=round(score, 6), runner=round(runner, 6),
                                 witnesses=" ".join(f"{u:#x}/{anchors[u]:#x}" for u in sorted(owners)))


def write_csv(name, fields, rows):
    path = OUTPUT / name
    with path.open("w", newline="", encoding="utf-8") as f:
        writer = csv.DictWriter(f, fieldnames=fields, lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)
    return digest(path.read_bytes())


def main():
    import capstone

    targets = json.loads((ROOT / "config/targets.json").read_text())["targets"]
    x, xr = target(targets, "steam-27397970")
    y, yr = target(targets, "cn-arm64-10.10.1032")
    steam, cn = boundaries(x, y)
    names = host_names(y, cn, yr)
    dx = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    dy = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    roots, tails = exports(x, y, steam, cn, dx, dy)
    slots, table = skills(x, y, xr, yr, steam, cn, dx, dy, tails)
    windows = common_windows(slot_windows(x, xr), slot_windows(y, yr))
    cg = cn_edges(cn, y.data, yr)
    sg, partial = steam_edges(steam, x, dx)
    pred, sites = predicate(x, y, steam, cn, dx, dy, names, reciprocal(slots), cg)
    # Resolve conflicts across methods as well as within each table.
    merged = {**slots, **windows, **tails, **roots, pred: sites}
    safe = reciprocal(merged)
    # A public Steam export may itself be a reused implementation while CN
    # has a separate wrapper. Retain the observed export, reject the guess.
    safe.update(roots)
    require(tails.keys() <= safe.keys() and pred in safe and len(reciprocal(safe)) == len(safe),
            "Conflicting anchor for verified correspondence")
    anchors = {a: b for a, b in safe if a in steam and b in cn}
    rows, anchor_rows = [], []

    def record(a, b, rule, confidence, **extra):
        host = names.get(b)
        common = dict(steamRVA=hex(a), cnVA=hex(b), name=host["name"] if host else "",
                      rule=rule, confidence=confidence, **extra)
        if rule != "graph":
            anchor_rows.append(common)
        if host and rule != "export":
            rows.append(dict(common, hostKind=host["kind"], callbackVA=hex(int(host["callbackVA"])),
                             hostCallVA=host["callSiteVA"], steamBytes=sum(n for _, n in steam[a]),
                             cnBytes=cn[b]))

    for a, b in sorted(anchors.items()):
        pair = a, b
        if pair in roots:
            record(a, b, "export", "observed", witnesses=roots[pair])
        elif pair in tails:
            refs = [n if k is None else f"{n}:{k}" for n, k in tails[pair]]
            rule = "tail"
            if assignment := tails[pair][0][1]:
                rule = "arg2-tail" if assignment.startswith("arg2") else "arg34-tail"
            record(a, b, rule, "verified-tail", witnesses=" ".join(refs))
        elif pair == pred:
            record(a, b, "u32-range-or-equal", "verified-predicate",
                   witnesses=" ".join(f"{p:#x}/{q:#x}" for p, q in sites))
        else:
            refs = [f"skill:{i}+{f}" for i, f in slots.get(pair, ())]
            refs += [f"{p:#x}/{q:#x}" for p, q in sorted(windows.get(pair, ()))]
            rule = "skill-table" if pair in slots else "relocation-window"
            record(a, b, rule, "review", witnesses=" ".join(refs))
    graph_count = 0
    for (a, b), info in graph_pairs(anchors, sg, cg):
        record(a, b, "graph", "review", **info)
        graph_count += 1

    OUTPUT.mkdir(exist_ok=True, parents=True)
    fields = ["steamRVA", "cnVA", "name", "rule", "confidence", "witnesses"]
    details = ["hostKind", "callbackVA", "hostCallVA", "steamBytes", "cnBytes",
               "commonOwners", "steamOwners", "cnOwners", "dice", "runner"]
    rows.sort(key=lambda r: int(r["steamRVA"], 0))
    outputs = {"Mappings.csv": write_csv("Mappings.csv", fields + details, rows),
               "Anchors.csv": write_csv("Anchors.csv", fields, anchor_rows)}
    summary = dict(sha256=HASHES, capstone=capstone.__version__, outputs=outputs,
                   steamEntries=len(steam), cnFrames=len(cn), namedCNHosts=len(names),
                   excludedSteamChunks=partial, skillTable=table, sharedExports=len(roots),
                   namedMappings=len(rows), anchorPairs=len(anchors), graphPairs=graph_count,
                   anchorRules=Counter(r["rule"] for r in anchor_rows),
                   rules=Counter(r["rule"] for r in rows),
                   confidence=Counter(r["confidence"] for r in rows),
                   conflictingPairs=len(merged)-len(safe), unboundedPairs=len(safe)-len(anchors),
                   scope="CN reference names only. No Steam symbol, source or match claims.")
    report = json.dumps(summary, indent=2, sort_keys=True) + "\n"
    (OUTPUT / "Summary.json").write_text(report, encoding="utf-8")
    print(report, end="")


if __name__ == "__main__":
    main()
