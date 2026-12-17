"""Synthetic tests for name specialization, selector and incoming-edge validation."""

import struct
from types import SimpleNamespace
import unittest
from unittest.mock import patch

if __package__:
    from . import cn_predicates as predicates
else:
    import cn_predicates as predicates


def memory(base, offset=0, size=2, index=None, scale=1):
    return SimpleNamespace(type=3, mem=SimpleNamespace(base=base, index=index,
                                                       scale=scale, disp=offset), size=size)


def operand(value):
    if isinstance(value, int):
        return SimpleNamespace(type=2, imm=value)
    if isinstance(value, str):
        return SimpleNamespace(type=1, reg=value)
    return value


def sequence(*rows):
    """Test instructions have unit width and addresses equal to their positions."""
    return [SimpleNamespace(address=j, size=1, mnemonic=op, operands=list(map(operand, args)),
                            reg_name=lambda value: value)
            for j, (op, *args) in enumerate(rows)]


def example(index=19):
    return sequence(
        ("mov", "rdx", memory("rip", 999, 8)),
        ("movsx", "r9d", memory("rdx")),
        ("cmp", "r9d", index), ("jg", 6), ("xor", "eax", "eax"), ("ret",),
        ("movsx", "r8d", memory("rdx", 4*index+6)),
        ("test", "r8d", "r8d"), ("je", 4),
        ("movsx", "eax", memory("rdx", 4*index+4)),
        ("lea", "eax", memory("rax", index="r9", scale=2)),
        ("add", "eax", 2), ("cdqe",),
        ("lea", "rdx", memory("rdx", index="rax", scale=2)), ("jmp", 900))


class NamePredicateTests(unittest.TestCase):
    def test_kind_mask_signed_threshold_and_field(self):
        data = bytearray(predicates.KIND_COUNT*12)
        struct.pack_into("<hhh", data, 0, 6, 8, 0)
        struct.pack_into("<hhh", data, 12, 5, -1, 0)
        struct.pack_into("<hhh", data, 24, 5, 6, 0)
        self.assertEqual(predicates.kind_mask(data, 2, "setge", 6), {0, 2})
        self.assertEqual(predicates.kind_mask(data, 2, "setg", 6), {0})
        self.assertEqual(predicates.kind_mask(data, 2, "sete", 6), {2})
        self.assertEqual(predicates.kind_mask(data, 0, "sete", 5), {1, 2})
        with self.assertRaises(ValueError):
            predicates.kind_mask(data[:-1], 0, "sete", 5)

    def test_literal_joins_table_and_search(self):
        self.assertEqual(predicates.fixed_shape(example(), 1000, 900, 20), 19)
        for table, search, limit in ((999, 900, 20), (1000, 901, 20), (1000, 900, 19)):
            with self.subTest(table=table, search=search, limit=limit), self.assertRaises(ValueError):
                predicates.fixed_shape(example(), table, search, limit)
        with self.assertRaises(ValueError):
            predicates.fixed_shape(example(0), 1000, 900, 20)

    def test_reject_partial_formula(self):
        for pos, bad in ((3, 5), (6, memory("rdx", 78)), (8, 3), (9, memory("rdx", 80, 4)),
                         (10, memory("rax", index="r9", scale=4)), (11, 3),
                         (13, memory("rdx", index="rcx", scale=2))):
            seq = example()
            seq[pos].operands[-1] = operand(bad)
            with self.subTest(position=pos), self.assertRaises(ValueError):
                predicates.fixed_shape(seq, 1000, 900, 20)

    def test_selector_uses_running_difference(self):
        seq = sequence(("sub", "ecx", 5), ("sub", "ecx", 4), ("jne", 5),
                       ("lea", "rax", memory("rip", 46)), ("ret",),
                       ("xor", "eax", "eax"), ("ret",))
        self.assertEqual(predicates.dispatch(seq, 9), 50)
        for key in (-1, 0, 4, 5, 10):
            self.assertEqual(predicates.dispatch(seq, key), 0)

    def test_selector_resolves_relocated_pointer(self):
        seq = sequence(("cmp", "w0", 3), ("b.ne", 5), ("adrp", "x0", 80),
                       ("ldr", "x0", memory("x0", 12)), ("ret",),
                       ("mov", "x0", "xzr"), ("ret",))
        self.assertEqual(predicates.dispatch(seq, 3, {92: 7}), 7)
        self.assertEqual(predicates.dispatch(seq, 2, {92: 7}), 0)
        with self.assertRaises(KeyError):
            predicates.dispatch(seq, 3, {})

    def test_untrusted_call_inside_an_operand_does_not_count(self):
        pe = SimpleNamespace(unwind={32: 6, 48: 4})
        md = SimpleNamespace(disasm_lite=lambda *_: [(32, 5, "call", ""), (37, 1, "ret", "")])
        bodies = {"target": predicates.Body(48, 4, "test")}
        sites = {48: [("call", 33)]}
        with patch.object(predicates, "code", return_value=b""), \
                patch.object(predicates, "edges", return_value=sites):
            self.assertEqual(predicates.witnesses(pe, md, bodies), {})
            sites[48].append(("call", 32))
            self.assertEqual(predicates.witnesses(pe, md, bodies), {"target": ("call", 32)})

    def test_overlapping_entry_rejected_even_with_relocation(self):
        pe = SimpleNamespace(unwind={32: 20})
        with patch.object(predicates, "code", return_value=b"\xcc"), \
                patch.object(predicates, "edges", return_value={48: [("relocation", 99)]}), \
                self.assertRaisesRegex(ValueError, "Embedded label"):
            predicates.witnesses(pe, None, {"target": predicates.Body(48, 4, "test")})


if __name__ == "__main__":
    unittest.main()
