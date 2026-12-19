# Indexed flag classifier

The [indexed reader](../Source/steam_27397970/record_flag_index.cpp) at 0xCCF6B0 uses the same [record](../include/duel_property_record.h) as the [four fixed classifiers](RecordFlags.md). It returns 0 for a null pointer or a clear selected bit. With that bit present, it returns 2 if the mask contains multiple flags. A lone flag gives 1 unless it lies in the low five positions and the record belongs to an alternate group, which gives 2.

## Selector contract

The [selector declaration](../include/duel_flag_index.h) names the three observed values. Its type and names are inferred. All 19 direct Steam callers supply one of the following values.

| Selector | Direct calls |
| ---: | ---: |
| 13 | 5 |
| 15 | 1 |
| 16 | 13 |

In the last indirect-looking case a value defined at 0xD00603 reaches the call at 0xD02AC9 through a switch. Both predecessor searches agree on selector 13. The checks bind the assignments, call destinations and surrounding instructions. They cannot exclude every hypothetical computed route.

The recipe covers selector values 0 through 31. The enum has no fixed underlying type. Its enumerators give it this range under the C++14 enumeration rules. The pinned compiler uses four bytes for this enum and 32 bits for the unsigned shift operand. Inputs outside the stated range are excluded before conversion in the test driver. The processor can mask other shift counts. This rule makes no claim about such machine inputs or about an arbitrary unsigned argument. A separate bounded expression with explicit modulo 32 differed at 21 byte positions.

## Verification

The [standalone recipe](../config/recipes/steam_27397970_record_flag_index.example.json) reproduces the complete 166-byte body in the raw object and linked DLL. Its original slot lies between two previously verified readers. Neither neighbour contributes bytes here.

Both normal and strict tests exercised the full selector range. A separate set of 221,184 cases per build included null, real rows, individual bits and combined flags. Changing the low flag limit, alternate groups or count threshold caused 20, 22 and 138 failures respectively. Restoration reproduced the original result. The checker accepted 16 clean artifact pairings and rejected 4,306 invalid cases, including all 1,328 individual bits in each stream and simultaneous changes to both. An independent caller review checked the variable-selector path, all seven switch tables in its host and all 19 entry assignments.
