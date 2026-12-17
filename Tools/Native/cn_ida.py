"""Annotate a NEW local IDA database with Steam observations only."""
from __future__ import annotations

import argparse
import json
import os
from pathlib import Path
import shutil
import sys
import tempfile

from cn_tables import ROOT, WORK, STEAM, DIGESTS, check, digest, inventory, read_csv


def database_inventory():
    import ida_nalt
    import idautils

    base = ida_nalt.get_imagebase()
    check(ida_nalt.retrieve_input_file_sha256().hex() == DIGESTS[STEAM], "Unexpected IDB input")
    raw = {hex(start-base): [[a-base, b-a] for a, b in idautils.Chunks(start)]
           for start in idautils.Functions()}
    public = json.loads((ROOT / "site/steam-27397970-inventory.json").read_bytes())
    check(public["target_sha256"] == DIGESTS[STEAM], "Stale inventory")
    inventory(raw, base, public["inventory_sha256"])
    return base, raw


def annotations():
    summary = json.loads((WORK / "Summary.json").read_bytes())
    path = WORK / "Steam.csv"
    check(summary["targets"] == DIGESTS and digest(path.read_bytes()) == summary["files"][path.name],
          "Rebuild the Steam map first")
    return read_csv(path)


def annotate(base, records):
    import ida_funcs
    import ida_name
    import ida_bytes

    edits = []
    for row in records:
        if row["inventory"] != "yes":
            continue
        rva = int(row["steamRVA"], 0)
        ea = base + rva
        fn = ida_funcs.get_func(ea)
        check(fn and fn.start_ea == ea, f"Not a function start at {rva:#x}")
        notes = [part for part in (row["steamRole"], row["tableRoles"], row["accesses"]) if part]
        if not notes:
            continue
        label = row["label"]
        if label and not ida_bytes.has_user_name(ida_bytes.get_flags(ea)):
            check(label.startswith("dl_") and ida_name.set_name(ea, label, ida_name.SN_CHECK),
                  f"Cannot apply Steam label {label}")
        else:
            label = ""
        old = ida_funcs.get_func_cmt(fn, True) or ""
        note = "[Steam 27397970] " + " / ".join(notes)
        check(ida_funcs.set_func_cmt(fn, (old + "\n" if old else "") + note, True),
              f"Cannot add note at {rva:#x}")
        edits.append((ea, label, note))
    return edits


def verify(edits):
    import ida_funcs
    import ida_name

    for ea, label, note in edits:
        check(not label or ida_name.get_name(ea) == label, f"Missing name at {ea:#x}")
        check((ida_funcs.get_func_cmt(ida_funcs.get_func(ea), True) or "").endswith(note),
              f"Missing note at {ea:#x}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("database", type=Path, help="Closed original .i64, read only")
    parser.add_argument("--inventory-only", action="store_true", help="Export private boundaries on a temporary copy")
    args = parser.parse_args()
    check(args.database.suffix.lower() == ".i64" and args.database.is_file(), "Expected an existing .i64")
    if os.environ.get("IDADIR"):
        sys.path.insert(0, str(Path(os.environ["IDADIR"]) / "idalib/python"))
    import idapro

    WORK.mkdir(exist_ok=True, parents=True)
    records = [] if args.inventory_only else annotations()
    with tempfile.TemporaryDirectory(dir=WORK, prefix="ida-") as directory:
        copy = Path(directory) / "steam-27397970.i64"
        shutil.copyfile(args.database, copy)
        check(idapro.open_database(str(copy), False) == 0, "Opening copy failed")
        try:
            base, raw = database_inventory()
            print("Verified", len(raw), "functions")
            if args.inventory_only:
                path = WORK / "Boundaries.json"
                path.write_bytes(json.dumps(raw).encode())
                print(path, digest(path.read_bytes()))
                return
            edits = annotate(base, records)
        finally:
            idapro.close_database(not args.inventory_only)
        check(idapro.open_database(str(copy), False) == 0, "Cannot reopen saved database")
        try:
            database_inventory()
            verify(edits)
        finally:
            idapro.close_database(False)
        # Exclusive destination even on repeated runs. Never open the original.
        with tempfile.NamedTemporaryFile(dir=WORK, prefix="Steam27397970-", suffix=".i64",
                                         delete=False) as out, copy.open("rb") as source:
            shutil.copyfileobj(source, out)
        print(out.name, "verified", len(edits), "notes and", sum(bool(e[1]) for e in edits), "labels")


if __name__ == "__main__":
    main()
