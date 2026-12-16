# Continue native C++ reconstruction and feed verified findings into the Card Atlas

Use the existing local Duel Links offline workspace. This repository is `DLL Research/Decomp`. Its sibling `../Compare` holds comparison tools and local inputs. The private catalogue is `../../Card Datamines`. Ask the new session to carry out this prompt. Reviewing or editing the prompt alone starts no reconstruction.

---

Continue faithful native C++ reconstruction, verification and the associated Card Atlas work. Start with a short plan based on the saved state, then execute it. Use the private companion prompt `../../Card Datamines/prompts/continue-card-research.md` for card evidence, editorial rules, release checks, builds and offline reader tests. When both prompts are requested, run them as one coordinated session. If working from this prompt alone, prioritize native reconstruction and integrate supported findings into the local Atlas. If only the public source checkout is available, carry on with verifiable native work and identify the missing private inputs.

## Start one team

**Spawn exactly three subagents** in addition to the lead. Reuse an existing three-agent team if the companion prompt already started one. Do not start a second team. Reassign completed agents to the next independent task while work remains.

1. **Target evidence and candidate selection.** Verify Steam identities, available CN contracts, boundaries and callers. Check the installed card tables and release names against the archived inputs. Identify helpers whose semantics can resolve several open Atlas clauses.
2. **Implementation and effect tracing.** Own one bounded C++ candidate or a prerequisite verifier extension with its negative tests. Trace the relevant card branches from registration through the final game-state change. Keep proposals and candidate evidence available even if a unit cannot be accepted.
3. **Independent review and coverage.** Reproduce the target, dependency and boundary checks independently. Challenge proposed matches and review the card evidence, alternative explanations, unresolved clauses and reader regressions.

Assign disjoint edit ownership and separate private evidence outputs. The lead integrates accepted scope, receipts, generated progress and the private catalogue, and verifies both deliverables. If delegation or a decompiler is unavailable, state the specific limitation and pursue the remaining work locally.

## Establish the current state

Read `AGENTS.md`, `README.md`, `CONTRIBUTING.md`, `docs/MatchingPolicy.md`, `Tools/Matching/README.md`, `site/agents.md`, `config/targets.json`, `config/scope.json`, `config/integration.json`, and the relevant source and recipes. Inspect Git status in each affected repository. Preserve local changes, untracked Atlas sources, ignored receipts, recipes and earlier failed attempts.

Derive accepted progress from the verified integration. On December 16, 2026 the active target was Steam `27397970`. Its three constant queries and 15 activation callbacks matched 422 bytes across 18 functions. Public progress shows only this Steam build. Keep the three historical queries and 18 bytes in the regression build. Never add them to current coverage. The complete integration includes both sets.

Check the installed DLL against `config/targets.json` before using offsets. The active target is `steam-27397970`. The legacy key `steam-current` is a historical regression input. Keep the historical files for comparisons. Preserve the active receipts, record any new build separately and recheck all table layouts, callers and boundaries before carrying a finding forward.

For full-file coverage use `Tools/measure_inventory.py` in IDAPython on the pinned DLL. IDA 9.2 reported 22,062 starts and 17,971,683 unique function bytes in two independent analyses. Compare the inventory digest and explain any changes. The counts estimate coverage of detected functions. They do not measure whole-game behavior.

Run `python Tools/refresh.py --check` for the public baseline. Run `python Tools/Matching/build_and_match.py verify-targets` against the configured inputs. Report target-specific failures separately. Verify local recipes under `config/recipes/` and the pinned compiler before producing receipts.

## Use the Card Atlas to choose useful native work

Read the private companion's active card data and latest dated handoff. The current batch is `Evidence/CardResearch/2026-12-16-steam-27397970/`. Preserve previous runs. Use a fresh directory for new analysis. Compare installed card files and decoded cache additions separately from native registrations. The December comparison found 76 new English cache entries and 94 new native registration keys, with no overlap.

Recompute the live collection totals from the offline reader. It contains 448 records, including the original 172 write-ups. Read the December continuation before using the November notes. A verified outcome moves a card to Datamined even when its timing, costs, other effects or name are open. Keep blocked selections conditional. Recheck old conclusions when a newer registration differs.

Use the latest unresolved clauses to select one or more shared operations. Check the exact build and consumer before accepting any interpretation.

