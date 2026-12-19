"""The inspection report keeps both comparisons independent of enrollment."""
import unittest

from compare_bodies import compare


class RawComparisonTests(unittest.TestCase):
    def test_equal_spans(self):
        report = compare(b"abc", b"abc", b"abc")
        self.assertEqual(report["category"], "equal")
        self.assertEqual(report["object"], [])
        self.assertEqual(report["linked"], [])

    def test_linked_equality_does_not_hide_object_difference(self):
        report = compare(b"abcdef", b"axxxxf", b"abcdef", [1])
        self.assertEqual(report["category"], "references")
        self.assertEqual(report["object"], [1, 2, 3, 4])
        self.assertEqual(report["linked"], [])
        self.assertEqual(report["object_to_linked"], report["object"])

    def test_distinct_first_offsets_and_late_opcode(self):
        report = compare(b"abcdef", b"axcdef", b"abzdey", [1])
        self.assertEqual(report["object"], [1])
        self.assertEqual(report["linked"], [2, 5])
        self.assertEqual(report["first_outside_rel32"], 5)
        self.assertEqual(report["category"], "other")

    def test_full_suffix_in_both_directions(self):
        for lengths in [(7, 5, 6), (5, 7, 8), (6, 6, 5)]:
            report = compare(*(b"x" * n for n in lengths), rel32=[1])
            self.assertEqual(report["category"], "length")
            for n, field in zip(lengths[1:], ("object", "linked")):
                self.assertEqual(report[field], list(range(*sorted((lengths[0], n)))))

    def test_no_empty_spans_or_ambiguous_fields(self):
        for fields in [[-1], [3], [0, 3], [1, 1], [True]]:
            with self.assertRaises(ValueError):
                compare(b"abcdef", b"abcdef", b"abcdef", fields)
        for i in range(3):
            values = [b"a"] * 3
            values[i] = b""
            with self.assertRaises(ValueError):
                compare(*values)
