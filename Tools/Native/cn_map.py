"""Build the Steam-only index and a separate, private CN cross-reference."""
from __future__ import annotations

import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import json
from pathlib import Path
import re
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import cn_tables as t

PUBLIC = t.ROOT / "docs/SteamFunctions.csv"
WORK = t.WORK
HOSTS = "7af72a3d935bd4c47e2ce62d6d36aca5440f4ef53bf95888563addfb8803dd7c"
BINDINGS = "8e0eb86a144f7069996bf83605971f42abf1455fd8a5e477fb6bd3c22cf904c9"


def recovered(path, sha):
    source = t.RECOVERY / path
    t.check(t.digest(source.read_bytes()) == sha, f"Unexpected {path}")
    return t.read_csv(source)


def field_owners(starts, base, observations):
    """Reject ambiguous chunk ownership, including shared tails."""
    chunks = sorted((a-base, b-base, k) for k, ranges in starts.items() for a, b in ranges)
    ends, owners = [], defaultdict(set)
    for _, end, _ in chunks:
        ends.append(max(end, ends[-1] if ends else 0))
    left = [a for a, _, _ in chunks]
    for r in observations:
        if r["indexed"] != "0":
            continue
        site, origin = int(r["siteRVA"], 0), int(r["originRVA"], 0)
        i = bisect_right(left, site) - 1
        matches = set()
        while i >= 0 and ends[i] > site:
            a, b, k = chunks[i]
            if a <= origin <= site < b:
                matches.add(k)
            i -= 1
        if len(matches) == 1:
            owners[matches.pop()].add(feature(r))
    return owners


def feature(r):
    return int(r["selector"]), int(r["offset"]), int(r["bits"]), r["op"]


def field_notes(features):
    return " ".join(f"S{s}+{off:#x} {op}{bits}" for s, off, bits, op in sorted(features))


def role(row):
    """No host identifier, CN address, skill key or graph lead is a label source."""
    rule = row["rule"]
    if rule in ("tail", "arg2-tail", "arg34-tail"):
        exports = [re.split(r"[:@]", v)[0] for v in row["witnesses"].split()]
        t.check(all(re.fullmatch("DLL_[A-Za-z0-9_]+", v) for v in exports), "Bad export")
        return "impl_" + (exports[0][4:] if len(exports) == 1 else "shared_reincarnation_check")
    if rule in ("named-literal", "duel-conditional-name", "monster-gated-name"):
        prefix = {"named-literal": "card", "duel-conditional-name": "duel_conditional",
                  "monster-gated-name": "monster"}[rule]
        return f"{prefix}_name_id_{int(row['nameId'])}"
    if rule in ("kind-truth-table", "kind-equality"):
        return "card_kind_" + row["steamTest"].replace("-", "minus")
    if rule in ("selector-accessor", "paired-selector-edge"):
        key = json.loads(row["evidence"])
        if key[0] == "paired indexed reads":
            return f"read_s2_{key[1][1]}_s12_{key[2][1]}"
        if isinstance(key[0], int):
            return "s" + "_".join(str(v) for v in key).replace(" ", "_").replace("+", "_plus_")
        return {"command guards": "command_guards", "command save and replace": "command_save_replace",
                "common player lookup": "player_lookup_s2_s12_s13"}[key[0]]
    return {"dynamic-name": "card_check_name", "word-search": "binary_search_u16",
            "strided-word-search": "binary_search_strided_u16", "kind-exclusion": "card_kind_exclude_13_14",
            "default-name-id": "card_name_default", "name-id-implementation": "card_name_lookup",
            "index-dispatch": "name_predicate_by_index", "pointer-dispatch": "change_name_predicate",
            "u32-range-or-equal": "range11189Or10457"}[rule]


def corroborated():
    for source, confidence in (("predicates/Mappings", "verified-structure"),
                               ("predicates/SteamOnly", "verified-structure"),
                               ("calls/Anchors", "verified-tail"),
                               ("calls/Mappings", "verified-predicate"),
                               ("layouts/Mappings", "verified-layout")):
        for r in t.read_csv(WORK / (source + ".csv")):
            if r["confidence"] != confidence:
                continue
            yield r


