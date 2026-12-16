# Duel Links Decomp

We’re reconstructing the native Yu-Gi-Oh! Duel Links engine in readable C++, one function at a time. A match counts when the compiled function is byte-for-byte identical to the original and the full local build passes.

**[Progress dashboard](https://elderlich.github.io/Duel-Links-Decomp/) · [Verified functions](https://elderlich.github.io/Duel-Links-Decomp/progress/matches/) · [Contribute](CONTRIBUTING.md)**

Three Steam functions match so far, covering 18 bytes. They report the engine revision and two buffer sizes. We’re still mapping the full engine, so there’s no overall percentage yet. [Proposals](docs/SteamProposals.md) stay outside the count.

## Getting started

You need Python 3.11+ and Node.js for the public checks. From the repository root, run

```sh
python Tools/refresh.py --check
```

This checks the tests and published evidence. To reproduce matches, use your own copy of the [pinned game build](config/targets.json) and the [matching compiler](Tools/Matching/README.md). Configure both local recipes, then run `python Tools/refresh.py`.

Browse the [C++ source](Source/), [matching rules](docs/MatchingPolicy.md) or [agent guide](site/agents.md). This research repository contains no game binaries, assets or playable build.

## Credits

The workflow builds on [Momus Digital’s Fallout 3 decompilation](https://github.com/momusdigital/f3_decomp) and its [New Vegas predecessor](https://www.fnvdecomp.com/). The [Fallout 3](https://f3decomp.com/) and [Fallout 4](https://f4decomp.com/) reports inspired the dashboard. The Duel Links project maintains its own tools, evidence and review process.

Independent fan research. Yu-Gi-Oh! and Duel Links belong to their respective rights holders. This project is unaffiliated with Konami.
