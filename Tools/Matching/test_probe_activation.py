"""Synthetic activation fixtures. No game files or compiler required."""
import struct
import unittest
from unittest.mock import patch

import build_and_match as gate
from build_and_match import GateError, Image, sha
import probe_activation as probe
from test_build_and_match import pe


def body(value=17):
    return bytes([0xB8]) + struct.pack("<I", value) + bytes([0xC3])


def executable(original=False, code=None):
    raw = bytearray(pe())
    raw[0x200:0x230] = bytes([0xCC]) * 48
    code = body() if code is None else code
    index = 0x210 if original else 0x200
    raw[index:index + len(code)] = code
    if original:
        # Keep the exported fixture anchor distinct from the table callback.
        raw[0x200:0x206] = body(5)
        struct.pack_into("<QQQ", raw, 0x500, 33, 0x180001010, 0)
        struct.pack_into("<II", raw, 0x98 + 112 + 5 * 8, 0x2000, 12)
        struct.pack_into("<IIHH", raw, 0x400, 0x2000, 12, 0xA108, 0)
    return raw


def compiler_object(code=None):
    code = body() if code is None else code
    head = struct.pack("<HHIIIHH", 0x8664, 1, 0, 60 + len(code), 1, 0, 0)
    section = struct.pack("<8sIIIIIIHHI", b".text$mn", 0, 0, len(code), 60, 0, 0, 0, 0, 0x60000020)
    symbol = struct.pack("<8sIhHBB", b"leaf", 0, 1, 32, 2, 0)
    return bytearray(head + section + code + symbol + struct.pack("<I", 4))


class ActivationPolicyTests(unittest.TestCase):
    def test_only_the_reviewed_build_and_full_list_are_supported(self):
        manifest = gate.activation_manifest()
        self.assertEqual(len(manifest), 15)
        self.assertEqual(sum(f["original"]["size"] for f in manifest), 404)
        recipe = {"target": "steam-27397970", "functions": manifest}
        self.assertEqual(gate.recipe_policy(recipe), "activation-pair-x64-v1")
        for invalid in (
            {"target": "steam-current"},
            {"functions": manifest[:-1]},
            {"functions": manifest + [manifest[0]]},
            {"functions": [manifest[0]] * len(manifest)},
            {"functions": list(reversed(manifest))},
            {"functions": None},
        ):
            with self.subTest(field=next(iter(invalid))), self.assertRaises(GateError):
                gate.recipe_policy({**recipe, **invalid})

    def test_no_extra_or_changed_specifications(self):
        for section, key, value in (
            (None, "name", "replacement"),
            (None, "skip", True),
            ("original", "rva", "0x72b661"),
            ("original", "size", 10),
            ("original", "size", 11.0),
            ("original", "va", "0x180000000"),
            ("original", "boundary", "leaf-return-u32"),
            ("rebuilt", "boundary", "leaf-return-u32"),
            ("rebuilt", "export", "alias"),
            ("rebuilt", "size", 11),
        ):
            functions = gate.activation_manifest()
            spec = functions[0] if section is None else functions[0][section]
            spec[key] = value
            with self.subTest(section=section, key=key, value=value), self.assertRaises(GateError):
                gate.recipe_policy({"target": "steam-27397970", "functions": functions})

    def test_no_standalone_activation_range_or_cross_policy_comparison(self):
        spec = gate.activation_manifest()[0]
        with self.assertRaisesRegex(GateError, "Unknown/unproven"):
            Image(pe()).function(spec["original"])
        with self.assertRaises(GateError):
            gate.compare_functions(Image(pe()), Image(pe()), spec)
        scalar = {"boundary": "leaf-return-u32", "export": "leaf"}
        leaf = {"name": "leaf", "original": scalar, "rebuilt": scalar}
        self.assertEqual(gate.recipe_policy({"functions": [leaf]}), "leaf-return-u32-v2")
        with self.assertRaises(GateError):
            gate.recipe_policy({"target": gate.ACTIVATION_TARGET, "functions": [spec, leaf]})


