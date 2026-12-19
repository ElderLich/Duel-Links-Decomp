# Population counts and position search

The [three mask queries](../Source/steam_27397970/mask_queries.cpp) occupy consecutive slots in Steam 27397970. The [recipe](../config/recipes/steam_27397970_mask_queries.example.json) builds one source file with no external data, calls or additional flags.

| Inferred name | Steam RVA | Body bytes | Observed calls | Distinct owners |
| --- | --- | ---: | ---: | ---: |
| countSetBits | 0x23EFC0 | 84 | 311 | 42 |
| countSetBits64 | 0x23F020 | 197 | 101 | 71 |
| firstMarkedPosition | 0x23F0F0 | 70 | 10 | 8 |

Each count combines unsigned partial sums in progressively wider groups. The larger function counts both halves with the same operation, which the compiler inlines. The result fits in the range 0 through 64. Its original signedness is unknown.

The position search tests positions 0 through 12 for player zero, then for player one. A hit returns the position in the next byte above the player number. Empty input and masks containing only positions 13 through 15 of either half yield -1. The count functions include these positions.

## Evidence and limits

The incoming calls resolve to covering unwind records, including chained owners. The first entry immediately follows a return. A potential short branch at 0x23F186 lies inside a word-load displacement in the successor. The rule checks both neighbours, all 422 direct calls, the alignment gaps, the region for aliases and relocated pointers, and the complete function bodies. These checks do not exclude every computed path.

The pinned normal and strict builds reproduced all 351 bytes in both the objects and linked image. Alignment accounts for the other 23 bytes of the 374-byte isolated span. Two earlier Steam builds corroborated all three bodies. Changing a reduction mask, the upper-half shift or a position bound caused the respective byte checks to fail. Restoration brought both streams back to equality.

A driver exercised every 32-bit mask in both 32-bit functions. It also checked 4,294,967,296 distinct 64-bit inputs, covering each half separately. This samples the full 64-bit domain. A separate review rejected 8,784 invalid cases including coordinated changes to the object and linked output. No caller receives credit from this rule.
