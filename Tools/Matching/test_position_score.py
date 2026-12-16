"""Synthetic fixtures for the signed position score and its dispatch."""
import copy
import struct
import unittest
from types import SimpleNamespace
from unittest.mock import patch

import build_and_match as gate
import integrate
from test_probe_positions import compiler_object, image


def predicate(key=5, condition=0x9E):
    return struct.pack("<H6BHB", 0xC033, 0x83, 0xFA, key, 0x0F, condition, 0xC0, 0xC0FF, 0xC3)


class PositionScoreBody(unittest.TestCase):
    def compare(self, code, rebuilt, obj=None):
        raw = image(True, code)
        with patch.multiple(gate, POSITION_SCORE={"leaf": (0x1010, len(code), ())},
                            ACTIVATION_BYTES=len(raw), ACTIVATION_SHA256=gate.sha(raw),
                            position_score_entries=lambda _: None):
            originals = gate.position_score_originals(gate.Image(raw))
            row, = gate.compare_position_score(
                originals, gate.Image(image(code=rebuilt)), obj or compiler_object(rebuilt))
        return row

    def test_signed_score_and_mismatch(self):
        code = predicate()
        row = self.compare(code, code)
        self.assertEqual(row["status"], "matched")
        self.assertEqual(row["original"]["entryAnchor"], "pe-position-score")
        self.assertEqual(row["rebuilt"]["entryAnchor"], "pe-export")
        for changed, index in ((predicate(4), 4), (predicate(condition=0x9F), 6)):
            row = self.compare(code, changed)
            self.assertEqual((row["status"], row["firstDifferentByte"]), ("mismatch", index))

    def test_argument_width_unsigned_tail_and_truncation(self):
        code = predicate()
        for i in range(len(code)):
            with self.assertRaises(gate.GateError):
                gate.check_position_score_flow(code[:i])
            if i != 4:
                altered = bytearray(code)
                altered[i] ^= 0x80
                with self.subTest(index=i), self.assertRaises(gate.GateError):
                    gate.check_position_score_flow(altered)
        for bad in (predicate(condition=0x96), code[:3] + bytes([0xF9]) + code[4:],
                    code[:2] + bytes([0x66]) + code[2:], code + bytes([0xC3])):
            with self.assertRaises(gate.GateError):
                self.compare(code, bad)

    def test_object_disagreement_and_fixup(self):
        code = predicate(13)
        obj = compiler_object(code)
        struct.pack_into("<H", obj, 20 + 2 * 40 + 32, 1)
        for bad in (obj, compiler_object(predicate(14))):
            with self.assertRaises(gate.GateError):
                self.compare(code, code, bad)

    def test_unwind_alias_padding_and_middle(self):
        for code in (predicate(), predicate(13)):
            for change in ("unwind", "alias", "middle", "padding", "fixup"):
                raw = image(True, code)
                if change == "padding":
                    raw[0x210 + len(code)] = 0
                im = gate.Image(raw)
                start = im.base + 0x1010
                if change == "unwind":
                    im.unwind[start - 1] = 2
                if change == "alias":
                    im.exports["alias"] = start + 2
                if change == "middle":
                    start += 2
                if change == "fixup":
                    im.relocations.append((start + 3, 8))
                with self.assertRaises(gate.GateError):
                    gate.read_activation_slot(im, start, len(code), original=True, flow=gate.check_position_score_flow)


