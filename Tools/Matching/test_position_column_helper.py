"""Synthetic fixtures for the two-argument position column helper."""
import copy
import struct
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate
from test_probe_positions import compiler_object, image


def helper(sentinel=402, reflect=37):
    def end(register):
        return bytes([0x2B, register, 0x45, 0x85, 0xC0, 0x0F, 0x45, 0xC1, 0xC3])

    code = bytearray([0x44, 0x8B, 0xC1])
    code.extend(struct.pack("<BI", 0xB8, sentinel))
    code.extend([0x83, 0xFA, 4, 0x7F, 16])
    code.extend(struct.pack("<BI", 0xB9, reflect))
    code.extend([0x8B, 0xC2])
    code.extend(end(0xCA))
    code.extend([0x83, 0xFA, 6, 0x7F, 27])
    code.extend(struct.pack("<BIBI", 0xB9, 97, 0xB8, 29))
    code.extend([0x0F, 0x44, 0xC1])
    code.extend(struct.pack("<BI", 0xB9, reflect))
    code.extend(end(0xC8))
    code.extend([0x83, 0xFA, 11, 0x7F, 3, 0x8D, 0x42, 0xF9])
    code.extend(struct.pack("<BI", 0xB9, reflect))
    code.extend(end(0xC8))
    return bytes(code)


def original():
    raw = image(True, helper())
    end = 0x210 + len(helper())
    raw[end:0x270] = bytes([0xCC]) * (0x270 - end)
    return raw


class ColumnHelperBody(unittest.TestCase):
    def compare(self, linked, obj=None):
        raw = original()
        with patch.multiple(gate, COLUMN_HELPER_UNIT=("leaf", 0x1010, 83), ACTIVATION_BYTES=len(raw),
                            ACTIVATION_SHA256=gate.sha(raw), column_helper_entries=lambda _: None):
            left = gate.column_helper_originals(gate.Image(raw))
            row, = gate.compare_column_helper(left, gate.Image(image(code=linked)), obj or compiler_object(linked))
        return row

    def test_complete_body_and_constant_changes(self):
        row = self.compare(helper())
        self.assertEqual(row["status"], "matched")
        self.assertEqual(row["original"]["entryAnchor"], "pe-position-column-helper")
        self.assertEqual(row["rebuilt"]["entryAnchor"], "pe-export")
        for code, first in ((helper(401), 4), (helper(reflect=38), 14)):
            row = self.compare(code)
            self.assertEqual((row["status"], row["firstDifferentByte"]), ("mismatch", first))

    def test_all_operations_and_truncations(self):
        code = helper()
        constants = {i + j for i in (4, 14, 35, 40, 48, 70) for j in range(4)}
        for i in range(len(code)):
            with self.assertRaises(gate.GateError):
                gate.check_column_helper_flow(code[:i])
            if i not in constants:
                changed = bytearray(code)
                changed[i] ^= 0x80
                with self.subTest(index=i), self.assertRaises(gate.GateError):
                    gate.check_column_helper_flow(changed)
        with self.assertRaises(gate.GateError):
            gate.check_column_helper_flow(code + bytes(1))

    def test_branch_destination_and_missing_return(self):
        for index in (12, 33, 65):
            for target in (-1, 0, 6, 28, 62, 70, 83):
                code = bytearray(helper())
                struct.pack_into("<b", code, index, target - index - 1)
                with self.assertRaises(gate.GateError):
                    gate.check_column_helper_flow(code)
        for index in (28, 60, 82):
            code = bytearray(helper())
            code[index] = 0x90
            with self.assertRaises(gate.GateError):
                gate.check_column_helper_flow(code)

    def test_object_disagreement_fixup_and_linked_extent(self):
        obj = compiler_object(helper())
        struct.pack_into("<H", obj, 20 + 2 * 40 + 32, 1)
        for bad in (obj, compiler_object(helper(13))):
            with self.assertRaises(gate.GateError):
                self.compare(helper(), bad)
        for code in (helper()[:-1], helper() + bytes([0xCC])):
            with self.assertRaises(gate.GateError):
                self.compare(code)

    def test_slot_ownership_and_metadata(self):
        for change in ("unwind", "fixup", "export", "preceding", "tail", "alignment"):
            raw = original()
            if change == "preceding":
                raw[0x20F] = 0
            if change == "tail":
                raw[0x26F] = 0
            im = gate.Image(raw)
            start = im.base + 0x1010
            if change == "unwind":
                im.unwind[start + 3] = 2
            if change == "fixup":
                im.relocations.append((start + 64, 8))
            if change == "export":
                im.exports["alias"] = start + 16
            with self.subTest(change=change), self.assertRaises(gate.GateError):
                gate.read_activation_slot(im, start + int(change == "alignment"), 83, original=True,
                                          flow=gate.check_column_helper_flow)

    def test_indirect_references_and_caller_checks(self):
        with patch.multiple(gate, COLUMN_HELPER_UNIT=("leaf", 0x1010, 83), COLUMN_HELPER_CALLERS={},
                            COLUMN_HELPER_SITES=()):
            for offset in (0x1010, 0x1011, 0x1052, 0x1062, 0x106F):
                raw = original()
                struct.pack_into("<Q", raw, 0x500, 0x180000000 + offset)
                with self.assertRaisesRegex(gate.GateError, "helper pointer"):
                    gate.column_helper_entries(gate.Image(raw))
        self.assertEqual(len(set(gate.COLUMN_HELPER_SITES)), 14)
        self.assertEqual(len(gate.COLUMN_HELPER_CALLERS), 7)
        with self.assertRaises(gate.GateError):
            gate.column_helper_originals(gate.Image(original()))


