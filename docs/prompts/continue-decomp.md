# Continue native C++ reconstruction and feed verified findings into the Card Atlas

Use the existing local Duel Links offline workspace. This repository is `DLL Research/Decomp`. Its sibling `../Compare` holds comparison tools and local inputs. The private catalogue is `../../Card Datamines`. Ask the new session to carry out this prompt. Reviewing or editing the prompt alone starts no reconstruction.

---

Continue faithful native C++ reconstruction, verification and the associated Card Atlas work. Start with a short plan based on the saved state, then execute it. Use the private companion prompt `../../Card Datamines/prompts/continue-card-research.md` for card evidence, editorial rules, release checks, builds and offline reader tests. When both prompts are requested, run them as one coordinated session. If working from this prompt alone, prioritize native reconstruction and integrate supported findings into the local Atlas. If only the public source checkout is available, carry on with verifiable native work and identify the missing private inputs.

## Start one team

**Spawn exactly three subagents** in addition to the lead. Reuse an existing three-agent team if the companion prompt already started one. Do not start a second team. Reassign completed agents to the next independent task while work remains.

1. **Target evidence and candidate selection.** Verify Steam identities, available CN contracts, boundaries and callers. Check the installed card tables and release names against the archived inputs. Identify helpers whose semantics can resolve several open Atlas clauses.
2. **Implementation and effect tracing.** Own one bounded C++ candidate or a prerequisite verifier extension with its negative tests. Trace the relevant card branches from registration through the final game-state change. Keep proposals and candidate evidence available even if a unit cannot be accepted.
3. **Independent review and coverage.** Reproduce the target, dependency and boundary checks independently. Challenge proposed matches and review the card evidence, alternative explanations, unresolved clauses and reader regressions.

Assign disjoint edit ownership and separate private evidence outputs. The lead integrates accepted scope, receipts, generated progress and the private catalogue, then verifies both deliverables. If delegation or a decompiler is unavailable, state the specific limitation and pursue the remaining work locally.

## Establish the current state

Read `AGENTS.md`, `docs/Standards.md`, `README.md`, `CONTRIBUTING.md`, `docs/MatchingPolicy.md`, `Tools/Matching/README.md`, `site/agents.md`, `config/targets.json`, `config/scope.json`, `config/integration.json`, and the relevant source and recipes. Inspect Git status in each affected repository. Preserve local changes, untracked Atlas sources, ignored receipts, recipes and earlier failed attempts.

Read [pass 11](../2026-12-17-pass11.md), [pass 10](../2026-12-17-pass10.md), [pass 9](../2026-12-16-pass9.md), [pass 8](../2026-12-16-pass8.md), [pass 7](../2026-12-16-pass7.md) and [pass 6](../2026-12-16-pass6.md) and check Git for newer work. Derive accepted progress from the verified integration. On December 17, 2026 the active target was Steam `27397970`. Its three constant queries, 15 activation callbacks, three position checks, five single-owner registry conditions, five selection checks, six two-pointer callbacks, two selection key comparisons, nine scalar functions, two side helpers, one skill check and two option checks account for 53 functions and 1,284 bytes. Keep the three historical queries and 18 bytes in the regression build. Reproduce all twenty recipes, with 56 functions and 1,302 bytes across both builds. Ensure the deliberately wrong revision receipt is current for the checker before the release refresh. Preserve older failures.

The [two-pointer rule](../ActivationContexts.md) covers those six functions only. The additional [key rule](../SelectionKeys.md) covers two functions only. The [seven scalar rules](../VisitorPredicates.md) cover only the reviewed chain, column, field and position score predicates and the separate position column helper, score complement and recursive filter pair. The [side position rule](../SidePosition.md) covers the two functions using the 228-byte context only. The [skill and option rules](../SkillAndOptionPredicates.md) apply only to the 28-byte range predicate and the two seventh-argument checks. The remaining 4 of 25 intake trials cover 95 bytes. Start with the Native11 handoff, Remaining.json, RouteAudit.json and SideOwnership.json. Eight trials were pending on entry. Keep both pairs accepted in pass 11 in regression. Verify the indexed word and the next pointer in addition to the key and option cases. Keep the sole 0x90DD4E call and signed boundary controls in regression. Read Native9/ScoreRoutes.json. Check the earlier Native8 Initialization.json. Trace differentSelectionKey and optionLinked. The independent pass 9 review for signedThresholdSix covers only the 11-byte leaf at 0x93A8D0. Keep the other mode, seven alternatives and forwarding parents separate. Use Native7/Remaining.json for the prior diagnostic baseline. The separate 83-byte positionColumn helper at 0x2BBA00 passed review under position-column-helper-x64-v1. Keep its 14 calls and signed consumer checks in regression. See Native6/Boundaries17.json, StorageProof.json, ColumnProof.json, the Lead6/KeysAudit.json review and the earlier Native5 reviews. Verify owners, addresses taken as values, signed comparisons, boundaries and complete field reads before proposing further work. Keep the three separate state readers outside that count. Lead7/ReaderLink.json reproduces the earlier Lead6 check of the two real reference distances and Native6/Readback.json repeats the check. The middle body still compiles short. Check Native8/Initialization.json, Lead7/Packed.json and Native7/StorageMap.json before repeating any experiments. Use actual COFF symbol names to find the source ordinal. Never use section order or patch displacement bytes. Get separate maintainer review for each new rule, recipe or enrollment.

