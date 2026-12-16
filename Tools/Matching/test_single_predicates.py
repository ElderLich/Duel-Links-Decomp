"""Private-target-independent fixtures for the two separate one-function rules."""
import copy
import struct
import unittest
from unittest.mock import patch

import build_and_match as gate
import integrate
from test_probe_positions import compiler_object, image


def chain(key=615, condition=0x94):
    return struct.pack("<HHI4B", 0xC033, 0xF981, key, 0x0F, condition, 0xC0, 0xC3)


def column(reflect=81):
    # Synthetic branch fixture with different sentinel, columns and reflection.
    code = bytearray([0x44, 0x8B, 0xC9])
    code.extend(struct.pack("<BI", 0xB8, 902))
    code.extend([0x83, 0xFA, 4, 0x7F, 4, 0x8B, 0xC2, 0xEB, 28, 0x83, 0xFA, 6, 0x7F, 15])
    code.extend(struct.pack("<BIBI", 0xB8, 71, 0xB9, 73))
    code.extend([0x0F, 0x44, 0xC1, 0xEB, 8, 0x83, 0xFA, 11, 0x7F, 3, 0x8D, 0x42, 0xF9])
    code.extend(struct.pack("<BI", 0xB9, reflect))
    code.extend([0x2B, 0xC8, 0x45, 0x85, 0xC9, 0x0F, 0x44, 0xC8])
    code.extend([0x33, 0xC0, 0x41, 0x3B, 0xC8, 0x0F, 0x94, 0xC0, 0xC3])
    return bytes(code)


class SingletonTests(unittest.TestCase):
    def compare(self, sample, rebuilt=None, obj=None):
        code = sample()
        rebuilt = rebuilt or code
        raw = image(True, code)
        end = 0x210 + len(code)
        limit = (end + 15) & ~15
        raw[end:limit] = bytes([0xCC]) * (limit - end)
        key = "CHAIN" if sample == chain else "COLUMN"
        entry = key.lower() + "_entries"
        settings = {key + "_UNIT": ("leaf", 0x1010, len(code)), entry: lambda _: None,
                    "ACTIVATION_BYTES": len(raw), "ACTIVATION_SHA256": gate.sha(raw)}
        with patch.multiple(gate, **settings):
            originals = getattr(gate, key.lower() + "_originals")(gate.Image(raw))
            compare = getattr(gate, "compare_" + key.lower())
            row, = compare(originals, gate.Image(image(code=rebuilt)), obj or compiler_object(rebuilt))
            return row

    def test_exact_and_changed_chain(self):
        row = self.compare(chain)
        self.assertEqual(row["status"], "matched")
        self.assertEqual(row["original"]["entryAnchor"], "pe-chain-id")
        for code, offset in ((chain(616), 4), (chain(condition=0x95), 9)):
            row = self.compare(chain, code)
            self.assertEqual((row["status"], row["firstDifferentByte"]), ("mismatch", offset))

    def test_exact_and_changed_column(self):
        row = self.compare(column)
        self.assertEqual(row["status"], "matched")
        self.assertEqual(row["original"]["entryAnchor"], "pe-position-column")
        row = self.compare(column, column(82))
        self.assertEqual((row["status"], row["firstDifferentByte"]), ("mismatch", 46))

    def test_changed_object_relocation_and_linked_extent(self):
        for sample in (chain, column):
            obj = compiler_object(sample())
            struct.pack_into("<H", obj, 20 + 2 * 40 + 32, 1)
            for different in (obj, compiler_object(sample(22))):
                with self.assertRaises(gate.GateError):
                    self.compare(sample, obj=different)
            for changed in (sample() + bytes([0xCC]), sample()[:-1]):
                with self.assertRaises(gate.GateError):
                    self.compare(sample, changed)

    def test_truncation_width_external_and_interior_branches(self):
        for sample, decoder, constants in (
            (chain, gate.check_chain_flow, set(range(4, 8))),
            (column, gate.check_column_flow, {i + j for i in (4, 23, 28, 46) for j in range(4)}),
        ):
            raw = sample()
            for i in range(len(raw)):
                with self.assertRaises(gate.GateError):
                    decoder(raw[:i])
                if i not in constants:
                    bad = bytearray(raw)
                    bad[i] ^= 0x80
                    with self.subTest(sample=sample.__name__, index=i), self.assertRaises(gate.GateError):
                        decoder(bad)
            with self.assertRaises(gate.GateError):
                decoder(raw + bytes(1))
        for index in (12, 16, 21, 36, 41):
            for target in (-1, 1, 9, 22, 38, 67):
                bad = bytearray(column())
                struct.pack_into("<b", bad, index, target - index - 1)
                with self.assertRaises(gate.GateError):
                    gate.check_column_flow(bad)

    def test_middle_entry_export_padding_and_metadata(self):
        for sample, decoder in ((column, gate.check_column_flow), (chain, gate.check_chain_flow)):
            code = sample()
            raw = image(True, code)
            end = 0x210 + len(code)
            raw[end:0x260] = bytes([0xCC]) * (0x260 - end)
            start = 0x180001010
            for change in ("unwind", "fixup", "export", "preceding", "tail", "alignment"):
                trial = raw.copy()
                if change == "preceding":
                    trial[0x20F] = 0
                if change == "tail":
                    trial[end] = 0
                im = gate.Image(trial)
                if change == "unwind":
                    im.unwind[start + 3] = 2
                if change == "fixup":
                    im.relocations = [(start - 4, 8)]
                if change == "export":
                    im.exports["alias"] = start + 1
                with self.subTest(change=change), self.assertRaises(gate.GateError):
                    gate.read_activation_slot(im, start + int(change == "alignment"), len(code),
                                              original=True, flow=decoder)

    def test_relocated_interior_and_alias_including_final_tail(self):
        raw = image(True, column())
        gate.singleton_owner(gate.Image(raw), 0x1010, 0x1060, 0x1010, 0x2100)
        for offset in (0x1010, 0x1011, 0x1020, 0x1052, 0x105F):
            trial = raw.copy()
            struct.pack_into("<H", trial, 0x40A, 0xA108)
            struct.pack_into("<Q", trial, 0x508, 0x180000000 + offset)
            with self.assertRaises(gate.GateError):
                gate.singleton_owner(gate.Image(trial), 0x1010, 0x1060, 0x1010, 0x2100)
        for change in ([], [(0x180002100, 4)], [(0x180002100, 8)] * 2):
            im = gate.Image(raw)
            im.relocations = change
            with self.assertRaises(gate.GateError):
                gate.singleton_owner(im, 0x1010, 0x1060, 0x1010, 0x2100)

    def test_wrong_image_and_witness_span(self):
        im = gate.Image(image(True, chain()))
        for verify in (gate.chain_originals, gate.column_originals):
            with self.assertRaisesRegex(gate.GateError, "identity"):
                verify(im)
        for digest, message in ((gate.sha(chain()), "extent"), ("0" * 64, "witness")):
            with self.assertRaisesRegex(gate.GateError, message):
                gate.verify_witnesses(im, {0x1010: ((5, 7), digest)})


