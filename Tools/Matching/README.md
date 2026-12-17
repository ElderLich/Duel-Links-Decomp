# Native build and byte-matching gate

Run from the Decomp repository root with Python 3.11 or newer. The gate uses the standard library and reads game files without executing them. The first command needs all four private target files. The second needs the current Steam DLL and a configured local recipe.

```powershell
python Tools/Matching/build_and_match.py verify-targets
python Tools/Matching/build_and_match.py run config/recipes/steam_27397970_revision.local.json --report Results/steam_27397970_revision.json
python -m unittest discover -s Tools/Matching -p 'test_*.py' -v
```

`verify-targets` checks the exact SHA-256, byte count, architecture and format of CN ARM64 and the three pinned Steam images. `inspect <binary>` prints PE linker/Rich-header clues or ELF compiler strings. `run` builds declared C/C++ inputs with a recipe and compares the executable bytes. Exit 0 means every requested range matched. A mismatch, build failure or unproven input exits 1 and records the reason.

## December 17, 2026 integration

The [progress snapshot](../../site/progress.json) counts **58 functions and 1,623 bytes** on Steam 27397970. The [full integration](../../config/integration.json) also tests the November build with the same pinned MSVC 14.44.35229 tools.

| Steam build | Target key | Revision at RVA `0x2060` | Matched functions | Body bytes |
| --- | --- | --- | ---: | ---: |
| December 27397970 | `steam-27397970` | [`0x147b3`](../../Source/steam_27397970/revision.cpp) | 58 | 1,623 |
| November 26718015 | `steam-current` (historical key) | [`0x1456b`](../../Source/revision.cpp) | 3 | 18 |
| Full regression and current build | | | 61 | 1,641 |

Each build has three six-byte exports. The revision changes between builds. Both [buffer queries](../../docs/BufferSizeFunctions.md) retain their values at new addresses. The matcher excludes alignment padding. The December build also has [15 activation callbacks](../../docs/ActivationPredicates.md) totaling 404 bytes, [three position predicates](../../docs/PositionPredicates.md) totaling 30 bytes, [five registry conditions](../../docs/RegistryConditions.md) totaling 187 bytes, [five selection checks](../../docs/SelectionConditions.md) totaling 124 bytes, [six two-context checks](../../docs/ActivationContexts.md) totaling 118 bytes and [two selection key comparisons](../../docs/SelectionKeys.md) totaling 54 bytes. The remaining groups include [nine scalar functions](../../docs/VisitorPredicates.md), [two side helpers](../../docs/SidePosition.md), [five skill and option functions](../../docs/SkillAndOptionPredicates.md) and [three lookups](../../docs/CardLookups.md). The lookups add 306 complete body bytes.

Private receipts record the source and header hashes, tool identities, commands, outputs, addresses, sizes and exact bytes. The reconstructed DLLs have their own layout and exports. The comparison covers individual functions only. No game runtime test has been performed.

## Recipes and limits

Copy each of the [recipe templates](../../config/recipes/) from `*.example.json` to `*.local.json`. Replace the placeholder paths for the compiler, linker and `toolchainFiles` with local paths. Keep the pinned SHA-256 values. The November templates contain older example directory names. The gate checks file hashes and rejects missing or changed tools. The exact original compiler and flags remain uncertain.

Each recipe declares:

- One pinned target name from `config/targets.json`.
- `inputs`: C/C++ source and all local header/dependency paths relative to Decomp (absolute paths also work). Every source must appear directly in a build command.
- `buildProfile`: `msvc-x64-closed-v1`, the currently supported native build profile.
- `tools`: pinned `cc` and `link` executable paths; `toolchainFiles` pins the compiler's local dependency closure, including backends and configuration files.
- `commands`: argument arrays, with `{decomp}`, `{root}`, `{build}` and named tool placeholders. Commands run without a shell in a fresh build directory. Ambient MSVC `CL`, `_CL_`, `LINK`, `_LINK_`, `INCLUDE`, `LIB` and `LIBPATH` overrides are cleared.
- `output`: a newly generated PE/AMD64 DLL inside that attempt's build directory.
- `functions`: each has a name and separate original/rebuilt selectors. A selector uses `export`, PE `rva`, or explicit `va`, plus a supported boundary rule. Optional `size` must agree with the independently derived range.

