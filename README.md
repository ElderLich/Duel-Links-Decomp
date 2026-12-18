# Duel Links Decomp

We’re reconstructing the native Yu-Gi-Oh! Duel Links engine in readable C++, one function at a time. A match counts when the compiled function is byte-for-byte identical to the original and the full local build passes.

**[Progress dashboard](https://elderlich.github.io/Duel-Links-Decomp/) · [Verified functions](https://elderlich.github.io/Duel-Links-Decomp/progress/matches/) · [Contribute](CONTRIBUTING.md)**

Steam 27397970 has **63 matches covering 1,796 bytes** across three exported queries, [15 activation checks](docs/ActivationPredicates.md), [three position checks](docs/PositionPredicates.md), [five registry conditions](docs/RegistryConditions.md), [five selection checks](docs/SelectionConditions.md), [six checks with a second descriptor](docs/ActivationContexts.md), [two selection key comparisons](docs/SelectionKeys.md), [nine scalar functions](docs/VisitorPredicates.md), [two side helpers](docs/SidePosition.md), [five skill and option functions](docs/SkillAndOptionPredicates.md), [two card searches, a tuner count and a tuner mode](docs/CardLookups.md), and [four shared callbacks](docs/2026-12-18-pass19.md). [See the full DLL inventory](https://elderlich.github.io/Duel-Links-Decomp/progress/) for the measured totals.

The [Steam function index](docs/SteamFunctions.csv) lists 552 independently checked roles on 27397970. The [mapping notes](docs/SteamMapping.md) explain the CN references, work memory and callback evidence. These research entries carry no additional match credit.

## Getting started

You need Python 3.11+ and Node.js for the public checks. From the repository root, run

```sh
python Tools/refresh.py --check
```

This checks the tests and published evidence. To reproduce matches, use your own copies of the [current and regression inputs](config/targets.json) and the [pinned compiler](Tools/Matching/README.md). Configure all local recipes, then run `python Tools/refresh.py`.

Browse the [C++ source](Source/), [matching rules](docs/MatchingPolicy.md), [fourteen source standards](docs/Standards.md) or [agent guide](site/agents.md). This research repository contains no game binaries, assets or playable build.

## Credits

**ElderLich** leads the project. **OpenAI Codex** assisted with C++ reconstruction, verification and the progress site. The project credits this work under **6.3 Astra**. [View contributor credits](https://elderlich.github.io/Duel-Links-Decomp/progress/contributors/).

The workflow builds on [Momus Digital’s Fallout 3 decompilation](https://github.com/momusdigital/f3_decomp) and its [New Vegas predecessor](https://www.fnvdecomp.com/). The [Fallout 3](https://f3decomp.com/) and [Fallout 4](https://f4decomp.com/) reports inspired the dashboard. Our [source standards](https://elderlich.github.io/Duel-Links-Decomp/standards/) adapt the [Fallout 4 checklist](https://f4decomp.com/standards) for Duel Links.

Independent fan research. Yu-Gi-Oh! and Duel Links belong to their respective rights holders. This project is unaffiliated with Konami.
