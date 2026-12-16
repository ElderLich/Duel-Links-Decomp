"""Synthetic fixtures for the public C++ review step."""
from contextlib import redirect_stdout
import io
from pathlib import Path
import tempfile
import unittest

import check_source as lint


class SourceLintTests(unittest.TestCase):
    def rules(self, text, path="Source/check.cpp"):
        return [(item.level, item.rule) for item in lint.lint_text(path, text)]

    def test_steering_controls(self):
        for text in (
            '#pragma optimize("", off)',
            "#  pragma /* comment */ intrinsic(abs)",
            "__pragma(function(memcpy))",
            '_Pragma("GCC optimize (\\"O3\\")")',
            "#pragma clang optimize on",
            "#pragma inline_depth(5)",
            "_ReadWriteBarrier();",
            "_ReadBarrier();",
            "_WriteBarrier();",
        ):
            with self.subTest(text=text):
                self.assertEqual(self.rules(text), [("block", "Q1")])

    def test_assembly(self):
        for text in ("asm {}", "__asm int 3", "__asm__(expr)", "_emit 0", "__declspec(naked) void f();"):
            with self.subTest(text=text):
                self.assertEqual(self.rules(text), [("block", "Q2")])

    def test_generated_tokens(self):
        for token in ("param_1", "iVar22", "pVar3", "uVar1", "undefined8", "undefined1",
                      "CONCAT44", "ZEXT28", "SUB84", "SEXT14", "local_10", "local_c",
                      "local_1c", "in_EAX", "unaff_R12", "extraout_XMM2"):
            with self.subTest(token=token):
                self.assertEqual(self.rules(token), [("block", "Q3")])

    def test_ordinary_names_and_pragmas(self):
        self.assertEqual(self.rules("""
#pragma once
#pragma pack(push, 8)
int local_face, in_out_count, volume, variable, undefinedValue;
int param_count, SUBTOTAL, CONCAT, asmText, iVariety, is_noinline_candidate;
#pragma pack(pop)
"""), [])

    def test_comments_and_literals_do_not_trigger_code_rules(self):
        self.assertEqual(self.rules(r'''
// _ReadWriteBarrier(); __asm and param_9
/* volatile
   #pragma optimize("", off)
*/
const char* comment = "/*";
const char* note = "escaped \" quote // undefined8";
const auto a = R"tag(
    // Q14: not a review note
    #pragma intrinsic(abs)
    iVar1, noinline, " #pragma function", _Pragma("optimize")
)tag";
const auto b = u8R"(foo " // asm )";
char c = '\'';
'''), [])

    def test_physical_line_after_splice_and_comments(self):
        text = "// continued \\\nasm\nint n = 1'000;\n\n__a\\\nsm int 3;\n"
        item, = lint.lint_text("include/script.hpp", text)
        self.assertEqual((item.rule, item.line), ("Q2", 5))
        item, = lint.lint_text("include/script.hpp", "\n\n  #prag\\\nma optimize\n")
        self.assertEqual((item.rule, item.line), ("Q1", 3))

    def test_private_paths_are_removed_from_diagnostics(self):
        for text in (
            r"// C:\Users\PrivatePerson\file.cpp",
            r'const char* path = "D:\\private\\file.cpp";',
            "#include <E:/project/internal.h>",
            "// /home/person/work/project.cpp",
            "// /Users/person/work/project.cpp",
            "// /mnt/d/project/file.cpp",
            r"// \\host\Users\person\file.cpp",
        ):
            with self.subTest(text=text):
                item, = lint.lint_text("Source/check.cpp", text)
                self.assertEqual((item.level, item.rule), ("block", "Q10"))
                self.assertNotIn("PrivatePerson", str(item))
        self.assertEqual(self.rules('// https://example.net/src/path\n#include "duel_exports.h"'), [])

    def test_review_only(self):
        for text, rule in (
            ("volatile int value;", "Q1"),
            ("__declspec(noinline) void f();", "Q1"),
            ("return *(int*)((char*)this + 0x48);", "Q4"),
            ("return *reinterpret_cast<int*>(data + 32);", "Q4"),
            ("struct PrivateType { int count; };", "Q5"),
            ("int FUN_1234abcd();", "Q9"),
            ("// Q14: Reason for the temporary.", "Q14"),
        ):
            with self.subTest(text=text):
                self.assertEqual(self.rules(text), [("review", rule)])
        self.assertEqual(self.rules("class Shared {};", "include/shared.h"), [])
        self.assertEqual(self.rules("struct Forward;"), [])

    def test_scan_scope_and_exit_code(self):
        with tempfile.TemporaryDirectory() as temp, redirect_stdout(io.StringIO()):
            root = Path(temp)
            (root / "Source/proposals").mkdir(parents=True)
            (root / "include").mkdir()
            (root / "fixtures").mkdir()
            (root / "fixtures/example.cpp").write_text("asm", encoding="utf-8")
            (root / "Source/proposals/helper.cpp").write_text("volatile int value;", encoding="utf-8")
            self.assertEqual(lint.main(root), 0)
            (root / "include/layout.hpp").write_text("undefined4 field;", encoding="utf-8-sig")
            (root / "Source/file.ASM").write_text("", encoding="utf-8")
            self.assertEqual(lint.main(root), 1)
            blocked = {item.path for item in lint.check(root) if item.level == "block"}
            self.assertEqual(blocked, {"Source/file.ASM", "include/layout.hpp"})


if __name__ == "__main__":
    unittest.main()
