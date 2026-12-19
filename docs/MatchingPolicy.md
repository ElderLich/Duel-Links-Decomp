# What earns a match

A model may suggest incorrect code. It cannot award itself a match. A candidate must pass a real compile and the acceptance pipeline below.

1. Verify the original file's SHA-256, byte count, architecture and format against the reviewed target configuration.
2. Compile the declared readable C/C++ using the pinned compiler, linker and required backend components in a fresh build directory. Reject undeclared dependencies, prebuilt input objects and unsupported build profiles.
3. Derive both complete native ranges using a supported boundary rule. Check the original entry and byte count against the enrolled scope.
4. Compare every byte. A size difference, unknown reference or one wrong byte is a failure. No similarity threshold, wildcard bytes, forced acceptance or partial-region credit exists.
5. Rebuild **all** enrolled units. A failure prevents a new integration snapshot from replacing the last successful one and blocks local progress export.
6. Export public facts from that integration, then validate their hashes and totals in a clean checkout. Review source and proof together before publication.

## Current acceptance envelope

The `leaf-return-u32` rule accepts complete address-independent constant returns. It establishes the constant-return bodies of Steam's `DLL_GetRevision`, `DLL_DuelGetBackupSize` and `DLL_CardRareGetBufferSize`. General PE unwind ranges and ELF symbol sizes remain useful inventory evidence, but are not sufficient acceptance proofs.

A second rule, `activation-pair-x64-v1`, covers exactly [15 internal callbacks](ActivationPredicates.md) on Steam 27397970. Each entry must have its reviewed card ID, pointer field, relocation and complete size. The matcher checks reachable instructions, returns, local branches, padding and competing entries. It compares all bytes of the original, a single compiler object and the linked exports. Unknown instructions, external references, partial lists and mixed recipes fail. Names are inferred.

The `position-table-x64-v1` rule covers [slots 22, 23 and 25](PositionPredicates.md) on that same target. The matcher checks the extent of the 59-entry table, each unique relocated owner, register-only instruction forms, the complete range and padding. It requires the exact source, three object symbols and three linked exports. Integration reads the original, object and linked files again to validate the receipt. Other slots and stack-based predicates require separate review.

The `registry-condition-x64-v1` rule covers [five single-owner registry conditions](RegistryConditions.md) at offset 24. The exact ordered entries share a pinned recipe. Check ownership, caller evidence, complete ranges and all three byte streams. A different offset, new entry or larger manifest needs fresh review.

The `selection-condition-x64-v1` rule covers [five selection checks](SelectionConditions.md). It requires all thirteen selector references, their four wrappers, the two argument producers and an independent endpoint for the 16-byte callback. It accepts only the reviewed fifth-argument access and the exact fixed manifest.

The `activation-context-x64-v1` rule covers [six activation checks](ActivationContexts.md). Verify both descriptor arguments, 29 relocated owners and all 31 paths. Preserve the address comparison and the independent endpoints of the adjacent functions.

The `selection-key-x64-v1` rule covers [two selection key comparisons](SelectionKeys.md). Verify four primary rows, three visits and the full lifetime of the sixth argument. A new wrapper or a different argument contract needs separate evidence.

The [three scalar predicate rules](VisitorPredicates.md) are independent. `chain-id-x64-v1` requires one bounded chain visitor and its unique wrapper. `position-column-x64-v1` requires slot 52 and all six dispatch sites. `field-id-x64-v1` requires both reviewed owners, the replacement decision and all seven positions. Each rule pins the complete source and recipe. No additional predicate may share these manifests.

