"""Synthetic fixtures, no target binaries or native tools required."""
import struct
import unittest

import build_and_match as rule

GateError = rule.GateError


def unwind():
    # Version 1, two UWOP_SAVE_NONVOL operations.
    return struct.pack("<4BBBHBBH", 1, 10, 4, 0, 10, (7 << 4) + 4, 2, 5, (3 << 4) + 4, 1)


def object_fixture():
    names = list(rule.CARD_SEARCHES)
    sizes = [rule.CARD_SEARCHES[n][1] for n in names]
    sections = [(b".drectve", b" ".join(b"/EXPORT:"+n.encode() for n in names), 0x100A00),
                (b".debug$S", b"debug", 0x42100040)]
    sections += [(b".text$mn", bytes(size), 0x60501020) for size in sizes]
    for size in sizes:
        sections += [(b".xdata", unwind(), 0x40301040),
                     (b".pdata", struct.pack("<III", 0, size, 0), 0x40301040)]
    sections += [(b".chks64", b"synthetic", 0xA00)]
    syms = []
    strings = bytearray()

    def symbol(name, section, kind, storage, aux=0):
        i = len(syms)
        if len(name) > 8:
            at = len(strings) + 4
            strings.extend(name + b"\0")
            name = struct.pack("<II", 0, at)
        syms.append(struct.pack("<8sIhHBB", name, 0, section, kind, storage, aux))
        return i

    for j, (name, data, _) in enumerate(sections, 1):
        symbol(name, j, 0, 3, 1)
        assoc = name in {b".pdata", b".xdata"}
        syms.append(struct.pack("<IHHIhBBH", len(data), 3 if name == b".pdata" else 0,
                                0, 0, ((j-5)//2 + 3) if assoc else 0,
                                5 if assoc else int(name == b".text$mn"), 0, 0))
    fixes = {}
    for j, name in enumerate(names):
        symbol(name.encode(), j+3, 32, 2)
        start = symbol(b"$LN1", j+3, 0, 6)
        info = symbol(b"$unwind$"+name.encode(), 5+j*2, 0, 3)
        p = 6+j*2
        symbol(b"$pdata$"+name.encode(), p, 0, 3)
        fixes[p] = b"".join(struct.pack("<IIH", offset, idx, 3)
                             for offset, idx in ((0, start), (4, start), (8, info)))
    cursor = 20 + len(sections)*40
    table = bytearray()
    regions = bytearray()
    for j, (name, data, flags) in enumerate(sections, 1):
        pos = cursor + len(regions)
        regions.extend(data)
        table.extend(struct.pack("<8sIIIIIIHHI", name, 0, 0, len(data), pos,
                                 pos+len(data) if j in fixes else 0, 0, 3 if j in fixes else 0, 0, flags))
        regions.extend(fixes.get(j, b""))
    header = struct.pack("<HHIIIHH", 0x8664, len(sections), 0, cursor + len(regions), len(syms), 0, 0)
    return bytearray(header + table + regions + b"".join(syms) + struct.pack("<I", len(strings)+4) + strings)


class CardSearchTests(unittest.TestCase):
    def test_strict_manifest(self):
        manifest = rule.card_search_manifest()
        self.assertEqual([u["name"] for u in manifest], ["containsCardId", "findCardRecord"])
        self.assertEqual([u["original"]["size"] for u in manifest], [95, 107])
        self.assertEqual([u["original"]["rva"] for u in manifest], ["0x22d7e0", "0x22d840"])

    def test_unwind_requires_both_saves_and_no_handler(self):
        info = unwind()
        rule.card_search_check_unwind(info)
        for i in range(len(info)):
            with self.subTest(field=i), self.assertRaises(GateError):
                rule.card_search_check_unwind(info[:i]+bytes([info[i]^8])+info[i+1:])

    def test_truncated_object(self):
        raw = object_fixture()
        for size in (0, 18, len(raw)-1):
            with self.assertRaises(GateError):
                rule.card_search_read_object(raw[:size])

    def test_code_fixup_rejected(self):
        raw = object_fixture()
        self.assertEqual(set(rule.card_search_read_object(raw)), set(rule.CARD_SEARCHES))
        struct.pack_into("<H", raw, 20+40*2+32, 1)
        with self.assertRaises(GateError):
            rule.card_search_read_object(raw)

    def test_runtime_field_wrong_target_or_relocation_kind(self):
        for j in (0, 1):
            for i in range(3):
                for field in (0, 4, 8):
                    raw = object_fixture()
                    at, = struct.unpack_from("<I", raw, 20+40*(5+2*j)+24)
                    raw[at+i*10+field] ^= 1
                    with self.subTest(record=j, index=i, field=field), self.assertRaises(GateError):
                        rule.card_search_read_object(raw)

    def test_bad_auxiliary_parent_or_unwind_or_length(self):
        for j in (0, 1):
            raw = object_fixture()
            syms, = struct.unpack_from("<I", raw, 8)
            start, = struct.unpack_from("<I", raw, 20+40*(4+j*2)+20)
            pdata, = struct.unpack_from("<I", raw, 20+40*(5+j*2)+20)
            for pos in (syms+(9+j*4)*18+12, start+1, pdata+4):
                bad = raw[:]
                bad[pos] ^= 1
                with self.assertRaises(GateError):
                    rule.card_search_read_object(bad)

    def test_equal_nonmatching_streams_are_insufficient(self):
        raw = object_fixture()
        for name, code in rule.card_search_read_object(raw).items():
            with self.assertRaises(GateError):
                rule.card_search_check_flow(name, code)

    def test_internal_control_flow_is_required(self):
        for name, (_, size) in rule.CARD_SEARCHES.items():
            body = bytearray(size)
            test, repeat = (27, 67) if size == 95 else (23, 72)
            body[test:test+2] = struct.pack("<Bb", 0x7E, repeat-test)
            body[repeat:repeat+2] = struct.pack("<Bb", 0x7C, 30-repeat)
            body[-1] = 0xC3
            with self.assertRaisesRegex(GateError, "instruction"):
                rule.card_search_check_flow(name, body)
            for i in (test+1, repeat+1, size-1):
                bad = body[:]
                bad[i] ^= 1
                with self.assertRaisesRegex(GateError, "destination|edge|return"):
                    rule.card_search_check_flow(name, bad)


if __name__ == "__main__":
    unittest.main()
