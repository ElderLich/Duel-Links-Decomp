"""Synthetic fixtures for the two position helpers and their context."""
import copy
import struct
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate
from test_probe_positions import compiler_object, image


def store(stride, offset):
    prefix = struct.pack("<HHH", 0xC28B, 0x0F45, 0xC8BF)
    side = struct.pack("<HBBH", 0xE083, 1, 0x48, 0xC06B)
    return prefix + side + struct.pack("<BHHBB", stride, 0x8944, 0x084C, offset, 0xC3)


def lower(limit=3):
    body = bytearray(struct.pack("<HHHB", 0x018B, 0xD0F7, 0xE083, 1))
    body.extend(struct.pack("<HHH", 0x6B48, 0x6CD0, 0xC033))
    body.extend(struct.pack("<HHBHH", 0x7C83, 0x140A, limit, 0x9D0F, 0xC3C0))
    return bytes(body)


def fixture(code):
    raw = image(True, code)
    end = 0x210 + len(code)
    raw[end:(end + 15) & ~15] = bytes([0xCC]) * (-len(code) % 16)
    return raw


class SidePositionBodies(unittest.TestCase):
    def compare(self, code, linked, obj=None):
        raw = fixture(code)
        with patch.multiple(gate, SIDE_POSITIONS={"leaf": (0x1010, len(code))},
                            ACTIVATION_BYTES=len(raw), ACTIVATION_SHA256=gate.sha(raw),
                            side_position_entries=lambda _: None):
            left = gate.side_position_originals(gate.Image(raw))
            row, = gate.compare_side_positions(left, gate.Image(image(code=linked)), obj or compiler_object(linked))
        return row

    def test_every_comparison_byte(self):
        code = lower()
        row = self.compare(code, code)
        self.assertEqual(row["status"], "matched")
        self.assertEqual(row["original"]["entryAnchor"], "pe-side-position")
        self.assertEqual(row["rebuilt"]["entryAnchor"], "pe-export")
        row = self.compare(code, lower(19))
        self.assertEqual((row["status"], row["firstDifferentByte"]), ("mismatch", 17))

    def test_wrong_store_layout(self):
        for stride, offset in ((108, 56), (104, 60), (112, 64)):
            with self.assertRaises(gate.GateError):
                gate.check_side_position_flow(store(stride, offset))

    def test_changed_opcodes_widths_and_early_returns(self):
        for code, immediate in ((store(108, 60), None), (lower(), 17)):
            gate.check_side_position_flow(code)
            for i in range(len(code)):
                with self.assertRaises(gate.GateError):
                    gate.check_side_position_flow(code[:i])
                if i != immediate:
                    bad = bytearray(code)
                    bad[i] ^= 0x80
                    with self.subTest(length=len(code), i=i), self.assertRaises(gate.GateError):
                        gate.check_side_position_flow(bad)
            with self.assertRaises(gate.GateError):
                gate.check_side_position_flow(code + bytes([0xCC]))

    def test_object_disagreement_and_unsupported_fixup(self):
        obj = compiler_object(lower())
        struct.pack_into("<H", obj, 20 + 2 * 40 + 32, 1)
        for bad in (obj, compiler_object(lower(17))):
            with self.assertRaises(gate.GateError):
                self.compare(lower(), lower(), bad)

    def test_guarded_extent(self):
        for code in (lower(), store(108, 60)):
            for change in ("unwind", "fixup", "export", "preceding", "tail", "alignment"):
                raw = fixture(code)
                if change == "preceding":
                    raw[0x20F] = 0
                if change == "tail":
                    raw[0x210 + len(code)] = 0
                im = gate.Image(raw)
                start = im.base + 0x1010
                if change == "unwind":
                    im.unwind[start + 3] = 2
                if change == "fixup":
                    im.relocations.append((start + 4, 8))
                if change == "export":
                    im.exports["alias"] = start + 1
                with self.subTest(change=change), self.assertRaises(gate.GateError):
                    gate.side_position_body(im, start + int(change == "alignment"), len(code), original=True)

    def test_indirect_references_and_wrong_target(self):
        raw = fixture(lower())
        with self.assertRaisesRegex(gate.GateError, "identity"):
            gate.side_position_originals(gate.Image(raw))
        with patch.multiple(gate, SIDE_POSITIONS={"leaf": (0x1010, 22)},
                            SIDE_POSITION_CALLERS={}, SIDE_POSITION_REFERENCES={}):
            for offset in range(0x1010, 0x1030):
                struct.pack_into("<Q", raw, 0x500, 0x180000000 + offset)
                with self.assertRaisesRegex(gate.GateError, "helper pointer"):
                    gate.side_position_entries(gate.Image(raw))


class SidePositionScope(unittest.TestCase):
    def setUp(self):
        prefix = "config/recipes/steam_27397970_side_position"
        template = prefix + ".example.json"
        self.recipe = integrate.read(integrate.ROOT / template)
        self.targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        self.units = [
            dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                 target=self.recipe["target"], boundary=gate.SIDE_POSITION_POLICY, source=gate.SIDE_POSITION_SOURCE,
                 recipe=prefix + ".local.json", recipe_template=template)
            for f in gate.side_position_manifest()
        ]

    def test_bound_pair_and_callers(self):
        self.assertEqual(2, len(self.units))
        self.assertEqual(41, sum(u["body_bytes"] for u in self.units))
        self.assertEqual(8, len({r[0] for r in gate.SIDE_POSITION_READS}))
        self.assertEqual(5, len({r[0] for r in gate.SIDE_POSITION_WRITES}))
        calls = [site for sites in gate.SIDE_POSITION_TRANSFERS.values() for site in sites]
        self.assertEqual(61, len(set(calls)))
        self.assertEqual(gate.SIDE_POSITION_POLICY, gate.recipe_policy(self.recipe))
        integrate.validate_callbacks(integrate.ROOT, self.units, self.targets)

    def test_missing_header_and_changed_context(self):
        for inputs in ([gate.SIDE_POSITION_SOURCE], list(reversed(gate.SIDE_POSITION_INPUTS)),
                       [gate.SIDE_POSITION_SOURCE, "include/duel_selection.h"]):
            with self.assertRaises(gate.GateError):
                gate.recipe_policy({**self.recipe, "inputs": inputs})
        identity = integrate.file_identity

        def altered(root, path):
            return {"sha256": "0" * 64} if path == gate.SIDE_POSITION_INPUTS[1] else identity(root, path)

        with patch.object(integrate, "file_identity", side_effect=altered):
            with self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, self.units, self.targets)

    def test_mixed_alias_and_truncated_recipe(self):
        funcs = self.recipe["functions"]
        for change in ({"inputs": []}, {"inputs": [gate.CHAIN_SOURCE]}, {"target": "steam-current"},
                       {"functions": funcs[:-1]}, {"functions": funcs[::-1]},
                       {"functions": funcs + gate.chain_manifest()}, {"functions": [funcs[0]] * 2}):
            with self.assertRaises(gate.GateError):
                gate.recipe_policy({**self.recipe, **change})
        for side, field, value in (("original", "rva", "0x1010"), ("original", "size", 19.0),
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
