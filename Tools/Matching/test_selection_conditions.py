"""Synthetic fixtures for the closed Steam selection rule. No game inputs required."""
import copy
import struct
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate
from test_probe_positions import compiler_object, image


def predicate(shift=7):
    # Synthetic test of a different flag. The only memory operands are the
    # incoming fifth argument and the flags word in its record.
    return bytes([0x48, 0x8B, 0x44, 0x24, 40, 0x0F, 0xB7, 0x40, 2,
                  0xC1, 0xE8, shift, 0x83, 0xE0, 1, 0xC3])


class SelectionArtifactTests(unittest.TestCase):
    def setUp(self):
        raw = self.target = image(True, predicate())
        # Two rows share one callback. The third is a sentinel.
        for i, key in enumerate((71, 71, 65535)):
            struct.pack_into("<H", raw, 0x4E0 + 32 * i, key)
            if i < 2:
                struct.pack_into("<Q8xQ", raw, 0x4E8 + 32 * i, 0x180001080, 0x180001010)
        struct.pack_into("<Q", raw, 0x550, 0x180001020)
        struct.pack_into("<II", raw, 0x98 + 112 + 5 * 8, 0x2000, 20)
        struct.pack_into("<II6H", raw, 0x400, 0x2000, 20, 0xA0E8, 0xA0F8, 0xA108, 0xA118, 0xA150, 0)
        # Separate next entry, wrapper and consumer with independent unwind rows.
        raw[0x220] = raw[0x300] = 0xC3
        struct.pack_into("<Bi", raw, 0x280 + 80, 0xE8, 0x1100 - 0x1080 - 85)
        struct.pack_into("<II", raw, 0x98 + 112 + 3 * 8, 0x2180, 36)
        for i, (start, size) in enumerate(((0x1020, 1), (0x1080, 103), (0x1100, 1))):
            struct.pack_into("<III", raw, 0x580 + 12 * i, start, start + size, 0x21A8)
        settings = patch.multiple(
            gate, ACTIVATION_BYTES=len(raw), ACTIVATION_SHA256=gate.sha(raw),
            SELECTION_TABLE=(0x20E0, 3, gate.sha(raw[0x4E0:0x540])),
            SELECTION_CHECKS={"leaf": (0x1010, 16, ((0, 0x1080), (1, 0x1080)))},
            SELECTION_WRAPPERS={0x1080: (0x1100, gate.sha(raw[0x280:0x2E7]))},
            SELECTION_CONSUMERS={0x1100: (1, gate.sha(raw[0x300:0x301]))},
            SELECTION_NEXT=(0x1020, 1, 0x2150, gate.sha(raw[0x220:0x221])))
        settings.start()
        self.addCleanup(settings.stop)

    def verify(self, code=None, obj=None):
        left = gate.selection_originals(gate.Image(self.target))
        linked = gate.Image(image(code=code or predicate()))
        return gate.compare_selection(left, linked, obj or compiler_object(code or predicate()))

    def test_exact_and_wrong_flag(self):
        row, = self.verify()
        self.assertEqual(row["status"], "matched")
        self.assertEqual(row["original"]["entryAnchor"], "pe-selection-condition")
        self.assertEqual(row["original"]["boundary"], gate.SELECTION_POLICY)
        self.assertEqual(row["rebuilt"]["entryAnchor"], "pe-export")
        row, = self.verify(predicate(6))
        self.assertEqual((row["status"], row["firstDifferentByte"]), ("mismatch", 11))

    def test_identity_and_caller_digests(self):
        for offset in (0x4E0, 0x220, 0x280, 0x2D1, 0x300, 0x550, 0x584):
            raw = self.target.copy()
            raw[offset] ^= 1
            with self.subTest(offset=offset), self.assertRaises(gate.GateError):
                gate.selection_entries(gate.Image(raw))
        self.target[0x21B] ^= 1
        with self.assertRaisesRegex(gate.GateError, "identity"):
            self.verify()

    def test_wrapper_destination_independent_of_hash(self):
        self.target[0x2D1] ^= 1
        changed = gate.sha(self.target[0x280:0x2E7])
        with patch.object(gate, "SELECTION_WRAPPERS", {0x1080: (0x1100, changed)}):
            with self.assertRaisesRegex(gate.GateError, "destination"):
                gate.selection_entries(gate.Image(self.target))

    def test_missing_duplicated_or_width_changed_relocation(self):
        for offset in (0x408, 0x40A, 0x40C, 0x40E, 0x410):
            for value in (0, 0x3100, 0xA160):
                raw = self.target.copy()
                struct.pack_into("<H", raw, offset, value)
                with self.subTest(offset=offset, value=value), self.assertRaises(gate.GateError):
                    gate.selection_entries(gate.Image(raw))
        for value in (0xA0E8, 0xA0F8, 0xA108, 0xA118):
            raw = self.target.copy()
            struct.pack_into("<H", raw, 0x412, value)
            with self.subTest(duplicate=value), self.assertRaises(gate.GateError):
                gate.selection_entries(gate.Image(raw))

    def test_relocated_alias_interior_and_padding(self):
        for delta in (0, 1, 15, 16, 22, 31):
            raw = self.target.copy()
            struct.pack_into("<H", raw, 0x412, 0xA160)
            struct.pack_into("<Q", raw, 0x560, 0x180001010 + delta)
            with self.subTest(delta=delta), patch.object(
                    gate, "SELECTION_CHECKS", {"leaf": (0x1010, 23, ((0, 0x1080), (1, 0x1080)))}):
                with self.assertRaisesRegex(gate.GateError, "interior"):
                    gate.selection_entries(gate.Image(raw))

    def test_wrong_owner_and_unpadded_boundary(self):
        for row in (0, 1):
            for field in (8, 24):
                raw = self.target.copy()
                raw[0x4E0 + 32 * row + field] ^= 1
                table = (0x20E0, 3, gate.sha(raw[0x4E0:0x540]))
                with self.subTest(row=row, field=field), patch.object(gate, "SELECTION_TABLE", table):
                    with self.assertRaises(gate.GateError):
                        gate.selection_entries(gate.Image(raw))
        for owners in (((0, 0x1080),), ((0, 0x1080), (0, 0x1080)), ((2, 0x1080),)):
            with patch.object(gate, "SELECTION_CHECKS", {"leaf": (0x1010, 16, owners)}):
                with self.assertRaises(gate.GateError):
                    gate.selection_entries(gate.Image(self.target))
        with patch.object(gate, "SELECTION_CHECKS", {"leaf": (0x1010, 32, ((0, 0x1080),))}):
            with self.assertRaisesRegex(gate.GateError, "unpadded"):
                gate.selection_entries(gate.Image(self.target))

    def test_wrong_argument_field_or_unsupported_operation(self):
        for index, value in ((0, 0x49), (2, 0x45), (3, 0x23), (4, 48), (6, 0xBF),
                             (7, 0x41), (8, 0), (9, 0xE8), (11, 32)):
            code = bytearray(predicate())
            code[index] = value
            with self.subTest(index=index), self.assertRaises(gate.GateError):
                gate.check_selection_flow(code)
        for bad in (predicate()[:-1], predicate() + b"\xc3", predicate()[:9] + b"\x75\xff\xc3",
                    predicate()[:9] + b"\x75\x01" + predicate()[9:]):
            with self.subTest(bad=bad), self.assertRaises(gate.GateError):
                gate.check_selection_flow(bad)

    def test_competing_metadata_and_adjacent_exports(self):
        im = gate.Image(self.target)
        start = im.base + 0x1010
        with self.assertRaises(gate.GateError):
            gate.selection_body(im, start, 16, original=True, preceding="leaf")
        im.exports = {"leaf": start - 16, "second": start}
        im.data[0x20F] = 0
        with self.assertRaises(gate.GateError):
            gate.selection_body(im, start, 16, original=False)
        with self.assertRaises(gate.GateError):
            gate.selection_body(im, start, 16, original=False, preceding="leaf")
        im.data[0x200:0x210] = predicate(6)
        gate.selection_body(im, start, 16, original=False, preceding="leaf")
        for delta in (-1, 1):
            im.exports["leaf"] = start - 16 + delta
            with self.assertRaises(gate.GateError):
                gate.selection_body(im, start, 16, original=False, preceding="leaf")
        for field in ("unwind", "fixup", "export"):
            im = gate.Image(self.target)
            if field == "unwind":
                im.unwind[start - 1] = 2
            elif field == "fixup":
                im.relocations.append((start + 2, 8))
            else:
                im.exports["interior"] = start + 1
            with self.assertRaises(gate.GateError):
                gate.selection_body(im, start, 16, original=True)

    def test_object_disagreement_and_relocation(self):
        with self.assertRaisesRegex(gate.GateError, "Object and linked"):
            self.verify(obj=compiler_object(predicate(6)))
        obj = compiler_object(predicate())
        struct.pack_into("<H", obj, 20 + 2 * 40 + 32, 1)
        with self.assertRaises(gate.GateError):
            self.verify(obj=obj)

    def test_unexpected_linked_tail_or_directory(self):
        for offset, value in ((0x188 + 8, 17), (0x98 + 16, 0x1000), (0x98 + 112 + 8 * 9, 0x1000)):
            raw = image(code=predicate())
            struct.pack_into("<I", raw, offset, value)
            with self.subTest(offset=offset), self.assertRaises(gate.GateError):
                gate.compare_selection(gate.selection_originals(gate.Image(self.target)),
                                       gate.Image(raw), compiler_object(predicate()))



