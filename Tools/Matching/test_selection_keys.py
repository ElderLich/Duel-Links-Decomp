"""Synthetic tests for the two selection callbacks that consume a local key."""
import copy
import struct
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate
from test_probe_positions import compiler_object, image


def sample(mask=2, shift=7):
    # Synthetic inequality with deliberately different packing constants.
    def argument(mode, position):
        return [0x48, 0x8B, mode, 0x24, 8 * position]

    code = argument(0x44, 5)
    code.extend([0x0F, 0xB7, 0x48, 2, 0x8B, 0xC1])
    code.extend([0x83, 0xE1, mask, 0xC1, 0xE8, shift, 0x8D, 0x14, 0x41])
    code.extend(argument(0x4C, 6))
    code.extend([0x33, 0xC0, 0x3B, 0x11, 0x0F, 0x95, 0xC0, 0xC3])
    return bytes(code)


class KeyArtifactTests(unittest.TestCase):
    def setUp(self):
        raw = self.raw = image(True, sample())
        self.base = 0x180000000
        raw[0x231:0x240] = bytes([0xCC]) * 15
        struct.pack_into("<II", raw, 0x98 + 112 + 5 * 8, 0x2000, 16)
        struct.pack_into("<II4H", raw, 0x400, 0x2000, 16, 0xA108, 0xA128, 0, 0)
        for i, key in enumerate((13, 27, 65535)):
            struct.pack_into("<H6xQ16x", raw, 0x500 + i * 32, key, self.base + 0x1070 if i < 2 else 0)
        settings = patch.multiple(
            gate, ACTIVATION_BYTES=len(raw), ACTIVATION_SHA256=gate.sha(raw),
            SELECTION_TABLE=self.table(raw), SELECTION_KEYS={"leaf": (0x1010, 33, 0x1070, (0, 1))},
            KEY_VISITS={0x1070: ()}, KEY_CALLERS={0x1070: ((36,), "")}, key_callers=lambda _: None)
        settings.start()
        self.addCleanup(settings.stop)

    @staticmethod
    def table(raw):
        return 0x2100, 3, gate.sha(raw[0x500:0x560])

    def verify(self, code=None, obj=None):
        left = gate.selection_key_originals(gate.Image(self.raw))
        right = gate.Image(image(code=code or sample()))
        return gate.compare_selection_keys(left, right, obj or compiler_object(code or sample()))

    def test_exact_and_changed_calculation(self):
        row, = self.verify()
        self.assertEqual(row["status"], "matched")
        self.assertEqual(row["original"]["entryAnchor"], "pe-selection-key")
        self.assertEqual(row["rebuilt"]["entryAnchor"], "pe-export")
        for code, offset in ((sample(mask=1), 13), (sample(shift=8), 16)):
            changed, = self.verify(code)
            self.assertEqual((changed["status"], changed["firstDifferentByte"]), ("mismatch", offset))

    def test_invalid_key_access_register_mask_shift_and_return(self):
        for index in (0, 2, 3, 4, 6, 8, 9, 10, 12, 13, 16, 19, 22, 24, 26, 28, 29, 30, 31, 32):
            code = bytearray(sample())
            code[index] = 0
            with self.subTest(index=index), self.assertRaises(gate.GateError):
                gate.check_selection_key_flow(code)
        for code in (sample() + b"\xC3", sample()[:-1], bytes(21)):
            with self.assertRaises(gate.GateError):
                gate.check_selection_key_flow(code)

    def test_object_disagreement_and_relocation(self):
        with self.assertRaises(gate.GateError):
            self.verify(obj=compiler_object(sample(mask=1)))
        obj = compiler_object(sample())
        struct.pack_into("<H", obj, 20 + 2 * 40 + 32, 1)
        with self.assertRaises(gate.GateError):
            self.verify(obj=obj)

    def test_identity_and_boundaries(self):
        for offset in (0x20F, 0x231):
            raw = self.raw.copy()
            raw[offset] = 0
            with self.assertRaises(gate.GateError):
                gate.selection_key_body(gate.Image(raw), self.base + 0x1010, 33, original=True)
        self.raw[0x21A] ^= 1
        with self.assertRaisesRegex(gate.GateError, "identity"):
            self.verify()

    def test_missing_duplicate_and_wrong_owner(self):
        for pos, site in ((0x408, 0), (0x40A, 0), (0x40A, 0xA108), (0x408, 0xA118)):
            raw = self.raw.copy()
            struct.pack_into("<H", raw, pos, site)
            with self.assertRaises(gate.GateError):
                gate.selection_key_entries(gate.Image(raw))

    def test_changed_rows_even_with_new_table_digest(self):
        for offset, value in ((0x520, 13), (0x520, 1), (0x540, 77), (0x518, 1), (0x508, 0)):
            raw = self.raw.copy()
            struct.pack_into("<H", raw, offset, value)
            with patch.object(gate, "SELECTION_TABLE", self.table(raw)), self.assertRaises(gate.GateError):
                gate.selection_key_entries(gate.Image(raw))

    def test_extra_or_interior_reference_to_callback_or_wrapper(self):
        for target in (0x1010, 0x1011, 0x1030, 0x1037, 0x1070, 0x1092):
            raw = self.raw.copy()
            struct.pack_into("<H", raw, 0x40C, 0xA160)
            struct.pack_into("<Q", raw, 0x560, self.base + target)
            with self.assertRaisesRegex(gate.GateError, "interior"):
                gate.selection_key_entries(gate.Image(raw))

    def test_overlapping_entries_and_duplicate_rows(self):
        for addr, rows in ((0x1050, (0, 1)), (0x1010, (0, 0)), (0x1010, (1, 2))):
            scope = {"leaf": (addr, 33, 0x1070, rows)}
            with patch.object(gate, "SELECTION_KEYS", scope), self.assertRaises(gate.GateError):
                gate.selection_key_entries(gate.Image(self.raw))


