# Skill and option predicates on Steam 27397970

Two independent approvals cover the three entries below. The checker accepts only the corresponding target, complete manifest, compilation unit and recipe. Each name describes the observed comparison. Earlier builds provide corroboration only.

| Source and symbol | RVA | Bytes | First differing byte in four changed-source controls |
| --- | ---: | ---: | --- |
| [range11189Or10457](../Source/steam_27397970/skill_range.cpp) | 0x288F0 | 28 | 2, 13, 8, 0 |
| [equals3715](../Source/steam_27397970/option_seventh.cpp) | 0xE6D490 | 14 | 11, 6, 5, 2 |
| [nonzeroSeventhArgument](../Source/steam_27397970/option_seventh.cpp) | 0xE1DEC0 | 10 | 7, 2, 5, 2 |

## One shared range

[skill-range-x64-v1](../config/recipes/steam_27397970_skill_range.example.json) accepts a full 32-bit argument equal to 10457 or in the inclusive interval 11189 through 11192. The unsigned offset comparison in the binary has the same truth table. Writing the bounds directly avoids signed subtraction overflow. Both success edges return 1, and other values return 0.

The skill table has one field owner at index 1129. Its wrapper at 0x1F3B20 passes the address to 0x2B2670. All seven visit sites preserve a possibly sign-extended value. The alternate route and eleven substitution checks were traced. None substitutes this predicate.

Thirteen indices share the deck wrapper at 0x53940. Only 1130 reaches the switch arm at 0x53BE7. The six-slot dispatcher at 0xC490 passes the side and skill index, subject to busy and quantity checks. The visitor at 0x39F80 calls the predicate at 0x3A02B or 0x3A128 with a zero-extended word. It counts distinct matches using 0x1610. The threshold is four. The subsequent pass requests two and invokes the predicate at 0x53CD5 or 0x53D5B. A zero mode can cause the first pass to read the ordinary list while the second follows the original tag. The later pass need not produce two matches.

Tests covered all thirteen aliases, 900 list combinations, 150 divergent-list cases and 720 field wrapper inputs. Changed lower bound, alternate ID, upper bound and inverted equality give the four zero-based offsets above. The inverted variant compiled to only 12 bytes.

### Cross-platform reference

The [mapping pass](SteamMapping.md) identifies the same unsigned comparison at CN ARM64 VA `0x3df0a8`. The CN host registration calls it `SKILL_Is1127`. Two independent references from the field and deck paths agree with the Steam predicate at `0x288f0`. The Steam source keeps the tested name `range11189Or10457`. Neither the host suffix nor the owner indexes establish the availability of a CN skill in Steam.

## Two seventh-argument checks

[option-seventh-x64-v1](../config/recipes/steam_27397970_option_seventh.example.json) covers the +16 slot of four 72-byte rows at 0x13CF8E0. Key 3633 uses the equality test. Keys 9272, 9486 and 10562 use the nonzero test. The complete 30-row table and 22 substitutions are checked. None of the substitutions selects these four keys.

Argument eleven of 0xEEB010 supplies both reaching definitions of R14D. The lookup at 0xEE91A0 receives this value in argument six and forwards a dword to 0xEE5FE0 in argument seven. The row arrives in argument fourteen. The dispatcher has three runtime ranges of 542, 11,515 and 455 bytes. Its call at 0xEE67CC uses the row's +16 field and tests the full EAX result. The remaining indirect sites use different offsets or a separate table. The other three callers use independent tables, including the branches feeding 0xEF5120.

The two bodies read a dword at stack offset 56. Both retain fifteen argument positions. Pointers stay opaque. Signed and unsigned equality against these constants agree on all bit patterns. Tests varied high bits and neighboring arguments. Inversion, changed constants, adjacent slots and narrowed values give the four negative offsets above. One altered nonzero body grew to 11 bytes. The narrowed pair produced 16 and 11 bytes.

