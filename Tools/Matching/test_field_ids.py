"""Synthetic fixtures for the complete two-predicate field visitor rule."""
import copy
import struct
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate
from test_probe_positions import compiler_object, image


def choose(first=1317, second=1549):
    def compare(key, offset):
        return struct.pack("<HIBb", 0xF981, key, 0x74, offset)

    return compare(first, 11) + compare(second, 3) + struct.pack("<HBBIB", 0xC033, 0xC3, 0xB8, 1, 0xC3)


class FieldIDArtifacts(unittest.TestCase):
    def setUp(self):
        raw = self.original = image(True, choose())
        raw[0x229:0x230] = bytes([0xCC]) * 7
        settings = patch.multiple(
            gate, FIELD_IDS={"leaf": (0x1010, 25, 0x1030, 0, 0, 0x1040, 0x1050)},
            ACTIVATION_BYTES=len(raw), ACTIVATION_SHA256=gate.sha(raw), field_id_entries=lambda _: None)
        settings.start()
        self.addCleanup(settings.stop)

    def verify(self, code, obj=None):
        originals = gate.field_id_originals(gate.Image(self.original))
        rebuilt = gate.Image(image(code=code))
        row, = gate.compare_field_ids(originals, rebuilt, obj or compiler_object(code))
        return row

    def test_exact_or_changed_first_and_second_constant(self):
        row = self.verify(choose())
        self.assertEqual(row["status"], "matched")
        self.assertEqual(row["original"]["entryAnchor"], "pe-field-id")
        self.assertEqual(row["rebuilt"]["entryAnchor"], "pe-export")
        for changed, expected in ((choose(first=1318), 2), (choose(second=1548), 10)):
            row = self.verify(changed)
            self.assertEqual((row["status"], row["firstDifferentByte"]), ("mismatch", expected))

    def test_nonlocal_branches_and_truncated_returns(self):
        raw = choose()
        for i in range(len(raw)):
            with self.assertRaises(gate.GateError):
                gate.check_field_id_flow(raw[:i])
            if i not in (*range(2, 6), *range(10, 14)):
                bad = bytearray(raw)
                bad[i] ^= 0x80
                with self.subTest(index=i), self.assertRaises(gate.GateError):
                    gate.check_field_id_flow(bad)
        for i in (7, 15):
            for target in (0, 3, 8, 20, 25):
                bad = bytearray(raw)
                struct.pack_into("<b", bad, i, target - i - 1)
                with self.assertRaises(gate.GateError):
                    gate.check_field_id_flow(bad)

    def test_object_disagreement_and_unsupported_fixup(self):
        obj = compiler_object(choose())
        struct.pack_into("<H", obj, 20 + 2 * 40 + 32, 1)
        for bad in (obj, compiler_object(choose(first=1318))):
            with self.assertRaises(gate.GateError):
                self.verify(choose(), bad)

    def test_wrong_image_and_invalid_boundary(self):
        for where in (0x20F, 0x229, 0x22F):
            raw = self.original.copy()
            raw[where] = 0
            with self.assertRaisesRegex(gate.GateError, "identity"):
                gate.field_id_originals(gate.Image(raw))
            with self.assertRaises(gate.GateError):
                gate.field_id_body(gate.Image(raw), 0x180001010, 25, original=True)

    def test_substituted_pointer_before_field_visit(self):
        def instruction(_, site, fmt):
            if site == 0x2B2697:
                return 0x4C, 0x8B, 0xFA
            if site == 0x2B26A1:
                return 0x48, 0x8B, 0xF0
            if site == 0x2B269C:
                return 0xE8, 0x2474E0 - site - 5
            self.assertEqual((site, fmt), (0x2474E0, "3Bi"))
            return 0x48, 0x8D, 0x05, 0x1010 - site - 7

        with patch.object(gate, "read_instruction", side_effect=instruction):
            with self.assertRaisesRegex(gate.GateError, "substituted"):
                gate.field_id_visits(None)


class FieldIDScope(unittest.TestCase):
    def setUp(self):
        prefix = "config/recipes/steam_27397970_field_ids"
        template = prefix + ".example.json"
        self.recipe = integrate.read(integrate.ROOT / template)
        self.targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        self.units = [
            dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                 target=self.recipe["target"], boundary=gate.FIELD_ID_POLICY, source=gate.FIELD_ID_SOURCE,
                 recipe=prefix + ".local.json", recipe_template=template)
            for f in gate.field_id_manifest()
        ]

    def test_seven_positions_and_two_owners(self):
        self.assertEqual(2, len(self.units))
        self.assertEqual(37, sum(u["body_bytes"] for u in self.units))
        self.assertEqual(7, len(set(gate.FIELD_ID_VISITS)))
        self.assertEqual({(413, 24), (423, 0)}, {item[3:5] for item in gate.FIELD_IDS.values()})
        self.assertEqual(gate.FIELD_ID_POLICY, gate.recipe_policy(self.recipe))
        integrate.validate_callbacks(integrate.ROOT, self.units, self.targets)

    def test_mixed_alias_and_truncated_recipe(self):
        funcs = self.recipe["functions"]
        for change in ({"inputs": []}, {"inputs": [gate.CHAIN_SOURCE]}, {"target": "steam-current"},
                       {"functions": funcs[:-1]}, {"functions": funcs[::-1]},
                       {"functions": funcs + gate.chain_manifest()}, {"functions": [funcs[0]] * 2}):
            with self.assertRaises(gate.GateError):
                gate.recipe_policy({**self.recipe, **change})
        for side, field, value in (("original", "rva", "0x1010"), ("original", "size", 25.0),
                                   ("original", "size", 24), ("original", "mask", True),
                                   ("rebuilt", "boundary", gate.CHAIN_POLICY), ("rebuilt", "export", "alias")):
            recipe = copy.deepcopy(self.recipe)
            recipe["functions"][0][side][field] = value
            with self.assertRaises(gate.GateError):
                gate.recipe_policy(recipe)

    def test_wrong_scope_and_source(self):
        units = self.units
        for change in ({"source": gate.CHAIN_SOURCE}, {"recipe": "other.local.json"}, {"target": "steam-current"},
                       {"boundary": integrate.LEAF}, {"name": units[1]["name"]}, {"body_bytes": 17}):
            with self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, [dict(units[0], **change), *units[1:]], self.targets)
        for invalid in (units[:-1], [*units, units[0]], [*units, dict(units[0], boundary=integrate.CHAIN)]):
            with self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, invalid, self.targets)
        with patch.object(integrate, "file_identity", return_value={"sha256": "0" * 64}):
            with self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, units, self.targets)

    def test_changed_toolchain(self):
        for change in ("compiler", "flags", "backend"):
            recipe = copy.deepcopy(self.recipe)
            if change == "compiler":
                recipe["tools"]["cc"]["sha256"] = "0" * 64
            elif change == "flags":
                recipe["commands"][0].append("/Od")
            else:
                recipe["toolchainFiles"].pop()
            with patch.object(integrate, "read", return_value=recipe):
                with self.assertRaises(integrate.IntegrationError):
                    integrate.validate_callbacks(integrate.ROOT, self.units, self.targets)


if __name__ == "__main__":
    unittest.main()
