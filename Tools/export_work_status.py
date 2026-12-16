"""Read the current Steam reconstruction ledger without loading a game binary."""
from __future__ import annotations

import argparse
from collections import Counter
import json
from pathlib import Path
import sys

import build_site
from check_source import STANDARDS_VERSION

ROOT = Path(__file__).resolve().parents[1]


def status(root: Path, query: str | None = None) -> dict:
    site = root / "site"
    progress = build_site.read_json(site / "progress.json")
    dashboard = build_site.read_json(site / "dashboard.json")
    integration = build_site.read_json(root / "config/integration.json")
    scope = build_site.read_json(root / "config/scope.json")
    # Require exactly the Steam target, inventory digest and bounds used on Pages.
    build_site.progress_overview(progress, site)
    target, = [t for t in progress["targets"] if t["platform"] == "steam"]
    key = target["id"]
    inventory = build_site.read_json(site / f"{key}-inventory.json")
    if (integration["status"] != "passed" or dashboard["integration"]["status"] != "passed"
            or dashboard["integration"]["id"] != integration["id"]):
        raise ValueError("Integration and published dashboard disagree")

    def index(rows):
        result = {}
        for row in rows:
            if row["target"] != key:
                continue
            if row["name"] in result:
                raise ValueError("Duplicate function name in active ledger")
            result[row["name"]] = row
        return result

    enrolled = index(scope["units"])
    matched = index([u for u in progress["units"] if u["status"] == "matched"])
    measured = index(dashboard["size_map"])
    if measured.keys() != enrolled.keys() or not matched.keys() <= enrolled.keys():
        raise ValueError("Scope and published function identities disagree")
    for name, row in enrolled.items():
        tile = measured[name]
        if (row["source"] != tile["source"] or row["body_bytes"] != tile["body_bytes"]
                or (tile["status"] in {"integrated", "matched"}) != (name in matched)):
            raise ValueError("Scope and map disagree for " + name)
        if name in matched:
            unit = matched[name]
            if (unit["target_sha256"] != target["sha256"] or unit["source"]["path"] != row["source"]
                    or any(row[k] != unit[k] for k in ("body_sha256", "original_rva", "body_bytes", "boundary"))):
                raise ValueError("Match and enrollment disagree for " + name)
    size = sum(u["body_bytes"] for u in matched.values())
    if (len(matched), size) != (progress["summary"]["verified_functions"], progress["summary"]["matched_body_bytes"]):
        raise ValueError("Published totals disagree with matched bodies")

    def metric(total, done):
        return {"detected": total, "matched": done, "remaining": total - done}

    result = {
        "standards_version": STANDARDS_VERSION, "target": key, "sha256": target["sha256"],
        "integration": integration["id"], "inventory_sha256": inventory["inventory_sha256"],
        "functions": metric(inventory["functions"], len(matched)),
        "body_bytes": metric(inventory["body_bytes"], size),
        "matched_by_rule": dict(sorted(Counter(u["boundary"] for u in matched.values()).items())),
        "enrolled_without_match": sorted(enrolled.keys() - matched.keys()),
    }
    if query is not None:
        options = [u for u in enrolled.values() if query.casefold() in
                   (u["name"].casefold(), u["original_rva"].casefold())]
        if len(options) != 1:
            raise ValueError("No unique enrolled function for this name or RVA. Check local boundaries and open work.")
        row, = options
        result["unit"] = {k: row[k] for k in ("name", "original_rva", "body_bytes", "source", "boundary", "recipe_template")}
        result["unit"]["matched"] = row["name"] in matched
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--unit", help="Enrolled function name or hexadecimal RVA from the ledger")
    parser.add_argument("--json", action="store_true", help="Emit structured status for automation")
    args = parser.parse_args()
    try:
        report = status(ROOT, args.unit)
    except (OSError, ValueError, KeyError, TypeError) as err:
        print(f"Status unavailable: {err}", file=sys.stderr)
        return 1
    if args.json:
        print(json.dumps(report, indent=2))
        return 0
    print(f"{report['target']}  {report['sha256']}")
    print(f"Standards v{report['standards_version']}  |  Integration {report['integration']}")
    for key in ("functions", "body_bytes"):
        metric = report[key]
        print(f"{key.replace('_', ' ').capitalize()}  {metric['matched']:,} / {metric['detected']:,} detected"
              f"  ({metric['remaining']:,} remaining)")
    print("Enrolled without a match  " + (", ".join(report["enrolled_without_match"]) or "none"))
    if "unit" in report:
        for key, value in report["unit"].items():
            print(f"{key}  {value}")
    print("Published snapshot only. Run Tools/refresh.py --check for consistency checks.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
