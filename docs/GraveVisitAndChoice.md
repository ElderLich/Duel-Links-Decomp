# Graveyard visit filter and choice output

Each function has a separate reviewed rule on Steam 27397970. Each starts immediately after a return in an independently verified unwind range. Neither permits an arbitrary missing alignment gap. The comparisons include every original, COFF and linked byte.

## Graveyard visit filter

The [filter](../Source/steam_27397970/filter_visit_row7642.cpp) reads the card ID from the four-byte candidate passed as argument five. The optional sixth argument is unused. It returns zero for 20743, 20744, 20771, 23143 and 23431 and one for the other 16-bit IDs.

The 32-byte row at `0x11F58A0` contains 7642, variant 42 and mask `0x8002`. Its slot at +8 points to the [wrapper](../Source/steam_27397970/card_rules/pairs/visit_both_graveyard_row7642.cpp). That wrapper passes the filter address twice to the scanner at `0x740BC0`, first with mode `0x1001` and then with `0x1000`. It returns only the second result. The scanner can reject a candidate before the indirect call. When it calls, the fifth argument comes from the current graveyard record.

The [recipe](../config/recipes/steam_27397970_filter_visit_row7642.example.json) covers the 51 bytes at `0x758BF0`. The 144-byte preceding function ends at the filter. Thirteen padding bytes precede the 133-byte wrapper. The only two external address loads are in that wrapper. Three apparent short branches fall inside two verified stack accesses in the preceding body. No export or relocated pointer addresses the filter. The wrapper's own comparisons still fail at offset 27.

The filter passed 131,072 calls per clean profile. Changing a card ID first differed at offset 23. Reading the flags instead of the card ID first differed at 7. The permanent rule rejected 554 negative controls and passed all 16 valid artifact pairs.

## Choice output

The [initializer](../Source/steam_27397970/initialize_choice_output.cpp) writes one to the word at +26 before reading the card ID. It clears the word at +28 for the 18 cases grouped in the source and for ID 22352. Only 22352 copies the input choice at +38 to the output at +32. All paths return zero.

The [output prefix](../include/duel_choice_output.h) describes the observed writes. Its caller must supply writable storage through byte 33. The implementation uses separate valid input and output objects. Tests of emitted write order do not establish that the engine passes overlapping objects.

The [recipe](../config/recipes/steam_27397970_initialize_choice_output.example.json) covers 229 bytes at `0x4E5A00`. The preceding 5,104-byte unwind function ends with a return. Eleven padding bytes separate the next 118-byte function. The checker validates 32 direct registration slots, five calls, the separate wrapper for 22352 and the three unwind regions of the generic dispatcher. The static scan cannot exclude unknown computed destinations.

The tests swept every 16-bit ID twice per clean profile with different input choices, preserving the input and comparing every output word. The three changed sources first differed at offsets 4, 172 and 221. The permanent rule rejected 2,195 controls and passed all 16 valid artifact pairs. Both earlier Steam counterparts are 216 bytes and omit the 25646 case.