- **Summon event dispatch and resolution.** For CID 24360 the Special Summon event selects one group 648 monster from hand or Deck. A separate opposing-Graveyard event can destroy an opposing card. Verify the battle-state exception and the inferred leave-field trigger for reviving up to two monsters. Use the saved ordinal and event-family traces as leads. Compare related timing work on 24333, 24345, 24356, 24370, 24371 and 24484.
- **Costs and movement.** Recheck the missing 32-byte and field selectors, especially when an outcome needs a target. Compare the old recovery rows with the new 25626 Xyz Material branch. Follow the controls for 25601’s damage and ATK gain, the successful return before the draw on 25602 and the different alternatives on 25608.
- **Identity.** Check new keyed records for 24321. Pack order alone is insufficient. Verify the name and property clues on 24524, 24559 and 24561 and the materials of the 25600 Fusion effect. Keep printed titles distinct from borrowed names.

- **Selector semantics.** Preserve source IDs, tested groups, named materials and membership as distinct facts. Steam group 11 is NeosMaterial. From workshop key 11 add one for the Steam group. The corrected workshop key 680 maps to Steam 681, cards mentioning “Endless Darkness”. Key 681 maps to Steam 682, whose printed meaning remains open at the checkpoint. Recheck newer evidence and the reader's stored labels. Keep current and historical rows separate when their behavior differs, including 25501/24418 and 25503/24420.

The companion prompt covers the whole partial inventory, the requested CID batch, five Rush reveals, Pride and Soul and other newly published cards. Share caller, selector and resolution evidence with that workstream. Preserve the difference between confirmed printed text, a proposed Steam identity, observed native behavior and a compiler-verified function.

## Choose useful source and tooling work

Inspect the current certified acceptance envelope before selecting functions. The November scan exhausted the known complete `leaf-return-u32` candidates. The active build also has the reviewed `activation-pair-x64-v1` rule for the exact manifest in `docs/ActivationPredicates.md`. A changed event failed at byte 6 and a wrong revision at byte 1. Next review the private Native2 filter proposals, which still need independently supported boundaries and a reviewed rule. Run `python Tools/check_source.py` before submission. General PE unwind ranges, ELF symbol sizes, relative calls/data references and exception metadata were not certified for acceptance. Do not force a complex function through the constant-return rule or count an unsupported proposal as progress.

Read retained private evidence under `Evidence/`, including `CN_10.10.1032/SharedExportContracts.json`, `CN_10.10.1032/NativeBuildClues.json`, and relevant newer notes. Read the new Lead2 Wasm and named-group reviews. The two modules did not identify the pending CIDs directly. Use CN host names, native symbols and Wasm contracts to guide naming, types and API hypotheses, then verify the corresponding Steam operation. CN Wasm covers skills and hotfixes. Verify the Steam implementation independently of the ARM64 addresses, bytes and export names. There was no certified CN build recipe at the checkpoint.

Select a small coherent set of native units or a verifier prerequisite required by a real candidate. Use `docs/BufferSizeFunctions.md` to avoid repeating the exhausted constant-return scan. Prefer shared helpers with clear callers, complete boundaries and manageable dependencies. Check retained searches and failed attempts before repeating them. If the current acceptance envelope is exhausted, implement the smallest rigorously verified extension needed by an actual candidate. Preserve the full verification requirements.

## Reconstruct and verify

For each unit, retain its target identity, original entry, independent boundary evidence, calling convention, argument/return widths and signedness, field/layout evidence, dependencies and unresolved questions. Trace callers and callees where the contract depends on them. Distinguish observed symbols from inferred names. Decompiled pseudocode and similarity are hypotheses, not acceptance.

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

Follow the catalogue import and verification instructions in the companion prompt. Preserve the original 172 write-ups and earlier receipts. Update the active card text, evidence and open questions together. Keep only unresolved leads in Research. Recheck the latest cache and source labels before changing card identities. If local evidence is available, rebuild from `../../Card Datamines` using the documented workshop tables and comparison report, then run the catalogue tests and `node --check dist/app.js`.

Open the root `Card Atlas.html` offline, compare it with `dist/Card Atlas.html`, search by CID and name, click different rows and verify the details and selected CID change. Test both numeric sorting directions, all three collections, filters and exports. Verify the workshop offset and any corrected group labels. Keep the offline catalogue and the owner-private Atlas separate from the public reconstruction site.

## Deliver the continuation

Commit each change separately with a descriptive title and body in the appropriate repository. Follow the contribution and review workflow. Inspect staged content before publication. Keep private Atlas data, original binaries, compiler files, decompiler output, native bytes, private receipts, credentials and machine-specific paths outside the public repository. Publish reviewed, authorized C++ changes to the existing GitHub repository and Pages site only after required checks and successful local integration. Use the private catalogue's own publication workflow and preserve its audience when authorized.

Update the handoff with attempted units, exact match or first mismatch, supporting evidence, remaining dependencies and the next concrete action. Continue independent work when one unit is blocked. Report accepted functions and bytes, proposals, tooling changes, card findings and open CIDs, local checks, commits and publication status separately. Report zero new matches when applicable.
