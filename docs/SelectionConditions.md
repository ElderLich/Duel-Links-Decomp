# Steam 27397970 selection checks

[Source](../Source/steam_27397970/selection.cpp) · [Prefix](../include/duel_selection.h) · [Recipe](../config/recipes/steam_27397970_selection.example.json)

The fixed `selection-condition-x64-v1` manifest covers five address-independent callbacks. The original symbols are unknown. The names describe the observed comparisons. Bit numbers start at zero.

| Function | Entry RVA | Bytes | Owners | Test |
| --- | --- | ---: | ---: | --- |
| sameSelectionPlayer | 0x74A550 | 20 | 1 | Bit 0 equals the incoming player value |
| selectionBitTwo | 0x74B390 | 27 | 8 | Bit 2 set and bit 5 clear |
| selectionBitThree | 0x74B770 | 27 | 1 | Bit 3 set and bit 5 clear |
| selectionBitFour | 0x78C5E0 | 34 | 1 | Bit 4 set, bit 5 clear and at least one of bits 2 and 3 set |
| rawSelectionBitTwo | 0x756330 | 16 | 2 | Bit 2 set regardless of bit 5 |

## Evidence

The gate hashes the selector table at RVA `0x11EF3C0`. It verifies thirteen relocated owners at offset 24 and their primary wrappers at offset 8. Four wrappers forward the callback to one of two consumers at `0x73EB40` and `0x740BC0`. The gate pins each complete caller and checks every direct wrapper destination.

Each consumer supplies a pointer to a four-byte selection record as the callback's fifth argument. On entry this pointer is at stack offset 40. The check reads an unsigned word at offset 2. The consumer tests the 32-bit result. The type names and unused arguments are inferred. Assigning gameplay meanings to the flags requires separate evidence.

The 16-byte raw test ends exactly at the independently referenced 161-byte unwind entry at `0x756340`. The linked comparison permits adjacency only after that reviewed 16-byte export, with a complete instruction graph and the next export at the exact end. Other boundary rules keep their original padding requirements.

## Reproduction

Run the [matching workflow](../Tools/Matching/README.md) with all eight local recipes. The checker requires all five complete functions and verifies original, COFF and linked bodies. It rejects missing owners, aliases, out-of-range branches, unexpected stack accesses and different dependencies. Two private altered-source builds each disagreed on all five functions. No general support for stack arguments, unpadded functions or address-sensitive code is implied.
