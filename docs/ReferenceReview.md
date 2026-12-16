# Workflow references and matching rules

The Duel Links workflow follows Momus Digital’s [Fallout 3 reconstruction method](https://f3decomp.com/how) and the earlier [New Vegas project](https://www.fnvdecomp.com/). We wrote the Duel Links tools independently. Each match requires a successful compile, a byte comparison and a rebuild of the entire enrolled scope.

## November 17, 2026 review

Fallout 3 was still accepting contributions. Its contributor and agent guides described version checks, bounded tasks, local compilation, host verification and attribution. The [New Vegas repository at 402ce2c](https://github.com/momusdigital/fnv_decomp/tree/402ce2c8e41cd587d79376ab0e497d330ce94e61) provided a public implementation to inspect. The review covered its README, build and comparison tools, function boundaries, CI workflow and license.

The New Vegas comparator checks where supported COFF relocations point. Its pull request checks also cover dependent translation units and exception-handling references. Those checks target x86. General reference resolution remains open for our Steam AMD64 and CN ARM64 builds.

In November the Duel Links matcher accepted only complete, address-independent constant returns. The Steam 26718015 [revision and buffer queries](BufferSizeFunctions.md) matched three functions totaling 18 bytes.

## December 16, 2026 update

The [Fallout 3 report](https://f3decomp.com/how) records the close of contributions on November 21 and links to the [published source](https://github.com/momusdigital/f3_decomp). The [Fallout 4 checklist](https://f4decomp.com/standards) also informed our [source standards](https://elderlich.github.io/Duel-Links-Decomp/standards/).

On Steam 27397970 the pinned MSVC 14.44.35229 toolchain matched three constant queries plus [15 activation callbacks](ActivationPredicates.md) and [three position checks](PositionPredicates.md). Those first 21 matches covered 452 bytes. See the [public report](https://elderlich.github.io/Duel-Links-Decomp/progress/) for the latest verified totals. The November build remains a separate regression check.

| Observed mechanism | Duel Links implementation |
| --- | --- |
| Compiler verification | The native gate compiles declared source with pinned tools and compares original and rebuilt bytes. |
| Canonical function extents | Scope records identify target, entry, boundary and size. Uncertain boundaries do not earn progress. |
| Reference checks | The [matching policy](MatchingPolicy.md) allows complete constant returns and the reviewed activation manifest. The latter checks each table pointer and relocation, then compares the original, object and linked bodies. |
| Header changes rebuild dependent units | Full integration rebuilds every enrolled unit, including shared-header consumers. No incremental shortcut is needed at the current scale. |
| Integration | A successful full build supplies the published results. Each accepted target range counts once. |
| Build identity | SHA-256, size, architecture and format identify each original file. Each build requires its own comparison. |
| Credits | The [contribution ledger](../config/contributions.json) links contributor and tool credits to original enrollment receipts. The two views describe the same work. |
| Contribution workflow | The [agent guide](../site/agents.md) explains the local commands and GitHub pull request process. |

## What remains open

The original compiler and link settings remain unresolved. General COFF relocation handling, data-object equivalence, exception tables, function fragments, original section layout and whole-image reproduction still need validation.

The maintainer compares the original binaries locally. GitHub CI checks that the committed code and evidence agree. It cannot independently repeat the native comparison without the private inputs.
