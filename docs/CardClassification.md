# Steam card classification

The [card classifier](../Source/steam_27397970/classify_card.cpp) at `0x22FF20` takes a signed card ID and an integer mode. The name describes the observed return values. The native meaning of each class remains open.

| Input | Result |
| --- | ---: |
| 15 IDs in the first case group | 1 |
| 23 IDs in the second unconditional group | 2 |
| 17044 or 17834 with mode zero | 2 |
| All other combinations | 0 |

## How the boundary was checked

The preceding seven-byte wrapper at `0x22FF10` has three direct callers. It clears the second argument and jumps to this entry. Nine bytes of padding separate the wrapper and the classifier. One byte of padding follows the classifier before a separate 93-byte unwind function.

The classifier has 263 direct calls and the one tail transfer. The checker verifies the exact sites, instruction kinds and destinations. It rejects a transfer to an interior address, a shifted boundary, a pointer from the relocated data, an exported alias or an overlapping unwind range. The static scan cannot exclude all possible indirect control flow.

The [single recipe](../config/recipes/steam_27397970_classify_card.example.json) compiles the source with the [shared declaration](../include/duel_card_class.h). The `card-class-x64-v1` rule checks all 95 instructions, the forward decision tree, return blocks and exact identity. All 415 bytes must agree in the original, raw object and linked export. The twenty existing query fixture comparisons retained their previous results.

## Reproduction and limits

Both normal and strict builds passed 393,240 probes each in clean and restored trials. An independent check partitioned the signed input space into 76 intervals for each mode outcome. A mode of 256 exercises the full dword test. Reversing the mode condition, moving one ID and changing the last group first differed at offsets 8, 40 and 400 respectively. Each change failed twelve probes per profile. All 16 valid object and DLL pairings passed. Each of the 84 pairs containing at least one changed artifact failed.

The [default-mode wrapper](../Source/steam_27397970/card_effects/queries/default_card_class.cpp) is still a proposal. Linking it with the classifier in that order reproduced all seven bytes of the wrapper, but its raw object first differs at offset 3. Reversing the input order moved the linked target. Changing a classifier case left the wrapper's linked bytes unchanged and failed two of its behavioral probes. A matching caller cannot establish the callee's identity.
