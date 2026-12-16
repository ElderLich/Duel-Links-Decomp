"""Synthetic PE and COFF fixtures for the position-table diagnostic."""
import struct
import unittest
from unittest.mock import patch

from build_and_match import GateError, Image, sha, recipe_policy
import build_and_match as gate
import integrate
import probe_positions as probe
from test_build_and_match import pe


def example(value=91, adjust=None):
    # Synthetic register-only equality predicate, independent test constants.
    out = bytearray([0x33, 0xC0])
    if adjust is not None:
        out.extend([0x8D, 0x4A, adjust])
    out.extend([0x83, 0xFA if adjust is None else 0xF9, value, 0x0F, 0x94, 0xC0, 0xC3])
    return bytes(out)


def image(original=False, code=None):
    raw = bytearray(pe())
    code = code or example()
    if original:
        raw[0x20F:0x220] = bytes([0xCC]) * 17
        raw[0x210:0x210 + len(code)] = code
        struct.pack_into("<II", raw, 0x98 + 112 + 5 * 8, 0x2000, 12)
        struct.pack_into("<IIHH", raw, 0x400, 0x2000, 12, 0xA100, 0)
        struct.pack_into("<Q", raw, 0x500, 0x180001010)
    else:
        raw[0x200:0x200 + len(code)] = code
        struct.pack_into("<I", raw, 0x188 + 8, len(code))
    return raw


