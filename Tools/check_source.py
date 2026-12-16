"""Review native source for common reconstruction mistakes before refreshing.

Heuristic only. Full builds and human review still decide provenance, layout,
flag choices and eligibility. Rule numbers follow https://f4decomp.com/standards.
"""
from __future__ import annotations

from bisect import bisect_right
from pathlib import Path
import re
from typing import NamedTuple


ROOT = Path(__file__).resolve().parents[1]
STANDARDS_VERSION = 2
SUFFIXES = {".c", ".cc", ".cpp", ".cxx", ".h", ".hh", ".hpp", ".hxx", ".inc", ".inl"}
ASSEMBLY = {".asm", ".s", ".s64"}


class Finding(NamedTuple):
    level: str
    rule: str
    path: str
    line: int
    message: str


# Preserve token positions while excluding comments and C++ literals, including
# multi-line raw strings, escaped quotes and digit separators in integer literals.
TOKENS = re.compile(
    r'(?P<comment>//[^\n]*|/\*.*?(?:\*/|\Z))'
    r'|(?:u8|u|U|L)?R"(?P<delimiter>[^ ()\\\t\r\n]{0,16})\(.*?\)(?P=delimiter)"'
    r'|"(?:\\.|[^"\\\n])*"'
    r"|\b(?:0[xX][0-9a-fA-F']+|[0-9][0-9']*)[uUlL]*\b"
    r"|'(?:\\.|[^'\\\n])*'",
    re.DOTALL,
)
PRIVATE_PATH = re.compile(
    r"(?<![\w:])(?:[A-Za-z]:[\\/]+[\w.]|/(?:home|Users)/[\w.-]+/|/mnt/[A-Za-z]/[\w.]"
    r"|\\{2,4}[\w.-]+\\{1,2}(?:Users|[A-Za-z]\$)[\\/])", re.I)
STEERING = r"(?:(?:GCC|clang)\s+)?(?:optimize|intrinsic|function|auto_inline|inline_depth|inline_recursion)"
# Scan physical source too. Old preprocessors interpret trigraphs and splice
# lines before deciding whether text is part of a comment or literal.
TRIGRAPH = re.compile(r"\?\?[=/()'<>!-]")
CONTACT = re.compile(r"[\w.+-]+@[\w.-]+\.[A-Za-z]{2,}\b")
TOOL_CREDIT = re.compile(
    r"\b(?:ChatGPT|OpenAI Codex|GPT[- ]?\d+(?:\.\d+)?|Claude (?:Opus|Sonnet|Haiku)"
    r"|(?:generated|written|produced) by (?:Codex|Copilot|Claude|Gemini)"
    r"|(?:model|harness|pipeline)\s*[:=]\s*\S+)\b", re.I)
CODE_RULES = [
    ("block", "Q1", rf"\b__pragma\b(?!\s*\(\s*{STEERING}\b)",
     "Remove the inline pragma and document the intended declaration."),
    ("block", "Q11", r"(?im)^[ \t]*#\s*pragma\s+(?:warning\s*\(\s*(?:disable|suppress|push\s*,)|(?:clang|GCC)\s+diagnostic\s+ignored)",
     "Remove the diagnostic override and fix the warning."),
    ("block", "Q11", r"\b__pragma\s*\(\s*warning\s*\(\s*(?:disable|suppress|push\s*,)",
     "Remove the inline warning override."),
    ("block", "Q2", r"(?im)^[ \t]*#\s*(?:line\s+\d+|pragma\s+(?:comment\s*\(\s*linker|code_seg\b))",
     "Keep locations and section placement under the reviewed build recipe."),
    ("block", "Q3", r"\b(?:LOBYTE|HIBYTE|LOWORD|HIWORD|LODWORD|HIDWORD|BYTE[1-9]\d*|__PAIR(?:16|32|64)__|__CFADD__|__OFSUB__|__ROL[1248]__|__ROR[1248]__)\s*\(",
     "Use typed operations and check signedness against the callers."),
    ("block", "Q1", rf"(?im)(?:^[ \t]*#\s*pragma\s+|\b__pragma\s*\(\s*){STEERING}\b",
     "Remove the optimization or inlining pragma."),
    ("block", "Q1", r"\b_(?:ReadWrite|Read|Write)Barrier\b",
     "Remove the explicit compiler barrier."),
    ("block", "Q2", r"\b(?:asm|__asm|__asm__|_asm|_emit|__emit|__emitbyte|__emitword)\b"
     r"|\b__declspec\s*\(\s*naked\b", "Express the operation in C or C++."),
    ("block", "Q3", r"\b(?:undefined[1248]|(?:CONCAT|SUB|ZEXT|SEXT)[0-9]+|param_\d+|[uipcblsfd]Var\d+"
     r"|local_(?:[a-fA-F]|[0-9a-fA-F]*\d[0-9a-fA-F]*)"
     r"|(?:in|unaff|extraout)_(?:[RE](?:[ABCD]X|[SD]I|[BS]P|IP)|R(?:[89]|1[0-5])|XMM\d+))\b",
     "Replace decompiler tokens with named fields, types and operations."),
    ("review", "Q1", r"\b(?:volatile|__volatile__|noinline|__noinline__)\b",
     "Verify the original declaration and explain any optimization impact."),
    ("review", "Q4", r"(?:\*\s*\([^();]*\*+\s*\)|reinterpret_cast\s*<[^;>]*\*+\s*>)"
     r"\s*\([^;{}\n]*[+-]\s*(?:0[xX][0-9a-fA-F]+|\d+)\b",
     "Check this offset against the shared layout."),
    ("review", "Q5", r"\b(?:class|struct|union)\s+\w+\s*(?:final\s*)?(?::[^;{}]+)?\{",
     "Check for an existing shared definition or propose a shared header."),
    ("review", "Q9", r"\b(?:FUN|DAT|LAB|sub|unk)_[0-9a-fA-F]{4,}\b",
     "Investigate the name and record its provenance."),
]


