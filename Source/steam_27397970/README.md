# Steam 27397970 source

The files directly in this directory implement the [enrolled Steam functions](../../site/progress.json). The three folders below hold the remaining 1,298 implementations tested with substitute dependencies. Use the per-function results in each folder to check the actual comparison before relying on a particular body.

| Source | Entries | Original bytes | Contents |
| --- | ---: | ---: | --- |
| [Callbacks](callbacks/README.md) | 31 | 1,857 | Admission, costs, selection and field checks |
| [Card effects](card_effects/README.md) | 175 | 6,261 | Dispatch, actions, zones, filters, state and searches |
| [Card rules](card_rules/README.md) | 1,092 | 94,183 | Rules, selectors, field tests, name groups and table readers |

Run `python -B Tests/steam_callbacks/run.py` from the repository root with Windows x64 Python and the pinned MSVC tools. The runner compiles 23 isolated groups and executes each twice. The fixture declarations model the fields and calls used by each group. They still need reconciliation before a combined link.

The [acceptance policy](../../docs/MatchingPolicy.md) requires independent boundaries, exact code and supported references. Four bodies agreed in isolated comparisons but lack trusted entry points. The other 1,294 differ from the original, including 686 whose differences lie in reference fields. All three groups remain outside the [enrolled scope](../../config/scope.json).