class PositionScoreOwners(unittest.TestCase):
    def setUp(self):
        self.data = bytearray(22000)
        self.slots = []
        self.table = 6000
        self.aliases = 128
        self.entry = 0x30300
        self.index = 267
        self.key = 10704
        self.owner = self.table + 24 * self.index
        for i in range(492):
            key = 12 + i if i < self.index else self.key + i - self.index
            struct.pack_into("<HH", self.data, self.table + 24 * i, key, 0xF204)
            self.pointer(self.table + 24 * i + 8, 0x8EC220)
        self.pointer(self.owner + 16, self.entry)
        for i in range(1143):
            source = {1141: 12150, 1142: 13409}.get(i, i + 100)
            target = self.key if i >= 1141 else 12
            struct.pack_into("<Hh", self.data, self.aliases + 4 * i, source, target)

    def pointer(self, pos, value):
        struct.pack_into("<Q", self.data, pos, value)
        self.slots.append((pos, 8))

    def verify(self, executable=False):
        section = {"va": self.table + 128, "file_size": 256, "exec": executable}
        im = SimpleNamespace(base=0, relocations=self.slots, sections=[section],
                             offset=lambda p, n, executable=False: p, span=lambda p, n: self.data[p:p + n],
                             unpack=lambda fmt, p: struct.unpack_from("<" + fmt, self.data, p))
        table = self.table, 492, gate.sha(self.data[self.table:self.table + 24 * 492])
        aliases = self.aliases, 1143, gate.sha(self.data[self.aliases:self.aliases + 4 * 1143])
        functions = {"score": (self.entry, 11, (self.index, self.key))}
        with patch.multiple(gate, POSITION_SCORE=functions, POSITION_SCORE_TABLE=table,
                            POSITION_SCORE_ALIASES=aliases):
            gate.position_score_owners(im)

    def test_exact_owners_and_changed_fields(self):
        self.verify()
        with self.assertRaises(gate.GateError):
            self.verify(executable=True)
        for delta in (0, 2, 4, 8, 16):
            self.data[self.owner + delta] ^= 1
            with self.assertRaises(gate.GateError):
                self.verify()
            self.data[self.owner + delta] ^= 1

    def test_relocations_and_interior_references(self):
        for slot in (self.slots[0], self.slots[-1]):
            self.slots.remove(slot)
            with self.assertRaises(gate.GateError):
                self.verify()
            self.slots.append(slot)
        for address, target in ((32, self.entry), (32, self.entry + 1), (32, self.entry + 15),
                                (self.table, 1), (self.aliases, 1)):
            self.pointer(address, target)
            with self.assertRaises(gate.GateError):
                self.verify()
            self.slots.pop()

    def test_missing_and_additional_aliases(self):
        for index in (1141, 1142, 0):
            p = self.aliases + index * 4 + 2
            old = self.data[p:p + 2]
            struct.pack_into("<H", self.data, p, 12 if index else self.key)
            with self.assertRaises(gate.GateError):
                self.verify()
            self.data[p:p + 2] = old


class PositionScoreScope(unittest.TestCase):
    def setUp(self):
        prefix = "config/recipes/steam_27397970_position_score"
        template = prefix + ".example.json"
        self.recipe = integrate.read(integrate.ROOT / template)
        self.targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        self.units = [
            dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                 target=self.recipe["target"], boundary=gate.POSITION_SCORE_POLICY, source=gate.POSITION_SCORE_SOURCE,
                 recipe=prefix + ".local.json", recipe_template=template)
            for f in gate.position_score_manifest()
        ]

    def test_one_unit(self):
        self.assertEqual(len(self.units), 1)
        self.assertEqual(self.units[0]["body_bytes"], 11)
        self.assertEqual(gate.POSITION_SCORE_POLICY, gate.recipe_policy(self.recipe))
        integrate.validate_callbacks(integrate.ROOT, self.units, self.targets)

    def test_unreviewed_units_inputs_or_selectors(self):
        funcs = self.recipe["functions"]
        for change in ({"inputs": []}, {"inputs": [gate.FIELD_ID_SOURCE]}, {"target": "steam-current"},
                       {"functions": gate.chain_manifest() + funcs},
                       {"functions": funcs + gate.chain_manifest()}, {"functions": [funcs[0]] * 2}):
            with self.assertRaises(gate.GateError):
                gate.recipe_policy({**self.recipe, **change})
        for side, field, value in (("original", "rva", "0x93a8d1"), ("original", "size", 11.0),
                                   ("original", "size", 13), ("original", "mask", True),
                                   ("rebuilt", "boundary", gate.FIELD_ID_POLICY), ("rebuilt", "export", "alias")):
            recipe = copy.deepcopy(self.recipe)
            recipe["functions"][0][side][field] = value
            with self.assertRaises(gate.GateError):
                gate.recipe_policy(recipe)

    def test_wrong_scope_and_source(self):
        units = self.units
        for change in ({"source": gate.FIELD_ID_SOURCE}, {"recipe": "other.local.json"}, {"target": "steam-current"},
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
