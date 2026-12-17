# Identifying functions in Steam build 27397970

The [Steam function index](SteamFunctions.csv) contains **552 unique RVAs**. Five are exports with independently recognized bodies. Of 547 internal roles, 492 start at entries in the published IDA inventory. The other 55 are literal-name wrappers with checked instructions, incoming references and no overlap with recorded chunks. They are marked `inventory=no` and excluded from IDA annotations. Four internal roles have integrated compiler matches. These are [range11189Or10457](SkillAndOptionPredicates.md) and [two card searches and the tuner count](CardLookups.md).

The index uses descriptions of the Steam instructions, constants and exports. The private CN references identify corresponding host functions in a different build. A correspondence does not prove a Steam symbol, full gameplay behavior or a byte match. No acceptance rules, target settings or counts depend on this index.

## Evidence

| Pass | Checks on the pinned binaries |
| --- | --- |
| [Predicates](../Tools/Native/cn_predicates.py) | 477 pairs with an incoming Steam reference, plus five Steam-only literal checks. The fixed-name family resolves the same search and table arithmetic. The card-kind tests compare all 57 common records. No assertion is made for other encodings. |
| [Exports and callers](../Tools/Native/cn_calls.py) | 234 shared exports. Matching direct transfers or argument adapters yield 57 internal destinations, 56 with a CN host reference. One more predicate has exact unsigned comparisons and two independent caller paths. Call-graph, pointer-window and skill-row leads are held for review. |
| [Work memory](../Tools/Native/cn_layouts.py) | 13 internal correspondences using selector accesses, guards and related callees. One also has export evidence. There are 81 shared field observations across 67 exported paths. A separate check of the switch in 0x6DED00 traced index 5 through the byte and RVA tables to 0x6E1CE5 and the call at 0x6E1D84 into 0x2FBF30. This establishes a static path only. |
| [Owner tables](../Tools/Native/cn_tables.py) | 118,924 populated Steam fields in 25 tables address 9,208 inventory entries and one additional wrapper. Of the inventory entries, 8,673 have reciprocal CN peers under unique row metadata, equal pointer masks, checked relocation types, IDA starts and ARM64 frame starts. This identifies a callback position only. |

Counts overlap. For example, Steam 0x2fe060 is reached through an export and also participates in the paired lookups at 0x52510 and 0x52560. For 0x288f0 the verified Steam comparison is stronger evidence than any skill table key.

The main Steam skill table contains 2,201 rows and CN has 2,051. Rows 2043–2050 already disagree on occupied fields. Equal masks elsewhere cannot establish equal skills. No skill name, key or behavior is transferred from a table, window, graph or CN-only module. IDs 679, 681, 682, 684 and 691 are Steam literal checks without corresponding CN literal helpers. The 238 CN literals without a matching Steam body remain unassigned by this pass.

### Work memory

The short labels S1–S14 refer to selectors in the CN interface. The Steam slots and sizes come from the Steam allocator and backup/restore paths. S1 is static. The other RVAs hold pointers. The difference in S10 means offsets inferred from one build need separate checking on the other.

| Selector | CN reference | Steam RVA | Steam bytes | CN ARM64 bytes |
| --- | --- | --- | ---: | ---: |
| 1 | wasm_v_SkillParam | 0x14de980 | 704 | 704 |
| 2 | LOCAL_DUELVAL | 0x14de960 | 18,880 | 18,880 |
| 3 | LOCAL_DUELLIST | 0x14de908 | 5,424 | 5,424 |
| 4 | v_DuelAct | 0x14de920 | 2,084 | 2,084 |
| 5 | v_DuelSummon | 0x14de928 | 80 | 80 |
| 6 | v_DuelSummonBk | 0x14de910 | 80 | 80 |
| 7 | LOCAL_DUELMAGIC | 0x14de938 | 3,488 | 3,488 |
| 8 | v_DuelSio | 0x14de930 | 596 | 596 |
| 9 | v_DuelBtlVal | 0x14de940 | 136 | 136 |
| 10 | LOCAL_THINK | 0x14de918 | 3,484,840 | 3,484,288 |
| 11 | LOCAL_DUELMEMO | 0x14de950 | 744 | 744 |
| 12 | v_DuelTag | 0x14de958 | 1,940 | 1,940 |
| 13 | v_DuelInterface | 0x14de948 | 1,224 | 1,224 |
| 14 | v_ExtensionWork | 0x14dec48 | 32 | 32 |

## Reproduce

Use the checkout name `Decomp`, Python 3.11+ with Capstone 5 (tested with 5.0.7), the four pinned [targets](../config/targets.json), the private 10.10.1032 Wasm3 bindings and the sibling CNRecovery outputs. The latter include the managed bindings, Wasm structs and native New64 inventories under the sibling Compare work directory. All analyses run locally. The tests need no game files.

From the Decomp root run the following. The two IDA commands require a configured IDA 9.2 Python library, a closed database matching the [published inventory](../site/steam-27397970-inventory.json) and `STEAM_IDB` set to its path. Skip the first IDA command when the matching private boundary export already exists.

```powershell
python -B -m unittest discover -s Tools/Native -p 'test_cn*.py' -v
python -B Tools/Native/cn_ida.py $env:STEAM_IDB --inventory-only
python -B Tools/Native/cn_map.py
python -B Tools/Native/cn_ida.py $env:STEAM_IDB
```

The default mapping command recomputes all passes and checks the tracked CSV. Use `--write-index` only when intentionally regenerating it. `--reuse` is for private diagnostics with trusted prior results. It cannot regenerate the tracked index.

### Private outputs in Work/CNMapping

* `Steam.csv` covers the inventory plus the 55 additional entries. Only Steam observations feed the IDA comments and labels. Table names followed by +N indicate a byte offset within the row. The count in parentheses gives the number of Steam owners.
* `References.csv` contains 547 distinct checked pairs including 546 named CN counterparts. `HostCoverage.csv` accounts for all 3,980 registrations, including 683 with only review leads. The other 2,751 currently lack an assignment or named lead. One checked host also has a competing review lead.
* `tables/Owners.csv` records each owner and why a peer was retained or excluded. For structural comparison, `FieldAgreement.csv` lists matching fixed-offset accesses by selector, width and operation. It omits indexed terms and ambiguous owners. The field inventory is a static observation and makes no execution claim.
* The IDA helper creates a new database, preserves user names and existing comments, skips outside entries and reopens the copy to verify its inventory, labels and notes. It never writes to the original database.
