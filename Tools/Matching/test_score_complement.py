"""Synthetic fixtures for the signed cap and low-dword complement."""
import copy
import struct
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate
from test_probe_positions import compiler_object, image


def scalar(cap=40, base=53):
    body = bytearray(struct.pack("<BI", 0xB8, cap))
    body.extend([0x3B, 0xC8, 0x0F, 0x4F, 0xC8])
    body.extend(struct.pack("<BI", 0xB8, base))
    body.extend([0x2B, 0xC1, 0xC3])
    return bytes(body)


def original():
    raw = image(True, scalar())
    raw[0x222:0x230] = bytes([0xCC]) * 14
    return raw


class ScoreComplementBody(unittest.TestCase):
    def compare(self, linked, obj=None):
        raw = original()
        with patch.multiple(gate, SCORE_COMPLEMENT_UNIT=("leaf", 0x1010, 18), ACTIVATION_BYTES=len(raw),
                            ACTIVATION_SHA256=gate.sha(raw), score_complement_entries=lambda _: None):
            left = gate.score_complement_originals(gate.Image(raw))
            row, = gate.compare_score_complement(left, gate.Image(image(code=linked)), obj or compiler_object(linked))
        return row

    def test_exact_and_changed_constants(self):
        row = self.compare(scalar())
        self.assertEqual(row["status"], "matched")
        self.assertEqual(row["original"]["entryAnchor"], "pe-score-complement")
        self.assertEqual(row["rebuilt"]["entryAnchor"], "pe-export")
        for code, first in ((scalar(41), 1), (scalar(base=54), 11), (scalar(42, 55), 1)):
            row = self.compare(code)
            self.assertEqual((row["status"], row["firstDifferentByte"]), ("mismatch", first))

    def test_complete_operations_only(self):
        code = scalar()
        for i in range(len(code)):
            with self.assertRaises(gate.GateError):
                gate.check_score_complement_flow(code[:i])
            if i not in (*range(1, 5), *range(11, 15)):
                for value in (0x01, 0x80):
                    changed = bytearray(code)
                    changed[i] ^= value
                    with self.subTest(index=i, value=value), self.assertRaises(gate.GateError):
                        gate.check_score_complement_flow(changed)
        with self.assertRaises(gate.GateError):
            gate.check_score_complement_flow(code + bytes(1))

    def test_signed_comparison(self):
        for op in range(0x40, 0x4F):
            code = bytearray(scalar())
            code[8] = op
            with self.assertRaises(gate.GateError):
                gate.check_score_complement_flow(code)

    def test_relocation_object_and_extent(self):
        obj = compiler_object(scalar())
        struct.pack_into("<H", obj, 20 + 2 * 40 + 32, 1)
        for bad in (obj, compiler_object(scalar(base=72))):
            with self.assertRaises(gate.GateError):
                self.compare(scalar(), bad)
        for code in (scalar()[:-1], scalar() + bytes([0xCC])):
            with self.assertRaises(gate.GateError):
                self.compare(code)

    def test_slot_ownership_and_metadata(self):
        for change in ("unwind", "fixup", "export", "preceding", "tail", "alignment"):
            raw = original()
            if change == "preceding":
                raw[0x20F] = 0
            if change == "tail":
                raw[0x22F] = 0
            im = gate.Image(raw)
            start = im.base + 0x1010
            if change == "unwind":
                im.unwind[start + 3] = 2
            if change == "fixup":
                im.relocations.append((start + 16, 8))
            if change == "export":
                im.exports["alias"] = start + 16
            with self.subTest(change=change), self.assertRaises(gate.GateError):
                gate.read_activation_slot(im, start + int(change == "alignment"), 18, original=True,
                                          flow=gate.check_score_complement_flow)

    def test_indirect_references_and_caller_checks(self):
        with patch.multiple(gate, SCORE_COMPLEMENT_UNIT=("leaf", 0x1010, 18), SCORE_COMPLEMENT_CALLERS={}):
            for offset in range(0x1010, 0x1030):
                raw = original()
                struct.pack_into("<Q", raw, 0x500, 0x180000000 + offset)
                with self.assertRaisesRegex(gate.GateError, "complement pointer"):
                    gate.score_complement_entries(gate.Image(raw))
        self.assertEqual(set(gate.SCORE_COMPLEMENT_CALLERS), {0x902300, 0xA45710, 0xA47480})
        with self.assertRaises(gate.GateError):
            gate.score_complement_originals(gate.Image(original()))


class ScoreComplementScope(unittest.TestCase):
    def setUp(self):
        prefix = "config/recipes/steam_27397970_score_complement"
        template = prefix + ".example.json"
        self.recipe = integrate.read(integrate.ROOT / template)
        self.targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        self.units = [
            dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                 target=self.recipe["target"], boundary=gate.SCORE_COMPLEMENT_POLICY, source=gate.SCORE_COMPLEMENT_SOURCE,
                 recipe=prefix + ".local.json", recipe_template=template)
            for f in gate.score_complement_manifest()
        ]

    def test_one_unit(self):
        self.assertEqual(len(self.units), 1)
        self.assertEqual(self.units[0]["body_bytes"], 18)
        self.assertEqual(gate.SCORE_COMPLEMENT_POLICY, gate.recipe_policy(self.recipe))
        integrate.validate_callbacks(integrate.ROOT, self.units, self.targets)

    def test_unreviewed_units_inputs_or_selectors(self):
        funcs = self.recipe["functions"]
        for change in ({"inputs": []}, {"inputs": [gate.COLUMN_SOURCE]}, {"target": "steam-current"},
                       {"functions": gate.column_manifest() + funcs},
                       {"functions": funcs + gate.column_manifest()}, {"functions": [funcs[0]] * 2}):
            with self.assertRaises(gate.GateError):
                gate.recipe_policy({**self.recipe, **change})
        for side, field, value in (("original", "rva", "0x8e1711"), ("original", "size", 18.0),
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
