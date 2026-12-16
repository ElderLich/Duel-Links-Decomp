# Duel Links reconstruction standards · v2

Effective 16 December 2026. These rules apply to maintainers, contributors and agents working on the Steam x64 DLL. The [F4 standards](https://f4decomp.com/standards) inspired the numbering. Duel Links has its own targets, source review, evidence requirements and local verification tools.

Read this with [the matching policy](MatchingPolicy.md). A byte match can still fail review. A clean source check can still fail to match. For each proposal, record the base commit and standards version. Use the same revision of the checker and symbol declarations during review. If the branch changes, explain what changed, update the branch and rerun checks before accepting it.

## How to apply a rule

Run `python Tools/check_source.py` from the repository root. The diagnostic includes the file, line, rule and suggested fix. A block stops the normal refresh. A review finding requires evidence and an explicit resolution in the PR. The checker uses patterns and cannot prove author intent, ABI, licensing or behavioral equivalence. Reviewers enforce the full text below even when the tool finds nothing.

### Q1 · Let the compiler implement the logic

**Block** pragmas, barriers, dummy work, artificial helper boundaries or storage qualifiers chosen to manipulate code generation. Avoid trigraphs, continued source lines and inline MSVC pragmas. The checker rejects these forms and flags volatile or noinline declarations for inspection. Keep a qualifier only where the underlying contract independently justifies it. Never vary approved flags silently.

### Q2 · Reconstruct instructions from source

**Block** assembly, naked entry points, byte arrays used as executable bodies, post-link modifications, linker directives in source, fixed game addresses and precompiled implementations. Use declared functions and data with proved linkage. A call whose relocation cannot be verified stays pending. Keep RVAs in the evidence and manifest.

### Q3 · Replace decompiler artifacts

**Block** register aliases, synthetic temporaries and extraction macros that merely restate a disassembly. Express the operation with the right integer width, signedness and lifetime. For example, a signed upper-bound test must still accept negative inputs when the original comparison does. Preserve observable side effects and evaluation order.

### Q4 · Prove each field

**Review** offset arithmetic against multiple accesses and an independent layout source. Use named members, fixed-width types and layout assertions for shared structures. Describe verified padding as unknown storage. Reject type punning or a guessed field used to force a desired encoding. Keep unresolved experiments out of accepted source.

### Q5 · Maintain one shared declaration

**Review** definitions in translation units against `include/`. Block duplicate or incompatible layouts, local replicas of shared types and mismatched calling conventions. Put reusable definitions in a reviewed header, identify all consumers and rebuild them. A forward declaration is sufficient for an opaque pointer if the code never dereferences it.

### Q6 · Identify one complete implementation

**Integration and review.** Key work by target digest and entry RVA. Check aliases, all chunks, owners and overlaps. Preserve real export spellings. Distinguish overloaded functions by the complete signature. Resolve conflicting names or duplicate definitions before enrollment. Identical bytes at a second address require independent ownership evidence. Never count shared code twice.

### Q7 · Reproduce in the enrolled build

**Integration.** Compile declared sources and headers using the pinned tools. Compare complete original, COFF and linked bodies. Require a real negative control and a fresh rebuild of all enrolled recipes. An isolated match earns no credit. If another unit regresses, keep the failure and fix the source or dependency that caused it.

### Q8 · Preserve translation unit evidence

**Review.** Group related definitions where caller evidence, shared declarations and the build recipe support the grouping. Reject artificial file splits or wrappers added solely to improve code generation. Document inferred groupings and compiler uncertainty. A set of linked test DLLs still leaves the complete original translation units and final image layout to reconstruct.

### Q9 · State the source of a name

**Review.** Prefer a verified export or symbol. Otherwise give a concise descriptive name and record the caller, RTTI, binding or other evidence behind it. Mark inferred names and unresolved terminology. A CN host binding is a lead for Steam and requires its own mapping. Replace address placeholders before presenting a name as recovered.

### Q10 · Keep native comments useful

**Block** machine paths, personal contact data, authoring tool attribution, copied decompiler text and private evidence in native source. Describe invariants, counterintuitive edge cases and the reason for a declaration. Put authorized contributor and model credit in the PR and contribution records. Do not invent dates, model labels or usage numbers.

### Q11 · Resolve build diagnostics

**Review the log.** Fix compiler and linker warnings before acceptance. Reject suppressed diagnostics and edits that hide them. For a separate diagnostic build, use MSVC warning level 3 or higher with the same headers and defines. Keep the approved acceptance recipe intact. Record the command and outcome independently. A missing diagnostic log leaves this review open.

### Q12 · Preserve origin and licensing

**Review.** Use original reconstruction work and authorized reference material. Reject leaked source, game assets in source form, copied middleware and unidentified library code. Identify compiler runtime and library routines separately from game code. Any proposed dependency needs its origin, version, license, build inputs and maintainer review. An exception in another project grants no permission here.

### Q13 · Test another build

**Review.** When a counterpart exists, pair it using exports or independent caller evidence. Compare layouts, constants and argument use. Explain moved functions and divergent behavior. Keep per-target recipes and receipts separate. If the second build lacks a counterpart, document the search and uncertainty. ARM64 and Wasm evidence cannot substitute for a Steam object comparison.

### Q14 · Disclose equivalent rewrites

**Review.** Explain any change in expression shape, branching, loop form or temporary lifetime chosen for code generation. State why signed overflow, aliasing, narrowing, short-circuit evaluation and side effects remain valid. Record unresolved cleanup in the PR. A native comment beginning with `Q14:` also raises an advisory. Reject undefined behavior and optimizer tricks under Q1.

## Maintaining the rules

For a policy change, update this version, the checker version, the public guide and affected examples together. Add a failing case and a legitimate near miss for each automated check. Rerun the public tests and inspect existing accepted source. A change to native source, dependencies, scope, recipes or acceptance logic also needs fresh full integration. Never erase a historical failure or grandfather a new acceptance through an older rule.

Version 2 adds preprocessor, diagnostic suppression, source privacy and decompiler checks. It documents the evidence required for all fourteen rules. Existing native unit scope and toolchain approval remain unchanged.
