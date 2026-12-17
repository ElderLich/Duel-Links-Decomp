"""Synthetic tests for selector transfer with no game images or native libraries."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[3]))
from Decomp.Tools.Native import cn_layouts as layouts


def stream(ops):
    return [(4 * i, 4, op, args) for i, (op, args) in enumerate(ops)]


class PartitionTests(unittest.TestCase):
    @staticmethod
    def allocation():
        ops = [("test", "rcx, rcx"), ("jne", "0x10"), ("mov", "eax, 104"),
               ("ret", ""), ("lea", "rax, [rcx + 8]")]
        for i in range(13):
            if i > 1:
                ops.append(("add", "rax, 8"))
            disp = 512 + 8 * i - 4 * (len(ops) + 1)
            src = "rcx" if i == 0 else "rax"
            ops.append(("mov", f"qword ptr [rip + {disp}], {src}"))
        return stream(ops + [("xor", "eax, eax"), ("ret", "")])

    def test_cn_copy_requires_final_extension_after_scalars(self):
        got = {4096 + i * 8: i for i in range(1, 15)}
        sizes = dict.fromkeys(got.values(), 8)
        ops = []
        order = list(range(2, 14)) + [1, 14]
        for selector in order:
            if selector == 14:
                ops.extend([("mov", "w2, #4"), ("bl", "#0x500")])
            ops.extend([
                ("adrp", "x3, #0x1000"), ("ldr", f"x3, [x3, #{8 * selector}]"),
                ("mov", "w2, #8"), ("ldr", "x1, [x3]"), ("bl", "#0x500"),
            ])
        self.assertEqual(list(layouts.cn_copies(stream(ops), got, sizes)), order)
        with self.assertRaises(ValueError):
            layouts.cn_copies(stream(ops[:-5]), got, sizes)

    def test_partition_has_independent_last_size(self):
        slots, sizes = layouts.allocation(self.allocation())
        self.assertEqual(list(slots.values()), list(range(512, 616, 8)))
        self.assertEqual(sizes, {i: 8 for i in range(2, 15)})

    def test_colliding_slots_and_bad_total_fail(self):
        for i, args in [(6, "qword ptr [rip + 484], rax"), (2, "eax, 96")]:
            seq = self.allocation()
            seq[i] = (*seq[i][:3], args)
            with self.assertRaises(ValueError):
                layouts.allocation(seq)

    def test_copy_order_disambiguates_equal_sizes(self):
        slots = {i: 1024 + i * 8 for i in range(2, 15)}
        sizes = dict.fromkeys(slots, 8)
        ops = []
        for sel in slots:
            if sel == 14:
                ops.extend([("lea", "rcx, [rip + 400]"), ("lea", "r9, [rip + 452]")])
            disp = slots[sel] - 4 * (len(ops) + 1)
            ops.append(("mov", f"rcx, qword ptr [rip + {disp}]"))
            ops.append(("lea", ("rdx" if sel == 14 else "r9") + ", [rcx + 0x8]"))
        layouts.check_copies(stream(ops), slots, sizes, False)
        self.assertEqual(sizes[1], 56)
        slots[4], slots[5] = slots[5], slots[4]
        with self.assertRaises(ValueError):
            layouts.check_copies(stream(ops), slots, sizes, False)


class FieldTests(unittest.TestCase):
    def fields(self, *ops):
        return list(layouts.steam_fields(stream(ops), {1: 1024, 2: 128}, {1: 16, 2: 64}))

    def test_lost_pointer_and_unreachable_code(self):
        ptr = ("mov", "rax, qword ptr [rip + 124]")
        read = ("mov", "edx, dword ptr [rax + 8]")
        for barrier in (("call", "0x80"), ("je", "0x8"), ("xor", "eax, eax"), ("mov", "al, 1")):
            self.assertFalse(self.fields(ptr, barrier, read))
        seq = stream([ptr, ("jmp", "r9"), read])
        self.assertEqual(layouts.reachable(seq), seq[:2])

    def test_indexed_and_out_of_bounds(self):
        ops = [("mov", "rax, qword ptr [rip + 124]"), ("mov", "rcx, rax"),
               ("movzx", "edx, word ptr [rcx + r8*2 + 4]"), ("inc", "dword ptr [rax + 62]")]
        self.assertEqual(self.fields(*ops), [(8, 2, 4, 16, "read", 1, 0)])

    def test_static_only_inside_measured_range(self):
        self.assertEqual(self.fields(("mov", "dword ptr [rip + 1024], ecx")),
                         [(0, 1, 4, 32, "write", 0, 0)])
        self.assertFalse(self.fields(("mov", "dword ptr [rip + 1036], ecx")))

    def test_shifted_immediate_and_symbolic_index(self):
        self.assertEqual(layouts.normalize_offset(5, "(#3@0x40 lsl #12)"), (12293, 0))
        self.assertEqual(layouts.normalize_offset(5, "(x3@0x40 lsl #12)"), (5, 1))


class TransferTests(unittest.TestCase):
    def test_shift_mask_and_unrelated_followup(self):
        arm = stream([("ubfx", "w0, w8, #3, #4")])
        steam = stream([("shr", "eax, 3"), ("and", "eax, 0xf")])
        self.assertEqual(layouts.item_slice(arm, True), (3, 15))
        self.assertEqual(layouts.item_slice(steam, False), (3, 15))
        self.assertIsNone(layouts.item_slice(steam + stream([("xor", "eax, eax")]), False))

    def test_collision_on_either_side_fails(self):
        left = {4: "a", 8: "a", 12: "b", 16: "c", 24: None}
        right = {28: "a", 32: "b", 36: "b", 40: "c", 44: None}
        self.assertEqual(list(layouts.paired_keys(left, right)), [(16, 40, "c")])

    def test_shared_export_does_not_transfer_cn_only_skill_fields(self):
        class Image:
            base = 0
            exports = {"Shared": 32, "Regional": 36}
        a = (1, 4, 32, "read", 0)
        b = (1, 8, 32, "read", 0)
        steam = {32: {a}, 36: set()}
        cn = {32: {a, b}, 36: {b}}
        rows = layouts.shared_exports(Image, Image, None, {}, steam, cn)
        self.assertEqual([(r["export"], r["offset"]) for r in rows], [("Shared", 4)])


if __name__ == "__main__":
    unittest.main()