Check the installed DLL against `config/targets.json` before using offsets. The active target is `steam-27397970`. The legacy key `steam-current` is a historical regression input. Keep the historical files for comparisons. Preserve the active receipts, record any new build separately and recheck all table layouts, callers and boundaries before carrying a finding forward.

For full-file coverage use `Tools/measure_inventory.py` in IDAPython on the pinned DLL. IDA 9.2 reported 22,062 starts and 17,971,683 unique function bytes in two independent analyses. Compare the inventory digest and explain any changes. The counts estimate coverage of detected functions. They do not measure whole-game behavior.

Check the current standards version and run `python Tools/export_work_status.py --json` for the active inventory. Inspect a unit by exact name or RVA with `--unit`. Run `python Tools/refresh.py --check` for the public baseline. Run `python Tools/Matching/build_and_match.py verify-targets` against the configured inputs. Report target-specific failures separately. Verify local recipes under `config/recipes/` and the pinned compiler before producing receipts.

## Use the Card Atlas to choose useful native work

Read the companion prompt, private data and latest dated handoff in the local workspace. Use a fresh private evidence directory. Keep installed table changes separate from changes to the native registration list. Check the activation predicate, event, cost, selection and resolution through the final game-state change. Test both sides of each decisive condition against known controls. A blocked selection or a missing record can prevent an otherwise clear branch from running. State which path is supported. Preserve previous readings and evidence. Keep unreleased identities and all card-specific work in the private project.

## Choose useful source and tooling work

Inspect the current certified acceptance envelope before selecting functions. The November scan exhausted the known complete `leaf-return-u32` candidates. The active build also has the reviewed `activation-pair-x64-v1` rule for the exact manifest in `docs/ActivationPredicates.md`. A changed event failed at byte 6 and a wrong revision at byte 1. The position-table-x64-v1 rule applies only to indices 22, 23 and 25 under docs/PositionPredicates.md. The approval covered those three functions only. Review the latest private Native8 handoff, check the full set of owners, and obtain maintainer approval for any new rule, recipe or scope before enrollment. Run `python Tools/check_source.py` before submission. Resolve Q1–Q14, including a separate warning audit, then rerun the enrolled integration for native changes. Keep whole-image ABI, layout, data, initialization and full file equivalence as distinct future verification steps. General PE unwind ranges, ELF symbol sizes, relative calls/data references and exception metadata were not certified for acceptance. Do not force a complex function through the constant-return rule or count an unsupported proposal as progress.

Read retained private evidence under `Evidence/`, including `CN_10.10.1032/SharedExportContracts.json`, `CN_10.10.1032/NativeBuildClues.json`, and relevant newer notes. Read the latest private Wasm and named-group reviews. The two modules did not identify the pending CIDs directly. Use CN host names, native symbols and Wasm contracts to guide naming, types and API hypotheses, then verify the corresponding Steam operation. CN Wasm covers skills and hotfixes. Verify the Steam implementation independently of the ARM64 addresses, bytes and export names. There was no certified CN build recipe at the checkpoint.

Select a small coherent set of native units or a verifier prerequisite required by a real candidate. Use `docs/BufferSizeFunctions.md` to avoid repeating the exhausted constant-return scan. Prefer shared helpers with clear callers, complete boundaries and manageable dependencies. Check retained searches and failed attempts before repeating them. If the current acceptance envelope is exhausted, implement the smallest rigorously verified extension needed by an actual candidate. Preserve the full verification requirements.

## Reconstruct and verify

