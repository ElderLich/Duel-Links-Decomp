'''Measure recognized function ranges in an analyzed, pinned Steam database.

Run with IDAPython against an existing local database. Publish only aggregate
counts. Keep the original file, database and per-function ranges private.
'''
from pathlib import Path
import hashlib
import json
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "Tools" / "Matching"))
from build_and_match import Image


def measure(image, functions, units):
    sections = [(s["va"], s["va"] + s["file_size"]) for s in image.sections if s["exec"]]
    entries = {}
    ranges = set()
    for start, chunks in functions:
        if start in entries or not chunks or not any(a == start for a, _ in chunks):
            raise ValueError("Invalid or repeated function entry")
        for a, b in chunks:
            if b <= a or not any(lo <= a < b <= hi for lo, hi in sections):
                raise ValueError("Function range outside file-backed executable code")
            ranges.add((a, b))
        entries[start] = sorted(chunks)
    # Two distinct functions may share a tail. Count its bytes just once.
    total = end = 0
    for a, b in sorted(ranges):
        total += max(0, b - max(a, end))
        end = max(b, end)
    for unit in units:
        start = image.base + int(unit["original_rva"], 16)
        size = unit["body_bytes"]
        if entries.get(start) != [(start, start + size)]:
            raise ValueError("Inventory disagrees with certified boundary for " + unit["name"])
        body = image.span(image.offset(start, size, executable=True), size)
        if hashlib.sha256(body).hexdigest() != unit["body_sha256"]:
            raise ValueError("Certified body changed")
    raw = json.dumps(sorted(entries.items()), separators=(",", ":")).encode()
    return dict(functions=len(entries), body_bytes=total, executable_bytes=sum(b-a for a, b in sections),
                inventory_sha256=hashlib.sha256(raw).hexdigest())


def main():
    import ida_auto
    import ida_nalt
    import ida_kernwin
    import idautils

    ida_auto.auto_wait()
    data = json.loads((ROOT / "site/progress.json").read_bytes())
    raw = Path(ida_nalt.get_input_file_path()).read_bytes()
    identity = hashlib.sha256(raw).hexdigest()
    targets = [t for t in data["targets"] if t["sha256"] == identity and t["image_bytes"] == len(raw)]
    if len(targets) != 1 or identity != ida_nalt.retrieve_input_file_sha256().hex():
        raise ValueError("Expected the pinned input for this database")
    target = targets[0]["id"]
    image = Image(raw)
    if image.base != ida_nalt.get_imagebase() or image.arch != "amd64" or image.kind != "pe":
        raise ValueError("Expected the original Steam image base and architecture")
    units = [u for u in data["units"] if u["target"] == target]
    functions = ((ea, list(idautils.Chunks(ea))) for ea in sorted(set(idautils.Functions())))
    counts = measure(image, functions, units)
    result = dict(target=target, target_sha256=identity, ida_version=ida_kernwin.get_kernel_version(),
                  **counts)
    path = ROOT / "site" / (target + "-inventory.json")
    path.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8", newline="\n")
    print(result)


if __name__ == "__main__":
    main()