class ColumnHelperScope(unittest.TestCase):
    def setUp(self):
        prefix = "config/recipes/steam_27397970_position_column_helper"
        template = prefix + ".example.json"
        self.recipe = integrate.read(integrate.ROOT / template)
        self.targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        self.units = [
            dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                 target=self.recipe["target"], boundary=gate.COLUMN_HELPER_POLICY, source=gate.COLUMN_HELPER_SOURCE,
                 recipe=prefix + ".local.json", recipe_template=template)
            for f in gate.column_helper_manifest()
        ]

    def test_one_unit(self):
        self.assertEqual(len(self.units), 1)
        self.assertEqual(self.units[0]["body_bytes"], 83)
        self.assertEqual(gate.COLUMN_HELPER_POLICY, gate.recipe_policy(self.recipe))
        integrate.validate_callbacks(integrate.ROOT, self.units, self.targets)

    def test_unreviewed_units_inputs_or_selectors(self):
        funcs = self.recipe["functions"]
        for change in ({"inputs": []}, {"inputs": [gate.COLUMN_SOURCE]}, {"target": "steam-current"},
                       {"functions": gate.column_manifest() + funcs},
                       {"functions": funcs + gate.column_manifest()}, {"functions": [funcs[0]] * 2}):
            with self.assertRaises(gate.GateError):
                gate.recipe_policy({**self.recipe, **change})
        for side, field, value in (("original", "rva", "0x2bba01"), ("original", "size", 83.0),
                                   ("original", "size", 13), ("original", "mask", True),
                                   ("rebuilt", "boundary", gate.COLUMN_POLICY), ("rebuilt", "export", "alias")):
            recipe = copy.deepcopy(self.recipe)
            recipe["functions"][0][side][field] = value
            with self.assertRaises(gate.GateError):
                gate.recipe_policy(recipe)

    def test_wrong_scope_and_source(self):
        units = self.units
        for change in ({"source": gate.COLUMN_SOURCE}, {"recipe": "other.local.json"}, {"target": "steam-current"},
                       {"name": "alias"}, {"body_bytes": 17}):
            with self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, [dict(units[0], **change), *units[1:]], self.targets)
        for invalid in ([*units, units[0]], [*units, dict(units[0], boundary=integrate.CHAIN)]):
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
