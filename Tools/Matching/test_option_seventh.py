"""Synthetic fixtures for the two 15-argument option predicates."""
import copy
import struct
import unittest
from types import SimpleNamespace
from unittest.mock import patch

import build_and_match as gate
import integrate
from test_probe_positions import compiler_object, image


def predicate(key=None, condition=0x94):
    compare = (struct.pack("<4B", 0x39, 0x44, 0x24, 0x38) if key is None else
               struct.pack("<4BI", 0x81, 0x7C, 0x24, 0x38, key))
    return struct.pack("<H", 0xC033) + compare + struct.pack("<4B", 0x0F, condition, 0xC0, 0xC3)


class OptionSeventhBody(unittest.TestCase):
    def compare(self, code, rebuilt, obj=None):
        raw = image(True, code)
        with patch.multiple(gate, OPTION_SEVENTH={"leaf": (0x1010, len(code), ())},
                            ACTIVATION_BYTES=len(raw), ACTIVATION_SHA256=gate.sha(raw),
                            option_seventh_entries=lambda _: None):
            originals = gate.option_seventh_originals(gate.Image(raw))
            row, = gate.compare_option_seventh(
                originals, gate.Image(image(code=rebuilt)), obj or compiler_object(rebuilt))
        return row

    def test_exact_or_changed_each_condition_and_immediate(self):
        for key in (None, 791):
            code = predicate(key)
            row = self.compare(code, code)
            self.assertEqual(row["status"], "matched")
            self.assertEqual(row["original"]["entryAnchor"], "pe-option-seventh")
            self.assertEqual(row["rebuilt"]["entryAnchor"], "pe-export")
            row = self.compare(code, predicate(key, 0x95))
            self.assertEqual((row["status"], row["firstDifferentByte"]), ("mismatch", len(code) - 3))
        row = self.compare(predicate(791), predicate(792))
        self.assertEqual((row["status"], row["firstDifferentByte"]), ("mismatch", 6))

    def test_other_stack_slot_width_unsupported_condition_or_tail(self):
        for code in (predicate(), predicate(791)):
            for i in range(len(code)):
                with self.assertRaises(gate.GateError):
                    gate.check_option_seventh_flow(code[:i])
                if len(code) == 14 and 6 <= i < 10:
                    continue
                altered = bytearray(code)
                altered[i] ^= 0x80
                with self.subTest(index=i), self.assertRaises(gate.GateError):
                    gate.check_option_seventh_flow(altered)
            for slot in (0x28, 0x30, 0x37, 0x39, 0x40):
                altered = bytearray(code)
                altered[5] = slot
                with self.assertRaises(gate.GateError):
                    self.compare(code, altered)
            with self.assertRaises(gate.GateError):
                self.compare(code, bytes([0x66]) + code)
            with self.assertRaises(gate.GateError):
                self.compare(code, code + bytes(1))

    def test_object_disagreement_and_fixup(self):
        code = predicate(791)
        obj = compiler_object(code)
        struct.pack_into("<H", obj, 20 + 2 * 40 + 32, 1)
        for bad in (obj, compiler_object(predicate(792))):
            with self.assertRaises(gate.GateError):
                self.compare(code, code, bad)

    def test_unwind_alias_padding_and_middle(self):
        for code in (predicate(), predicate(791)):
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
                    gate.read_activation_slot(im, start, len(code), original=True, flow=gate.check_option_seventh_flow)


