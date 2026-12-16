"""Synthetic fixtures for a single range predicate with two different callers."""
import copy
import struct
import unittest
from types import SimpleNamespace
from unittest.mock import patch

import build_and_match as gate
import integrate
from test_probe_positions import compiler_object, image


def predicate(lower=307, extra=541):
    test = struct.pack("<HiHBBb", 0x818D, -lower, 0xF883, 3, 0x76, 11)
    alternative = struct.pack("<HIBb", 0xF981, extra, 0x74, 3)
    return test + alternative + struct.pack("<HBBIB", 0xC033, 0xC3, 0xB8, 1, 0xC3)


class SkillRangeBody(unittest.TestCase):
    def setUp(self):
        raw = self.original = image(True, predicate())
        raw[0x22C:0x230] = bytes([0xCC]) * 4
        settings = patch.multiple(
            gate, SKILL_RANGE_UNIT=("leaf", 0x1010, 28), ACTIVATION_BYTES=len(raw),
            ACTIVATION_SHA256=gate.sha(raw), skill_range_entries=lambda _: None)
        settings.start()
        self.addCleanup(settings.stop)

    def verify(self, code, obj=None):
        originals = gate.skill_range_originals(gate.Image(self.original))
        rebuilt = gate.Image(image(code=code))
        row, = gate.compare_skill_range(originals, rebuilt, obj or compiler_object(code))
        return row

    def test_exact_and_changed_comparands(self):
        row = self.verify(predicate())
        self.assertEqual(row["status"], "matched")
        self.assertEqual(row["original"]["entryAnchor"], "pe-skill-range")
        self.assertEqual(row["rebuilt"]["entryAnchor"], "pe-export")
        for code, offset in ((predicate(lower=308), 2), (predicate(extra=542), 13)):
            row = self.verify(code)
            self.assertEqual((row["status"], row["firstDifferentByte"]), ("mismatch", offset))

    def test_wrong_width_signedness_branches_and_truncation(self):
        code = predicate()
        for i in range(len(code)):
            with self.assertRaises(gate.GateError):
                gate.check_skill_range_flow(code[:i])
            if i not in (*range(2, 6), *range(13, 17)):
                altered = bytearray(code)
                altered[i] ^= 0x80
                with self.subTest(index=i), self.assertRaises(gate.GateError):
                    gate.check_skill_range_flow(altered)
        for i, op in ((9, 0x7E), (9, 0x72), (17, 0x75), (8, 2)):
            altered = bytearray(code)
            altered[i] = op
            with self.assertRaises(gate.GateError):
                gate.check_skill_range_flow(altered)
        for i in (10, 18):
            for dst in (0, 1, 11, 19, 21, 23, 28):
                altered = bytearray(code)
                struct.pack_into("<b", altered, i, dst - i - 1)
                with self.assertRaises(gate.GateError):
                    gate.check_skill_range_flow(altered)

    def test_bad_image_padding_interiors_and_metadata(self):
        for pos in (0x20F, 0x22C, 0x22F):
            raw = self.original.copy()
            raw[pos] = 0
            with self.assertRaisesRegex(gate.GateError, "identity"):
                gate.skill_range_originals(gate.Image(raw))
            with self.assertRaises(gate.GateError):
                gate.read_activation_slot(gate.Image(raw), 0x180001010, 28, original=True)
        for kind in ("middle", "unwind", "fixup", "export"):
            im = gate.Image(self.original)
            start = im.base + 0x1010
            if kind == "unwind":
                im.unwind[start - 8] = 9
            elif kind == "fixup":
                im.relocations.append((start + 18, 8))
            elif kind == "export":
                im.exports["alias"] = start + 22
            else:
                start += 16
            with self.assertRaises(gate.GateError):
                gate.read_activation_slot(im, start, 28, original=True, flow=gate.check_skill_range_flow)

    def test_bad_object_and_linked_size(self):
        obj = compiler_object(predicate())
        struct.pack_into("<H", obj, 20 + 2 * 40 + 32, 1)
        for bad in (obj, compiler_object(predicate(extra=540))):
            with self.assertRaises(gate.GateError):
                self.verify(predicate(), bad)
        with self.assertRaises(gate.GateError):
            self.verify(predicate() + bytes(1))