## Standards v2 review

- Q1–Q5 and Q14. Plain C++ expressions implement the tests. No data layout is invented. The forward declaration of the common context introduces no competing definition. The source uses no inline instructions, forced placement, padding or patched references.
- Q6–Q8 and Q11. The IDA boundaries, relocations, caller paths and named COFF symbols agree. Pinned MSVC 14.44.35229 compiled and linked the normal and warning-as-error variants. All three original, object and linked bodies agree byte for byte. The full integration rebuilt every earlier unit. The original source grouping and historical compiler remain uncertain.
- Q9–Q10 and Q12. The names and unused parameter types are inferred. Comments explain the observed widths. The implementations are new work. The release includes no original binary or decompiler listing.
- Q13. On the November build the corresponding entries are 0x28000, 0xE81EB0 and 0xE32F60. On the earlier archive they are 0x27570, 0xE6B630 and 0xE1D7F0. The same owners and argument widths corroborate the active review.

The [integration ledger](../config/integration.json) credits the three bodies above separately from the later options. Callers, tables, diagnostic variants and reconstructed names add no matched bytes. Run `python Tools/refresh.py` with the pinned local inputs for a complete rebuild. The public `--check` path validates fixtures and the existing snapshot.

## Option rows and values

The +16 check and +40 value slot use different parameter lists under the Win64 calling convention. Both are dispatched through 0xEE5FE0. Its four direct callers and eight indirect sites distinguish these two paths from the other slots and a separate array. The review covered seven ordinary tables, a 14-row follow-up table and their remappings. The follow-up table contains neither callback.

| Rule | Entry | Size | Changed source first differences, zero-based |
| --- | --- | ---: | --- |
| option-value-x64-v1 | [nextValue](../Source/steam_27397970/option_value.cpp) · 0xE1F760 | 7 | field 3, increment 4, argument 2, signed read 1, narrowed field read 1 |
| option-linked-x64-v1 | [optionLinked](../Source/steam_27397970/option_linked.cpp) · 0xE14850 | 26 | field 13, inversion 15, argument 4, null handling 9 |

**Value.** The only +40 owner is row 507 in the 530-row table at 0x13D5680. The value call at 0xEE7CF4 takes 18 argument positions. It reads a live unsigned word at offset 22 of the first descriptor and adds one. The next instruction stores all 32 result bits. A word of 65,535 gives 65,536. The width control narrowed the input to eight bits before addition and retained a full-width return. The first pointer must be valid. The existing declaration covers the accessed prefix. A 56-byte allocation stride elsewhere does not establish a complete source type.

**Link.** The +16 call at 0xEE67CC uses 15 arguments. Argument 14 is the row pointer. The callback first checks that pointer, then tests the entire pointer at offset 40 and returns zero or one. It calls neither pointer. All 93 relocated owners are noninitial rows across five tables. Only one of these rows has a populated value slot, and that slot names a third function. Five additional address loads support identity comparisons. A comparison to the following row uses an offset of 88. Null rows, null slots and pointers with only high bits set distinguish the two tests.

### Review of the two new bodies

- Q1–Q5 and Q14. Both definitions use readable C++ with measured field offsets. The 72-byte row layout retains unnamed gaps. No code bytes, forced placement or relocation changes are used.
- Q6–Q8 and Q11. The owner and dispatch checks bind complete ranges to the target, COFF symbols and linked output. Normal and strict MSVC 14.44.35229 builds match. The [full integration](../config/integration.json) compiles both recipes and the prior scope.
- Q9–Q10 and Q12. Function names, field meanings, unused types and historical compiler identity remain inferred. Conditional trials established forwarding and the result with supplied event or guard conditions. Natural event reachability remains open.
- Q13. The November value and link counterparts are 0xE34780 and 0xE29850. The earlier archive corroborates the value path at 0xE1EFC0. No earlier link counterpart was established. These comparisons earn no additional body credit.
