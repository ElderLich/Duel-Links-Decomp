# Buffer allocation queries

The same [C++ source](../Source/buffer_sizes.cpp) matches both buffer queries on two Steam builds. Each function occupies six bytes. The return values stayed the same when the entry addresses moved.

| Export | Client return type | Steam result | December 27397970 RVA | November 26718015 RVA |
| --- | --- | ---: | --- | --- |
| `DLL_DuelGetBackupSize` | signed 32-bit integer | 3,520,264 bytes | `0x4fc0` | `0x4f70` |
| `DLL_CardRareGetBufferSize` | unsigned 32-bit integer | 4,096 bytes | `0x5de0` | `0x5d90` |

The [December 16, 2026 integration](../config/integration.json) verified both complete export bodies against each pinned DLL. The [public ledger](https://elderlich.github.io/Duel-Links-Decomp/progress/matches/) counts the 12 bytes on Steam 27397970 once. Steam 26718015 remains a regression check under the historical key `steam-current`.

## Evidence for the signatures

Recovered Steam and CN client declarations agree that both queries take no arguments and distinguish signed from unsigned results. CN client allocation sites use the results as byte-array lengths. The review retained hashes of those declarations and call sites. The internal layouts and serialized fields remain unknown.

The CN backup query returns **3,519,712 bytes**, 552 fewer than either Steam build. The CN rarity query branches to a helper that returns 4,096. The Wasm host contract names that helper `CARDRARE_GetBufferSize` with signature `i()`. These observations support the signature analysis. CN has no accepted native matches.

## November candidate scan

The Steam 26718015 scan checked 234 export entries and 33,488 runtime entries, yielding 33,686 distinct candidate addresses. Only the revision query and these two buffer queries satisfied the `leaf-return-u32` rule. The December [DLL inventory](../site/steam-27397970-inventory.json) measures function ranges separately. The [coverage report](https://elderlich.github.io/Duel-Links-Decomp/progress/) also counts the [activation callbacks](ActivationPredicates.md) verified under a second rule.