def compiler_object(code=None):
    sections = [
        (b".drectve", b"/EXPORT:leaf", 0x100A00),
        (b".debug$S", bytes(4), 0x42100040),
        (b".text$mn", code or example(), 0x60501020),
        (b".chks64", bytes(32), 0xA00),
    ]
    content = bytearray(20 + 40 * len(sections))
    symbols = bytearray()
    for i, (name, data, flags) in enumerate(sections):
        struct.pack_into("<8sIIIIIIHHI", content, 20 + 40 * i, name, 0, 0, len(data),
                         len(content), 0, 0, 0, 0, flags)
        content.extend(data)
        symbols.extend(struct.pack("<8sIhHBB", name, 0, i + 1, 0, 3, 1))
        symbols.extend(struct.pack("<IHHIhBBH", len(data), 0, 0, 0, 0, int(i == 2), 0, 0))
    symbols.extend(struct.pack("<8sIhHBB", b"leaf", 0, 3, 32, 2, 0))
    struct.pack_into("<HHIIIHH", content, 0, 0x8664, 4, 0, len(content), len(symbols) // 18, 0, 0)
    return content + symbols + struct.pack("<I", 4)


class PositionProbeTests(unittest.TestCase):
    def setUp(self):
        self.target = image(True)
        self.linked = image()
        self.obj = compiler_object()
        settings = patch.multiple(
            gate, ACTIVATION_BYTES=len(self.target), ACTIVATION_SHA256=sha(self.target),
            POSITIONS={"leaf": (0, 0x1010, 9)}, POSITION_TABLE=0x2100, POSITION_COUNT=1)
        settings.start()
        self.addCleanup(settings.stop)

    def verify(self):
        return probe.inspect(bytes(self.target), bytes(self.linked), bytes(self.obj))

    def test_complete_comparison(self):
        self.assertEqual(self.verify(), {"leaf": {"size": 9, "sha256": sha(example())}})
        originals = gate.position_originals(Image(self.target))
        row, = gate.compare_positions(originals, Image(self.linked), self.obj)
        self.assertEqual(row["original"]["entryAnchor"], "pe-position-table")
        self.assertEqual(row["rebuilt"]["entryAnchor"], "pe-export")
        self.assertEqual(row["original"]["boundary"], gate.POSITION_POLICY)
        self.assertEqual(row["rebuilt"]["boundary"], gate.POSITION_POLICY)

    def test_signed_unsigned_and_index_variants(self):
        for condition in (0x94, 0x96, 0x9E):
            for adjustment in (None, 31):
                code = bytearray(example(adjust=adjustment))
                code[-3] = condition
                gate.check_position_flow(code)

    def test_input_identity(self):
        self.target[0x214] ^= 1
        with self.assertRaisesRegex(GateError, "identity"):
            self.verify()

    def test_wrong_table_index_reference_or_width(self):
        for index, value in ((0x408, 0), (0x408, 0x3100), (0x408, 0xA108), (0x40A, 0xA100),
                             (0x40A, 0xA108), (0x40A, 0xA0F8), (0x500, 0x1000), (0x500, 0x1011)):
            raw = self.target.copy()
            struct.pack_into("<H", raw, index, value)
            with self.subTest(index=index, value=value), self.assertRaises(GateError):
                gate.position_entries(Image(raw))

    def test_alias_or_interior_reference_outside_table(self):
        for delta in (0, 1, 8, 15):
            raw = self.target.copy()
            struct.pack_into("<H", raw, 0x40A, 0xA120)
            struct.pack_into("<Q", raw, 0x520, 0x180001010 + delta)
            with self.subTest(delta=delta), self.assertRaisesRegex(GateError, "aliased"):
                gate.position_entries(Image(raw))

    def test_wrong_instruction_or_truncation(self):
        for original in (example(), example(adjust=35)):
            for offset in range(len(original)):
                if offset in ([4] if len(original) == 9 else [4, 7]):
                    continue
                code = bytearray(original)
                code[offset] = 0xE8  # direct call opcode in place of a required token
                with self.subTest(offset=offset), self.assertRaises(GateError):
                    gate.check_position_flow(code)
            with self.assertRaises(GateError):
                gate.check_position_flow(original[:-1])

    def test_middle_entry_partial_slot_or_oversized_body(self):
        for delta, size in ((1, 9), (0, 8), (0, 12)):
            im = Image(self.target)
            with self.subTest(delta=delta, size=size), self.assertRaises(GateError):
                gate.read_position_slot(im, im.base + 0x1010 + delta, size, original=True)

    def test_slot_padding_export_unwind_and_relocations(self):
        for offset in (0x20F, 0x219, 0x21F):
            raw = self.target.copy()
            raw[offset] = 0
            im = Image(raw)
            with self.subTest(offset=offset), self.assertRaises(GateError):
                gate.read_position_slot(im, im.base + 0x1010, 9, original=True)
        for attr in ("unwind", "relocations", "exports"):
            im = Image(self.target)
            start = im.base + 0x1010
            if attr == "unwind":
                im.unwind[start - 1] = 2
            elif attr == "relocations":
                im.relocations.append((start + 9, 8))
            else:
                im.exports["extra"] = start + 1
            with self.subTest(attr=attr), self.assertRaises(GateError):
                gate.read_position_slot(im, start, 9, original=True)

    def test_real_byte_mismatch(self):
        self.linked = image(code=example(92))
        self.obj = compiler_object(example(92))
        originals = gate.position_originals(Image(self.target))
        row, = gate.compare_positions(originals, Image(self.linked), self.obj)
        self.assertEqual((row["status"], row["firstDifferentByte"]), ("mismatch", 4))
        with self.assertRaisesRegex(GateError, "byte 4"):
            self.verify()

    def test_stale_object(self):
        self.obj = compiler_object(example(90))
        with self.assertRaisesRegex(GateError, "Object and linked"):
            self.verify()

    def test_linked_tail_or_metadata(self):
        struct.pack_into("<I", self.linked, 0x188 + 8, 10)
        with self.assertRaisesRegex(GateError, "extent"):
            self.verify()
        self.linked = image()
        struct.pack_into("<II", self.linked, 0x98 + 112 + 5 * 8, 0x2000, 12)
        struct.pack_into("<IIHH", self.linked, 0x400, 0x1000, 12, 0xA001, 0)
        with self.assertRaisesRegex(GateError, "metadata"):
            self.verify()

    def test_unexpected_entry_or_directory(self):
        for field in (16, 112 + 8 * 9, 112 + 8 * 10):
            self.linked = image()
            struct.pack_into("<I", self.linked, 0x98 + field, 0x1000)
            with self.subTest(field=field), self.assertRaises(GateError):
                self.verify()

    def test_invalid_coff_metadata_or_function(self):
        symbols, = struct.unpack_from("<I", self.obj, 8)
        for offset in (0, 2, 8, 12, 16, 20, 100, 116, 120, 124, 132, 136, 180,
                       symbols + 2 * 36 + 18, symbols + 144, symbols + 152,
                       symbols + 156, symbols + 158, symbols + 160, symbols + 161, len(self.obj) - 1):
            raw = self.obj.copy()
            raw[offset] ^= 1
            with self.subTest(offset=offset), self.assertRaises(GateError):
                gate.read_position_object(raw)


class PositionScopeTests(unittest.TestCase):
    def setUp(self):
        self.template = "config/recipes/steam_27397970_positions.example.json"
        self.recipe = integrate.read(integrate.ROOT / self.template)

    def test_only_complete_reviewed_manifest(self):
        self.assertEqual(len(gate.POSITIONS), 3)
        self.assertEqual(sum(row[2] for row in gate.POSITIONS.values()), 30)
        self.assertEqual(recipe_policy(self.recipe), gate.POSITION_POLICY)
        functions = self.recipe["functions"]
        for change in (
            {"target": "steam-current"}, {"inputs": []}, {"inputs": ["Source/other.cpp"]},
            {"functions": functions[:2]}, {"functions": [functions[0]] * 3},
            {"functions": functions[::-1]}, {"functions": functions + gate.activation_manifest()},
        ):
            with self.subTest(change=change), self.assertRaises(GateError):
                recipe_policy({**self.recipe, **change})

    def test_wrong_range_or_unreviewed_spec(self):
        for side, field, value in (
            ("original", "rva", "0x2a8211"), ("original", "size", 8), ("original", "size", 9.0),
            ("original", "boundary", gate.ACTIVATION_POLICY), ("original", "ignore", True),
            ("rebuilt", "export", "alias"), ("rebuilt", "boundary", "leaf-return-u32"),
        ):
            manifest = gate.position_manifest()
            manifest[0][side][field] = value
            with self.subTest(side=side, field=field), self.assertRaises(GateError):
                recipe_policy({**self.recipe, "functions": manifest})
        with self.assertRaises(GateError):
            Image(pe()).function(gate.position_manifest()[0]["original"])

    def test_scope_and_template_are_inseparable(self):
        targets = integrate.read(integrate.ROOT / "config/targets.json")["targets"]
        units = [dict(name=f["name"], original_rva=f["original"]["rva"], body_bytes=f["original"]["size"],
                      target=self.recipe["target"], boundary=gate.POSITION_POLICY, source=gate.POSITION_SOURCE,
                      recipe="positions.local.json", recipe_template=self.template)
                 for f in gate.position_manifest()]
        integrate.validate_callbacks(integrate.ROOT, units, targets)
        for change in (
            {"source": "Source/another.cpp"}, {"recipe": "other.local.json"}, {"boundary": integrate.LEAF},
            {"body_bytes": 8}, {"target": "steam-current"}, {"name": units[1]["name"]},
        ):
            with self.subTest(change=change), self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, [dict(units[0], **change), *units[1:]], targets)
        for invalid in (units[:-1], [*units, units[0]], [*units, dict(units[0], boundary=integrate.LEAF)]):
            with self.assertRaises(integrate.IntegrationError):
                integrate.validate_callbacks(integrate.ROOT, invalid, targets)


if __name__ == "__main__":
    unittest.main()