class SingleScopeTests(unittest.TestCase):
    def setUp(self):
        self.targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]

    def examples(self):
        for name, policy, source, manifest in (
                ("chain_id", gate.CHAIN_POLICY, gate.CHAIN_SOURCE, gate.chain_manifest()),
                ("position_column", gate.COLUMN_POLICY, gate.COLUMN_SOURCE, gate.column_manifest())):
            prefix = "config/recipes/steam_27397970_" + name
            template = prefix + ".example.json"
            recipe = integrate.read(integrate.ROOT / template)
            entry, = manifest
            unit = dict(name=entry["name"], original_rva=entry["original"]["rva"],
                        body_bytes=entry["original"]["size"], target=recipe["target"], boundary=policy,
                        source=source, recipe=prefix + ".local.json", recipe_template=template)
            yield unit, recipe

    def test_independent_scopes(self):
        rows = list(self.examples())
        self.assertEqual([12, 67], [u["body_bytes"] for u, _ in rows])
        self.assertEqual(6, len(set(gate.COLUMN_VISITS)))
        for u, r in rows:
            self.assertEqual(u["boundary"], gate.recipe_policy(r))
            integrate.validate_callbacks(integrate.ROOT, [u], self.targets)
        integrate.validate_callbacks(integrate.ROOT, [u for u, _ in rows], self.targets)

    def test_unapproved_unit_or_recipe(self):
        for unit, recipe in self.examples():
            for change in ({"source": gate.POSITION_SOURCE}, {"recipe": "other.local.json"},
                           {"target": "steam-current"}, {"name": "alias"},
                           {"body_bytes": float(unit["body_bytes"])}, {"body_bytes": 17}):
                with self.assertRaises(integrate.IntegrationError):
                    integrate.validate_callbacks(integrate.ROOT, [dict(unit, **change)], self.targets)
            for second in (unit, dict(unit, boundary=integrate.LEAF)):
                with self.assertRaises(integrate.IntegrationError):
                    integrate.validate_callbacks(integrate.ROOT, [unit, second], self.targets)
            for change in ({"inputs": []}, {"inputs": [gate.REGISTRY_SOURCE]},
                           {"target": "steam-current"}, {"functions": recipe["functions"] * 2}):
                with self.assertRaises(gate.GateError):
                    gate.recipe_policy({**recipe, **change})

    def test_mixed_and_truncated_boundaries(self):
        for unit, recipe in self.examples():
            for side, field, value in (("original", "rva", "0x1010"), ("original", "mask", True),
                                       ("original", "size", float(unit["body_bytes"])),
                                       ("original", "size", unit["body_bytes"] - 1),
                                       ("rebuilt", "boundary", gate.POSITION_POLICY),
                                       ("rebuilt", "export", "alias")):
                trial = copy.deepcopy(recipe)
                trial["functions"][0][side][field] = value
                with self.assertRaises(gate.GateError):
                    gate.recipe_policy(trial)

    def test_unreviewed_arithmetic_and_toolchain(self):
        for unit, recipe in self.examples():
            with patch.object(integrate, "file_identity", return_value={"sha256": "0" * 64}):
                with self.assertRaises(integrate.IntegrationError):
                    integrate.validate_callbacks(integrate.ROOT, [unit], self.targets)
            for change in ("flags", "backend", "compiler"):
                changed = copy.deepcopy(recipe)
                if change == "flags":
                    changed["commands"][0].append("/Od")
                elif change == "backend":
                    changed["toolchainFiles"].pop()
                else:
                    changed["tools"]["cc"]["sha256"] = "0" * 64
                with patch.object(integrate, "read", return_value=changed):
                    with self.assertRaises(integrate.IntegrationError):
                        integrate.validate_callbacks(integrate.ROOT, [unit], self.targets)


if __name__ == "__main__":
    unittest.main()