The [position column helper](VisitorPredicates.md#column-helper) has its own `position-column-helper-x64-v1` rule. Require all 14 calls in seven parents, absence of incoming pointers, the full signed domain and the observed reflection and return semantics. Keep this 83-byte body distinct from the 67-byte column predicate.

The [score complement](VisitorPredicates.md#score-complement) uses `score-complement-x64-v1` for the one 18-byte function at `0x8E1710`. Verify the sole direct call, the complete reviewed scoring arm, signed cap and low-word subtraction. No part of its parent is enrolled.

The [recursive filters](VisitorPredicates.md#recursive-filters) use `recursive-filter-x64-v1` for exactly the 19-byte and 9-byte leaves at `0x8EA540` and `0x95AF20`. Both entries share one recipe. Check the three dword inputs, both recursive routes, identity comparisons and forwarded pointers against the fixed caller set. Verify the signed position comparison, full index and dword returns. Recheck both the object and linked image during integration.

The [side helpers](SidePosition.md) use `side-position-x64-v1` for exactly the 19-byte setter and 22-byte predicate at `0xBA8BA0` and `0xBA8C50`. Bind the header and implementation in the same recipe. Recheck the initialization, object size, copies, stride, index, stores, signed comparison, caller witnesses and transfer graph. No other context operation is accepted.

The [signed position score](VisitorPredicates.md) has its own `position-score-x64-v1` rule. The complete owner and alias tables, both side paths, primary wrapper, visitor mode, argument widths and signed ranking are required for its single 11-byte function. No visitor or alternative score is enrolled by this rule.

The [skill and option rules](SkillAndOptionPredicates.md) have separate manifests. `skill-range-x64-v1` requires both skill contexts, both lists and the alternate routes. `option-seventh-x64-v1` requires the four row owners, alias exclusions, all dispatcher callers and full dword forwarding. These scopes contain one and two functions respectively.

Two additional [option callbacks](SkillAndOptionPredicates.md#option-rows-and-values) have separate decisions. `option-value-x64-v1` accepts only `nextValue` at 0xE1F760. Bind the shared descriptor declaration and verify the +40 owner, both reaching definitions, 18 argument positions and the full result store. `option-linked-x64-v1` accepts only `optionLinked` at 0xE14850. Bind the option header, all 93 +16 owners, four dispatch callers, argument 14 and both pointer widths. Each manifest requires the exact target, complete leaf, compiler profile and dependency set. Preserve the alternate tables, remappings and identity comparisons in the checks. Neither decision admits a related callback.

The [card searches](CardLookups.md) use `card-search-x64-v1` for exactly the 95-byte and 107-byte functions at 0x22D7E0 and 0x22D840 on Steam 27397970. Verify both together, including the setter and consumer anchors, full control flow, both runtime-function records, the shared unwind description and the associated COFF metadata. Both bodies must be free of external references.

The [tuner count](CardLookups.md) uses `tuner-count-x64-v1` only for the 104-byte switch at 0x316780 on that Steam target. Check the export tail, parent functions, caller evidence, both neighboring boundaries and all cases and returns. Each lookup recipe pins its source and compiler profile. Require complete equality between original, object and linked code during integration.

The [tuner mode](CardLookups.md#tuner-mode) uses `tuner-mode-x64-v1` for the single 120-byte Steam 27397970 body at 0x3167F0. Check the five caller functions, both neighboring extents, the signed case partition and all return paths. Reject aliases, interior entries, metadata overlaps and external references. The mode and count recipes cannot share a manifest.

Identical bytes alone are unsafe for code with relative references at different addresses: the same displacement can point to different callees or data. A future general matcher must reconstruct and verify those targets, all relevant data, exception metadata and fragments. Until then such candidates fail closed.

Compiler-produced dependency information checks which source/header inputs were used. The closed build profile and source checks reduce accidental or deliberate byte-emission shortcuts. They are not a proof that arbitrary C++ is benign, or that a determined maintainer cannot alter the trusted tools. Source and tooling review remain part of acceptance.

The [four Steam callback rules](2026-12-18-pass19.md) each bind a single entry to its target, adjacent ranges, owners, caller evidence, exact source and header, and approved recipe. The event check alone permits the preceding function to end at its first byte, with a verified terminal jump away from the join. Reject alternate entries, missing owners, partial bodies, overlapping metadata, changed field widths, extra relocations and mixed recipes. Preserve raw equality of the complete original, COFF and linked bodies. This gives no general permission to accept unanchored leaves or resolve external references.

The [opponent event seven check](OpponentEventSeven.md) uses `opponent-event-seven-x64-v1` only at `0x7035E0` on Steam 27397970. Validate both adjacent unwind bodies, all 13 blocks, the sole direct caller, 40 stored pointers and 40 keyed paths. Require the exact 200 bytes in Steam, the COFF object and the single linked export. The auxiliary table and the wrapper have different roles.

The [card classification rule](CardClassification.md) covers only the 415-byte leaf at `0x22FF20` on Steam 27397970. Verify the three calls to its preceding wrapper, the 264 transfers to this function, both gaps, the next unwind entry and the complete 95-instruction tree. The wrapper remains outside the rule.

The [three property readers](RecordProperties.md) share the record-property-bits-x64-v1 rule and one recipe. Require exactly three 24-byte entries at 0xCCF940, 0xCCF960 and 0xCCF980. Bind the 80-byte declaration, original field loads, six verified calls and both gaps. Only the bodies count.

The [two group readers](RecordGroups.md) use record-group-checks-x64-v1 at 0xCCF9A0 and 0xCCFA20. Require the revised shared record, both callers, both complete bodies and the isolated 94-byte layout. Count 38 and 46 bytes. Exclude the separate intervening function.

The [three mask queries](MaskQueries.md) use mask-queries-x64-v1 for 0x23EFC0, 0x23F020 and 0x23F0F0. Require the exact three functions, both neighbours, all 422 direct callers and the verified source and recipe. Count 351 body bytes in the 374-byte isolated layout.

The [record flag classifiers](RecordFlags.md) use record-flag-checks-x64-v1 for 0xCCF620, 0xCCF760, 0xCCF800 and 0xCCF8A0. Require both record fields, the four complete bodies, the 22 direct calls and the separate intervening witness. Count 587 bytes in a 620-byte layout.

The [indexed reader](IndexedFlag.md) uses record-flag-index-x64-v1 for 0xCCF6B0 only. Require its two headers, 19 selector assignments, enclosing witnesses, raw object and linked comparisons. The accepted contract covers only selectors 0 through 31.

The [graveyard filter and choice output](GraveVisitAndChoice.md) each have a separate reviewed policy. `grave-visit-filter-7642-x64-v1` covers 51 bytes at `0x758BF0`. `choice-output-x64-v1` covers 229 bytes at `0x4E5A00`. Only these two joins admit the immediately preceding return with its exact independently checked function. Require the registered owners, complete bodies and all three sets of raw bytes.

## Scope and counting

Scope is a reviewed list of target-specific native units, not a count inferred from the largest card ID, exports, Wasm imports or `.pdata` entries. Accepted entries cannot quietly disappear or shrink during integration. Aliases and overlapping ranges cannot inflate the totals.

An enrolled-scope percentage describes that list only. The full report uses 22,062 detected functions and 17,971,683 unique body bytes in Steam 27397970. The analysis can miss code. CN naming references, decompiled pseudocode and card research are never added to matched-source totals.

Daily charts use first-recorded acceptance dates, not the day a snapshot is regenerated. Rebuilding a unit again earns no additional function or byte credit. Unknown historical contributors and models stay unattributed. The site has no visitor collection or billing telemetry.

The initial revision pilot retains its historical published-snapshot date. New entries use `Tools/Matching/enroll.py`, which compiles the reviewed recipe, verifies the actual receipt and records the UTC time after that result. Full integration checks the retained enrollment receipt for newly added units and recompiles the entire scope. Enrollment by itself is not published progress. Later rebuilds cannot rewrite the first recorded day.

## Trust boundary

The original game binaries and exact compiler are local inputs. Full integration verifies against them on the maintainer's machine. Public CI runs fixture tests and validates snapshot consistency; it does not possess or execute the game and cannot independently reproduce the original comparison.

Hash commitments detect stale inputs and accidental editing, but do not authenticate who ran a build. The current public receipt is a maintainer-published record, not a signed independent attestation. No absolute claim of hallucination prevention is made: unsupported or uncertain work must remain uncounted, and defects in the checker itself require review and regression tests.

The current result is function-body reconstruction, not original-source recovery, whole-DLL identity, runtime equivalence of an entire engine, or a playable replacement.
