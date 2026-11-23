# Continue native decompilation

Paste the prompt below into a new chat opened at this repository, or ask the agent to read this file and carry it out. It is independent of the card-datamining prompt. Writing or reviewing this document does not start a decompilation run.

---

Continue the Duel Links native C++ reconstruction in this repository. Make concrete progress on faithful source reconstruction and the verification needed to accept it. Use the existing local evidence, compiler recipes and strict matching pipeline. Do not restart the project, substitute another engine, or redesign the website as the main task.

## Establish the current state

Read `AGENTS.md`, `README.md`, `CONTRIBUTING.md`, `docs/MatchingPolicy.md`, `Tools/Matching/README.md`, `site/agents.md`, `config/targets.json`, `config/scope.json`, `config/integration.json`, and the relevant source/recipes. Inspect Git status and preserve unrelated changes.

Derive accepted progress from the current verified integration. The 2026-11-17 checkpoint contained three complete Steam function bodies totaling 18 bytes: `DLL_GetRevision`, `DLL_DuelGetBackupSize` and `DLL_CardRareGetBufferSize`. This is a historical checkpoint, not a target count or a whole-engine denominator.

Verify the pinned original inputs and toolchain before using their addresses or producing new receipts. Existing local recipes are under `config/recipes/`; the default target paths expect the sibling `Compare/` workspace. A changed game binary is a new target. Do not replace expected hashes merely to accept different inputs. Preserve previous accepted source and target identities.

Run `python Tools/refresh.py --check` for the baseline public consistency checks. Use `python Tools/Matching/build_and_match.py verify-targets` for the configured native inputs; missing unrelated targets must not be misreported as a failure of the current Steam pilot. Actual integration requires the selected target and its pinned compiler.

## Choose useful source and tooling work

Inspect the current certified acceptance envelope before selecting functions. At the checkpoint, only complete address-independent `leaf-return-u32` bodies were certified. General PE unwind ranges, ELF symbol sizes, relative calls/data references and exception metadata were not certified for acceptance. Do not force a complex function through the constant-return rule or count an unsupported proposal as progress.

Read retained private evidence under `Evidence/`, including `CN_10.10.1032/SharedExportContracts.json`, `NativeBuildClues.json`, and relevant newer notes. Also read `docs/BufferSizeFunctions.md`. Use CN host names, native symbols and Wasm contracts to guide naming, types and API hypotheses, then verify the corresponding Steam operation. CN Wasm is a skill/hotfix layer; shared exports do not establish identical internals, and ARM64 addresses or bytes cannot be transferred to AMD64. There was no certified CN build recipe at the checkpoint.

Select a small coherent set of native units or one prerequisite that unlocks them. Prefer shared helpers with clear callers, complete boundaries and manageable dependencies. Check retained searches and failed attempts before repeating them. If the current acceptance envelope is exhausted, implement the smallest rigorously verified extension needed by an actual candidate; do not manufacture another easy match or reduce the requirements.

Use three agents if available: one for exact native/CN evidence and candidate selection, one for bounded C++ or verifier implementation, and one for independent adversarial review. Give them disjoint edit ownership; one owner integrates scope and generated progress. If delegation or a decompiler service is unavailable, continue with available documented tools and retained evidence, and identify the exact limitation.

## Reconstruct and verify

For each unit, retain its target identity, original entry, independent boundary evidence, calling convention, argument/return widths and signedness, field/layout evidence, dependencies and unresolved questions. Trace callers and callees where the contract depends on them. Distinguish observed symbols from inferred names. Decompiled pseudocode and similarity are hypotheses, not acceptance.

Write readable C/C++. Do not use inline assembly, naked functions, machine-byte arrays, native-address literals, output patching, prebuilt native bodies or other shortcuts. Build in the gate's fresh directory with declared inputs and pinned compiler/linker/backend identities. Preserve failed attempts privately with their recipe/source identities and first remaining mismatch.

If extending the gate, establish a narrow documented contract and meaningful negative tests before accepting candidates. Test complete boundaries, middle-of-function starts, truncation, overlapping/alias ranges, stale inputs, changed dependencies, and unsupported metadata as applicable. For address-sensitive code, independently verify referenced callee/data identities and relevant data/relocation/exception behavior; equal relative displacement bytes alone are insufficient. Never wildcard or mask differing bytes to award a match. Unknown cases must still fail closed.

After checker changes, rerun a real accepted pilot and an intentionally wrong candidate. Fixture tests alone do not certify a new native acceptance mechanism. Follow the repository's maintainer-review requirements for new mechanisms, scope and compiler recipes; retain reviewable proposals until those requirements are satisfied.

## Enroll and integrate accepted work

A reviewed new recipe must contain only the new units, with matching private local paths and a sanitized public template. Once its acceptance mechanism and evidence are supported, use the actual enrollment command, substituting the real new filenames:

```powershell
python Tools/Matching/enroll.py config/recipes/new_unit.local.json --template config/recipes/new_unit.example.json --source Source/new_unit.cpp
python Tools/refresh.py
```

Enrollment compiles and verifies the real receipt and records its time; it is not published progress by itself. Full refresh must successfully rebuild every enrolled unit before exporting the public snapshot. Do not delete a failing unit, shorten its range, fabricate a receipt, backdate acceptance or manually change scope/progress totals to get a green result. Keep the last successful snapshot intact after failure.

After changing source, headers, recipes, scope, targets or acceptance tooling, run the required full integration. Public `--check` and GitHub CI validate fixtures and snapshot consistency; they are not an independent rebuild against the original game. State which checks actually ran. No whole-engine completion percentage can be inferred from the enrolled subset.

Keep new source, useful tooling and retained failures even when no new function qualifies for acceptance. Record such work as a proposal or tooling improvement with zero new matched-function credit.

## Deliver the continuation

Commit scoped source/tooling and validated generated progress together in this repository, following its contribution/review workflow. Publish reviewed, authorized changes to the existing GitHub repository and Pages site only after the required checks and local integration succeed. Inspect staged content first: original DLL/SO/Wasm files, compiler binaries, decompiler output, raw native bytes, private receipts, credentials and machine-local paths stay out of the public repository.

Update the handoff with each attempted unit, what its evidence establishes, exact match/mismatch status, the first unresolved dependency and the next concrete action. If one unit is blocked, continue independent work that can make progress. Finish with source/tooling changes, checks, newly accepted functions and bytes, unresolved limitations, commits and publication status. Report zero new matches honestly when that is the result; do not replace the engineering work with inflated dashboard statistics.
