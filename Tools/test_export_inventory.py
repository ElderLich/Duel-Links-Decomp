from types import SimpleNamespace
import hashlib
import unittest

from measure_inventory import measure


class InventoryTests(unittest.TestCase):
    def setUp(self):
        self.image = SimpleNamespace(base=0, sections=[dict(va=10, file_size=50, exec=True)],
                                     offset=lambda start, size, executable: start,
                                     span=lambda offset, n: b"x" * n)
        self.unit = dict(name="test", original_rva="0xa", body_bytes=3,
                         body_sha256=hashlib.sha256(b"xxx").hexdigest())

    def test_shared_tail_and_overlapping_chunks_are_counted_once(self):
        entries = [(10, [(10, 13)]), (15, [(15, 20), (35, 40)]),
                   (22, [(22, 24), (35, 40)]), (28, [(28, 37)])]
        result = measure(self.image, entries, [self.unit])
        self.assertEqual((4, 22, 50), (result["functions"], result["body_bytes"], result["executable_bytes"]))
        self.assertEqual(result, measure(self.image, reversed(entries), [self.unit]))

    def test_rejects_missing_entry_partial_body_and_bad_address(self):
        for entries in [[], [(10, [(11, 13)])], [(10, [(10, 12)])], [(10, [(10, 65)])],
                        [(10, [(10, 13)]), (10, [(10, 13)])]]:
            with self.subTest(entries=entries), self.assertRaises(ValueError):
                measure(self.image, entries, [self.unit])
        self.unit["body_sha256"] = "0" * 64
        with self.assertRaises(ValueError):
            measure(self.image, [(10, [(10, 13)])], [self.unit])
