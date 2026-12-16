# Activation checks with a second descriptor

The [six functions](../Source/steam_27397970/activation_contexts.cpp) share a two-pointer calling convention on Steam 27397970. Names and fields are inferred. Only the two event exclusion checks inspect the second pointer. One function returns a count.

| Function | Entry RVA | Bytes | Owner slots | Observed result |
| --- | --- | ---: | ---: | --- |
| event41SameCard | 0xE0A0C0 | 53 | 20 | Event 41 followed by matching packed card, player and instance fields |
| word32Count | 0x73A610 | 12 | 1 | One when the word at byte offset 32 is zero, two otherwise |
| word40Present | 0xDDA700 | 10 | 1 | A nonzero word at offset 40 on the option path |
| eventSixWithoutOther | 0xDDD340 | 16 | 3 | No second descriptor and event 6 |
| eventTwoWithoutOther | 0xDF56E0 | 16 | 3 | No second descriptor and event 2 |
| positionTwo | 0xDDC470 | 11 | 1 | Position equals 2 |

## What to reproduce

Use all nine [local recipes](../Tools/Matching/README.md). The fixed `activation-context-x64-v1` rule binds these 118 bytes to the declared source, header and pinned compiler. Check all 29 relocated slots through their actual parents. They include nested dispatch, the first arm of an alternative and an option behind a resolver. Two pairs of parent rows reuse slots, giving 31 paths. Verify forwarding in RCX and RDX and preserve the separate comparison with the address of `positionTwo`.

The two 16-byte bodies end immediately before independently identified entries at 0xDDD350 and 0xDF56F0. Check each next entry, both object boundaries and the actual linked neighbors. Neither adjacency authorizes a general rule for unpadded functions.

Two independent changed-source builds disagreed on all six bodies. Bounded expression checks also cover the event gate before the packed read, the early exits on the second pointer and both count results. Original, object and linked bytes must agree in full. These checks cover individual callbacks. Enclosing gameplay, dependencies of other functions and the final DLL layout require separate evidence.