The matcher supports constant queries and the fixed Steam 27397970 activation, position, registry, selection, [two-context activation](../../docs/ActivationContexts.md), [selection key](../../docs/SelectionKeys.md), [chain, column and field](../../docs/VisitorPredicates.md), [skill and option](../../docs/SkillAndOptionPredicates.md) and [card search and tuner](../../docs/CardLookups.md) manifests. PE runtime-function ranges (`boundary: unwind`) and ELF function-symbol sizes (`boundary: symbol`) do not prove reference destinations, exception behavior or all fragments, so these selectors are refused for matching. Unknown boundaries and supplied guesses are rejected. The parser retains PE/ELF metadata for inspection. There is no certified ARM64 compile profile yet.

A constant query requires an independently identified entry such as a PE export or runtime-function entry, or an ELF function symbol with a nonzero size. An arbitrary RVA containing return instructions is insufficient. Starting inside another known function range is rejected, even if the selected suffix looks like a complete leaf.

Any overlapping dynamic/base relocation rejects the range; unsupported relocation kinds reject the image. Equal raw bytes are insufficient for address-sensitive instructions: the same relative displacement at a different address can reference a different object. The leaf grammar excludes those instructions. There are no wildcard, relocation-masking, percentage-similarity, padding-filling or forced-match modes. General relocation-aware comparison requires new verified tooling.

The gate injects MSVC `/sourceDependencies` and requires the compiler-observed source/header set to equal the declared inputs. It checks fresh ordinary AMD64 COFF outputs and permits only the closed compile/link argument profile. Response files, prebuilt object/library inputs, forced includes, PCH, modules and unsupported compiler/linker options are rejected. Ambient option variables are cleared and identities are checked again after compilation.

Local static/delay DLL imports, known compiler backends and compiler configuration files are pinned. Windows system libraries remain a trusted boundary; this is not a hermetic operating-system image or runtime DLL-load trace. Source checks reject recognizable assembly, byte emission and section-allocation tricks, but they are conservative textual heuristics, not a complete C++ parser. Human source and tooling review remains required.

## Integrate and publish

From the Decomp repository root, `python Tools/refresh.py` runs tests, rebuilds every enrolled recipe, exports public data, and checks both snapshots. `python Tools/refresh.py --check` runs fixture tests and public consistency checks without private binaries.

`config/scope.json` defines the enrolled target-specific units. `Tools/Matching/integrate.py` rebuilds them all afresh and verifies their complete original ranges and body hashes. Previous accepted units cannot silently disappear or shrink. A successful integration writes sanitized `config/integration.json`; full receipts and attempt state stay under ignored `Results/Integration/`.

For a reviewed new recipe, use `enroll.py <local-recipe> --template <public-template> --source <primary-source>` first. It runs the compiler and verifies the real receipt before adding scope entries, binding the first recorded UTC time to retained local evidence. It does not update public progress. Then rebuild the full scope. A failed recipe cannot add enrollment, and a new unit cannot borrow the historical pilot's publication-date basis.

Both public exporters require the latest local integration to have passed. A failure leaves the last successful public snapshot intact and blocks new local export. Public `--check` validates source, scope, recipes, target and verification-tool identities, not the original binary itself. See [the matching policy](../../docs/MatchingPolicy.md) for the explicit trust boundary.

The refresh command first prepares `config/research.json` from the local CN reference evidence and deliberately wrong compile receipt. Integration also binds this sanitized record, so public reference counts and negative-control status cannot change independently of the accepted snapshot. For the individual commands, run `python Tools/export_progress.py --prepare-references` before integration.

## Next native source work

Use `Evidence/CN_10.10.1032/SharedExportContracts.json` for 154 verified CN host-name/shared-export anchors. Keep original symbols, CN reference names and inferred internal names distinct. Begin with small helpers, preserve source and native provenance, establish the entire compared boundary, then build and inspect failures. Reconstruct functions from behavior; copying native machine bytes into data arrays is not restoration.

For CN, `NativeBuildClues.json` records API 23/NDK r21d and mixed Clang 9.0.8/18.0.4 objects. Configure a specific NDK and try bounded ARM64 helpers before expanding. No Android compiler recipe has been certified. REA Wasm validation separately requires WABT 1.0.42 configured in its launch environment; that does not supply an Android compiler.

`Build/` holds replaceable attempt artifacts. `Results/` is the audit receipt; preserve a receipt together with its source/recipe/toolchain identities. Do not report a whole-engine completion percentage from this pilot.