class SkillRangeDispatch(unittest.TestCase):
    def test_every_alias_and_both_address_loads(self):
        table = gate.FIELD_ID_TABLE[0]
        owners = {table + 32 * row + 8: 0x53940 for row in gate.SKILL_RANGE_ROWS}
        owners[table + 32 * 1129] = 0x1F3B20
        self.assertEqual(len(owners), 14)

        def verify(entries, moved=0):
            im = SimpleNamespace(base=0, relocations=[(p, 8) for p in entries],
                                 offset=lambda p, n: p, unpack=lambda fmt, p: (entries[p],))

            def pointer(_, site, fmt):
                rex, mode = {0x53BE7: (0x4C, 0x35), 0x1F3B7E: (0x48, 0x15)}[site]
                return rex, 0x8D, mode, gate.SKILL_RANGE_UNIT[1] - site - 7 + int(site == moved)

            with patch.object(gate, "read_instruction", side_effect=pointer):
                gate.skill_range_owners(im)

        verify(owners)
        for p in owners:
            missing = dict(owners)
            del missing[p]
            with self.assertRaises(gate.GateError):
                verify(missing)
            with self.assertRaises(gate.GateError):
                verify({**owners, p: owners[p] + 1})
        for alias in (0x288F0, 0x28906, 0x2890F, 0x53940, 0x53BE7, 0x1F3B20, 0x1F3B7E):
            with self.assertRaises(gate.GateError):
                verify({**owners, table - 8: alias})
        for pos in (0x53BE7, 0x1F3B7E):
            with self.assertRaises(gate.GateError):
                verify(owners, pos)

    def test_switch_redirects_and_unexpected_alias(self):
        branches = (0x53B9B, 0x53BA9, 0x53BC2, 0x53BB7, 0x53BCE, 0x53BE7, 0x53DF6)
        indices = [6] * 180
        for slot, key in enumerate((951, 953, 954, 955, 991, 1130)):
            indices[key - 951] = slot

        def verify(entries, destinations=branches):
            with patch.object(gate, "read_instruction", side_effect=[
                    (0x53E50,), (0x53E34,), destinations, entries]):
                gate.skill_range_switch(None)

        verify(indices)
        for i in range(len(indices)):
            changed = indices.copy()
            changed[i] = 5 if i != 179 else 6
            with self.assertRaises(gate.GateError):
                verify(changed)
        with self.assertRaises(gate.GateError):
            verify([7, *indices[1:]])
        with self.assertRaises(gate.GateError):
            verify(indices, (*branches[:5], 0x53BEE, branches[6]))


class SkillRangeScope(unittest.TestCase):
    def setUp(self):
        prefix = "config/recipes/steam_27397970_skill_range"
        template = prefix + ".example.json"
        self.recipe = integrate.read(integrate.ROOT / template)
        self.targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        self.unit = dict(name="range11189Or10457", original_rva="0x288f0", body_bytes=28,
                         target="steam-27397970", boundary=gate.SKILL_RANGE_POLICY, source=gate.SKILL_RANGE_SOURCE,
                         recipe=prefix + ".local.json", recipe_template=template)

    def test_fixed_recipe_and_only_this_unit(self):
        self.assertEqual(gate.SKILL_RANGE_POLICY, gate.recipe_policy(self.recipe))
        integrate.validate_callbacks(integrate.ROOT, [self.unit], self.targets)
        funcs = self.recipe["functions"]
        for change in ({"inputs": []}, {"inputs": [gate.FIELD_ID_SOURCE]}, {"target": "steam-current"},
                       {"functions": funcs * 2}, {"functions": funcs + gate.field_id_manifest()}):
            with self.assertRaises(gate.GateError):
                gate.recipe_policy({**self.recipe, **change})
        for side, field, value in (("original", "rva", "0x28900"), ("original", "size", 28.0),
                                   ("original", "size", 27), ("original", "mask", True),
                                   ("rebuilt", "boundary", gate.FIELD_ID_POLICY), ("rebuilt", "export", "alias")):
            recipe = copy.deepcopy(self.recipe)
            recipe["functions"][0][side][field] = value
            with self.assertRaises(gate.GateError):
                gate.recipe_policy(recipe)

    def test_invalid_scope_source_and_recipe(self):
        for change in ({"source": gate.FIELD_ID_SOURCE}, {"recipe": "other.local.json"}, {"target": "steam-current"},
                       {"name": "other"}, {"body_bytes": 28.0}, {"body_bytes": 27}):
            with self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, [{**self.unit, **change}], self.targets)
        for extra in (self.unit, {**self.unit, "boundary": integrate.FIELD_ID}):
            with self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, [self.unit, extra], self.targets)
        with patch.object(integrate, "file_identity", return_value={"sha256": "0" * 64}):
            with self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, [self.unit], self.targets)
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
                    integrate.validate_callbacks(integrate.ROOT, [self.unit], self.targets)


if __name__ == "__main__":
    unittest.main()
