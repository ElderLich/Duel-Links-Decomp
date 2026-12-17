# Native parsers and cross-platform research

These five core modules are used by comparison or CN bridge verification.

| Module | Purpose |
| --- | --- |
| `InspectNativeBuild.py` | Bounds-checked ELF reader and build metadata inspection. |
| `NativeCardRecords.py` | PE/ELF numeric records backed by relocations and executable pointers. |
| `NativeInstructionInventory.py` | PE integer-operand inventory; numbers alone are not card identities. |
| `NativeJumpTables.py` | Exclude recognized PE switch-table data from instruction decoding. |
| `ExtractWasm3Bindings.py` | Recover hash-pinned CN ARM64 wasm3 host registrations. |

## Steam function mapping

See the [Steam mapping guide](../../docs/SteamMapping.md) for private inputs and the annotation workflow. `cn_map.py` combines the checked passes from `cn_calls.py`, `cn_predicates.py`, `cn_layouts.py` and `cn_tables.py`. `cn_ida.py` can export the boundary inventory and annotate a fresh copy. The mapping tools have no role in compilation or acceptance.

## Running the core tools

These modules import `Decomp.Tools.Native`. Use a checkout named `Decomp` and run Python from the directory containing it. In the local workspace that directory is `DLL Research`. Starting at the root of the `Decomp` checkout, run

```powershell
Set-Location ..
python -m Decomp.Tools.Native.InspectNativeBuild --help
python -m Decomp.Tools.Native.ExtractWasm3Bindings --help
python -m unittest Decomp.Tools.Native.test_native_jump_tables -v
```

Instruction scanning and wasm3 registration recovery require `capstone`. The ELF/PE file readers use only Python's standard library. A private evidence file at `Decomp/Evidence/CN_10.10.1032/BuildAndBindingsSummary.json` pins the CN registration range, link target and input SHA-256.

After the move, the ten switch-table regression tests pass and the retained CN extractor independently recovered all 3,969 main and 11 support bindings from the selected `libduel.so`. These are static callback mappings; they do not certify complete effects or identical Steam implementations.
