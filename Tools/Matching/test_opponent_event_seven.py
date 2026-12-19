"""Regression checks for the reviewed Steam event-seven callback."""
import copy
from pathlib import Path
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate


RULE = "opponent-event-seven-x64-v1"
ROOT = Path(__file__).resolve().parents[2]


class OpponentEventSevenTests(unittest.TestCase):
    def setUp(self):
        self.proof = gate.REVIEWED_LEAVES[RULE]
        self.recipe = integrate.read(ROOT / "config/recipes/steam_27397970_accepts_opponent_event_seven.example.json")

    def test_only_one_complete_body_and_one_prefix(self):
        self.assertEqual(self.proof["unit"], ("acceptsOpponentEventSeven", 0x7035E0, 200))
        self.assertEqual(gate.recipe_policy(self.recipe), RULE)
        self.assertEqual(self.proof["digests"], tuple(gate.sha((ROOT / p).read_bytes()) for p in self.recipe["inputs"]))
        self.assertEqual(self.recipe["inputs"][1:], ["include/duel_activation.h"])
        for side, field, value in (("original", "rva", "0x7035e1"), ("original", "size", 199),
                                   ("original", "size", 201), ("rebuilt", "export", "matchesEventFour"),
                                   ("rebuilt", "boundary", "matches-event-four-x64-v1")):
            recipe = copy.deepcopy(self.recipe)
            recipe["functions"][0][side][field] = value
            with self.subTest(side=side, field=field, value=value), self.assertRaises(gate.GateError):
                gate.recipe_policy(recipe)

    def test_wrong_targets_rejected_before_owner_checks(self):
        inspect, _ = gate.reviewed_leaf_readers(RULE)
        with patch.object(gate, "event_seven_neighbours") as check:
            with self.assertRaisesRegex(gate.GateError, "target identity"):
                inspect(SimpleNamespace(data=b"short"))
            check.assert_not_called()

    def test_missing_and_interior_entries_fail(self):
        for length in (0, 1, 197, 199, 201, 208):
            with self.subTest(length=length), self.assertRaisesRegex(gate.GateError, "length"):
                gate.event_seven_flow(bytes(length))
        with self.assertRaisesRegex(gate.GateError, "side rejection"):
            gate.event_seven_flow(bytes(200))
        with self.assertRaisesRegex(gate.GateError, "neighbour or caller"):
            gate.event_seven_neighbours(SimpleNamespace(base=0, unwind={}))

    def test_reject_duplicate_and_untyped_pointers(self):
        for relocs in ([(8, 8), (8, 8)], [(8, 4)], [(8, 8), (16, 2)]):
            image = SimpleNamespace(relocations=relocs)
            with self.subTest(relocs=relocs), patch.object(gate, "context_callers"), self.assertRaisesRegex(
                    gate.GateError, "Repeated or non-DIR64"):
                gate.event_seven_owners(image)

    def test_absent_table_pointer_fails_even_with_key(self):
        image = SimpleNamespace(relocations=[], base=0)
        keys = {"pairs": [15661], "triples": [], "either": []}
        with patch.object(gate, "context_callers"), patch.object(gate, "context_tables", return_value=(keys, 0)):
            with self.assertRaisesRegex(gate.GateError, "Non-relocated"):
                gate.event_seven_owners(image)

    def test_special_neighbour_proof_is_mandatory(self):
        inspect, _ = gate.reviewed_leaf_readers(RULE)
        image = SimpleNamespace(data=bytes(gate.ACTIVATION_BYTES))
        with patch.object(gate, "sha", return_value=gate.ACTIVATION_SHA256), patch.object(
                gate, "check_activation_image"), patch.object(
                gate, "event_seven_neighbours", side_effect=gate.GateError("wrong wrapper")) as check:
            with self.assertRaisesRegex(gate.GateError, "wrong wrapper"):
                inspect(image)
            check.assert_called_once_with(image)


if __name__ == "__main__":
    unittest.main()