class KeyCallerTests(unittest.TestCase):
    def test_pinned_caller_and_unwind(self):
        class Fixture:
            base = 0

            def offset(self, start, size, executable=False):
                return start

            def span(self, start, size):
                return bytes(size)

        im = Fixture()
        im.unwind = {}
        with self.assertRaisesRegex(gate.GateError, "caller or argument"):
            gate.key_callers(im)
        with patch.object(gate, "KEY_CALLERS", {0x1000: ((23,), gate.sha(bytes(23)))}):
            with self.assertRaisesRegex(gate.GateError, "caller extent"):
                gate.key_callers(im)


class SelectionKeyScopeTests(unittest.TestCase):
    def setUp(self):
        prefix = "config/recipes/steam_27397970_selection_keys"
        self.template = prefix + ".example.json"
        self.recipe = integrate.read(integrate.ROOT / self.template)
        self.targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        self.units = [
            dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                 target=self.recipe["target"], boundary=gate.SELECTION_KEY_POLICY, source=gate.SELECTION_KEY_SOURCE,
                 recipe=prefix + ".local.json", recipe_template=self.template)
            for f in gate.selection_key_manifest()
        ]

    def test_reviewed_count_endpoints_and_dependencies(self):
        self.assertEqual(2, len(self.units))
        self.assertEqual(54, sum(u["body_bytes"] for u in self.units))
        self.assertEqual(4, sum(len(row[-1]) for row in gate.SELECTION_KEYS.values()))
        self.assertEqual(3, sum(len(v) for _, v in gate.KEY_VISITS.values()))
        self.assertEqual(gate.SELECTION_KEY_POLICY, gate.recipe_policy(self.recipe))
        integrate.validate_callbacks(integrate.ROOT, self.units, self.targets)

    def test_partial_mixed_aliased_and_reordered_manifest(self):
        funcs = self.recipe["functions"]
        for change in ({"inputs": [gate.SELECTION_KEY_SOURCE]}, {"inputs": gate.SELECTION_KEY_INPUTS[::-1]},
                       {"target": "steam-current"}, {"functions": funcs[:-1]}, {"functions": funcs[::-1]},
                       {"functions": funcs + gate.activation_manifest()}, {"functions": [funcs[0]] * 2}):
            with self.subTest(change=change), self.assertRaises(gate.GateError):
                gate.recipe_policy({**self.recipe, **change})
        for side, field, value in (("original", "rva", "0x1000"), ("original", "size", 21.0),
                                   ("original", "size", 52), ("original", "mask", True),
                                   ("rebuilt", "boundary", gate.SELECTION_POLICY), ("rebuilt", "export", "alias")):
            recipe = copy.deepcopy(self.recipe)
            recipe["functions"][0][side][field] = value
            with self.subTest(field=field), self.assertRaises(gate.GateError):
                gate.recipe_policy(recipe)

    def test_scope_and_template_are_inseparable(self):
        units = self.units
        for change in ({"source": gate.SELECTION_SOURCE}, {"recipe": "other.local.json"},
                       {"target": "steam-current"}, {"boundary": integrate.LEAF},
                       {"name": units[1]["name"]}, {"body_bytes": 17}):
            with self.subTest(change=change), self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, [dict(units[0], **change), *units[1:]], self.targets)
        for invalid in (units[:-1], [*units, units[0]], [*units, dict(units[0], boundary=integrate.LEAF)]):
            with self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, invalid, self.targets)
        with self.assertRaises(integrate.IntegrationError):
            integrate.validate_callbacks(integrate.ROOT, [dict(u, recipe="alias.local.json") for u in units],
                                         self.targets)

    def test_altered_shared_header_and_toolchain_pins(self):
        with patch.object(integrate, "file_identity", return_value={"sha256": "0" * 64}):
            with self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, self.units, self.targets)
        for change in ("compiler", "flags", "backend"):
            recipe = copy.deepcopy(self.recipe)
            if change == "compiler":
                recipe["tools"]["cc"]["sha256"] = "0" * 64
            elif change == "flags":
                recipe["commands"][0].append("/Od")
            else:
                recipe["toolchainFiles"].pop()
            with patch.object(integrate, "read", return_value=recipe):
                with self.subTest(change=change), self.assertRaises(integrate.IntegrationError):
                    integrate.validate_callbacks(integrate.ROOT, self.units, self.targets)


if __name__ == "__main__":
    unittest.main()
