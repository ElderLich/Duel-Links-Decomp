# Steam 26718015 export proposals

These proposals use the November Steam build **26718015**, stored under the historical key `steam-current` in [targets.json](../config/targets.json). They remain outside the enrolled scope and earn no credit on the December build 27397970.

The pinned MSVC toolchain compiled the sources with the closed x64 build profile. Its revision control passed and an intentionally changed revision failed at byte index 1.

| Export | Steam 26718015 RVA | Observation |
| --- | --- | --- |
| `DLL_SetDbgPrint` | `0x7f20` | Returns immediately. All three instruction bytes equal the optimized candidate’s body. The approved matcher cannot certify this instruction. |
| `DLL_DuelSkillSetDueltainMeter` | `0x63c0` | Stores the larger of zero and the signed input. The first difference is at byte index 9. |
| `DLL_DuelSkillGetDueltainMeter` | `0x63d0` | Returns the same signed 32-bit value. The first difference is at byte index 2. |

The Steam debug hook never reads its argument. The proposed callback type comes from the CN client. The CN ARM64 implementation stores the callback, so its behavior differs.

The two meter functions reference the same storage within each image. The compiler chose a different location for that storage. Proving equivalence would require an independently verified mapping of the object, its initialization, relocations and other users. The comparison keeps every displacement byte.

## Inspect the empty export

From the repository root, with the original target configured and a locally compiled DLL containing the proposed export, run

```powershell
python Tools/Matching/probe_empty_export.py path/to/local-build.dll --target steam-current
python -m unittest discover -s Tools/Matching -p 'test_probe_empty_export.py' -v
```

The probe recognizes a single zero-adjustment return followed by alignment padding in a dedicated 16-byte slot. It requires a named export with an independent start boundary. It rejects competing entries, intersecting unwind metadata and relocation fixups. It reports only sizes, addresses and fingerprints. The probe does not verify how a DLL was built or produce acceptance records.

A new grammar, toolchain or scope entry requires maintainer review and successful integration.
