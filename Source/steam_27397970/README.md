# Steam 27397970 source

This directory contains 62 [enrolled Steam functions](../../site/progress.json) across 27 source files. The other two share [buffer_sizes.cpp](../buffer_sizes.cpp). The three folders below hold the remaining 1,294 implementations tested with substitute dependencies. Use the per-function results in each folder to check the actual comparison before relying on a particular body.

| Source | Entries | Original bytes | Contents |
| --- | ---: | ---: | --- |
| [Callbacks](callbacks/README.md) | 30 | 1,851 | Admission, costs, selection and field checks |
| [Card effects](card_effects/README.md) | 172 | 6,214 | Dispatch, actions, zones, filters, state and searches |
| [Card rules](card_rules/README.md) | 1,092 | 94,183 | Rules, selectors, field tests, name groups and table readers |

Run `python -B Tests/steam_callbacks/run.py` from the repository root with Windows x64 Python and the pinned MSVC tools. The runner compiles 23 isolated groups and executes each twice. The fixture declarations model the fields and calls used by each group. They still need reconciliation before a combined link.

The [acceptance policy](../../docs/MatchingPolicy.md) requires independent boundaries, exact code and supported references. [Four shared callbacks](../../docs/2026-12-18-pass19.md) passed their separate checks and moved into the enrolled build. All 1,294 remaining bodies differ from Steam. In 686 cases the differences are confined to reference fields.
