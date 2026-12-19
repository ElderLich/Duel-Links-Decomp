"""Regression checks for the one reviewed Steam card classifier."""
import copy
from pathlib import Path
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate


RULE = "card-class-x64-v1"
ROOT = Path(__file__).resolve().parents[2]


class CardClassTests(unittest.TestCase):
    def setUp(self):
        self.proof = gate.REVIEWED_LEAVES[RULE]
        self.recipe = integrate.read(ROOT / "config/recipes/steam_27397970_classify_card.example.json")

    def test_only_one_complete_body_and_declaration(self):
        self.assertEqual(self.proof["unit"], ("classifyCard", 0x22FF20, 415))
        self.assertEqual(gate.recipe_policy(self.recipe), RULE)
        self.assertEqual(self.proof["digests"], tuple(gate.sha((ROOT / p).read_bytes()) for p in self.recipe["inputs"]))
        self.assertEqual(self.recipe["inputs"][1:], ["include/duel_card_class.h"])
        for side, field, value in (("original", "rva", "0x22ff10"), ("original", "size", 414),
                                   ("original", "size", 416), ("rebuilt", "export", "defaultCardClass"),
                                   ("rebuilt", "boundary", "opponent-event-seven-x64-v1")):
            recipe = copy.deepcopy(self.recipe)
            recipe["functions"][0][side][field] = value
            with self.subTest(side=side, field=field, value=value), self.assertRaises(gate.GateError):
                gate.recipe_policy(recipe)

    def test_non_target_stops_before_witnesses(self):
        inspect, _ = gate.reviewed_leaf_readers(RULE)
        with patch.object(gate, "card_class_bounds") as check:
            with self.assertRaisesRegex(gate.GateError, "target identity"):
                inspect(SimpleNamespace(data=b"short"))
            check.assert_not_called()

    def test_wrapper_is_required(self):
        inspect, _ = gate.reviewed_leaf_readers(RULE)
        image = SimpleNamespace(data=bytes(gate.ACTIVATION_BYTES))
        with patch.object(gate, "sha", return_value=gate.ACTIVATION_SHA256), patch.object(
                gate, "check_activation_image"), patch.object(
                gate, "card_class_bounds", side_effect=gate.GateError("wrong wrapper")) as check:
            with self.assertRaisesRegex(gate.GateError, "wrong wrapper"):
                inspect(image)
            check.assert_called_once_with(image)

    def test_checked_lengths_and_instruction_forms(self):
        for length in (0, 1, 7, 414, 416, 432):
            with self.subTest(length=length), self.assertRaisesRegex(gate.GateError, "length"):
                gate.card_class_flow(bytes(length))
        for start in ([0], [0xC3], [0x0F, 0x80], [0x81, 0xFA], [0x33, 0xC0], [0x85, 0xD2]):
            with self.subTest(start=start), self.assertRaises(gate.GateError):
                gate.card_class_flow(bytes(start).ljust(415, b"\x00"))
        with self.assertRaisesRegex(gate.GateError, "Incomplete"):
            gate.card_class_flow(bytes([0xEB, 0]) * 207 + bytes([0xE9]))

    def test_exclude_extra_target_or_interior(self):
        wrapper = ({(x, 0x22FF10) for x in (0x59411E, 0x5A334F, 0xB7FA22)}, set())
        sites = {(10 * i, 0x22FF20) for i in range(264)}
        for branches in ((set(), set()), (sites, {(100, 0x22FF21)}),
                         ((sites - {(0, 0x22FF20)}) | {(0, 0x22FF23)}, set()), (sites, set())):
            with patch.object(gate, "tuner_transfers", side_effect=[wrapper, branches]), self.assertRaises(
                    gate.GateError):
                self.proof["validate_owners"](object())
        with patch.object(gate, "tuner_transfers", return_value=(set(), set())), self.assertRaisesRegex(
                gate.GateError, "wrapper entries"):
            self.proof["validate_owners"](object())


if __name__ == "__main__":
    unittest.main()