For each unit, retain its target identity, original entry, independent boundary evidence, calling convention, argument/return widths and signedness, field/layout evidence, dependencies and unresolved questions. Trace callers and callees where the contract depends on them. Distinguish observed symbols from inferred names. Use decompiled pseudocode and similarity to form hypotheses.

Write readable C/C++. Do not use inline assembly, naked functions, machine-byte arrays, native-address literals, output patching, prebuilt native bodies or other shortcuts. Build in the gate's fresh directory with declared inputs and pinned compiler/linker/backend identities. Preserve failed attempts privately with their recipe/source identities and first remaining mismatch.

If extending the gate, establish a narrow documented contract and meaningful negative tests before accepting candidates. Test complete boundaries, middle-of-function starts, truncation, overlapping/alias ranges, stale inputs, changed dependencies, and unsupported metadata as applicable. For address-sensitive code, independently verify referenced callee/data identities and relevant data/relocation/exception behavior. Equal relative displacement bytes alone are insufficient. Never wildcard or mask differing bytes to award a match. Unknown cases must still fail closed.

After checker changes, rerun a real accepted pilot and an intentionally wrong candidate. Fixture tests alone do not certify a new native acceptance mechanism. Follow the repository's maintainer-review requirements for new mechanisms, scope and compiler recipes. Retain reviewable proposals until those requirements are satisfied.

## Enroll and integrate accepted work

A reviewed new recipe must contain only the new units, with matching private local paths and a sanitized public template. Once its acceptance mechanism and evidence are supported, run the enrollment command with the actual new filenames.

```powershell
python Tools/Matching/enroll.py config/recipes/new_unit.local.json --template config/recipes/new_unit.example.json --source Source/new_unit.cpp
python Tools/refresh.py
```

Enrollment compiles and verifies the real receipt and records its time. Only the successful full integration can advance public progress. Full refresh must successfully rebuild every enrolled unit before exporting the public snapshot. Do not delete a failing unit, shorten its range, fabricate a receipt, backdate acceptance or manually change scope/progress totals to get a green result. Keep the last successful snapshot intact after failure.

After changing source, headers, recipes, scope, targets or acceptance tooling, run the required full integration. Public `--check` and GitHub CI validate fixtures and snapshot consistency. Report an original-binary rebuild only when that step ran locally. State which checks actually ran. No whole-engine completion percentage can be inferred from the enrolled subset.

Keep new source, useful tooling and retained failures even when no new function qualifies for acceptance. Record such work as a proposal or tooling improvement with zero new matched-function credit.

## Update and test the private Card Atlas

Record each useful card finding under the correct private evidence batch with its CID, target hash, caller, complete checked ranges, branch conditions, outcome and remaining uncertainty. A source match can still leave gameplay semantics unresolved. An independently traced outcome can improve the Atlas while the C++ candidate remains a proposal.

Follow the catalogue import and verification instructions in the companion prompt. Preserve the original 172 write-ups and earlier receipts. Update every affected card draft, source comparison, evidence and open question together. Test every registration for exactly one reader text and preserve the distinction between Steam, other editions, translations and incomplete reconstructions. Keep only unresolved leads in Research. Recheck the latest cache and source labels before changing card identities. If local evidence is available, rebuild from `../../Card Datamines` using the documented workshop tables and comparison report, then run the catalogue tests and `node --check dist/app.js`.

Open the root `Card Atlas.html` offline, compare it with `dist/Card Atlas.html`, search by CID and name, click different rows and verify the details and selected CID change. Test both numeric sorting directions, all three collections, filters and exports. Verify the workshop offset and any corrected group labels. Keep the offline catalogue and the owner-private Atlas separate from the public reconstruction site.

## Deliver the continuation

Commit each change separately with a descriptive title and body in the appropriate repository. Follow the contribution and review workflow. Inspect staged content before publication. Keep private Atlas data, original binaries, compiler files, decompiler output, native bytes, private receipts, credentials and machine-specific paths outside the public repository. Publish reviewed, authorized C++ changes to the existing GitHub repository and Pages site only after required checks and successful local integration. Use the private catalogue's own publication workflow and preserve its audience when authorized.

Update the handoff with attempted units, exact match or first mismatch, supporting evidence, remaining dependencies and the next concrete action. Continue independent work when one unit is blocked. Test the map at desktop and mobile widths, including all tile selections, keyboard controls, empty targets and the inventory. Report accepted functions and bytes, proposals, tooling changes, local checks, commits and publication status separately. Record card findings only in the private handoff. Report zero new matches when applicable.
