"""Publication must not promote arbitrary receipts or malformed public claims."""
import copy
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import export_progress as exporter


ROOT = Path(__file__).resolve().parents[1]


class ProgressTests(unittest.TestCase):
    def setUp(self):
        self.snapshot = exporter.read(ROOT / "site/progress.json")

    def test_lookup_rules_restricted_to_reviewed_steam_target(self):
        for boundary in ("card-search-x64-v1", "tuner-count-x64-v1", "tuner-mode-x64-v1",
                         "admission-code-x64-v1", "zero-admission-x64-v1",
                         "matches-event-four-x64-v1", "different-selection-key-x64-v1",
                         "opponent-event-seven-x64-v1", "card-class-x64-v1",
                         "grave-visit-filter-7642-x64-v1", "choice-output-x64-v1",
                         "record-property-bits-x64-v1",
                         "record-group-checks-x64-v1",
                         "mask-queries-x64-v1",
                         "record-flag-checks-x64-v1",
                         "record-flag-index-x64-v1"):
            self.assertIn(boundary, exporter.STEAM_CALLBACKS)
            self.assertIn(boundary, exporter.BOUNDARIES)
            self.assertNotIn(boundary + "-alias", exporter.BOUNDARIES)

    def test_steam_callback_rules_do_not_apply_to_regression_target(self):
        for boundary in exporter.STEAM_CALLBACKS:
            with self.subTest(boundary=boundary):
                data = copy.deepcopy(self.snapshot)
                data["units"][0].update(boundary=boundary, target="steam-current")
                with self.assertRaisesRegex(ValueError, "reviewed Steam target"):
                    exporter.validate(data)

    def test_duplicate_range_cannot_inflate_progress(self):
        data = copy.deepcopy(self.snapshot)
        data["units"].append(copy.deepcopy(data["units"][0]))
        data["summary"]["verified_functions"] += 1
        data["summary"]["matched_body_bytes"] += data["units"][0]["body_bytes"]
        with self.assertRaisesRegex(ValueError, "Duplicate/overlapping"):
            exporter.validate(data)

    def test_private_bytes_cannot_enter_public_ledger(self):
        data = copy.deepcopy(self.snapshot)
        data["units"][0]["hex"] = "private-byte-dump"
        with self.assertRaisesRegex(ValueError, "Unexpected unit fields"):
            exporter.validate(data)

    def test_engine_denominator_cannot_be_invented(self):
        data = copy.deepcopy(self.snapshot)
        data["summary"]["completion_percent"] = 100
        with self.assertRaisesRegex(ValueError, "denominator"):
            exporter.validate(data)

    def test_loose_matched_receipt_does_not_bypass_failed_integration(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "config").mkdir()
            (root / "config/targets.json").write_bytes((ROOT / "config/targets.json").read_bytes())
            (root / "Results").mkdir()
            (root / "Results/forged.json").write_text(json.dumps({"status": "matched", "functions": [{"name": "Invented"}]}))
            with patch.object(exporter.integrate, "current_local_receipts", side_effect=ValueError("Latest local integration did not pass")):
                with self.assertRaisesRegex(ValueError, "did not pass"):
                    exporter.export(root, "https://github.com/ElderLich/Duel-Links-Decomp")

    def test_research_counts_cannot_be_modified_independently(self):
        data = copy.deepcopy(self.snapshot)
        data["references"]["host_bindings"] = 999999
        canonical = {"references": self.snapshot["references"], "negative_control": {"status": self.snapshot["summary"]["negative_control"]}}
        original_digest, original_read = exporter.digest, exporter.read
        def digest(path):
            return data["units"][0]["gate_sha256"] if path.name == "build_and_match.py" else original_digest(path)
        def read(path):
            return canonical if path.name == "research.json" else original_read(path)
        with patch.object(exporter, "validate_research", return_value=canonical), patch.object(exporter, "digest", side_effect=digest), patch.object(exporter, "read", side_effect=read):
            # Source/hash binding is covered separately; this isolates research claims.
            with self.assertRaisesRegex(ValueError, "Published research/control"):
                exporter.validate_checkout(data, ROOT)


if __name__ == "__main__":
    unittest.main()
