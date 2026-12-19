"""Public contract checks for the separately reviewed indexed record classifier."""
from copy import deepcopy
from pathlib import Path
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate


ROOT = Path(__file__).resolve().parents[2]
TEMPLATE = "config/recipes/steam_27397970_record_flag_index.example.json"


class RecordFlagIndexTests(unittest.TestCase):
    def test_index_only(self):
        recipe = integrate.read(ROOT / TEMPLATE)
        self.assertEqual(gate.recipe_policy(recipe), "record-flag-index-x64-v1")
        self.assertEqual(recipe["functions"], gate.flag_index_manifest())
        self.assertEqual(recipe["inputs"], ["Source/steam_27397970/record_flag_index.cpp",
                                            "include/duel_property_record.h", "include/duel_flag_index.h"])
        entries = recipe["functions"]
        self.assertEqual(len(entries), 1)
        self.assertEqual(entries[0]["original"]["rva"], "0xccf6b0")
        self.assertEqual(entries[0]["original"]["size"], 166)
        for updates in (dict(target="steam-current"), dict(inputs=recipe["inputs"][1:]),
                        dict(inputs=recipe["inputs"][:2]), dict(inputs=recipe["inputs"][::2]),
                        dict(functions=gate.flag_manifest() + entries), dict(functions=entries * 2)):
            with self.subTest(updates=updates), self.assertRaises(gate.GateError):
                gate.recipe_policy({**recipe, **updates})
        for side, field, value in (("original", "rva", "0xccf620"), ("rebuilt", "export", "classifyFlag16"),
                                   ("original", "size", 166.0), ("original", "boundary", gate.FLAG_POLICY),
                                   ("rebuilt", "boundary", gate.PROPERTY_POLICY)):
            bad = deepcopy(recipe)
            bad["functions"][0][side][field] = value
            with self.subTest(field=field), self.assertRaises(gate.GateError):
                gate.recipe_policy(bad)

    def test_index_callback(self):
        targets = integrate.read(ROOT / "config/targets.json")["targets"]
        unit = dict(name="classifyFlag", original_rva="0xccf6b0", body_bytes=166, source=gate.FLAG_INDEX_INPUTS[0],
                    boundary=gate.FLAG_INDEX_POLICY, target=gate.ACTIVATION_TARGET,
                    recipe=TEMPLATE.replace(".example.", ".local."), recipe_template=TEMPLATE)
        integrate.validate_callbacks(ROOT, [unit], targets)
        with self.assertRaises(integrate.IntegrationError):
            integrate.validate_callbacks(ROOT, [unit, unit], targets)
        for field, value in (("body_bytes", 166.0), ("name", "alias"), ("source", gate.FLAG_INPUTS[0]),
                             ("original_rva", "0xccf760"), ("recipe", "other.local.json")):
            with self.subTest(field=field), self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(ROOT, [{**unit, field: value}], targets)

    def test_all_callers_and_neighbors_required(self):
        image = SimpleNamespace(data=bytes(gate.ACTIVATION_BYTES))
        with self.assertRaisesRegex(gate.GateError, "identity"):
            gate.flag_index_originals(image)
        with patch.object(gate, "ACTIVATION_SHA256", gate.sha(image.data)), patch.object(gate, "check_activation_image"):
            with patch.object(gate, "flag_witnesses") as bounds, patch.object(gate, "flag_bodies") as four:
                with patch.object(gate, "flag_index_callers") as calls, patch.object(gate, "flag_index_bodies") as body:
                    for part in (bounds, four, calls):
                        part.side_effect = gate.GateError("witness")
                        with self.assertRaisesRegex(gate.GateError, "witness"):
                            gate.flag_index_originals(image)
                        part.side_effect = None
                        body.assert_not_called()
                    gate.flag_index_originals(image)
                    body.assert_called_once_with(image, True)

    def test_index_extent_and_names(self):
        for size in (0, 149, 165, 166, 167):
            with self.assertRaises(gate.GateError):
                gate.flag_index_flow(bytes(size))
        for size, name, addr in ((149, "classifyFlag", 4096), (176, "classifyFlag", 4096),
                                 (166, "classifyFlag15", 4096), (166, "classifyFlag", 4097)):
            image = SimpleNamespace(base=0, sections=[dict(exec=True, va=4096, file_size=size)], exports={name: addr})
            with patch.object(gate, "check_linked_predicates"), self.assertRaises(gate.GateError):
                gate.flag_index_bodies(image, False)

    def test_index_object_disagreement(self):
        original = {"classifyFlag": {"hex": "01"}}
        with patch.object(gate, "flag_index_bodies", return_value=original):
            with patch.object(gate, "read_predicate_object", return_value={"classifyFlag": bytes([2])}):
                with self.assertRaisesRegex(gate.GateError, "disagree"):
                    gate.compare_flag_index(original, None, b"")


if __name__ == "__main__":
    unittest.main()
