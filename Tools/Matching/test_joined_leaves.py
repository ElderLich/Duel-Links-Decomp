"""Two Steam leaves whose separately verified predecessors end with a return."""
import copy
from pathlib import Path
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate


ROOT = Path(__file__).resolve().parents[2]
CASES = (
    ("grave-visit-filter-7642-x64-v1", "filter_visit_row7642", ("filterVisitRow7642", 0x758BF0, 51),
     "grave_visit", ["include/duel_selection.h"]),
    ("choice-output-x64-v1", "initialize_choice_output", ("initializeChoiceOutput", 0x4E5A00, 229),
     "choice_output", ["include/duel_activation.h", "include/duel_choice_output.h"]),
)


class JoinedLeafTests(unittest.TestCase):
    def test_exact_inputs(self):
        for rule, stem, unit, _, headers in CASES:
            recipe = integrate.read(ROOT / "config/recipes" / ("steam_27397970_" + stem + ".example.json"))
            proof = gate.REVIEWED_LEAVES[rule]
            self.assertEqual(unit, proof["unit"])
            self.assertEqual(rule, gate.recipe_policy(recipe))
            self.assertEqual(recipe["inputs"], ["Source/steam_27397970/" + stem + ".cpp", *headers])
            self.assertEqual(proof["digests"], tuple(gate.sha((ROOT / f).read_bytes()) for f in recipe["inputs"]))
            for count in (0, len(headers)):
                wrong = copy.deepcopy(recipe)
                del wrong["inputs"][count]
                with self.assertRaises(gate.GateError):
                    gate.recipe_policy(wrong)

    def test_boundaries_cannot_be_substituted(self):
        for rule, stem, unit, _, _headers in CASES:
            other = next(row for row in CASES if row[0] != rule)
            recipe = integrate.read(ROOT / "config/recipes" / ("steam_27397970_" + stem + ".example.json"))
            for key, field, value in (("original", "size", unit[2] - 1), ("original", "size", unit[2] + 1),
                                      ("original", "rva", hex(unit[1] - 1)), ("rebuilt", "export", other[2][0]),
                                      ("original", "boundary", other[0]), ("rebuilt", "boundary", other[0])):
                changed = copy.deepcopy(recipe)
                changed["functions"][0][key][field] = value
                with self.subTest(rule=rule, field=field, value=value), self.assertRaises(gate.GateError):
                    gate.recipe_policy(changed)

    def test_required_predecessor_and_owners(self):
        image = SimpleNamespace(data=bytes(gate.ACTIVATION_BYTES))
        for rule, _, _unit, prefix, _headers in CASES:
            inspect, _compare = gate.reviewed_leaf_readers(rule)
            with self.assertRaisesRegex(gate.GateError, "target identity"):
                inspect(SimpleNamespace(data=b"wrong"))
            with patch.object(gate, "sha", return_value=gate.ACTIVATION_SHA256), patch.object(
                    gate, "check_activation_image"), patch.object(gate, prefix + "_neighbours") as check:
                check.side_effect = gate.GateError("wrong return")
                with self.assertRaisesRegex(gate.GateError, "wrong return"):
                    inspect(image)
                check.side_effect = None
                with patch.dict(gate.REVIEWED_LEAVES[rule], {"validate_owners": self.reject_owner}):
                    with self.assertRaisesRegex(gate.GateError, "owner mismatch"):
                        inspect(image)
                self.assertEqual(check.call_count, 2)

    @staticmethod
    def reject_owner(image):
        raise gate.GateError("owner mismatch")

    def test_empty_short_long_and_unknown_instructions(self):
        for _rule, _, unit, prefix, _headers in CASES:
            check = getattr(gate, prefix + "_flow")
            for n in (0, 1, unit[2] - 1, unit[2] + 1, 256):
                with self.assertRaisesRegex(gate.GateError, "length"):
                    check(bytes(n))
            with self.assertRaises(gate.GateError):
                gate.reviewed_leaf_flow(unit, bytes(unit[2]))

    def test_registration_slots_must_be_unique_and_relocated(self):
        for entries in ([], [(1, 8), (1, 8)], [(1, 4)], [(1, 8), (2, 2)]):
            image = SimpleNamespace(relocations=entries)
            with self.assertRaisesRegex(gate.GateError, "DIR64"):
                gate.leaf_and_wrapper_slots(image, 0x1000, 0x1020, 0x1030)

    def test_unwind_size_and_digest_are_both_required(self):
        content = bytes(12)
        image = SimpleNamespace(base=0, span=lambda *_: content, offset=lambda *_, **kw: 0, unwind={0x100: 12})
        self.assertEqual(content, gate.checked_unwind_range(image, 0x100, 12, gate.sha(content)))
        for size, digest in ((11, gate.sha(content)), (12, gate.sha(content[:-1]))):
            with self.assertRaisesRegex(gate.GateError, "unwind record"):
                gate.checked_unwind_range(image, 0x100, size, digest)


if __name__ == "__main__":
    unittest.main()