class SelectionScopeTests(unittest.TestCase):
    def setUp(self):
        self.template = "config/recipes/steam_27397970_selection.example.json"
        self.recipe = integrate.read(integrate.ROOT / self.template)
        self.targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        self.units = [
            dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                 target=self.recipe["target"], boundary=gate.SELECTION_POLICY, source=gate.SELECTION_SOURCE,
                 recipe="selection.local.json", recipe_template=self.template)
            for f in gate.selection_manifest()
        ]

    def test_exact_manifest_only(self):
        self.assertEqual(5, len(self.units))
        self.assertEqual(124, sum(u["body_bytes"] for u in self.units))
        self.assertEqual(gate.SELECTION_POLICY, gate.recipe_policy(self.recipe))
        functions = self.recipe["functions"]
        for change in (
                {"inputs": [gate.SELECTION_SOURCE]}, {"inputs": gate.SELECTION_INPUTS[::-1]},
                {"target": "steam-current"}, {"functions": functions[:-1]}, {"functions": functions[::-1]},
                {"functions": functions + gate.position_manifest()}, {"functions": functions + gate.registry_manifest()}, {"functions": functions + gate.activation_manifest()},
                {"functions": [functions[0]] * 5}):
            with self.subTest(change=change), self.assertRaises(gate.GateError):
                gate.recipe_policy({**self.recipe, **change})

    def test_changed_ranges_aliases_and_extra_fields(self):
        for side, field, value in (
                ("original", "rva", "0x74a551"), ("original", "size", 30), ("original", "size", 20.0),
                ("original", "boundary", gate.ACTIVATION_POLICY), ("original", "mask", True),
                ("rebuilt", "boundary", gate.POSITION_POLICY), ("rebuilt", "export", "alias")):
            recipe = copy.deepcopy(self.recipe)
            recipe["functions"][0][side][field] = value
            with self.subTest(field=field, value=value), self.assertRaises(gate.GateError):
                gate.recipe_policy(recipe)
        with self.assertRaises(gate.GateError):
            gate.Image(image()).function(gate.selection_manifest()[0]["original"])

    def test_scope_and_template_are_inseparable(self):
        units = self.units
        integrate.validate_callbacks(integrate.ROOT, units, self.targets)
        changes = ({"source": gate.POSITION_SOURCE}, {"recipe": "other.local.json"}, {"boundary": integrate.LEAF},
                   {"body_bytes": 17}, {"target": "steam-current"}, {"name": units[1]["name"]})
        for change in changes:
            with self.subTest(change=change), self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, [dict(units[0], **change), *units[1:]], self.targets)
        for invalid in (units[:-1], [*units, units[0]], [*units, dict(units[0], boundary=integrate.LEAF)]):
            with self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, invalid, self.targets)


if __name__ == "__main__":
    unittest.main()
