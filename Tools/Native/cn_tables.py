"""Verify concrete table roles on Steam and independent owner evidence on CN.

This tool emits private research records. It never grants reconstruction credit.
"""
from __future__ import annotations

from collections import Counter, defaultdict
import csv
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT.parent))
from Decomp.Tools.Matching import build_and_match as gate
from Decomp.Tools.Native.NativeCardRecords import load_image, executable, section_at

STEAM = "steam-27397970"
CN = "cn-arm64-10.10.1032"
DIGESTS = {STEAM: "08a49181719b3596b819a22644338b0fcb364ad940ea9d8a2aaaff84b040ee1a",
           CN: "b3a348dbf1e2be1bbbd243bbf1dcf4287abf611688c831e86a5bbf75ca501621"}
RECOVERY = ROOT.parent / "Compare/Work/CNRecovery"
WORK = ROOT / "Work/CNMapping"
BOUNDS = ROOT / "Evidence/CardResearch/2026-12-16-steam-27397970/Native3/Boundaries.json"
OUT = WORK / "tables"


def check(ok, message):
    if not ok:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def read_csv(path):
    with path.open(encoding="utf-8-sig", newline="") as stream:
        return list(csv.DictReader(stream))


def write_csv(path, rows):
    with path.open("w", newline="", encoding="utf-8") as stream:
        writer = csv.DictWriter(stream, fieldnames=rows[0], lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def inventory(raw, base, expected):
    starts = {int(k, 16): sorted((a + base, a + base + n) for a, n in chunks)
              for k, chunks in raw.items()}
    encoded = json.dumps(sorted((k + base, v) for k, v in starts.items()), separators=(",", ":"))
    check(len(starts) == len(raw) and digest(encoded.encode()) == expected, "IDA inventory identity")
    return starts


def verified_inventory(base):
    public = json.loads((ROOT / "site/steam-27397970-inventory.json").read_bytes())
    check(public["target_sha256"] == DIGESTS[STEAM], "Inventory target")
    local = WORK / "Boundaries.json"
    raw = json.loads((local if local.exists() else BOUNDS).read_bytes())
    return inventory(raw, base, public["inventory_sha256"])


def inputs():
    targets = json.loads((ROOT / "config/targets.json").read_bytes())["targets"]
    result = []
    for key in (STEAM, CN):
        meta = targets[key]
        path = ROOT.parent / meta["path"]
        data, im, _, relocs = load_image(path)
        check(digest(data) == DIGESTS[key] == meta["sha256"] and len(data) == meta["bytes"], key)
        result.append((im, relocs))
    return result


def frame_index():
    path = RECOVERY / "native/New64/Frames.csv"
    check(digest(path.read_bytes()) == "aba89c9dd7119138aa8e4bbe4390b228fe0d85b413ea6168be4592b844478a01",
          "Expected recovered ARM64 frame inventory")
    return {int(r["startVA"], 0) for r in read_csv(path)}


@dataclass(frozen=True)
class Table:
    name: str
    stride: int
    steam: int
    steam_count: int
    cn: int
    cn_count: int
    fields: tuple[int, ...]
    sha: str = ""


def tables():
    # Coordinates are independent for each pinned binary. Never offset one
    # table by the address delta of another. End sentinels do not own roles.
    other = {"pairs": (0x13B73C8, 6183), "triples": (0x13DB770, 1918),
             "quad": (0x13B49C0, 269), "either": (0x13B2B48, 125)}
    for name, (rva, n, stride, sha) in gate.CONTEXT_TABLES.items():
        yield Table(name, stride, rva, n, *other[name], tuple(range(8, stride, 8)), sha)
    registries = {0: (0x1452538, 4848), 1: (0x148B238, 5230),
                  2: (0x14C86D8, 5540), 3: (0x1509598, 6548)}
    for k, (rva, n, _) in sorted({**gate.REGISTRY_TABLES, 2: (0x12E8BB0, 5735, 0)}.items()):
        yield Table(f"registry{k}", 48, rva, n, *registries[k], (8, 16, 24, 32, 40))
    rva, n, sha = gate.SELECTION_TABLE
    yield Table("selection", 32, rva, n, 0x13EC850, 12761, (8, 24), sha)
    options = [(0x15F31B0, 28), (0x160EC60, 130), (0x15E6D50, 505), (0x15F1548, 101),
               (0x16110F0, 302), (0x15F3990, 1537), (0x160E9D8, 9), (0x15F1158, 14)]
    for k, ((rva, n, sha, *_), pair) in enumerate(zip(gate.OPTION_ROW_TABLES, options, strict=True)):
        yield Table(f"option{k}", 72, rva, n, *pair, tuple(range(16, 72, 8)), sha)
    rva, n, sha = gate.POSITION_SCORE_TABLE
    yield Table("score", 24, rva, n, 0x1570350, 484, (8, 16), sha)
    # Index-addressed. Only the common prefix has an identical non-null mask.
    rva, n, sha = gate.FIELD_ID_TABLE
    yield Table("skill", 32, rva, n, 0x13926E0, 2051, (0, 8, 16, 24), sha)
    # Separate collections, identified by complete matching metadata and
    # relocation patterns. They are in a different order in the two images.
    yield Table("skill32", 32, 0x11569D0, 19, 0x1390F48, 19, (8, 16))
    for label, start, count, other, length in [
        ("skill40a", 0x1156C50, 10, 0x1391568, 10),
        ("skill40b", 0x1156DE0, 7, 0x13911A8, 7),
        ("skill40c", 0x1156EF8, 17, 0x13912C0, 17),
        ("skill40d", 0x1157FE0, 171, 0x138E060, 167),
    ]:
        yield Table(label, 40, start, count, other, length, (8, 24))
    yield Table("skill24", 24, 0x1159AA0, 232, 0x138FA78, 222, (8, 16))


def parse(im, relocs, spec, steam):
    start = im.base + (spec.steam if steam else spec.cn)
    n = spec.steam_count if steam else spec.cn_count
    size = spec.stride * n
    section = section_at(im, start)
    check(section and not executable(im, section) and section == section_at(im, start + size - 1),
          f"{spec.name} table outside data")
    raw = im.span(im.file_offset(start), size)
    if steam and spec.sha:
        check(spec.sha == digest(raw), f"{spec.name} Steam digest")
    keys = []
    rows = []
    for index in range(n):
        pos = index * spec.stride
        address = start + pos
        key = index if spec.name == "skill" else struct.unpack_from("<H", raw, pos)[0]
        keys.append(key)
        metadata, pointers = [], {}
        for field in range(0, spec.stride, 8):
            word, = struct.unpack_from("<Q", raw, pos + field)
            rel = relocs.get(address + field)
            if field not in spec.fields:
                check(rel is None, f"{spec.name} pointer in metadata")
                metadata.append(word)
            elif rel:
                dest = rel["value"]
                check(rel["kind"] == ("PE_DIR64" if steam else "R_AARCH64_RELATIVE") and
                      executable(im, section_at(im, dest)) and im.file_offset(dest) is not None,
                      f"{spec.name} invalid callback")
                pointers[field] = dest - im.base
            else:
                check(word == 0, f"{spec.name} row {index} unexpected non-relocated field {field}")
        if key != 65535:
            # Include every non-address word and all callback presence bits.
            token = (key, tuple(metadata), tuple(pointers))
            rows.append((token, index, address - im.base, pointers))
    if spec.name == "skill24":
        check(sum(a > b for a, b in zip(keys, keys[1:])) == 2, "Unexpected skill24 key breaks")
    else:
        check(keys == sorted(keys), f"{spec.name} ordering")
    if spec.name.startswith("option") or spec.name == "selection":
        check(keys.count(65535) == 1 and keys[-1] == 65535, f"{spec.name} sentinel")
    return rows


def owners(steam, cn):
    """Emit every observed Steam field. Only a unique full row may supply a peer."""
    by_key = defaultdict(list)
    for token, _, address, fields in cn:
        by_key[token].append((address, fields))
    counts = Counter(token for token, *_ in steam)
    for token, index, address, fields in steam:
        choices = by_key[token]
        matched = len(choices) == counts[token] == 1
        for field, dest in fields.items():
            yield (index, token[0], address, field, dest,
                   choices[0][0] if matched else None, choices[0][1][field] if matched else None)


def reciprocal(pairs):
    forward, reverse = defaultdict(set), defaultdict(set)
    for a, b in pairs:
        forward[a].add(b)
        reverse[b].add(a)
    return {a: b for a, peers in forward.items() if len(peers) == 1
            for b in peers if len(reverse[b]) == 1}


def main():
    (pe, dirs), (elf, rels) = inputs()
    ida, fdes = verified_inventory(pe.base), frame_index()
    all_rows, stats = [], {}
    for spec in tables():
        steam = parse(pe, dirs, spec, True)
        cn = parse(elf, rels, spec, False)
        overlap = set(x[0] for x in steam) & set(x[0] for x in cn)
        check(len(overlap) >= len(cn) * 0.6, f"{spec.name} inadequate common metadata")
        if spec.name == "skill":
            check([i for i, (s, c) in enumerate(zip(steam, cn)) if s[0] != c[0]] == list(range(2043, 2051)),
                  "Unexpected skill mask differences")
        records = list(owners(steam, cn))
        all_rows.extend((spec.name, *row) for row in records)
        stats[spec.name] = dict(steamRows=spec.steam_count, cnRows=spec.cn_count, stride=spec.stride,
                                commonDescriptors=len(overlap), steamFields=len(records),
                                pairedFields=sum(r[-1] is not None for r in records))
    peers = reciprocal((s, c) for _, _, _, _, _, s, _, c in all_rows if c is not None)
    matched = {s: c for s, c in peers.items() if s in ida and c in fdes}
    output = []
    for table, index, key, addr, field, s, ca, c in all_rows:
        reason = ("outside-inventory" if s not in ida else "steam-only" if c is None else
                  "missing-frame" if c not in fdes else "reciprocal" if s in matched else "shared-or-conflicting")
        output.append(dict(steamRVA=hex(s), table=table, row=index, key=key, field=field,
                           steamSlotRVA=hex(addr+field), cnSlotVA="" if ca is None else hex(ca+field),
                           cnVA="" if c is None else hex(c), status=reason))
    OUT.mkdir(parents=True, exist_ok=True)
    write_csv(OUT / "Owners.csv", output)
    summary = dict(targets=DIGESTS, tables=stats, fieldStatus=dict(Counter(r["status"] for r in output)),
                   steamEntries=len({r[5] for r in all_rows if r[5] in ida}), reciprocalEntries=len(matched),
                   ownersSha256=digest((OUT / "Owners.csv").read_bytes()))
    (OUT / "Summary.json").write_text(json.dumps(summary, indent=2)+"\n", encoding="utf8")
    print(summary["fieldStatus"], summary["steamEntries"], summary["reciprocalEntries"])


if __name__ == "__main__":
    main()
