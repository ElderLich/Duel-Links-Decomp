# Comparing a selection record with a key

Steam 27397970 has two verified [selection key callbacks](../Source/steam_27397970/selection_keys.cpp). The names are inferred. Their fifth argument points to a record with two unsigned 16-bit words. Their sixth points to a local 32-bit integer.

| Function | Entry RVA | Complete bytes | Primary wrapper | Selector rows, zero-based |
| --- | --- | ---: | --- | --- |
| matchingCard | 0x756610 | 21 | 0x756630 | 593 |
| packedSelectionKey | 0x7697D0 | 33 | 0x769800 | 2054, 7395, 9191 |

## Follow the arguments

All four 32-byte rows have a relocated wrapper at +8 and an empty +24 slot. The wrappers load the callback address directly. The first uses a positive signed word at +4, with a fallback to the row ID. The other saves its incoming key once, then visits the same search routine twice using modes 0 and 1.

The wrappers keep the key at offset 64 from the adjusted stack pointer. All three calls pass its address to the visitor at 0x73EB40. The visitor passes the current record and the unchanged key pointer to the callback at 0x73F1F3. This happens before the wrapper releases its frame. The first callback compares the record ID with the full key. The second doubles the high byte of the flags word and adds bit zero before comparing.

The second visit can stop before scanning if the first consumed the search limit. The wrapper returns the second result. The enclosing dispatchers also read a count, so a zero return alone cannot establish that the first visit found nothing.

## Scope of verification

The fixed `selection-key-x64-v1` manifest and [recipe](../config/recipes/steam_27397970_selection_keys.example.json) cover only these two complete functions. Verify the pinned caller ranges, stack arguments, record layout, pointer lifetime and all four rows. Compare the original with each COFF symbol and linked body. Rebuild all ten [local recipes](../Tools/Matching/README.md).

The decoded comparisons were checked across every possible 16-bit operand, each with a matching key and five other keys. Two edited builds disagreed on both bodies. A different record access changed the body length and failed verification. These results confer no coverage on the wrappers, the search routine or callbacks with other callers.
