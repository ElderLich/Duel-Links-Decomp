"""Synthetic fixtures only. No compiler or game installation required."""
import struct
import unittest

from build_and_match import GateError, Image
from probe_empty_export import inspect_empty_export
from test_build_and_match import elf, pe


def fixture(relocation=None):
    raw = bytearray(pe(relocation=relocation))
    raw[0x200:0x210] = b"\xc2\0\0" + b"\xcc" * 13
    return raw


def inspect(raw):
    return inspect_empty_export(Image(bytes(raw)), "leaf")


class EmptyExportTests(unittest.TestCase):
    def test_isolated_export_with_padding(self):
        row = inspect(fixture())
        self.assertEqual((row["rva"], row["size"]), ("0x1000", 3))
        self.assertNotIn("hex", row)
        with self.assertRaises(GateError):
            Image(bytes(fixture())).function({"export": "leaf", "boundary": "leaf-return-u32"})

    def test_cannot_swap_architecture_or_name(self):
        with self.assertRaises(GateError):
            inspect(elf())
        with self.assertRaises(GateError):
            inspect_empty_export(Image(bytes(fixture())), "other")

    def test_middle_or_truncated_slot(self):
        for start, size in ((0x1001, 0x200), (0x1000, 2), (0x1000, 15), (0x1010, 0x200)):
            raw = fixture()
            struct.pack_into("<I", raw, 0x470, start)
            struct.pack_into("<I", raw, 0x188 + 8, size)
            raw[0x210:0x220] = raw[0x200:0x210]
            with self.subTest(start=start, size=size), self.assertRaises(GateError):
                inspect(raw)

    def test_nonzero_adjustment_different_instruction_and_padding(self):
        for index in range(16):
            raw = fixture()
            raw[0x200 + index] ^= 1
            with self.subTest(index=index), self.assertRaises(GateError):
                inspect(raw)

    def test_relocations(self):
        for kind in (7, 10):
            with self.subTest(kind=kind), self.assertRaisesRegex(GateError, "relocation"):
                inspect(fixture(relocation=kind))

    def test_unwind_overlaps(self):
        for start, end in ((0x0ff0, 0x1001), (0x1000, 0x1003), (0x1002, 0x1010)):
            raw = fixture()
            struct.pack_into("<II", raw, 0x98 + 112 + 3 * 8, 0x2000, 12)
            struct.pack_into("<III", raw, 0x400, start, end, 0)
            with self.subTest(start=start), self.assertRaisesRegex(GateError, "Unwind"):
                inspect(raw)

    def test_alias_or_interior_export(self):
        for second in (0x1000, 0x1001, 0x1003):
            raw = fixture()
            struct.pack_into("<IIIII", raw, 0x440 + 20, 2, 2, 0x2070, 0x2078, 0x2080)
            struct.pack_into("<IIIIHH", raw, 0x470, 0x1000, second, 0x2090, 0x2095, 0, 1)
            raw[0x490:0x49b] = b"leaf\0other\0"
            with self.subTest(second=second), self.assertRaisesRegex(GateError, "Aliased"):
                inspect(raw)

    def test_anonymous_export(self):
        raw = fixture()
        struct.pack_into("<IIIII", raw, 0x440 + 20, 2, 1, 0x2070, 0x2078, 0x2080)
        struct.pack_into("<IIIH", raw, 0x470, 0x1000, 0x1002, 0x2090, 0)
        raw[0x490:0x495] = b"leaf\0"
        with self.assertRaisesRegex(GateError, "anonymous"):
            inspect(raw)

    def test_prior_leaf_requires_known_end_and_complete_padding(self):
        raw = fixture()
        struct.pack_into("<IIIII", raw, 0x440 + 20, 2, 2, 0x2070, 0x2078, 0x2080)
        struct.pack_into("<IIIIHH", raw, 0x470, 0x1010, 0x1000, 0x2090, 0x2095, 0, 1)
        raw[0x490:0x49b] = b"leaf\0other\0"
        raw[0x210:0x220] = raw[0x200:0x210]
        raw[0x200:0x206] = pe()[0x200:0x206]
        self.assertEqual(inspect(raw)["rva"], "0x1010")
        for index in (0, 5, 6, 15):
            changed = raw.copy()
            changed[0x200 + index] ^= 1
            with self.subTest(index=index), self.assertRaises(GateError):
                inspect(changed)


if __name__ == "__main__":
    unittest.main()