class OptionSeventhOwners(unittest.TestCase):
    def setUp(self):
        self.data = bytearray(4096)
        self.slots = []
        for i in range(30):
            key = 65535 if i == 29 else 201 + i
            struct.pack_into("<I", self.data, 1024 + i * 72, key)
        self.functions = {"a": (0x2000, 14, ((1, 202),)), "b": (0x2020, 10, ((5, 206), (6, 207), (9, 210)))}
        for entry, _, rows in self.functions.values():
            for i, key in rows:
                self.pointer(1024 + i * 72 + 16, entry)
        for j in range(22):
            struct.pack_into("<Hh", self.data, 256 + 4 * j, 300 + j, 201)
        self.table = (1024, 30, gate.sha(self.data[1024:1024 + 30 * 72]))
        self.aliases = (256, 22, gate.sha(self.data[256:256 + 22 * 4]))

    def pointer(self, pos, value):
        struct.pack_into("<Q", self.data, pos, value)
        self.slots.append((pos, 8))

    def verify(self):
        im = SimpleNamespace(base=0, relocations=self.slots, sections=[],
                             offset=lambda p, n, executable=False: p, span=lambda p, n: self.data[p:p + n],
                             unpack=lambda fmt, p: struct.unpack_from("<" + fmt, self.data, p))
        with patch.multiple(gate, OPTION_SEVENTH=self.functions, OPTION_SEVENTH_TABLE=self.table,
                            OPTION_SEVENTH_ALIASES=self.aliases):
            gate.option_seventh_owners(im)

    def test_all_four_required(self):
        self.verify()
        for slot in self.slots.copy():
            self.slots.remove(slot)
            with self.assertRaises(gate.GateError):
                self.verify()
            self.slots.append(slot)

    def test_unlisted_interior_and_aliases(self):
        for target in (0x2000, 0x2001, 0x200F, 0x2020, 0x202F):
            self.pointer(32, target)
            with self.assertRaises(gate.GateError):
                self.verify()
            self.slots.pop()
        for source, target in ((202, 201), (302, 207)):
            struct.pack_into("<Hh", self.data, 256, source, target)
            self.aliases = (256, 22, gate.sha(self.data[256:344]))
            with self.assertRaisesRegex(gate.GateError, "Remapped"):
                self.verify()

    def test_wrong_table_field_key_or_alias_data(self):
        for p in (1024, 1096, 1096 + 16, 256, 343):
            self.data[p] ^= 1
            with self.assertRaises(gate.GateError):
                self.verify()
            self.data[p] ^= 1
        self.slots.append((1024 + 24, 8))
        with self.assertRaises(gate.GateError):
            self.verify()


class OptionSeventhScope(unittest.TestCase):
    def setUp(self):
        prefix = "config/recipes/steam_27397970_option_seventh"
        template = prefix + ".example.json"
        self.recipe = integrate.read(integrate.ROOT / template)
        self.targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        self.units = [
            dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                 target=self.recipe["target"], boundary=gate.OPTION_SEVENTH_POLICY, source=gate.OPTION_SEVENTH_SOURCE,
                 recipe=prefix + ".local.json", recipe_template=template)
            for f in gate.option_seventh_manifest()
        ]

    def test_four_rows_and_two_units(self):
        self.assertEqual(len(self.units), 2)
        self.assertEqual(sum(u["body_bytes"] for u in self.units), 24)
        self.assertEqual({key for _, _, rows in gate.OPTION_SEVENTH.values() for _, key in rows},
                         {3633, 9272, 9486, 10562})
        self.assertEqual(gate.OPTION_SEVENTH_POLICY, gate.recipe_policy(self.recipe))
        integrate.validate_callbacks(integrate.ROOT, self.units, self.targets)

    def test_unreviewed_units_inputs_or_selectors(self):
        funcs = self.recipe["functions"]
        for change in ({"inputs": []}, {"inputs": [gate.FIELD_ID_SOURCE]}, {"target": "steam-current"},
                       {"functions": funcs[:-1]}, {"functions": funcs[::-1]},
                       {"functions": funcs + gate.chain_manifest()}, {"functions": [funcs[0]] * 2}):
            with self.assertRaises(gate.GateError):
                gate.recipe_policy({**self.recipe, **change})
        for side, field, value in (("original", "rva", "0xe6d491"), ("original", "size", 14.0),
                                   ("original", "size", 13), ("original", "mask", True),
                                   ("rebuilt", "boundary", gate.FIELD_ID_POLICY), ("rebuilt", "export", "alias")):
            recipe = copy.deepcopy(self.recipe)
            recipe["functions"][0][side][field] = value
            with self.assertRaises(gate.GateError):
                gate.recipe_policy(recipe)

    def test_wrong_scope_and_source(self):
        units = self.units
        for change in ({"source": gate.FIELD_ID_SOURCE}, {"recipe": "other.local.json"}, {"target": "steam-current"},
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
