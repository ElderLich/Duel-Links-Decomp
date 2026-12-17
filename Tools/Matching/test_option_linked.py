"""Synthetic fixtures for a single option callback and its context."""
import copy
import struct
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate
from test_probe_positions import compiler_object, image


def example():
    row = struct.pack("<HHB", 0x8B48, 0x2444, 112)
    first = struct.pack("<HBH", 0x8548, 0xC0, 0x0D74)
    value = struct.pack("<HHBH", 0x8348, 0x2878, 0, 0x0674)
    return row + first + value + struct.pack("<BI4B", 0xB8, 1, 0xC3, 0x33, 0xC0, 0xC3)


def fixture(code):
    raw = image(True, code)
    end = 0x210 + len(code)
    raw[end:(end + 15) & ~15] = bytes([0xCC]) * (-len(code) % 16)
    return raw


class OptionLinkedBodies(unittest.TestCase):
    def compare(self, code, linked, obj=None):
        raw = fixture(code)
        with patch.multiple(gate, LINKED_OPTIONS={"leaf": (0x1010, len(code))},
                            ACTIVATION_BYTES=len(raw), ACTIVATION_SHA256=gate.sha(raw),
                            option_linked_entries=lambda _: None):
            left = gate.option_linked_originals(gate.Image(raw))
            row, = gate.compare_linked_options(left, gate.Image(image(code=linked)), obj or compiler_object(linked))
        return row

    def test_complete_comparison_and_wrong_target(self):
        body = example()
        row = self.compare(body, body)
        self.assertEqual(row["status"], "matched")
        self.assertEqual(row["original"]["entryAnchor"], "pe-option-linked")
        with self.assertRaisesRegex(gate.GateError, "identity"):
            gate.option_linked_originals(gate.Image(fixture(body)))

    def test_changed_opcodes_widths_and_early_returns(self):
        body = example()
        gate.check_option_linked_flow(body)
        for i in range(len(body)):
            with self.assertRaises(gate.GateError):
                gate.check_option_linked_flow(body[:i])
            bad = bytearray(body)
            bad[i] ^= 0x80
            with self.subTest(offset=i), self.assertRaises(gate.GateError):
                gate.check_option_linked_flow(bad)
        with self.assertRaises(gate.GateError):
            gate.check_option_linked_flow(body + bytes([0xCC]))

    def test_object_disagreement_and_unsupported_fixup(self):
        body = example()
        obj = compiler_object(body)
        struct.pack_into("<H", obj, 20 + 2 * 40 + 32, 1)
        for bad in (obj, compiler_object(body[:-1] + bytes([0]))):
            with self.assertRaises(gate.GateError):
                self.compare(body, body, bad)

    def test_guarded_extent(self):
        for code in [example()]:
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
                    gate.option_linked_body(im, start + int(change == "alignment"), len(code), original=True)


class OptionLinkedScope(unittest.TestCase):
    def setUp(self):
        prefix = "config/recipes/steam_27397970_option_linked"
        template = prefix + ".example.json"
        self.recipe = integrate.read(integrate.ROOT / template)
        self.targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        self.units = [
            dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                 target=self.recipe["target"], boundary=gate.OPTION_LINKED_POLICY, source=gate.OPTION_LINKED_SOURCE,
                 recipe=prefix + ".local.json", recipe_template=template)
            for f in gate.option_linked_manifest()
        ]

    def test_bound_scope_and_dispatch(self):
        self.assertEqual(1, len(self.units))
        self.assertEqual(26, self.units[0]["body_bytes"])
        self.assertEqual(8, len(gate.OPTION_ROW_TABLES))
        self.assertEqual(gate.OPTION_LINKED_POLICY, gate.recipe_policy(self.recipe))
        integrate.validate_callbacks(integrate.ROOT, self.units, self.targets)

    def test_missing_header_and_changed_context(self):
        for inputs in ([gate.OPTION_LINKED_SOURCE], list(reversed(gate.OPTION_LINKED_INPUTS)),
                       [gate.OPTION_LINKED_SOURCE, "include/duel_selection.h"]):
            with self.assertRaises(gate.GateError):
                gate.recipe_policy({**self.recipe, "inputs": inputs})
        identity = integrate.file_identity

        def altered(root, path):
            return {"sha256": "0" * 64} if path == gate.OPTION_LINKED_INPUTS[1] else identity(root, path)

        with patch.object(integrate, "file_identity", side_effect=altered):
            with self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, self.units, self.targets)

    def test_mixed_alias_and_truncated_recipe(self):
        funcs = self.recipe["functions"]
        for change in ({"inputs": []}, {"inputs": [gate.CHAIN_SOURCE]}, {"target": "steam-current"},
                       {"functions": funcs[:-1]},
                       {"functions": funcs + gate.chain_manifest()}, {"functions": [funcs[0]] * 2}):
            with self.assertRaises(gate.GateError):
                gate.recipe_policy({**self.recipe, **change})
        for side, field, value in (("original", "rva", "0x1010"), ("original", "size", 26.0),
                                   ("original", "size", 24), ("original", "mask", True),
                                   ("rebuilt", "boundary", gate.CHAIN_POLICY), ("rebuilt", "export", "alias")):
            recipe = copy.deepcopy(self.recipe)
            recipe["functions"][0][side][field] = value
            with self.assertRaises(gate.GateError):
                gate.recipe_policy(recipe)

    def test_wrong_scope_and_source(self):
        units = self.units
        with self.assertRaises(integrate.IntegrationError):
            integrate.verify_callback_group(integrate.ROOT, [], self.targets, integrate.OPTION_LINKED)
        for change in ({"source": gate.CHAIN_SOURCE}, {"recipe": "other.local.json"}, {"target": "steam-current"},
                       {"name": "other"}, {"body_bytes": 17}):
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
