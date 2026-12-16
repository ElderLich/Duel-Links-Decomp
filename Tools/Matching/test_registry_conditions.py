"""Synthetic fixtures for registry-condition-x64-v1 without game inputs."""
import copy
import struct
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate
from test_probe_positions import compiler_object, image


def example(event=93):
    # Synthetic event equality. The value is independent of the reviewed predicates.
    return bytes([0x33, 0xC0, 0x66, 0x83, 0x79, 6, event, 0x0F, 0x94, 0xC0, 0xC3])


class RegistryArtifactTests(unittest.TestCase):
    def setUp(self):
        self.target = image(True, example())
        # Three ordered synthetic keys. The middle record owns the only callback.
        for i, key in enumerate((83, 97, 113)):
            struct.pack_into("<H", self.target, 0x4B8 + i * 48, key)
        settings = patch.multiple(
            gate, ACTIVATION_BYTES=len(self.target), ACTIVATION_SHA256=gate.sha(self.target),
            REGISTRY_TABLES={0: (0x20B8, 3, 0)}, REGISTRY_CHECKS={"leaf": (0, 1, 0x1010, len(example()))})
        settings.start()
        self.addCleanup(settings.stop)

    def verify(self, code=None, obj=None):
        originals = gate.registry_originals(gate.Image(self.target))
        linked = gate.Image(image(code=code or example()))
        return gate.compare_registry(originals, linked, obj or compiler_object(code or example()))

    def test_exact_and_control(self):
        row, = self.verify()
        self.assertEqual(row["status"], "matched")
        self.assertEqual(row["original"]["entryAnchor"], "pe-registry-condition")
        self.assertEqual(row["rebuilt"]["entryAnchor"], "pe-export")
        self.assertEqual(row["original"]["boundary"], gate.REGISTRY_POLICY)
        row, = self.verify(example(94))
        self.assertEqual((row["status"], row["firstDifferentByte"]), ("mismatch", 6))

    def test_target_identity(self):
        self.target[0x216] ^= 1
        with self.assertRaisesRegex(gate.GateError, "identity"):
            self.verify()

    def test_wrong_field_relocation_or_pointer(self):
        for offset, value in ((0x408, 0), (0x408, 0x3100), (0x408, 0xA0F8),
                              (0x408, 0xA108), (0x40A, 0xA100), (0x500, 0x1011), (0x500, 0x1000)):
            raw = self.target.copy()
            struct.pack_into("<H", raw, offset, value)
            with self.subTest(offset=offset, value=value), self.assertRaises(gate.GateError):
                gate.registry_entries(gate.Image(raw))

    def test_duplicate_unsorted_or_unsearchable_key(self):
        for key in (82, 83, 113, 114):
            raw = self.target.copy()
            struct.pack_into("<H", raw, 0x4E8, key)
            with self.subTest(key=key), self.assertRaises(gate.GateError):
                gate.registry_entries(gate.Image(raw))
        with patch.object(gate, "REGISTRY_TABLES", {0: (0x20B8, 3, 2)}), self.assertRaises(gate.GateError):
            gate.registry_entries(gate.Image(self.target))

    def test_external_alias_or_interior_reference_in_later_blocks(self):
        for delta in (0, 1, 15, 16, 22, 47, 58, 63):
            raw = self.target.copy()
            struct.pack_into("<H", raw, 0x40A, 0xA150)
            struct.pack_into("<Q", raw, 0x550, 0x180001010 + delta)
            with self.subTest(delta=delta), patch.object(gate, "REGISTRY_CHECKS", {"leaf": (0, 1, 0x1010, 59)}):
                with self.assertRaisesRegex(gate.GateError, "aliased"):
                    gate.registry_entries(gate.Image(raw))

    def test_overlapping_manifest_entries(self):
        rows = {"first": (0, 1, 0x1010, 31), "second": (0, 2, 0x1020, 11)}
        with patch.object(gate, "REGISTRY_CHECKS", rows), self.assertRaisesRegex(gate.GateError, "Overlapping"):
            gate.registry_entries(gate.Image(self.target))

    def test_middle_entry_partial_length_padding_and_metadata(self):
        for delta, size in ((1, 11), (0, 10), (0, 12)):
            im = gate.Image(self.target)
            with self.subTest(delta=delta, size=size), self.assertRaises(gate.GateError):
                gate.registry_body(im, im.base + 0x1010 + delta, size, original=True)
        for offset in (0x20F, 0x21B, 0x21F):
            raw = self.target.copy()
            raw[offset] = 0
            im = gate.Image(raw)
            with self.subTest(offset=offset), self.assertRaises(gate.GateError):
                gate.registry_body(im, im.base + 0x1010, len(example()), original=True)
        for field in ("unwind", "fixup", "export"):
            im = gate.Image(self.target)
            entry = im.base + 0x1010
            if field == "unwind":
                im.unwind[entry - 1] = 2
            elif field == "fixup":
                im.relocations.append((entry + 2, 8))
            else:
                im.exports["interior"] = entry + 1
            with self.subTest(field=field), self.assertRaises(gate.GateError):
                gate.registry_body(im, entry, len(example()), original=True)

    def test_closed_branch_graph(self):
        # The two forward paths terminate at separate return instructions.
        for condition in (0x72, 0x73, 0x75):
            gate.check_registry_flow(bytes([condition, 1, 0xC3, 0xC3]))
        for code in ([], [0x75, 0xFE, 0xC3], [0x73, 1, 0x33, 0xC0, 0xC3],
                     [0x72, 3, 0xC3], [0x33, 0xC0], [0xC3, 0xC3], [0xB8, 0, 0]):
            with self.subTest(code=code), self.assertRaises(gate.GateError):
                gate.check_registry_flow(bytes(code))

    def test_reject_calls_writes_prefixes_and_unproved_fields(self):
        for op in ([0xE8, 0, 0, 0, 0], [0xFF, 0xD0], [0x89, 0x41, 48], [0x8B, 0x41, 46],
                   [0x8B, 5, 0, 0, 0, 0], [0x8B, 0x44, 0x24, 8], [0x48, 0x8B, 0x41, 48],
                   [0x0F, 0xBA, 0xE2, 32], [0x66, 0x83, 0x79, 8, 0]):
            with self.subTest(op=op), self.assertRaises(gate.GateError):
                gate.check_registry_flow(bytes([*op, 0xC3]))

    def test_object_disagreement_or_relocation(self):
        with self.assertRaisesRegex(gate.GateError, "Object and linked"):
            self.verify(obj=compiler_object(example(92)))
        obj = compiler_object(example())
        struct.pack_into("<H", obj, 20 + 40 * 2 + 32, 1)
        with self.assertRaises(gate.GateError):
            self.verify(obj=obj)

    def test_linked_tail_or_unexpected_directory(self):
        for offset, value in ((0x188 + 8, 12), (0x98 + 16, 0x1000), (0x98 + 112 + 8 * 9, 0x1000)):
            raw = image(code=example())
            struct.pack_into("<I", raw, offset, value)
            with self.subTest(offset=offset), self.assertRaises(gate.GateError):
                gate.compare_registry(gate.registry_originals(gate.Image(self.target)),
                                      gate.Image(raw), compiler_object(example()))


