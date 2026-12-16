# Steam 27397970 position checks

The [C++ predicates](../Source/steam_27397970/position_predicates.cpp)
cover 30 bytes under `position-table-x64-v1`. The [matching gate](../Tools/Matching/build_and_match.py)
requires all three in the same [recipe](../config/recipes/steam_27397970_positions.example.json).
Only a successful [full integration](MatchingPolicy.md) can publish their results.

| Table index | Original RVA | Bytes | Inferred meaning |
| ---: | --- | ---: | --- |
| 22 | `0x2a8210` | 9 | Signed position at most 4, including negative values |
| 23 | `0x2a8220` | 12 | Position 5 or 6 |
| 25 | `0x2a8230` | 9 | Position 12 |

## How to identify the callbacks

At RVA `0x1177f40`, 59 consecutive 64-bit relocations point to executable
entries. The preceding and following slots have no such relocation. As a
cross-check, entries 24 and 26 point to the named exports
`DLL_DuelIsMagicZone` and `DLL_DuelIsThisTrapMonster`. Each function
has just one relocated owner. The three code ranges also agree with the
individual single-chunk boundaries from local IDA analysis.

Six indirect calls use this table at RVAs `0x2acb5a`, `0x2acd3a`,
`0x2acf94`, `0x2b0e68`, `0x2b1164` and `0x2b2ee1`. The callers pass
three 32-bit values and test a 32-bit result. The first call supplies
position 12 explicitly. Only the second argument affects these three
results. Steam and CN client constants agree on main monster positions 0–4,
extra monster positions 5–6 and Field Zone position 12. The signed
comparison also accepts negative integers. None of these checks
establishes the type of the card occupying a slot. The original source
names and unused parameter types remain inferred. The comparison exports provide
stable labels for the test DLL.

## Repeat the diagnostic

From the repository root in an x64 MSVC 14.44.35229 shell, set `$original` to
the path of your own pinned Steam 27397970 DLL. Use a fresh directory.

```powershell
$trial = New-Item -ItemType Directory -Path ("Work/positions-" + [guid]::NewGuid())
cl.exe /nologo /O2 /GS- /GR- /EHsc /Zl /c "/Fo$trial/positions.obj" Source/steam_27397970/position_predicates.cpp
link.exe /NOLOGO /DLL /NOENTRY /NODEFAULTLIB /MACHINE:X64 /OPT:REF "/OUT:$trial/positions.dll" "$trial/positions.obj"
python Tools/Matching/probe_positions.py $original "$trial/positions.dll" "$trial/positions.obj"
python -m unittest discover -s Tools/Matching -p 'test_probe_positions.py' -v
```

The [probe](../Tools/Matching/probe_positions.py) checks the original file pin, table extent, relocated owners,
complete aligned bodies, instruction forms, padding, fixups, unwind ranges,
compiler object and linked exports. It expects the observed MSVC object
layout and rejects other formats. It does not attest to compiler identity
or source provenance. It cannot enroll a function or update the dashboard.

## Pinned compilation and controls

Configure the local [recipe](../config/recipes/steam_27397970_positions.example.json)
with the pinned MSVC executable and backend paths. The original, object and
linked bodies must agree byte for byte. Run the recipe from the repository root.

```powershell
python Tools/Matching/build_and_match.py run config/recipes/steam_27397970_positions.local.json --report Results/positions.json
```

The local trial checked the pinned compiler, backend files, declared
inputs and generated dependencies. Original, object and linked bytes agreed
for all three ranges. Four independent controls changed the limit to 3, the
pair to 6 and 7, and the final constant to 11 or 13. Each trial produced a
first difference at zero-based offset 4 in the altered predicate. Changing
the first comparison to unsigned produced a difference at offset 6.
All five compiled successfully and failed the byte comparison. The revision query and all 15 activation checks
passed separately. The integration step reopens the position object and
linked image to check each receipt against the retained artifacts.
