"""Synthetic fixtures for the two filters and their shared calling convention."""
import copy
import struct
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate
from test_probe_positions import compiler_object, image


def upper(limit=3):
    body = bytearray(struct.pack("<HB", 0xFA83, limit))
    body.extend([0x7F, 11, 0x45, 0x85, 0xC0, 0x75, 6])
    body.extend(struct.pack("<BIB", 0xB8, 1, 0xC3))
    body.extend([0x33, 0xC0, 0xC3])
    return bytes(body)


def exclude(position=11):
    return struct.pack("<HHBHH", 0xC033, 0xFA83, position, 0x950F, 0xC3C0)


def fixture(code):
    raw = image(True, code)
    end = 0x210 + len(code)
    raw[end:(end + 15) & ~15] = bytes([0xCC]) * (-len(code) % 16)
    return raw


class RecursiveFilterBodies(unittest.TestCase):
    def compare(self, code, linked, obj=None):
        raw = fixture(code)
        with patch.multiple(gate, RECURSIVE_FILTERS={"leaf": (0x1010, len(code))},
                            ACTIVATION_BYTES=len(raw), ACTIVATION_SHA256=gate.sha(raw),
                            recursive_filter_entries=lambda _: None):
            left = gate.recursive_filter_originals(gate.Image(raw))
            row, = gate.compare_recursive_filters(left, gate.Image(image(code=linked)), obj or compiler_object(linked))
        return row

    def test_every_comparison_byte(self):
        for make, offset in ((upper, 2), (exclude, 4)):
            code = make()
            row = self.compare(code, code)
            self.assertEqual(row["status"], "matched")
            self.assertEqual(row["original"]["entryAnchor"], "pe-recursive-filter")
            self.assertEqual(row["rebuilt"]["entryAnchor"], "pe-export")
            row = self.compare(code, make(19))
            self.assertEqual((row["status"], row["firstDifferentByte"]), ("mismatch", offset))

    def test_changed_opcodes_widths_and_early_returns(self):
        for code, immediate in ((upper(), 2), (exclude(), 4)):
            for i in range(len(code)):
                with self.assertRaises(gate.GateError):
                    gate.check_recursive_filter_flow(code[:i])
                if i != immediate:
                    bad = bytearray(code)
                    bad[i] ^= 0x80
                    with self.subTest(length=len(code), i=i), self.assertRaises(gate.GateError):
                        gate.check_recursive_filter_flow(bad)
            with self.assertRaises(gate.GateError):
                gate.check_recursive_filter_flow(code + bytes([0xCC]))

    def test_branch_edges(self):
        for i in (4, 9):
            for target in range(-1, 21):
                code = bytearray(upper())
                struct.pack_into("<b", code, i, target - i - 1)
                if target == 16:
                    gate.check_recursive_filter_flow(code)
                else:
                    with self.assertRaises(gate.GateError):
                        gate.check_recursive_filter_flow(code)

    def test_object_disagreement_and_unsupported_fixup(self):
        for make in (upper, exclude):
            obj = compiler_object(make())
            struct.pack_into("<H", obj, 20 + 2 * 40 + 32, 1)
            for bad in (obj, compiler_object(make(17))):
                with self.assertRaises(gate.GateError):
                    self.compare(make(), make(), bad)

    def test_guarded_extent(self):
        for code in (upper(), exclude()):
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
                    gate.recursive_filter_body(im, start + int(change == "alignment"), len(code), original=True)

    def test_changed_visitor_argument_or_return_width(self):
        raw = fixture(upper())
        body = [0x45, 0x33, 0xC0, 0x8B, 0xD5, 0x8B, 0xCE, 0xFF, 0xD0, 0x85, 0xC0]
        raw[0x210:0x210 + len(body)] = bytes(body)
        gate.recursive_filter_visit(gate.Image(raw), 0x1010, 0x1017, 0)
        for offset in range(len(body)):
            bad = raw.copy()
            bad[0x210 + offset] ^= 0x20
            with self.subTest(offset=offset), self.assertRaises(gate.GateError):
                gate.recursive_filter_visit(gate.Image(bad), 0x1010, 0x1017, 0)

    def test_indirect_references_and_wrong_target(self):
        raw = fixture(upper())
        with self.assertRaisesRegex(gate.GateError, "identity"):
            gate.recursive_filter_originals(gate.Image(raw))
        with patch.multiple(gate, RECURSIVE_FILTERS={"leaf": (0x1010, 19)}, RECURSIVE_FILTER_CALLERS={}):
            for offset in range(0x1010, 0x1030):
                struct.pack_into("<Q", raw, 0x500, 0x180000000 + offset)
                with self.assertRaisesRegex(gate.GateError, "filter pointer"):
                    gate.recursive_filter_entries(gate.Image(raw))


class RecursiveFilterScope(unittest.TestCase):
    def setUp(self):
        prefix = "config/recipes/steam_27397970_recursive_filter"
        template = prefix + ".example.json"
        self.recipe = integrate.read(integrate.ROOT / template)
        self.targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        self.units = [
            dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                 target=self.recipe["target"], boundary=gate.RECURSIVE_FILTER_POLICY, source=gate.RECURSIVE_FILTER_SOURCE,
                 recipe=prefix + ".local.json", recipe_template=template)
            for f in gate.recursive_filter_manifest()
        ]

    def test_bound_pair_and_dispatch(self):
        self.assertEqual(2, len(self.units))
        self.assertEqual(28, sum(u["body_bytes"] for u in self.units))
        self.assertEqual(21, len({v[1] for v in gate.RECURSIVE_FILTER_VISITS}))
        calls = [site for sites in gate.RECURSIVE_FILTER_TRANSFERS.values() for site in sites]
        self.assertEqual(37, len(set(calls)))
        self.assertEqual(gate.RECURSIVE_FILTER_POLICY, gate.recipe_policy(self.recipe))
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
