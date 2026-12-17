# Card searches and tuner count

Steam build 27397970, based on `7f1e9d8` and [standards v2](Standards.md). The [target manifest](../config/targets.json) pins the original PE by size, format, architecture and SHA-256. The [mapping](SteamMapping.md) pointed to three functions. Their names describe the observed Steam behavior. Only names beginning with `DLL_` below are observed exports.

| Inferred name | Steam RVA | Bytes | Independent Steam evidence |
| --- | --- | ---: | --- |
| [containsCardId](../Source/steam_27397970/card_search.cpp) | 0x22D7E0 | 95 | DLL_SetCardNamed stores the table pointer consumed by DLL_CardCheckName. Its final jump enters this search. |
| [findCardRecord](../Source/steam_27397970/card_search.cpp) | 0x22D840 | 107 | DLL_SetCardSame stores a table and count. DLL_CardIsThisSameCard reaches 0x1610, which uses both globals and calls this function four times with a six-byte stride. |
| [requiredTunerCount](../Source/steam_27397970/tuner_count.cpp) | 0x316780 | 104 | DLL_FusionHowManyTunerThisSyncNeed at 0x4F90 jumps directly here. Eleven additional calls come from ten checked parents. |

The searches share a [recipe](../config/recipes/steam_27397970_card_search.example.json) because their code is adjacent and shares one unwind descriptor. The tuner switch has a [separate recipe](../config/recipes/steam_27397970_tuner_count.example.json). These groupings are inferred. The original source files, exact compiler flags and final link layout remain unknown. Both recipes use the pinned MSVC 14.44.35229 closed x64 profile. Fresh object and linked code agree byte for byte with the three full original ranges. The 306 bytes exclude padding and metadata.

## Search contract

On Windows x64, ECX carries a signed 32-bit search key, RDX the table, R8D the count and, for the record search, R9D the stride. Keys are unsigned 16-bit values in nondecreasing order. The first routine returns a dword membership flag. The second returns the first matching row address or null. A two-byte copy reads a potentially unaligned key without aliasing a byte array through an incompatible pointer. The compiler inlined it. There is no library call or new type layout.

The loop reuses the count as an inclusive high index and narrows toward the first possible match. It tests entry zero even for count zero. Callers must provide valid storage for every probe. Unsigned subtraction, addition and multiplication preserve 32-bit intermediates. Conversion back to signed int on this target preserves the bits before the arithmetic shift or sign extension. This avoids signed overflow in the expressions and assumes valid indices and row offsets. There is no invented empty-table branch.

The gate checks entry points, direct transfers, every internal branch, whole runtime-function extents and alignment. The shared 12-byte unwind record at 0x147BC34 describes a ten-byte prologue saving RBX and RDI at stack offsets 8 and 16. The checker verifies the COFF exception data and relocations, rejects handlers and chains, and rechecks the linked unwind information. No code relocation, alias, import or external transfer is allowed in either search.

## Tuner count

Steam supplies a full signed 32-bit card ID. The switch returns two for IDs 9119, 9394, 12080, 12449, 12781, 20607 and 22723, three for 14957 and four for 22547. Other inputs return one. The caller evidence includes dword inputs, a dword store and comparisons of the result. All cases come from Steam. No CN skill, card list or work layout supplies implementation data.

The checker verifies 30 reachable instructions, five returns, the preceding endpoint, following padding and independent entry of the next function. Four apparent incoming transfers are embedded in other instructions. The rule checks those enclosing operations. This switch has no stack frame, unwind entry, external reference or shared tail.

## Reproduction and controls

Run the [matching workflow](../Tools/Matching/README.md) with the pinned inputs, then `python Tools/refresh.py`. The [integration ledger](../config/integration.json) records the current rebuild and its input identities. The private checks used only the newly built DLLs for execution. The original Steam files were read as data.

* Separate diagnostic builds added `/W4` to the search compile and `/W4 /WX` to the tuner compile with the same includes and defines. There were no compiler or linker warnings. The source checks reported no findings.
* Synthetic tests exercised each search on 7,410 inputs per build. Replacing the strict ordering condition and inverting the equality test first changed offsets 55 and 85 for the word search and 60 and 96 for the row search. All four builds failed verification.
* The tuner case model and instruction interpreter covered 98,316 inputs. All 104 one-byte mutations failed. Five changed-source builds first differed at offsets 12, 50, 87, 7 and 76. The production checker rejected all five. Byte offsets are zero-based.
* Following the corresponding export paths on `steam-current` found the same complete bodies at 0x226EF0, 0x226F50 and 0x30F6E0 in table order. On `steam-previous` they occur at 0x21E2E0, 0x21E340 and 0x307A20. Those comparisons give no extra enrolled credit.

## Tuner mode

The separate [mode switch](../Source/steam_27397970/tuner_mode.cpp) and [recipe](../config/recipes/steam_27397970_tuner_mode.example.json) were reviewed against a79ccbc under standards v2. Approval covers this function, rule and recipe alone. The mode is an inferred name. The complete leaf at 0x3167F0 ends before 0x316868. Eight alignment bytes separate it from the following runtime function. It uses no global or pointer arguments.

| Original caller | Call | Observed use |
| --- | --- | --- |
| 0x319BF0 | 0x31AE8C | Compares the result with 2. The preceding count preserves ECX on this path. |
| 0x31DF10 | 0x31DF71 | Saves the dword and later checks for zero. |
| 0x33D1D0 | 0x33E79A | A nonzero mode skips the count call at 0x33E7A5. |
| 0x4A97C0 | 0x4A9CF4 | Tests for zero before trying the alternate order. |
| 0x76FCF0 | 0x76FEE6 | Saves the result, with separate comparisons to 1 and 2. |

**Q1–Q6, Q14.** The C++ switch takes a signed Windows x64 int in ECX and returns 0, 1 or 2 in EAX. It needs no arithmetic rewrite, external storage or artificial qualifiers. All 37 instructions and four returns are reachable. Two apparent incoming transfers are operands within other instructions. The checker verifies their container instructions, the parent fingerprints, the neighboring count and the next function. It rejects competing starts, incompatible metadata and reference fixups.

**Q7–Q12.** The grouping is inferred. The approved compiler profile produced identical original, named COFF and linked bodies. The additional /W4 /WX build had no warnings. The source uses only the Steam case partition. Six changed-source controls first differed at offsets 106, 22, 12, 27, 58 and 0, respectively, for the last case, first case, second class boundary, default, return mode and input width. Tests also rejected truncations, shifted starts, single-bit changes and changes to either built body. The project records maintainer and tool credit in the contribution ledger.

**Q13.** The earlier Steam callers contain an inline check for twelve common inputs. The December switch adds one case. A separate ARM64 host comparison also lacks that case. Across 98,320 inputs, both local C++ builds agreed with the December Steam instruction model. The isolated test DLLs were the only native code executed for that comparison. This function lies outside the original 547-role internal index.

## Remaining work

Of the 547 internal roles, four are now integrated, including [the earlier skill predicate](SkillAndOptionPredicates.md). In isolated builds, 445 name checks, 14 card-kind helpers and seven workspace operations have different linked displacements. Their first differing offsets are 3 or 4 for name checks, 2, 3 or 7 for kind checks and 3 for workspace operations. Evaluating the object references against both layouts explains the differences in these 466 cases. A genuine matching layout and dependency review remain open.

Seven more roles have object-only trials. Six show additional code differences, including a setter whose first difference outside the reference is at offset 10. The other 64 require reconstruction of references and callers. All of these remain outside accepted progress.
