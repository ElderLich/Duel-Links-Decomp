# Side records on Steam 27397970

The [reviewed recipe](../config/recipes/steam_27397970_side_position.example.json) builds one [source file](../Source/steam_27397970/side_position.cpp) with its [context declaration](../include/position_context.h). The verifier requires both inputs in that order. The names are inferred.

| Function | RVA | Bytes | Observed contract |
| --- | --- | ---: | --- |
| setSideValue | 0xBA8BA0 | 19 | Select a side with the low bit of argument two. Sign-extend the low 16 bits of argument three into the side's 32-bit field. |
| oppositePositionAtLeastSeven | 0xBA8C50 | 22 | Invert bit zero of the flags to select the opposite side. Compare that side's signed 32-bit position with seven and return zero or one. |

## Layout evidence

The initializer at 0xBC9AB0 sets the side flag and widens two signed positions. Clears at 0xC367DA, 0xC7FD7E and 0xC7FD90 use 228 bytes. Copies at 0xC7B8B3 and 0xC7FF76 include the last four bytes of that range. The 12-byte header precedes two records with a 108-byte stride. Size and offset assertions protect the two accessed fields.

| Field | Side 0 offset | Side 1 offset |
| --- | ---: | ---: |
| Signed position | 20 | 128 |
| Stored value | 60 | 168 |

The earlier name for the predicate treated the tested value as a count. The consumer at 0xBA8C70 uses it in a position lookup, which supports the present name. The purpose of the stored value remains unresolved. All five observed callers pass zero. The widening operation in the function body and synthetic nonzero inputs establish how the store behaves. They cannot establish the exact source-language parameter spelling. Of eight consumers of the predicate, seven use EAX and one saves AL. The checker binds the thirteen call sites and 61 forwarding calls. Caller functions receive no match credit.

## Verification

The source and layout follow Q1–Q9 in the [standards](Standards.md). Unknown regions keep their observed sizes. The checks for Q10–Q14 include normal and strict compiler and linker runs, earlier builds, source and header identity checks and reconstruction of the object and linked comparisons. The following entries are zero-based offsets of the first differing byte.

| Alteration | Store | Predicate |
| --- | ---: | ---: |
| Field offset | 17 | 16 |
| Record stride | 12 | 10 |
| Argument contract | 2 | 1 |
| Signedness | 4 | 19 |
| Value or threshold | 4 | 17 |
| Side selection | 0 | 2 |

Run `python Tools/refresh.py --check` with the reviewed private inputs to validate integration and published totals. A changed header, incomplete recipe or unreviewed scope must fail.
