"""Contract tests for the two Steam group readers."""
import copy
from pathlib import Path
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate


ROOT = Path(__file__).resolve().parents[2]
TEMPLATE = "config/recipes/steam_27397970_record_groups.example.json"


class RecordGroupTests(unittest.TestCase):
    def test_complete_recipe(self):
        recipe = integrate.read(ROOT / TEMPLATE)
        self.assertEqual("record-group-checks-x64-v1", gate.recipe_policy(recipe))
        self.assertEqual(recipe["functions"], gate.group_manifest())
        self.assertEqual(recipe["inputs"], ["Source/steam_27397970/record_groups.cpp",
                                            "include/duel_property_record.h"])
        functions = recipe["functions"]
        for edits in ({"inputs": recipe["inputs"][:1]}, {"inputs": recipe["inputs"][1:]},
                      {"functions": functions[:-1]}, {"functions": functions[::-1]},
                      {"functions": functions + functions[:1]}, {"target": "steam-current"}):
            with self.subTest(edits=edits), self.assertRaises(gate.GateError):
                gate.recipe_policy({**recipe, **edits})
        for i in range(2):
            for side, field, value in (("original", "rva", "0xccfa30"), ("original", "size", 38.0),
                                       ("original", "size", 23), ("rebuilt", "export", "alias"),
                                       ("original", "boundary", gate.FIELD_ID_POLICY)):
                other = copy.deepcopy(recipe)
                other["functions"][i][side][field] = value
                with self.subTest(i=i, field=field), self.assertRaises(gate.GateError):
                    gate.recipe_policy(other)

    def test_missing_and_repeated_units(self):
        targets = integrate.read(ROOT / "config/targets.json")["targets"]
        units = [dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                      source=gate.GROUP_INPUTS[0], boundary=gate.GROUP_POLICY, target=gate.ACTIVATION_TARGET,
                      recipe=TEMPLATE.replace(".example.", ".local."), recipe_template=TEMPLATE)
                 for f in gate.group_manifest()]
        integrate.validate_callbacks(ROOT, units, targets)
        for group in (units[:1], units[1:], [units[1], *units[1:]], [*units, units[0]]):
            with self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(ROOT, group, targets)
        for key, value in (("source", "other.cpp"), ("recipe", "other.local.json"), ("body_bytes", 38.0),
                           ("name", "alias"), ("original_rva", "0xccfa31")):
            with self.subTest(key=key), self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(ROOT, [{**units[0], key: value}, *units[1:]], targets)

    def test_all_witnesses_are_required(self):
        image = SimpleNamespace(data=bytes(gate.ACTIVATION_BYTES))
        with self.assertRaisesRegex(gate.GateError, "identity"):
            gate.group_originals(image)
        with patch.object(gate, "ACTIVATION_SHA256", gate.sha(image.data)), \
                patch.object(gate, "check_activation_image"), \
                patch.object(gate, "group_witnesses") as records, \
                patch.object(gate, "group_owners") as owners, \
                patch.object(gate, "group_bodies") as bodies:
            records.side_effect = gate.GateError("host")
            with self.assertRaisesRegex(gate.GateError, "host"):
                gate.group_originals(image)
            records.side_effect = None
            owners.side_effect = gate.GateError("alias")
            with self.assertRaisesRegex(gate.GateError, "alias"):
                gate.group_originals(image)
            bodies.assert_not_called()
            owners.side_effect = None
            gate.group_originals(image)
            bodies.assert_called_once_with(image, True)

    def test_reject_bad_slots_and_code(self):
        for entries in ([], [(1, 8), (1, 8)], [(1, 4)]):
            with self.assertRaises(gate.GateError):
                gate.group_owners(SimpleNamespace(relocations=entries))
        for name in (*gate.GROUP_READERS, 'other'):
            for size in (0, 37, 38, 39, 45, 46, 47):
                with self.assertRaises(gate.GateError):
                    gate.group_flow(bytes(size), name)

    def test_linked_order_extent_and_names(self):
        image = SimpleNamespace(sections=[dict(exec=True, va=4096, file_size=94)],
                                exports={name: 4096 + 48 * i for i, name in enumerate(gate.GROUP_READERS)})
        with patch.object(gate, "check_linked_predicates"):
            for count in (84, 93, 95):
                image.sections[0]["file_size"] = count
                with self.assertRaisesRegex(gate.GateError, "extent"):
                    gate.group_bodies(image, False)
            image.sections[0]["file_size"] = 94
            image.exports["classifyGroup20Or21"] += 1
            with self.assertRaisesRegex(gate.GateError, "order"):
                gate.group_bodies(image, False)
            image.exports.pop("hasCombinedGroups")
            with self.assertRaisesRegex(gate.GateError, "exports"):
                gate.group_bodies(image, False)


if __name__ == "__main__":
    unittest.main()