class RegistryScopeTests(unittest.TestCase):
    def setUp(self):
        self.template = "config/recipes/steam_27397970_registry.example.json"
        self.recipe = integrate.read(integrate.ROOT / self.template)
        self.targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        self.units = [
            dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                 target=self.recipe["target"], boundary=gate.REGISTRY_POLICY, source=gate.REGISTRY_SOURCE,
                 recipe="registry.local.json", recipe_template=self.template)
            for f in gate.registry_manifest()
        ]

    def test_exact_manifest_only(self):
        self.assertEqual(5, len(self.units))
        self.assertEqual(187, sum(u["body_bytes"] for u in self.units))
        self.assertEqual(gate.REGISTRY_POLICY, gate.recipe_policy(self.recipe))
        functions = self.recipe["functions"]
        for change in (
                {"inputs": [gate.REGISTRY_SOURCE]}, {"inputs": gate.REGISTRY_INPUTS[::-1]},
                {"target": "steam-current"}, {"functions": functions[:-1]}, {"functions": functions[::-1]},
                {"functions": functions + gate.position_manifest()}, {"functions": functions + gate.activation_manifest()},
                {"functions": [functions[0]] * 5}):
            with self.subTest(change=change), self.assertRaises(gate.GateError):
                gate.recipe_policy({**self.recipe, **change})

    def test_changed_ranges_aliases_and_extra_fields(self):
        for side, field, value in (
                ("original", "rva", "0xdbc051"), ("original", "size", 30), ("original", "size", 31.0),
                ("original", "boundary", gate.ACTIVATION_POLICY), ("original", "mask", True),
                ("rebuilt", "boundary", gate.POSITION_POLICY), ("rebuilt", "export", "alias")):
            recipe = copy.deepcopy(self.recipe)
            recipe["functions"][0][side][field] = value
            with self.subTest(field=field, value=value), self.assertRaises(gate.GateError):
                gate.recipe_policy(recipe)
        with self.assertRaises(gate.GateError):
            gate.Image(image()).function(gate.registry_manifest()[0]["original"])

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
