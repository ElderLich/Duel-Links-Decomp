"""Synthetic PE, COFF and registry fixtures for the two-context manifest."""
import copy
import struct
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate
from test_probe_positions import compiler_object, image


def predicate(value=29):
    # Synthetic comparison against a test value.
    return bytes([0x33, 0xC0, 0x66, 0x83, 0x79, 4, value, 0x0F, 0x94, 0xC0, 0xC3])


class ContextArtifactTests(unittest.TestCase):
    def setUp(self):
        raw = self.raw = image(True, predicate())
        # Two roots dispatch to the second of two equal keys.
        self.base = 0x180000000
        for offset in (0x510, 0x540):
            struct.pack_into("<H22xQ", raw, offset, 103, self.base + 0x1040)
        struct.pack_into("<Q", raw, 0x4E8, self.base + 0x1010)
        struct.pack_into("<II", raw, 0x98 + 112 + 5 * 8, 0x2000, 16)
        struct.pack_into("<II4H", raw, 0x400, 0x2000, 16, 0xA0E8, 0xA128, 0xA158, 0)
        self.owner = ("leaf", "pairs", 1, 16, 1, (0x2110, 0x2140))
        settings = patch.multiple(
            gate, ACTIVATION_BYTES=len(raw), ACTIVATION_SHA256=gate.sha(raw),
            CONTEXT_TABLES={"pairs": (0x20C0, 2, 24, "")}, CONTEXT_CHECKS={"leaf": (0x1010, 11)},
            CONTEXT_DISPATCH={"pairs": (0x1030, 0x1040)}, CONTEXT_OWNERS=(self.owner,),
            CONTEXT_NEXT={}, CONTEXT_JOINS={},
            context_tables=lambda *_: ({"pairs": [103, 103]}, 0), context_callers=lambda _: None)
        settings.start()
        self.addCleanup(settings.stop)

    def verify(self, code=None, obj=None):
        left = gate.context_originals(gate.Image(self.raw))
        right = gate.Image(image(code=code or predicate()))
        return gate.compare_contexts(left, right, obj or compiler_object(code or predicate()))

    def test_exact_and_changed_predicate(self):
        row, = self.verify()
        self.assertEqual(row["status"], "matched")
        self.assertEqual(row["original"]["boundary"], gate.CONTEXT_POLICY)
        self.assertEqual(row["original"]["entryAnchor"], "pe-activation-context")
        self.assertEqual(row["rebuilt"]["entryAnchor"], "pe-export")
        row, = self.verify(predicate(31))
        self.assertEqual((row["status"], row["firstDifferentByte"]), ("mismatch", 6))

    def test_identity_and_boundaries(self):
        for offset in (0x20F, 0x21B):
            raw = self.raw.copy()
            raw[offset] = 0
            with self.subTest(offset=offset), self.assertRaises(gate.GateError):
                gate.context_body(gate.Image(raw), self.base + 0x1010, 11, original=True)
        self.raw[0x216] ^= 1
        with self.assertRaisesRegex(gate.GateError, "identity"):
            self.verify()

    def test_shared_roots_and_secondary_ordinal(self):
        for offset in (0x4E8, 0x510, 0x528, 0x540, 0x558):
            raw = self.raw.copy()
            raw[offset] ^= 1
            with self.subTest(offset=offset), self.assertRaises(gate.GateError):
                gate.context_entries(gate.Image(raw))
        for index, field, ordinal in ((0, 16, 1), (1, 8, 1), (1, 24, 1), (1, 16, 0), (1, 16, 2)):
            owner = ("leaf", "pairs", index, field, ordinal, self.owner[-1])
            with self.subTest(owner=owner), patch.object(gate, "CONTEXT_OWNERS", (owner,)):
                with self.assertRaises(gate.GateError):
                    gate.context_entries(gate.Image(self.raw))

    def test_nested_dispatcher_requires_same_key_and_relocated_slot(self):
        raw = self.raw.copy()
        struct.pack_into("<H", raw, 0x40E, 0xA0C8)
        struct.pack_into("<Q", raw, 0x4C8, self.base + 0x1040)
        for offset in (0x528, 0x558):
            struct.pack_into("<Q", raw, offset, self.base + 0x1030)
        with patch.object(gate, "CONTEXT_NESTED", {("pairs", 1): ("pairs", 0, 8)}):
            gate.context_entries(gate.Image(raw))
            with patch.object(gate, "context_tables", lambda *_: ({"pairs": [101, 103]}, 0)):
                with self.assertRaises(gate.GateError):
                    gate.context_entries(gate.Image(raw))
            raw[0x40F] = 0
            with self.assertRaises(gate.GateError):
                gate.context_entries(gate.Image(raw))

    def test_missing_repeated_or_wrong_relocation(self):
        for offset in (0x408, 0x40A, 0x40C):
            for value in (0, 0x3100, 0xA160):
                raw = self.raw.copy()
                struct.pack_into("<H", raw, offset, value)
                with self.subTest(slot=offset, value=value), self.assertRaises(gate.GateError):
                    gate.context_entries(gate.Image(raw))
        for slot in (0xA0E8, 0xA128, 0xA158):
            raw = self.raw.copy()
            struct.pack_into("<H", raw, 0x40E, slot)
            with self.assertRaises(gate.GateError):
                gate.context_entries(gate.Image(raw))

    def test_interiors_aliases_and_competing_entries(self):
        for delta in (0, 1, 10, 11, 15):
            raw = self.raw.copy()
            struct.pack_into("<H", raw, 0x40E, 0xA160)
            struct.pack_into("<Q", raw, 0x560, self.base + 0x1010 + delta)
            with self.subTest(delta=delta), self.assertRaisesRegex(gate.GateError, "interior"):
                gate.context_entries(gate.Image(raw))
        for kind in ("export", "unwind", "fixup"):
            im = gate.Image(self.raw)
            start = self.base + 0x1010
            if kind == "export":
                im.exports["alias"] = start + 1
            elif kind == "unwind":
                im.unwind[start - 1] = 2
            else:
                im.relocations.append((start + 8, 8))
            with self.assertRaises(gate.GateError):
                gate.context_body(im, start, 11, original=True)

    def test_independent_leaf_after_unpadded_slot(self):
        raw = self.raw.copy()
        raw[0x220] = 0xC3
        struct.pack_into("<H", raw, 0x40E, 0xA160)
        struct.pack_into("<Q", raw, 0x560, self.base + 0x1020)
        endpoint = {0x1020: (1, False, gate.sha(raw[0x220:0x221]), (0x2160,))}
        with patch.object(gate, "CONTEXT_CHECKS", {"leaf": (0x1010, 16)}):
            with self.assertRaisesRegex(gate.GateError, "adjacent"):
                gate.context_entries(gate.Image(raw))
            with patch.object(gate, "CONTEXT_NEXT", endpoint):
                gate.context_entries(gate.Image(raw))
                for offset in (0x220, 0x560, 0x40F):
                    altered = raw.copy()
                    altered[offset] ^= 1
                    with self.assertRaises(gate.GateError):
                        gate.context_entries(gate.Image(altered))
                im = gate.Image(raw)
                im.unwind[self.base + 0x1020] = 1
                with self.assertRaises(gate.GateError):
                    gate.context_entries(im)

    def test_only_named_linked_join_allows_missing_left_padding(self):
        prior = bytes([0x33, 0xC0, 0xC1, 0xE8, 1]) + predicate()
        raw = image(code=prior + predicate())
        im = gate.Image(raw)
        start = self.base + 0x1010
        im.exports["next"] = start
        with patch.multiple(gate, CONTEXT_CHECKS={"leaf": (0x1010, 16), "next": (0x1040, 11)},
                            CONTEXT_JOINS={"leaf": "next"}):
            gate.context_body(im, start, 11, original=False, preceding="leaf")
            for name in (None, "alias", "next"):
                with self.assertRaises(gate.GateError):
                    gate.context_body(im, start, 11, original=False, preceding=name)
            im.exports["next"] += 1
            with self.assertRaises(gate.GateError):
                gate.context_body(im, start, 11, original=False, preceding="leaf")

    def test_object_disagreement_fixup_and_linked_tail(self):
        with self.assertRaisesRegex(gate.GateError, "Object and linked"):
            self.verify(obj=compiler_object(predicate(37)))
        obj = compiler_object(predicate())
        struct.pack_into("<H", obj, 20 + 2 * 40 + 32, 1)
        with self.assertRaises(gate.GateError):
            self.verify(obj=obj)
        for off, value in ((0x188 + 8, 12), (0x98 + 16, 0x1000), (0x98 + 112 + 8 * 9, 0x1000)):
            raw = image(code=predicate())
            struct.pack_into("<I", raw, off, value)
            with self.assertRaises(gate.GateError):
                gate.compare_contexts(gate.context_originals(gate.Image(self.raw)),
                                      gate.Image(raw), compiler_object(predicate()))

    def test_only_reviewed_operand_forms_and_reachable_returns(self):
        gate.check_context_flow(bytes([0x48, 0x85, 0xD2, 0x74, 2, 0x33, 0xC0, 0xC3]))
        for code in ([], [0x33], [0xC3, 0xC3], [0x74, 1, 0x33, 0xC0, 0xC3],
                     [0x75, 4, 0xC3], [0x75, 254, 0xC3], [0x48, 0x85, 0xC9, 0xC3],
                     [0x66, 0x39, 0x41, 12, 0xC3], [0x66, 0x39, 0x42, 32, 0xC3],
                     [0x8B, 0x51, 24, 0xC3], [0x81, 0xE2, 1], [0xFF, 0xD0, 0xC3],
                     [0xC1, 0xE8, 32, 0xC3], [0x8B, 0x05, 0, 0, 0, 0, 0xC3]):
            with self.subTest(code=code), self.assertRaises(gate.GateError):
                gate.check_context_flow(bytes(code))