class ActivationProbeTests(unittest.TestCase):
    def setUp(self):
        self.target = executable(True)
        self.linked = executable()
        self.obj = compiler_object()
        self.settings = patch.multiple(
            gate, ACTIVATION_SHA256=sha(self.target), ACTIVATION_BYTES=len(self.target),
            ACTIVATION_CHECKS={"leaf": (33, 8, 0x1010, 6)}, ACTIVATION_PAIRS=0x2100, ACTIVATION_PAIR_COUNT=1)
        self.settings.start()
        self.addCleanup(self.settings.stop)

    def inspect(self):
        return probe.inspect(bytes(self.target), bytes(self.linked), bytes(self.obj))

    def test_exact_three_way_comparison(self):
        self.assertEqual(self.inspect(), {"leaf": {"size": 6, "sha256": sha(body())}})
        self.assertEqual(gate.ACTIVATION_CHECKS["leaf"][2], 0x1010)
        with self.assertRaises(GateError):
            Image(bytes(self.target)).function({"rva": 0x1010, "boundary": "leaf-return-u32"})

    def test_changed_original(self):
        self.target[0x211] ^= 1
        with self.assertRaisesRegex(GateError, "identity"):
            self.inspect()

    def test_receipt_anchors_and_first_real_mismatch(self):
        original = gate.activation_originals(Image(bytes(self.target)))
        for value in (17, 18):
            linked = Image(bytes(executable(code=body(value))))
            obj = bytes(compiler_object(body(value)))
            row, = gate.compare_activation(original, linked, obj)
            self.assertEqual(row["original"]["entryAnchor"], "pe-activation-pair")
            self.assertEqual(row["rebuilt"]["entryAnchor"], "pe-export")
            self.assertEqual(row["original"]["boundary"], gate.ACTIVATION_POLICY)
            self.assertEqual(row["rebuilt"]["boundary"], gate.ACTIVATION_POLICY)
            self.assertEqual(row["status"], "matched" if value == 17 else "mismatch")
            self.assertEqual(row["firstDifferentByte"], None if value == 17 else 1)

    def test_pe_section_alias(self):
        for key in ("va", "offset"):
            image = Image(bytes(self.linked))
            image.sections[1][key] = image.sections[0][key] + 1
            with self.subTest(key=key), self.assertRaisesRegex(GateError, "section overlap"):
                gate.check_activation_image(image)

    def test_repeated_callback_alias(self):
        with patch.dict(gate.ACTIVATION_CHECKS, alias=gate.ACTIVATION_CHECKS["leaf"]):
            with self.assertRaisesRegex(GateError, "Repeated callback"):
                gate.activation_originals(Image(bytes(self.target)))

    def test_wrong_table_field_cid_or_address(self):
        for pos in (0x500, 0x508, 0x509):
            raw = self.target.copy()
            raw[pos] ^= 1
            with self.subTest(pos=pos), self.assertRaisesRegex(GateError, "owner"):
                gate.activation_entries(Image(bytes(raw)))

    def test_missing_or_wrong_width_relocation(self):
        for kind in (0, 3):
            struct.pack_into("<H", self.target, 0x408, (kind << 12) | 0x108)
            with self.subTest(kind=kind), self.assertRaisesRegex(GateError, "DIR64"):
                gate.activation_entries(Image(bytes(self.target)))

    def test_interior_pair_reference(self):
        struct.pack_into("<Q", self.target, 0x510, 0x180001011)
        with self.assertRaisesRegex(GateError, "Interior"):
            gate.activation_entries(Image(bytes(self.target)))

    def test_partial_tail(self):
        im = Image(bytes(self.linked))
        im.sections[0]["file_size"] = 7
        with self.assertRaisesRegex(GateError, "Truncated slot"):
            gate.read_activation_slot(im, im.base + 0x1000, 6, original=False)
        im.sections[0]["file_size"] = 6
        self.assertEqual(gate.read_activation_slot(im, im.base + 0x1000, 6, original=False), body())

    def test_bad_prior_or_trailing_padding(self):
        for offset in (0x20F, 0x216, 0x21F):
            raw = self.target.copy()
            raw[offset] = 0
            im = Image(bytes(raw))
            with self.subTest(offset=offset), self.assertRaises(GateError):
                gate.read_activation_slot(im, im.base + 0x1010, 6, original=True)

    def test_truncation_or_middle_entry(self):
        im = Image(bytes(self.linked))
        for start, length in ((0x1000, 5), (0x1001, 5), (0x1000, 7)):
            with self.subTest(start=start, length=length), self.assertRaises(GateError):
                gate.read_activation_slot(im, im.base + start, length, original=False)

    def test_runtime_overlap(self):
        struct.pack_into("<II", self.linked, 0x98 + 112 + 3 * 8, 0x2000, 12)
        struct.pack_into("<III", self.linked, 0x400, 0xFFF, 0x1001, 0)
        with self.assertRaisesRegex(GateError, "Unwind overlap"):
            self.inspect()

    def test_competing_entry(self):
        im = Image(bytes(self.linked))
        for offset in (0, 1, 8):
            im.exports["other"] = im.base + 0x1000 + offset
            with self.subTest(offset=offset), self.assertRaisesRegex(GateError, "Competing"):
                gate.read_activation_slot(im, im.base + 0x1000, 6, original=False)

    def test_object_identity_or_extent_change(self):
        for code in (body(18), body()[:-1], body() + bytes([0xCC])):
            self.obj = compiler_object(code)
            with self.subTest(code=code), self.assertRaisesRegex(GateError, "comparison"):
                self.inspect()

    def test_changed_linked_body(self):
        self.linked[0x201] ^= 1
        with self.assertRaisesRegex(GateError, "comparison"):
            self.inspect()

    def test_unsupported_object_metadata(self):
        for index in (0, 8, 12, 20, 52, 74, 78):
            raw = self.obj.copy()
            raw[index] ^= 1
            with self.subTest(index=index), self.assertRaises(GateError):
                gate.read_activation_object(bytes(raw))

    def test_code_fixup(self):
        struct.pack_into("<II", self.linked, 0x98 + 112 + 5 * 8, 0x2000, 12)
        struct.pack_into("<IIHH", self.linked, 0x400, 0x1000, 12, 0xA001, 0)
        with self.assertRaisesRegex(GateError, "Relocation overlap"):
            self.inspect()

    def test_internal_split(self):
        gate.check_activation_flow(bytes([0x74, 1, 0xC3, 0xC3]))

    def test_invalid_flow(self):
        for code in (
            [0x75, 0xFE, 0xC3],  # Cycle
            [0x74, 0x7F, 0xC3],  # External branch
            [0x74, 1, 0x33, 0xC0, 0xC3],  # Interior target
            [0xC3, 0xC3],  # Dead return
            [0x33, 0xC0],  # Fall-through
            [0xB8, 1, 0, 0],  # Short immediate
            [0x8B, 5, 0, 0, 0, 0, 0xC3],  # RIP-relative storage
            [0xFF, 0xD0, 0xC3],  # Indirect call
            [0xE8, 0, 0, 0, 0, 0xC3],  # Direct call
        ):
            with self.subTest(code=code), self.assertRaises(GateError):
                gate.check_activation_flow(bytes(code))


if __name__ == "__main__":
    unittest.main()
