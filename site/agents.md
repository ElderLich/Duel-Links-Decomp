# Duel Links Decomp · instructions for agents and contributors

Our goal is to rebuild the complete Windows x64 `duel.dll` from readable C++ and verify the result against a pinned Steam build. Each accepted function contributes to that goal. The current build verifies enrolled functions in small linked DLLs. A complete replacement DLL remains future work.

[Repository](https://github.com/ElderLich/Duel-Links-Decomp) · [Coverage](https://elderlich.github.io/Duel-Links-Decomp/progress/) · [Match ledger](https://elderlich.github.io/Duel-Links-Decomp/progress/matches/) · [Enrolled map](https://elderlich.github.io/Duel-Links-Decomp/progress/scope/)

## 1. Start with the checked-out revision

Read the repository's [AGENTS.md](https://github.com/ElderLich/Duel-Links-Decomp/blob/main/AGENTS.md), [contribution rules](https://github.com/ElderLich/Duel-Links-Decomp/blob/main/CONTRIBUTING.md), [standards v2](https://github.com/ElderLich/Duel-Links-Decomp/blob/main/docs/Standards.md) and [matching policy](https://github.com/ElderLich/Duel-Links-Decomp/blob/main/docs/MatchingPolicy.md). Check for a newer revision before submitting. If the hosted guide and working tree differ, reconcile them against the branch being reviewed.

Use the existing checkout where available. Otherwise clone once.

```powershell
git clone https://github.com/ElderLich/Duel-Links-Decomp.git
cd Duel-Links-Decomp
```

From the repository root, use Python 3.11+ and Node.js. The Python checks use the standard library.

```powershell
git status --short --branch
git log -5 --oneline
python Tools/export_work_status.py
python Tools/refresh.py --check
node --check site/app.js
```

The status command reads the public ledger, target digest, IDA inventory, integration identity and rule totals. Use `--json` for automation. `--check` runs tests and checks consistency without game files. Both commands leave published counts untouched. Public work can improve synthetic tests, source review, documentation and tooling even without a private DLL.

## 2. Choose one task and avoid collisions

1. Check [open issues](https://github.com/ElderLich/Duel-Links-Decomp/issues) and [pull requests](https://github.com/ElderLich/Duel-Links-Decomp/pulls), then inspect `config/scope.json` and the relevant history. Coordinate the target, complete entry RVA, files, dependency and owner. Use GitHub only with authorization to post. There is no separate job server, signup token or remote compiler.
2. Start by reproducing an enrolled function. Try `python Tools/export_work_status.py --unit positionTwelve` or `python Tools/export_work_status.py --unit 0x2a8230 --json`. A successful lookup gives the source, complete length, boundary rule and recipe template. Reproductions receive no duplicate credit.
3. For new work, select a complete unit or the missing verification capability it needs. Missing ledger entries may be unknown, privately under review or blocked. Establish the boundary on the actual binary before proposing a unit. Check for aliases, shared tails, thunks and similar bodies elsewhere.
4. In a team, divide evidence, implementation and independent review among separate owners. Keep caller notes and failed attempts private. A single integrator owns shared manifests and regenerated outputs. On handoff, record the target, attempted change, result and next falsifiable test.

## 3. Reproduce the local build

Use your own authorized copy of the exact target. Read [the build guide](https://github.com/ElderLich/Duel-Links-Decomp/blob/main/Tools/Matching/README.md), `config/targets.json` and `config/recipes/`. The current Steam target is `steam-27397970`. The legacy key `steam-current` selects a regression binary. Never overwrite an older target to accommodate an update.

Use Windows x64 and the specified MSVC 14.44.35229 tools for the native recipes. Configure an ignored `.local.json` file for each `.example.json` template. Change installation paths only. Confirm compiler, linker and backend digests. Preserve inputs, flags, headers, include order and environment restrictions. The original developer toolchain remains under investigation.

```powershell
python Tools/Matching/build_and_match.py verify-targets
python Tools/check_source.py
python Tools/Matching/build_and_match.py run config/recipes/steam_27397970_revision.local.json --report Results/steam_27397970_revision.json
```

The first command audits all four configured images. The example compile requires the active Steam DLL and its recipe. Full integration also rebuilds the previous enrolled Steam target. For private path overrides, use `python Tools/refresh.py --targets config/targets.local.json` when running full integration. Never amend target hashes to bypass a failed check.

## 4. Work through the function

- **Establish the contract.** Inspect the complete original boundary, callers, return consumers and dependencies. Derive argument and return widths, signedness, calling convention and field layout. Test both branches, boundary values and realistic counterexamples. Keep symbols observed in the target separate from names inferred through ARM64, Wasm, strings or a neighboring build.
- **Write the smallest faithful implementation.** Use the shared declarations in `include/`. Keep the real translation unit and surrounding functions intact. Current recipes support complete constant queries and eighteen fixed manifests for activation pairs, position callbacks, registry conditions, selection checks, activation checks with a second descriptor, selection key comparisons, a chain ID check, a column check, two field ID checks, a shared skill predicate, two seventh-argument option checks, a signed position score, the position column helper, a score complement, two recursive filters, two side helpers, one option value and one option link check. New scope, rule families, compiler profiles and recipes require maintainer review. No blanket approval extends to a similar body.
- **Run source review.** Follow all [fourteen standards](https://elderlich.github.io/Duel-Links-Decomp/standards/). Q1–Q3 protect implementation integrity. Q4–Q6 cover field, type and symbol ownership. Q7–Q9 cover build context, source grouping and naming. Q10–Q12 cover comments, diagnostics and origin. Q13–Q14 cover comparison builds and equivalent rewrites. Resolve blocks and explain every advisory.
- **Compare complete bodies.** In a fresh build directory compare the original, emitted object section and linked function. Require verified dependencies, boundaries, lengths and byte equality. Deliberately change a meaningful constant or comparison and verify rejection. Preserve the first difference privately. Restore the faithful implementation before integration.
- **Rebuild the enrolled set.** Run `python Tools/refresh.py` after native changes. This rebuilds all enrolled recipes, generates the sanitized exports and checks the pages. If the work only affects the website, run `python Tools/build_site.py`, then `python Tools/refresh.py --check` and the JavaScript check. Inspect the diff. Publish only verified outputs with authorization.

## 5. Interpret the result

| Observation | Next action |
| --- | --- |
| Source check failed | Fix the reported file and rule. Add a minimal regression fixture for a checker defect. |
| Unknown target or compiler | Recheck the version and hashes. Archive a new target separately. |
| Build error or warning | Check the pinned tool environment, declarations and dependency list. Preserve the log privately. |
| Body differs | Report the first differing offset, the lengths and the suspected cause without a byte dump. |
| Unsupported boundary or reference | Propose a narrowly tested verifier extension. Keep the candidate uncounted. |
| Local match breaks integration | Check other units, shared headers and link context. Leave the failure visible and retain the prior good snapshot. |
| CI passes | Public facts are consistent. A maintainer still reproduces native work locally. |
| Full local integration passes | Review the sanitized evidence, scope, credits and publication diff before release. |

## 6. Submit a reproducible change

Use the repository PR template. Record the base commit, standards version, target, unit, evidence for boundaries and ABI, source and dependencies, warning check, negative control, first failure or exact result, integration ID and open questions. State which checks were unavailable. Record supported contributor and model attribution only. Preserve the distinction between the author and assisting tools.

Do not upload original binaries, compiler files, disassembly, raw game bytes, private receipts, unpublished card analysis, machine paths or credentials. Follow hosting limits and retry instructions. Use separate commits for independent changes. A reviewer should be able to reproduce the conclusion using authorized local inputs.

## 7. Work toward the whole DLL

Track **detected function coverage**, **verified enrolled units** and **whole-image reconstruction** separately. The IDA inventory counts distinct function starts and the union of body ranges. It leaves out unassigned executable areas, data and image metadata. A fully matched enrollment can still cover very little of the DLL.

Work outward from proved functions to shared declarations, references, globals, caller graphs, unwind information, translation units, imports, exports and runtime initialization. Future whole-image verification must link a reproducible DLL, check the exported ABI and image layout, account for every differing region and test behavior with controlled regression cases. Claim byte identity for the full DLL only after a complete file comparison succeeds. Keep the original binary and generated native builds private.

The [F4 agent guide](https://f4decomp.com/agents.md) inspired this workflow. The Duel Links project uses local verification and GitHub review. Its accepted unit records, regression targets and contribution history are authoritative.
