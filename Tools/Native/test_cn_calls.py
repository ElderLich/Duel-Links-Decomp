"""Synthetic tests for the static bridge. No private inputs or native dependencies."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[3]))
from Decomp.Tools.Native import cn_calls as bridge


class TailTests(unittest.TestCase):
    def setUp(self):
        self.x = [(100, 5, "jmp", "0x200")]
        self.y = [(220, 4, "b", "#0x500")]

    def test_exact_tail(self):
        self.assertEqual(bridge.export_tail(self.x, self.y), (0x200, 0x500, None))
        self.assertIsNone(bridge.export_tail(self.x, [(220, 4, "bl", "#0x500")]))
        self.assertIsNone(bridge.export_tail([(100, 2, "jmp", "rax")], self.y))
        self.assertIsNone(bridge.export_tail([(98, 2, "nop", "")] + self.x, self.y))

    def test_adapters_require_same_slot_and_value(self):
        x = [(95, 5, "mov", "edx, 0x1234")] + self.x
        y = [(216, 4, "mov", "w1, #0x1234")] + self.y
        self.assertEqual(bridge.export_tail(x, y), (0x200, 0x500, "arg2=4660"))
        for bad in ("w0, #0x1234", "w1, #0x1235"):
            self.assertIsNone(bridge.export_tail(x, [(216, 4, "mov", bad)] + self.y))
        x = [(98, 2, "xor", "edx, edx")] + self.x
        y = [(216, 4, "mov", "w1, wzr")] + self.y
        self.assertEqual(bridge.export_tail(x, y)[2], "arg2=0")
        self.assertIsNone(bridge.export_tail(x, [(216, 4, "mov", "w2, wzr")] + self.y))

    def test_two_argument_adapter(self):
        x = [(91, 3, "xor", "r9d, r9d"), (94, 6, "mov", "r8d, 1")] + self.x
        y = [(212, 4, "mov", "w2, #1"), (216, 4, "mov", "x3, xzr")] + self.y
        self.assertEqual(bridge.export_tail(x, y)[2], "arg3=1,arg4=0")
        self.assertIsNone(bridge.export_tail(x, y[1::-1] + self.y))


class AnchorTests(unittest.TestCase):
    def test_consistent_repeat_and_conflicting_reuse(self):
        pairs = {(1, 2): [3, 5], (3, 4): [6], (3, 6): [7], (5, 6): [8]}
        self.assertEqual(bridge.reciprocal(pairs), {(1, 2): [3, 5]})

    def test_repeated_windows_are_ambiguous(self):
        x = {"shared": [(1, 2)], "ambiguous": [(3, 4), (5, 6)], "one-sided": [(7, 8)]}
        y = {"shared": [(11, 12)], "ambiguous": [(13, 14)]}
        self.assertEqual(bridge.common_windows(x, y), {(1, 11): [(2, 12)]})

    def test_signed_branch_and_non_branch(self):
        self.assertEqual(bridge.branch_target((5 << 26) | 2, 20), 28)
        self.assertEqual(bridge.branch_target((37 << 26) | ((1 << 26) - 2), 20), 12)
        self.assertIsNone(bridge.branch_target(0, 20))

    def test_skip_partial_chunks(self):
        class Image:
            base = 0
            data = bytes(16)

            def file_offset(self, address):
                return address

        class Decoder:
            def disasm_lite(self, data, start):
                return [(start, 3, "call", "0x8")]

        graph, dropped = bridge.steam_edges({0: [(0, 4)], 8: [(8, 3)]}, Image(), Decoder())
        self.assertEqual(dropped, 1)
        self.assertFalse(graph)


class GraphTests(unittest.TestCase):
    def setUp(self):
        self.anchors = {1: 11, 2: 12, 3: 13}
        self.x = {1: [(1, "call", 7), (2, "call", 7)], 2: [(3, "address", 7)]}
        self.y = {11: [(4, "call", 17)], 12: [(5, "address", 17)]}

    def pairs(self):
        return list(bridge.graph_pairs(self.anchors, self.x, self.y))

    def test_two_distinct_owners(self):
        ((a, b), row), = self.pairs()
        self.assertEqual((a, b), (7, 17))
        self.assertEqual((row["commonOwners"], row["dice"]), (2, 1.0))
        del self.y[12]
        self.assertFalse(self.pairs())

    def test_address_never_compared_to_call(self):
        self.y[12] = [(5, "call", 17)]
        self.assertFalse(self.pairs())

    def test_tied_destination_or_occupied_endpoint_is_rejected(self):
        self.y[11].append((6, "call", 18))
        self.y[12].append((7, "address", 18))
        self.assertFalse(self.pairs())
        self.y[12].pop()
        self.assertEqual(self.pairs()[0][1]["runner"], 0.666667)
        self.anchors[7] = 18
        self.assertFalse(self.pairs())


if __name__ == "__main__":
    unittest.main()
