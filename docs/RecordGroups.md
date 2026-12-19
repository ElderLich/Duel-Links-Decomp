# Group checks on Steam lookup records

One reader assigns an integer class. The other tests a combination of bits. Their inferred names describe the mask operations. The card effects represented by those bits remain unresolved.

| Function | Steam 27397970 | Body | Result for a non-null record |
| --- | --- | ---: | --- |
| classifyGroup20Or21 | 0xCCF9A0 | 38 bytes | 2 for bit 21, otherwise 1 for bit 20, otherwise 0 |
| hasCombinedGroups | 0xCCFA20 | 46 bytes | 1 if both bits 22 and 9 and at least one of bits 2, 3 or 4 are set |

Both return zero for a null pointer. The [shared record](../include/duel_property_record.h) now names the group field at offset 8. The [three adjacent property checks](RecordProperties.md) still read offset 64. The record stride remains 80. The layout assertions leave the intervening 48 bytes uninterpreted.

The direct call to the classifier is at 0xD4C8F1. At 0xC8DCE4 an address is passed to the scanner at 0xCC9670, which invokes the combination check indirectly at 0xCC96C3. A bit-39 test in the lookup selects a route. It does not impose a bit-39 condition on the group mask. A separate player filter can exclude rows. The caller and callback evidence supports the pointer contract without establishing every possible computed entry.

## Verification

The [implementation](../Source/steam_27397970/record_groups.cpp) and [recipe](../config/recipes/steam_27397970_record_groups.example.json) use the existing compiler profile. The approved `record-group-checks-x64-v1` rule binds both names, sizes, slots, control flow, adjoining functions, callers, table and shared declaration. A separate 72-byte function between the originals is outside this scope. The isolated linked layout is 94 bytes, including ten bytes of alignment. Only the two complete bodies contribute to the 84-byte total.

Normal and strict builds reproduced each complete object and linked body. Each reader passed 527,040 cases per build including all rows and null. Among the 2,751 rows including the sentinel, 2,177 yielded class 0, 533 yielded class 1 and 41 yielded class 2. Six passed the combination check. Changing the priority bit, the fallback bit, either required bit or the low mask failed the behavioral and byte checks. Restoring the source restored equality.

The permanent checker rejected 1,774 invalid comparisons. An independent review rejected 2,405 cases including simultaneous changes to object and linked bytes. Each review passed all 16 clean pairings. Two historical Steam versions corroborated the boundaries. Original names and source spelling remain unknown.