class ContextScopeTests(unittest.TestCase):
    def setUp(self):
        prefix = "config/recipes/steam_27397970_contexts"
        self.template = prefix + ".example.json"
        self.recipe = integrate.read(integrate.ROOT / self.template)
        self.targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        self.units = [
            dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                 target=self.recipe["target"], boundary=gate.CONTEXT_POLICY, source=gate.CONTEXT_SOURCE,
                 recipe=prefix + ".local.json", recipe_template=self.template)
            for f in gate.context_manifest()
        ]

    def test_reviewed_count_endpoints_and_dependencies(self):
        self.assertEqual(6, len(self.units))
        self.assertEqual(118, sum(u["body_bytes"] for u in self.units))
        self.assertEqual(29, len(gate.CONTEXT_OWNERS))
        self.assertEqual(31, sum(len(row[-1]) for row in gate.CONTEXT_OWNERS))
        self.assertEqual(2, len(gate.CONTEXT_NEXT))
        self.assertEqual(2, len(gate.CONTEXT_JOINS))
        self.assertEqual(gate.CONTEXT_POLICY, gate.recipe_policy(self.recipe))
        integrate.validate_callbacks(integrate.ROOT, self.units, self.targets)

    def test_partial_mixed_aliased_and_reordered_manifest(self):
        funcs = self.recipe["functions"]
        for change in ({"inputs": [gate.CONTEXT_SOURCE]}, {"inputs": gate.CONTEXT_INPUTS[::-1]},
                       {"target": "steam-current"}, {"functions": funcs[:-1]}, {"functions": funcs[::-1]},
                       {"functions": funcs + gate.activation_manifest()}, {"functions": [funcs[0]] * 6}):
            with self.subTest(change=change), self.assertRaises(gate.GateError):
                gate.recipe_policy({**self.recipe, **change})
        for side, field, value in (("original", "rva", "0x1000"), ("original", "size", 53.0),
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
