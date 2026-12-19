"""Narrow contract for the three adjacent Steam mask queries."""
import copy
from pathlib import Path
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate


ROOT = Path(__file__).resolve().parents[2]
TEMPLATE = "config/recipes/steam_27397970_mask_queries.example.json"
UNITS = {"countSetBits": (0x23EFC0, 84), "countSetBits64": (0x23F020, 197),
         "firstMarkedPosition": (0x23F0F0, 70)}


class MaskQueryTests(unittest.TestCase):
    def test_exact_unit(self):
        recipe = integrate.read(ROOT / TEMPLATE)
        self.assertEqual(UNITS, gate.MASK_UNITS)
        self.assertEqual("mask-queries-x64-v1", gate.recipe_policy(recipe))
        self.assertEqual(recipe["functions"], gate.mask_manifest())
        self.assertEqual(recipe["inputs"], ["Source/steam_27397970/mask_queries.cpp"])
        rows = recipe["functions"]
        for edits in ({"inputs": []}, {"inputs": recipe["inputs"] * 2}, {"target": "steam-current"},
                      {"functions": rows[:-1]}, {"functions": rows[::-1]}, {"functions": rows + rows[:1]}):
            with self.subTest(edits=edits), self.assertRaises(gate.GateError):
                gate.recipe_policy({**recipe, **edits})
        for i, (name, (rva, size)) in enumerate(UNITS.items()):
            self.assertEqual(name, rows[i]["name"])
            for side, field, value in (("original", "rva", hex(rva + 1)), ("original", "size", float(size)),
                                       ("original", "size", size - 1), ("original", "size", size + 1),
                                       ("rebuilt", "export", "alias"), ("original", "boundary", gate.FIELD_ID_POLICY),
                                       ("rebuilt", "boundary", gate.PROPERTY_POLICY)):
                other = copy.deepcopy(recipe)
                other["functions"][i][side][field] = value
                with self.subTest(i=i, field=field), self.assertRaises(gate.GateError):
                    gate.recipe_policy(other)

    def test_scope_and_source(self):
        targets = integrate.read(ROOT / "config/targets.json")["targets"]
        units = [dict(name=name, original_rva=hex(rva), body_bytes=size, source=gate.MASK_SOURCE,
                      boundary=gate.MASK_POLICY, target=gate.ACTIVATION_TARGET,
                      recipe=TEMPLATE.replace(".example.", ".local."), recipe_template=TEMPLATE)
                 for name, (rva, size) in UNITS.items()]
        integrate.validate_callbacks(ROOT, units, targets)
        for group in (units[:1], units[1:], [units[1], *units[1:]], [*units, units[0]]):
            with self.subTest(group=group), self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(ROOT, group, targets)
        for key, value in (("source", "other.cpp"), ("recipe", "other.local.json"), ("body_bytes", 84.0),
                           ("name", "alias"), ("original_rva", "0x23efc1")):
            with self.subTest(key=key), self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(ROOT, [{**units[0], key: value}, *units[1:]], targets)
        with patch.object(integrate, "file_identity", return_value={"sha256": "0" * 64}), \
                self.assertRaises(integrate.IntegrationError):
            integrate.validate_callbacks(ROOT, units, targets)

    def test_all_witnesses_are_required(self):
        image = SimpleNamespace(data=bytes(gate.ACTIVATION_BYTES))
        with self.assertRaisesRegex(gate.GateError, "identity"):
            gate.mask_originals(image)
        with patch.object(gate, "ACTIVATION_SHA256", gate.sha(image.data)), \
                patch.object(gate, "check_activation_image"), \
                patch.object(gate, "mask_bounds") as bounds, \
                patch.object(gate, "mask_entries") as entries, \
                patch.object(gate, "mask_bodies") as bodies:
            bounds.side_effect = gate.GateError("extent")
            with self.assertRaisesRegex(gate.GateError, "extent"):
                gate.mask_originals(image)
            entries.assert_not_called()
            bounds.side_effect = None
            entries.side_effect = gate.GateError("alias")
            with self.assertRaisesRegex(gate.GateError, "alias"):
                gate.mask_originals(image)
            bodies.assert_not_called()
            entries.side_effect = None
            gate.mask_originals(image)
            bodies.assert_called_once_with(image, True)

    def test_boundaries_and_transfers(self):
        for name, (_, size) in UNITS.items():
            for n in (0, size - 1, size, size + 1):
                with self.subTest(name=name, n=n), self.assertRaises(gate.GateError):
                    gate.mask_flow(bytes(n), name)
        with self.assertRaises(gate.GateError):
            gate.mask_flow(bytes(84), "unknown")
        with patch.object(gate, "tuner_transfers", return_value=(set(), set())), \
                self.assertRaisesRegex(gate.GateError, "short transfer"):
            gate.mask_entries(None)
        with patch.object(gate, "tuner_transfers", return_value=({(1, 0x23F0F1)}, {(0x23F186, 0x23F10B)})), \
                patch.object(gate, "read_instruction", return_value=(0x43, 0x0F, 0xB7, 0x4C, 0x19, 122)), \
                self.assertRaisesRegex(gate.GateError, "interior"):
            gate.mask_entries(None)

    def test_isolated_link(self):
        image = SimpleNamespace(base=0, sections=[dict(exec=True, va=4096, file_size=374)],
                                exports={name: rva - 0x23EFC0 + 4096 for name, (rva, _) in UNITS.items()})
        with patch.object(gate, "check_linked_predicates"), patch.object(gate, "singleton_body") as read:
            self.assertEqual(list(UNITS), list(gate.mask_bodies(image, False)))
            self.assertEqual(3, read.call_count)
            for n in (351, 373, 375, 384):
                image.sections[0]["file_size"] = n
                with self.assertRaisesRegex(gate.GateError, "extent"):
                    gate.mask_bodies(image, False)
            image.sections[0]["file_size"] = 374
            image.sections[0]["va"] += 16
            with self.assertRaisesRegex(gate.GateError, "start"):
                gate.mask_bodies(image, False)
            image.sections[0]["va"] -= 16
            for key in UNITS:
                image.exports[key] += 1
                with self.assertRaisesRegex(gate.GateError, "order"):
                    gate.mask_bodies(image, False)
                image.exports[key] -= 1
            image.exports["alias"] = 4096
            with self.assertRaisesRegex(gate.GateError, "exports"):
                gate.mask_bodies(image, False)

    def test_each_object_body_must_agree(self):
        linked = {name: {"hex": "00"} for name in UNITS}
        for key in UNITS:
            objects = {name: bytes([name == key]) for name in UNITS}
            with patch.object(gate, "mask_bodies", return_value=linked), \
                    patch.object(gate, "read_predicate_object", return_value=objects), \
                    self.assertRaisesRegex(gate.GateError, "disagree"):
                gate.compare_masks({}, None, b"")


if __name__ == "__main__":
    unittest.main()
