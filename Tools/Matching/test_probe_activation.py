"""Synthetic activation fixtures. No game files or compiler required."""
import struct
import unittest
from unittest.mock import patch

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


class ActivationProbeTests(unittest.TestCase):
    def setUp(self):
        self.target = executable(True)
        self.linked = executable()
        self.obj = compiler_object()
        self.settings = patch.multiple(
            probe, TARGET=sha(self.target), TARGET_SIZE=len(self.target),
            CHECKS={"leaf": (33, 8, 0x1010, 6)}, PAIRS=0x2100, PAIR_COUNT=1)
        self.settings.start()
        self.addCleanup(self.settings.stop)

    def inspect(self):
        return probe.inspect(bytes(self.target), bytes(self.linked), bytes(self.obj))

    def test_exact_three_way_comparison(self):
        self.assertEqual(self.inspect(), {"leaf": {"size": 6, "sha256": sha(body())}})
        self.assertEqual(probe.CHECKS["leaf"][2], 0x1010)
        with self.assertRaises(GateError):
            Image(bytes(self.target)).function({"rva": 0x1010, "boundary": "leaf-return-u32"})

    def test_changed_original(self):
        self.target[0x211] ^= 1
        with self.assertRaisesRegex(GateError, "identity"):
            self.inspect()

    def test_wrong_table_field_cid_or_address(self):
        for pos in (0x500, 0x508, 0x509):
            raw = self.target.copy()
            raw[pos] ^= 1
            with self.subTest(pos=pos), self.assertRaisesRegex(GateError, "owner"):
                probe.callback_entries(Image(bytes(raw)))

    def test_missing_or_wrong_width_relocation(self):
        for kind in (0, 3):
            struct.pack_into("<H", self.target, 0x408, (kind << 12) | 0x108)
            with self.subTest(kind=kind), self.assertRaisesRegex(GateError, "DIR64"):
                probe.callback_entries(Image(bytes(self.target)))

    def test_interior_pair_reference(self):
        struct.pack_into("<Q", self.target, 0x510, 0x180001011)
        with self.assertRaisesRegex(GateError, "Interior"):
            probe.callback_entries(Image(bytes(self.target)))

    def test_partial_tail(self):
        im = Image(bytes(self.linked))
        im.sections[0]["file_size"] = 7
        with self.assertRaisesRegex(GateError, "Truncated slot"):
            probe.read_slot(im, im.base + 0x1000, 6, original=False)
        im.sections[0]["file_size"] = 6
        self.assertEqual(probe.read_slot(im, im.base + 0x1000, 6, original=False), body())

    def test_bad_prior_or_trailing_padding(self):
        for offset in (0x20F, 0x216, 0x21F):
            raw = self.target.copy()
            raw[offset] = 0
            im = Image(bytes(raw))
            with self.subTest(offset=offset), self.assertRaises(GateError):
                probe.read_slot(im, im.base + 0x1010, 6, original=True)

    def test_truncation_or_middle_entry(self):
        im = Image(bytes(self.linked))
        for start, length in ((0x1000, 5), (0x1001, 5), (0x1000, 7)):
            with self.subTest(start=start, length=length), self.assertRaises(GateError):
                probe.read_slot(im, im.base + start, length, original=False)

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
                probe.read_slot(im, im.base + 0x1000, 6, original=False)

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
                probe.read_object(bytes(raw))

    def test_code_fixup(self):
        struct.pack_into("<II", self.linked, 0x98 + 112 + 5 * 8, 0x2000, 12)
        struct.pack_into("<IIHH", self.linked, 0x400, 0x1000, 12, 0xA001, 0)
        with self.assertRaisesRegex(GateError, "Relocation overlap"):
            self.inspect()

    def test_internal_split(self):
        probe.check_flow(bytes([0x74, 1, 0xC3, 0xC3]))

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
                probe.check_flow(bytes(code))


if __name__ == "__main__":
    unittest.main()
