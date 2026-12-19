# Opponent event seven

The `opponent-event-seven-x64-v1` rule applies to one 200-byte leaf on Steam 27397970. The [implementation](../Source/steam_27397970/accepts_opponent_event_seven.cpp) and [recipe](../config/recipes/steam_27397970_accepts_opponent_event_seven.example.json) use the existing [activation descriptor](../include/duel_activation.h). The name and descriptor meanings are inferred.

## What the callback checks

The function reads the first argument. It returns zero unless the event word at offset 6 is 7 and the exclusive OR of bits 9 and 17 of the event data equals one minus the player word. The event data is a 32-bit field at offset 48. A second descriptor can be null. The wrapper at `0xE11350` forwards both registers and tests the 32-bit result of the call at `0xE11360`.

| Card ID | Additional condition |
| --- | --- |
| 16369 | Bits 26–29 encode 1 through 3 |
| 17029, 20880 | Bits 21–25 encode 13 |
| 23261 | Bits 26–29 encode 1 through 8 |
| 23774 | Bits 26–29 encode 1 through 4 |
| All other IDs | None |

The count comparisons operate on the masked unsigned value. Subtracting one excludes zero through unsigned wraparound. That preserves the inclusive upper limits without signed overflow. Both earlier Steam counterparts retained the same 200 bytes. Their addresses and results remain outside this recipe.

## How to verify the range

The original range is `[0x7035E0, 0x7036A8)`. The preceding 41-byte function starts at `0x7035B0`. The next 779-byte function starts at `0x7036B0`. The verifier checks the two neighboring bodies, their unwind records, seven preceding and eight following padding bytes, all 13 reachable blocks, the sole direct call and the absence of competing entries. The fixed instruction digest supplements full byte comparison.

The owner scan distinguishes **40 stored pointers** from **40 card paths**. They have different members.

* Thirty-three pointers lie in intermediate tables. Six more are in direct registration rows for 3779, 15913, 16369, 16773, 17676 and 23938.
* Index 16 of a 48-pointer array holds the final stored pointer. This use alone establishes no additional card route.
* The extra card path belongs to 20880 through the wrapper. The first triple for 23777 dispatches to the either table. Card 21012 uses the second either slot.

The matcher rechecks table identities, every owner relocation and the dispatchers. It requires the complete object symbol without fixups and the sole linked export filling its executable section. A whole-image match, complete activation logic and runtime outcomes are outside this result.

## Controls

Each of four clean or restored test runs passed 286,720 calls. The normal build and the separate warning audit agreed. Wrong event, packed field and count limit variants first differed at offsets 4, 168 and 7. A cross-check of ten objects and ten linked images passed all 16 clean combinations and rejected all 84 combinations involving a changed artifact. Single-bit mutations at every position, truncated bodies, missing owners and changed neighbors were also rejected. The public tests exercise scope and rejection behavior without redistributing the native inputs.