def lint_text(path: str, source: str) -> list[Finding]:
    # C and C++ splice continued lines before tokenization. Keep physical line
    # numbers so a report points to the original file, including after a splice.
    lines = source.splitlines(keepends=True)
    offsets = []
    parts = []
    length = 0
    found = []
    for number, line in enumerate(lines, 1):
        if TRIGRAPH.search(line) or re.search(r"\\\r?\n\Z", line):
            found.append(Finding("block", "Q1", path, number,
                                 "Remove the trigraph or continued line before review."))
        offsets.append(length)
        part = re.sub(r"\\\r?\n\Z", "", line)
        parts.append(part)
        length += len(part)
    text = "".join(parts)

    def report(level, rule, index, message):
        found.append(Finding(level, rule, path, bisect_right(offsets, index), message))

    for match in PRIVATE_PATH.finditer(text):
        # Do not echo local names or source contents into a build log.
        report("block", "Q10", match.start(), "Remove the machine-specific path.")

    def mask(match):
        if match["comment"]:
            for pattern, message in (
                    (CONTACT, "Keep private contact information out of source comments."),
                    (TOOL_CREDIT, "Record model and tooling credit in the contribution record.")):
                for leak in pattern.finditer(match[0]):
                    report("block", "Q10", match.start() + leak.start(), message)
            for note in re.finditer(r"\bQ14\s*:", match[0]):
                report("review", "Q14", match.start() + note.start(), "Review the declared shaping choice.")
        elif match[0][0].isdigit():
            return match[0]
        return re.sub(r"[^\n]", " ", match[0])

    code = TOKENS.sub(mask, text)
    for level, rule, pattern, message in CODE_RULES:
        if rule == "Q5" and Path(path).suffix.lower() not in {".c", ".cc", ".cpp", ".cxx"}:
            continue
        for match in re.finditer(pattern, code):
            report(level, rule, match.start(), message)
    for pragma in re.finditer(r"\b_Pragma\s*\(", code):
        if re.match(r'\s*"\s*(?:warning\s*\(\s*(?:disable|suppress|push\s*,)|(?:clang|GCC)\s+diagnostic\s+ignored)', text[pragma.end():], re.I):
            report("block", "Q11", pragma.start(), "Remove the diagnostic override.")
        if re.match(rf'\s*"\s*{STEERING}\b', text[pragma.end():], re.I):
            report("block", "Q1", pragma.start(), "Remove the optimization or inlining pragma.")
    return found


def check(root: Path) -> list[Finding]:
    findings = []
    for name in ("Source", "include"):
        for path in sorted((root / name).rglob("*")):
            if not path.is_file():
                continue
            relative = path.relative_to(root).as_posix()
            suffix = path.suffix.lower()
            if suffix in ASSEMBLY:
                findings.append(Finding("block", "Q2", relative, 1, "Use a C or C++ source file."))
            elif suffix in SUFFIXES:
                findings.extend(lint_text(relative, path.read_text(encoding="utf-8-sig")))
    return findings


def main(root=ROOT):
    print(f"Duel Links source standards v{STANDARDS_VERSION}")
    findings = check(root)
    for item in findings:
        print(f"{item.path}:{item.line} [{item.level} {item.rule}] {item.message}")
    blocked = sum(item.level == "block" for item in findings)
    print(f"Native source review found {blocked} blocking and {len(findings) - blocked} advisory findings.")
    return int(bool(blocked))


if __name__ == "__main__":
    raise SystemExit(main())
