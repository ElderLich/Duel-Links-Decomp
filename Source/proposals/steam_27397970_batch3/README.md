# Steam 27397970 proposed functions, batch 3

These 1,092 C++ files describe 94,183 bytes across distinct Steam entry points. They add **zero verified functions**. The first [31 callbacks](../steam_27397970/README.md) and [175 card functions](../steam_27397970_batch2/README.md) have separate records. The entry names in this batch are inferred. None is a recovered Steam export name.

Run `python -B Tests/steam_callbacks/run.py` with the pinned Windows x64 toolchain. Each of the 23 fixtures runs twice against substitute dependencies. The [12 new fixtures](../../../Tests/steam_batch) run separately, so a shared target may have different local names or views across groups. These declarations describe accessed fields only. Check object sizes, aliases, calling conventions and exception behavior before combining them.

## Comparison with Steam

Target SHA-256 `08a49181719b3596b819a22644338b0fcb364ad940ea9d8a2aaaff84b040ee1a`. Normal and strict MSVC builds yielded identical results. The tables give decimal byte lengths and the first differing offset from each start. The fixture starts at the function pointer and uses the compiler section length. This cannot prove the original linked boundary. Every comparison retains every byte, including displacements.

For 527 entries the only differences fall in reference fields at the expected positions and point to the expected Steam targets in the original. The remaining 565 have further differences. The original targets, layout and caller contracts still need proof. None of the 1,092 reproduced both raw spans exactly.

| Group | Functions | Steam bytes | References only | Other differences |
| --- | ---: | ---: | ---: | ---: |
| [Field tests, choice stages and payment checks](priority/README.md) | 6 | 1,228 | 1 | 5 |
| [Selection callbacks](selectors/README.md) | 273 | 16,180 | 264 | 9 |
| [Field predicates](fields/README.md) | 77 | 5,084 | 43 | 34 |
| [Position and movement callbacks](moves/README.md) | 78 | 4,455 | 67 | 11 |
| [Paired selection paths](pairs/README.md) | 45 | 6,383 | 21 | 24 |
| [Selection rules](rules/README.md) | 198 | 18,983 | 35 | 163 |
| [Selection routes](routes/README.md) | 65 | 10,962 | 0 | 65 |
| [Admission and phase checks](gates/README.md) | 79 | 6,199 | 27 | 52 |
| [Identity and printed card fields](printed/README.md) | 101 | 8,067 | 30 | 71 |
| [Deck and Graveyard scans](scans/README.md) | 94 | 8,850 | 0 | 94 |
| [Name groups and kind tests](names/README.md) | 39 | 3,886 | 39 | 0 |
| [Sorted key and value lookups](tables/README.md) | 37 | 3,906 | 0 | 37 |

## Review notes

- The field lookup can fail to supply a row. A registration alone cannot establish that its conditions succeed. A temporary life total tests affordability without establishing that payment happened.
- A selection key can occur in multiple rows with different predicates. Preserve the actual row, signed inputs, active effect and call order. The 76 guarded rules have an inferred void return based on the observed callers.
- The printed-card helpers select a side by its low bit. Their slot arithmetic assumes valid list indices. An out-of-range card ID reads printed row zero. The kind table contains numeric values. Its nonzero test and comparison with 2 have different meanings.
- The ordered lookups use 36 physical arrays. Two secondary fields in six-byte rows default to 2 on a miss. The primary reader defaults to zero. Fixtures use synthetic tables and also check duplicate keys.
- Name membership checks preserve the original order of the kind test, the signed directory fields and the short circuit on an empty group. A group number alone does not establish a translated archetype.
