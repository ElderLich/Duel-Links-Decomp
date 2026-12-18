"""Scope and failure checks for Steam lookup recipes, without private images."""
import copy
import struct
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate


class LookupScopeTests(unittest.TestCase):
    def cases(self):
        for stem, policy in (("tuner_count", gate.TUNER_POLICY),
                             ("tuner_mode", gate.TUNER_MODE_POLICY),
                             ("card_search", gate.CARD_SEARCH_POLICY),
                             *((stem, rule) for rule, (stem, _) in integrate.STEAM_LEAVES.items())):
            prefix = "config/recipes/steam_27397970_" + stem
            template = prefix + ".example.json"
            recipe = integrate.read(integrate.ROOT / template)
            entries = [
                dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                     boundary=policy, target=recipe["target"], source=recipe["inputs"][0],
                     recipe=prefix + ".local.json", recipe_template=template)
                for f in recipe["functions"]
            ]
            yield recipe, entries

    def test_reviewed_leaves_reject_mixed_manifests_and_bad_ranges(self):
        self.assertEqual(set(gate.REVIEWED_LEAVES), set(integrate.STEAM_LEAVES))
        for policy, proof in gate.REVIEWED_LEAVES.items():
            unit = proof["unit"]
            original, compare = gate.reviewed_leaf_readers(policy)
            with self.subTest(rule=policy), self.assertRaises(gate.GateError):
                original(SimpleNamespace(data=b"short"))
            for size in (0, unit[2] - 1, unit[2], unit[2] + 1):
                with self.subTest(rule=policy, size=size), self.assertRaises(gate.GateError):
                    gate.reviewed_leaf_flow(unit, bytes(size))
            for other in set(gate.REVIEWED_LEAVES) - {policy}:
                mixed = gate.reviewed_leaf_manifest(policy) + gate.reviewed_leaf_manifest(other)
                with self.subTest(rule=policy, other=other), self.assertRaises(gate.GateError):
                    gate.recipe_policy(dict(target=gate.ACTIVATION_TARGET, functions=mixed, inputs=proof["inputs"]))

    def test_complete_recipe_only(self):
        for recipe, entries in self.cases():
            policy = entries[0]["boundary"]
            self.assertEqual(gate.recipe_policy(recipe), policy)
            functions = recipe["functions"]
            for change in ({"target": "steam-current"}, {"inputs": ["another.cpp"]},
                           {"functions": functions * 2}, {"functions": functions[:-1]}):
                with self.subTest(change=change), self.assertRaises(gate.GateError):
                    gate.recipe_policy({**recipe, **change})
            for side, field, value in (("original", "rva", "0x0"), ("original", "size", 1),
                                       ("original", "size", float(entries[0]["body_bytes"])),
                                       ("rebuilt", "export", "alias"), ("rebuilt", "boundary", "leaf-return-u32")):
                altered = copy.deepcopy(recipe)
                altered["functions"][0][side][field] = value
                with self.subTest(field=field), self.assertRaises(gate.GateError):
                    gate.recipe_policy(altered)

    def test_integration_pins_scope_source_and_recipe(self):
        targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        for recipe, entries in self.cases():
            def validate(units):
                integrate.validate_callbacks(integrate.ROOT, units, targets)
            validate(entries)
            if len(entries) > 1:
                with self.assertRaises(integrate.IntegrationError):
                    validate(entries[:1])
            for change in ({"name": "alias"}, {"source": "other.cpp"}, {"body_bytes": 1},
                           {"original_rva": "0x1000"}, {"recipe": "config/unreviewed.local.json"}):
                with self.subTest(change=change), self.assertRaises(integrate.IntegrationError):
                    validate([{**entries[0], **change}] + entries[1:])
            with patch.object(integrate, "file_identity", return_value={"sha256": "0"*64}):
                with self.assertRaises(integrate.IntegrationError):
                    validate(entries)
            altered = copy.deepcopy(recipe)
            altered["commands"][0].append("/DNEW_FLAG=1")
            with patch.object(integrate, "read", return_value=altered):
                with self.assertRaises(integrate.IntegrationError):
                    validate(entries)

    def test_no_unpinned_steam_image(self):
        for check in (gate.tuner_originals, gate.tuner_mode_originals, gate.card_search_originals):
            with self.assertRaisesRegex(gate.GateError, "target identity"):
                check(SimpleNamespace(data=b"short"))

    def test_tuner_mode_rejects_wrong_partition_and_extent(self):
        for size in (119, 121):
            with self.assertRaisesRegex(gate.GateError, "length"):
                gate.tuner_mode_flow(bytes(size))
        for key, op, distance, why in ((21959, 0x7F, 55, "operation"), (21960, 0x7E, 55, "operation"),
                                       (21960, 0x7F, 54, "branch"), (21960, 0x7F, 56, "branch")):
            prefix = struct.pack("<2BiBb", 0x81, 0xF9, key, op, distance)
            with self.subTest(key=key, op=op), self.assertRaisesRegex(gate.GateError, why):
                gate.tuner_mode_flow(prefix.ljust(120, b"\0"))

    def test_tuner_mode_rejects_tuner_count_manifest_and_mixed_rules(self):
        recipe, entries = next((r, u) for r, u in self.cases() if u[0]["boundary"] == gate.TUNER_MODE_POLICY)
        for group in (gate.tuner_manifest(), gate.tuner_manifest() + gate.tuner_mode_manifest()):
            with self.assertRaises(gate.GateError):
                gate.recipe_policy({**recipe, "functions": group})
        targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        other = {**entries[0], "boundary": gate.TUNER_POLICY}
        with self.assertRaises(integrate.IntegrationError):
            integrate.validate_callbacks(integrate.ROOT, [other, *entries], targets)

    def test_tuner_mode_disallows_changed_caller_and_alias(self):
        fake = SimpleNamespace(base=0, offset=lambda *args, **kwargs: 0,
                               span=lambda offset, length: bytes(length))
        with self.assertRaisesRegex(gate.GateError, "Changed callback witness"):
            gate.tuner_mode_callers(fake)
        for entry in ("0x3167f1", "0x316800", "0x316870"):
            recipe = next(r for r, u in self.cases() if u[0]["boundary"] == gate.TUNER_MODE_POLICY)
            recipe["functions"][0]["original"]["rva"] = entry
            with self.subTest(entry=entry), self.assertRaises(gate.GateError):
                gate.recipe_policy(recipe)

    def test_tuner_switch_rejects_bad_tail_and_false_branches(self):
        with self.assertRaisesRegex(gate.GateError, "Fusion export"):
            gate.tuner_callers(SimpleNamespace(base=0, exports={}))
        fake = SimpleNamespace(base=0, exports={gate.TUNER_EXPORT: gate.TUNER_THUNK})
        with patch.object(gate, "read_instruction", return_value=(0xE9, 0)):
            with self.assertRaisesRegex(gate.GateError, "Fusion tail"):
                gate.tuner_callers(fake)
        for size in (103, 105):
            with self.assertRaisesRegex(gate.GateError, "size"):
                gate.tuner_flow(bytes(size))
        for key, op, distance, why in ((12782, 0x7F, 40, "operation"), (12781, 0x7E, 40, "operation"),
                                       (12781, 0x7F, 39, "branch")):
            prefix = struct.pack("<2BiBb", 0x81, 0xF9, key, op, distance)
            with self.subTest(key=key, op=op), self.assertRaisesRegex(gate.GateError, why):
                gate.tuner_flow(prefix.ljust(104, b"\0"))


if __name__ == "__main__":
    unittest.main()