def compose():
    pe, cn = [t.gate.Image(im.data) for im, _ in t.inputs()]
    starts = t.verified_inventory(pe.base)
    hosts = recovered("native/New64/Hosts.csv", HOSTS)
    bindings = recovered("managed/Bindings.csv", BINDINGS)
    by_name = {r["name"]: r["targetVA"] for r in hosts}
    t.check(len(by_name) == len(hosts) == 3980, "CN registrations")
    exports = {addr-pe.base: name for name, addr in pe.exports.items()}
    t.check(len(exports) == len(pe.exports) == 234 and exports.keys() <= starts.keys(),
            "Ambiguous or missing Steam export")
    t.check({r["export"]: int(r["cnVA"], 0) for r in bindings} == cn.exports, "CN export list")
    t.check({r["export"]: pe.base + int(r[t.STEAM+"_RVA"], 0) for r in bindings
             if r[t.STEAM+"_RVA"]} == pe.exports, "Steam export list")
    matched = {}
    for unit in json.loads((t.ROOT / "site/progress.json").read_bytes())["units"]:
        if unit["target"] == t.STEAM and unit["status"] == "matched":
            a = int(unit["original_rva"], 0)
            t.check(unit["target_sha256"] == t.DIGESTS[t.STEAM] and a in starts, "Published unit")
            matched[a] = unit["name"]

    roles, refs, methods, extra = {}, [], defaultdict(set), set()
    for r in corroborated():
        addr = int(r["steamRVA"], 0)
        if r["confidence"] == "verified-structure":
            n = int(r["steamBytes"])
            offset = pe.offset(pe.base + addr, n, executable=True)
            t.check(t.digest(pe.span(offset, n)) == r["steamSha256"], "Unexpected predicate body")
            if addr in starts:
                t.check(starts[addr] == [(pe.base+addr, pe.base+addr+n)], "Predicate extent")
            else:
                t.check(r["rule"] == "named-literal" and not any(
                    a < pe.base+addr+n and pe.base+addr < b for ranges in starts.values() for a, b in ranges),
                    "Unexpected outside-inventory entry")
                extra.add(addr)
        t.check(addr in starts or addr in extra, f"Unbounded entry {addr:#x}")
        label = role(r)
        if r["rule"] == "u32-range-or-equal":
            t.check(matched.get(addr) == label, "Expected accepted Steam predicate")
        if addr in roles:
            t.check(r["confidence"] == "verified-layout" and "tail" in methods[addr], "Role conflict")
        roles.setdefault(addr, label)
        methods[addr].add(r["rule"])
        if not r.get("cnVA"):
            continue
        if r["name"]:
            t.check(by_name[r["name"]] == r["cnVA"], "Host mismatch")
        refs.append(dict(steamRVA=hex(addr), cnVA=r["cnVA"], cnReference=r["name"],
                         evidence=r["rule"], steamRole=roles[addr]))
    observed = {(int(r["steamRVA"], 0), int(r["cnVA"], 0)) for r in refs}
    t.check(len(t.reciprocal(observed)) == len(observed), "Conflicting cross-references")
    owners, counterparts = defaultdict(Counter), {}
    for r in t.read_csv(WORK / "tables/Owners.csv"):
        a = int(r["steamRVA"], 0)
        owners[a][r["table"]+"+"+r["field"]] += 1
        if r["status"] == "reciprocal":
            counterparts[a] = int(r["cnVA"], 0)
    t.check(owners.keys() <= starts.keys() | extra, "Unexpected table entry")

    sx = field_owners(starts, pe.base, t.read_csv(WORK / "layouts/SteamFields.csv"))
    cx = defaultdict(set)
    for r in t.read_csv(WORK / "layouts/CNFields.csv"):
        if r["indexed"] == "0":
            cx[int(r["cnVA"], 0)].add(feature(r))
    pairs = observed | set(counterparts.items()) | {(a, cn.exports[k]) for a, k in exports.items()}
    agreement = []
    for a, b in sorted(pairs):
        common = sx.get(a, set()) & cx.get(b, set())
        if common:
            agreement.append(dict(steamRVA=hex(a), cnVA=hex(b), common=len(common),
                                  access=field_notes(common)))

    # A host lookup is independent of the list used for IDA. Table peers and
    # call graph leads can only appear in the review column of this file.
    approved = {r["cnReference"]: r["steamRVA"] for r in refs if r["cnReference"]}
    leads = defaultdict(set)
    for r in t.read_csv(WORK / "calls/Mappings.csv"):
        if r["confidence"] == "review":
            leads[r["name"]].add(r["steamRVA"])
    peer_lookup = {hex(b): hex(a) for a, b in counterparts.items()}
    coverage = []
    for r in hosts:
        name = r["name"]
        if r["targetVA"] in peer_lookup:
            leads[name].add(peer_lookup[r["targetVA"]])
        candidates = sorted(leads[name] - {approved.get(name)})
        coverage.append(dict(cnReference=name, cnVA=r["targetVA"], kind=r["kind"],
                             signature=r["signature"], checkedRVA=approved.get(name, ""),
                             reviewOnly=" ".join(candidates)))

    steam, index = [], []
    for a in sorted(starts.keys() | extra):
        groups = [f"{k} ({v})" for k, v in sorted(owners.get(a, {}).items())]
        fields = sorted(sx.get(a, ()))
        # Only Steam observations are allowed into the annotation file.
        name = exports.get(a) or matched.get(a) or roles.get(a, "")
        label = "dl_"+name if name and a not in exports and a in starts else ""
        t.check(not label or re.fullmatch("dl_[A-Za-z0-9_]+", label), f"Invalid label {label}")
        record = dict(steamRVA=hex(a), inventory="yes" if a in starts else "no",
                      steamRole=name, label=label, evidence=" ".join(sorted(methods[a])),
                      tableRoles=" ".join(groups),
                      accesses=("Observed accesses " + field_notes(fields[:4]) if fields else "") +
                               (f" (+{len(fields)-4})" if len(fields) > 4 else ""))
        steam.append(record)
        if a in roles:
            index.append(dict(steamRVA=hex(a), inventory=record["inventory"],
                              steamRole=name, evidence=record["evidence"]))
    labels = [r["label"] for r in steam if r["label"]]
    t.check(len(set(labels)) == len(labels), "Duplicate Steam label")
    files = {"Steam.csv": steam, "References.csv": refs, "HostCoverage.csv": coverage,
             "FieldAgreement.csv": agreement, PUBLIC.name: index}
    for path, rows in files.items():
        t.write_csv(WORK / path, rows)
    stats = dict(targets=t.DIGESTS, inventory=len(starts), outside=len(extra), exports=len(exports),
                 managedShared=sum(bool(r["managedReturn"]) and bool(r[t.STEAM+"_RVA"]) for r in bindings),
                 cnHosts=len(hosts), checkedHostNames=len(approved), checkedPairs=len(observed),
                 reviewOnlyHosts=sum(bool(r["reviewOnly"]) and not r["checkedRVA"] for r in coverage),
                 pairedFields=len(agreement), commonAccesses=sum(r["common"] for r in agreement),
                 verifiedRoles=len(roles), internalRoles=len(roles.keys()-exports.keys()),
                 internalInventory=len((roles.keys() & starts.keys()) - exports.keys()),
                 internalOutside=len(extra), directTables=len(starts.keys() & owners.keys()),
                 reciprocalTables=len(counterparts), ownersOrRoles=len((owners.keys() | roles.keys()) & starts.keys()),
                 alreadyMatched=len(roles.keys() & matched.keys()), labels=len(labels),
                 coveredInventory=len((exports.keys() | roles.keys() | owners.keys() | matched.keys()) & starts.keys()),
                 files={p: t.digest((WORK / p).read_bytes()) for p in files})
    (WORK / "Summary.json").write_text(json.dumps(stats, indent=2)+"\n", encoding="utf-8")
    print(json.dumps(stats, indent=2))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--reuse", action="store_true", help="Diagnostic only. Trust existing private pass outputs.")
    parser.add_argument("--write-index", action="store_true", help="Regenerate docs/SteamFunctions.csv")
    args = parser.parse_args()
    t.check(not (args.reuse and args.write_index), "Regenerate all passes for a tracked index")
    if not args.reuse:
        for tool in ("cn_predicates", "cn_calls", "cn_layouts", "cn_tables"):
            subprocess.run([sys.executable, "-B", str(Path(__file__).with_name(tool+".py"))],
                           cwd=t.ROOT, check=True)
    compose()
    fresh = (WORK / PUBLIC.name).read_bytes()
    if args.write_index:
        PUBLIC.write_bytes(fresh)
    elif not args.reuse:
        t.check(PUBLIC.read_bytes().replace(b"\r\n", b"\n") == fresh, "Steam index differs")


if __name__ == "__main__":
    main()
