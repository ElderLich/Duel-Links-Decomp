"""Exercise the agent-facing snapshot without local targets or a compiler."""
import json
from pathlib import Path
import tempfile
import unittest

from export_work_status import ROOT, status, STANDARDS_VERSION


class WorkStatusTests(unittest.TestCase):
    def test_active_only_and_lookup(self):
        report = status(ROOT, "positionTwelve")
        self.assertEqual(report, status(ROOT, "0x2A8230"))
        self.assertEqual(report, json.loads(json.dumps(report)))
        self.assertEqual("steam-27397970", report["target"])
        self.assertEqual(9, report["unit"]["body_bytes"])
        self.assertTrue(report["unit"]["matched"])
        self.assertTrue((ROOT / report["unit"]["recipe_template"]).is_file())
        self.assertEqual(report["functions"]["matched"], sum(report["matched_by_rule"].values()))
        for key in ("functions", "body_bytes"):
            self.assertEqual(report[key]["remaining"], report[key]["detected"] - report[key]["matched"])
        self.assertEqual(status(ROOT, "DLL_GetRevision")["unit"]["source"], "Source/steam_27397970/revision.cpp")

    def test_unknown_does_not_imply_available(self):
        for query in ("", "position", "0xFFFF", "not_enrolled"):
            with self.assertRaisesRegex(ValueError, "No unique"):
                status(ROOT, query)

    def test_stale_snapshot_rejected(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            for path in ("site/progress.json", "site/dashboard.json", "site/steam-27397970-inventory.json",
                         "config/integration.json", "config/scope.json"):
                (root / path).parent.mkdir(exist_ok=True)
                (root / path).write_bytes((ROOT / path).read_bytes())
            self.assertEqual(status(ROOT), status(root))
            for path, keys, value in [
                    ("config/integration.json", ["id"], "stale"),
                    ("site/progress.json", ["units", 0, "body_sha256"], "0" * 64),
                    ("site/dashboard.json", ["size_map", 0, "source"], "wrong.cpp"),
                    ("site/dashboard.json", ["size_map", 0, "status"], "blocked"),
                    ("site/steam-27397970-inventory.json", ["target_sha256"], "1" * 64),
                    ("site/progress.json", ["summary", "matched_body_bytes"], -1)]:
                with self.subTest(path=path, keys=keys):
                    data = json.loads((ROOT / path).read_bytes())
                    current = data
                    for key in keys[:-1]:
                        current = current[key]
                    current[keys[-1]] = value
                    (root / path).write_text(json.dumps(data), encoding="utf-8")
                    with self.assertRaises(ValueError):
                        status(root)
                    (root / path).write_bytes((ROOT / path).read_bytes())

    def test_standards_version_and_rule_coverage(self):
        rules = (ROOT / "docs/Standards.md").read_text(encoding="utf-8")
        self.assertIn(f"standards · v{STANDARDS_VERSION}", rules)
        for relative in ("site/agents.md", "AGENTS.md", "CONTRIBUTING.md"):
            self.assertIn("docs/Standards.md", (ROOT / relative).read_text(encoding="utf-8"))
        guide = (ROOT / "site/agents.md").read_text(encoding="utf-8")
        self.assertIn(f"standards v{STANDARDS_VERSION}", guide)
        self.assertIn("Tools/export_work_status.py", guide)
        self.assertIn(f"Version {STANDARDS_VERSION}", (ROOT / "site/standards/index.html").read_text(encoding="utf-8"))
        for number in range(1, 15):
            self.assertEqual(1, rules.count(f"### Q{number} ·"))
