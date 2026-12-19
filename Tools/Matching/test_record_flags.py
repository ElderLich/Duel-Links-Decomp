"""Public contract checks for the four fixed Steam record classifiers."""
from copy import deepcopy
from pathlib import Path
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate


ROOT = Path(__file__).resolve().parents[2]
TEMPLATE = "config/recipes/steam_27397970_record_flags.example.json"


class RecordFlagTests(unittest.TestCase):
    def test_exact_manifest_and_declared_inputs(self):
        recipe = integrate.read(ROOT / TEMPLATE)
        self.assertEqual(gate.recipe_policy(recipe), "record-flag-checks-x64-v1")
        self.assertEqual(recipe["functions"], gate.flag_manifest())
        self.assertEqual(recipe["inputs"], ["Source/steam_27397970/record_flags.cpp",
                                            "include/duel_property_record.h"])
        entries = recipe["functions"]
        self.assertEqual([(row["original"]["rva"], row["original"]["size"]) for row in entries],
                         [("0xccf620", 140), ("0xccf760", 149), ("0xccf800", 149), ("0xccf8a0", 149)])
        for updates in (dict(target="steam-current"), dict(inputs=recipe["inputs"][1:]),
                        dict(inputs=recipe["inputs"][:1]), dict(functions=entries[:-1]),
                        dict(functions=entries[::-1]), dict(functions=entries + entries[:1])):
            with self.subTest(updates=updates), self.assertRaises(gate.GateError):
                gate.recipe_policy({**recipe, **updates})
        for i, row in enumerate(entries):
            for side, field, value in (("original", "rva", "0xccf6b0"), ("rebuilt", "export", "alias"),
                                       ("original", "size", float(row["original"]["size"])),
                                       ("original", "boundary", gate.GROUP_POLICY),
                                       ("rebuilt", "boundary", gate.PROPERTY_POLICY)):
                bad = deepcopy(recipe)
                bad["functions"][i][side][field] = value
                with self.subTest(i=i, field=field), self.assertRaises(gate.GateError):
                    gate.recipe_policy(bad)

    def test_callback_identity(self):
        targets = integrate.read(ROOT / "config/targets.json")["targets"]
        units = [dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                      source=gate.FLAG_INPUTS[0], boundary=gate.FLAG_POLICY, target=gate.ACTIVATION_TARGET,
                      recipe=TEMPLATE.replace(".example.", ".local."), recipe_template=TEMPLATE)
                 for f in gate.flag_manifest()]
        integrate.validate_callbacks(ROOT, units, targets)
        for group in (units[:1], units[1:], [units[1], *units[1:]], [*units, units[0]]):
            with self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(ROOT, group, targets)
        for field, value in (("body_bytes", 140.0), ("name", "alias"), ("source", "other.cpp"),
                             ("original_rva", "0xccf6b0"), ("recipe", "other.local.json")):
            with self.subTest(field=field), self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(ROOT, [{**units[0], field: value}, *units[1:]], targets)

    def test_no_partial_original(self):
        image = SimpleNamespace(data=bytes(gate.ACTIVATION_BYTES))
        with self.assertRaisesRegex(gate.GateError, "identity"):
            gate.flag_originals(image)
        with patch.object(gate, "ACTIVATION_SHA256", gate.sha(image.data)), patch.object(gate, "check_activation_image"):
            with patch.object(gate, "flag_witnesses") as bounds, patch.object(gate, "flag_entries") as owners:
                with patch.object(gate, "flag_bodies") as bodies:
                    bounds.side_effect = gate.GateError("bounds")
                    with self.assertRaisesRegex(gate.GateError, "bounds"):
                        gate.flag_originals(image)
                    owners.assert_not_called()
                    bounds.side_effect = None
                    owners.side_effect = gate.GateError("owners")
                    with self.assertRaisesRegex(gate.GateError, "owners"):
                        gate.flag_originals(image)
                    bodies.assert_not_called()
                    owners.side_effect = None
                    gate.flag_originals(image)
                    bodies.assert_called_once_with(image, True)

    def test_flag_extent_and_names(self):
        exports = {k: 4096 + 160 * j for j, k in enumerate(sorted(gate.FLAG_READERS))}
        exports["classifyFlag16"] += 1
        for length in (587, 619, 620, 621):
            image = SimpleNamespace(base=0, sections=[dict(exec=True, va=4096, file_size=length)], exports=exports)
            with patch.object(gate, "check_linked_predicates"), patch.object(gate, "read_activation_slot", return_value=b""):
                image.offset = lambda *args: 0
                with self.assertRaises(gate.GateError):
                    gate.flag_bodies(image, False)
        for name in (*gate.FLAG_READERS, "classifyFlag"):
            for length in (0, 139, 140, 141, 148, 149, 150, 166):
                with self.assertRaises(gate.GateError):
                    gate.flag_flow(bytes(length), name)

    def test_object_disagreement(self):
        originals = {k: {"hex": "01"} for k in gate.FLAG_READERS}
        parts = {k: bytes([1]) for k in gate.FLAG_READERS}
        with patch.object(gate, "flag_bodies", return_value=originals):
            for name in gate.FLAG_READERS:
                with patch.object(gate, "read_predicate_object", return_value={**parts, name: bytes([2])}):
                    with self.assertRaisesRegex(gate.GateError, "disagree"):
                        gate.compare_flags(originals, None, b"")


if __name__ == "__main__":
    unittest.main()
