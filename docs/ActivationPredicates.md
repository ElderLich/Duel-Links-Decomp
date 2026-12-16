# Steam 27397970 activation callbacks

These [15 C++ functions](../Source/steam_27397970/activation_predicates.cpp)
are internal callbacks verified under `activation-pair-x64-v1`. The C linkage and
exports give the comparison build stable labels. The original DLL has no named
exports for these functions.

## What identifies each function

The lookup at RVA `0x6ccbb0` searches 6,451 sorted 24-byte records at
`0x11c2db0`. It checks a 16-bit card ID and selects a row for that ID.
The dispatcher at `0x6ccc70` requests row zero, calls the pointer at +8
and tests its 32-bit result. On success it forwards the same two pointers
to the callback at +16. One row can refer to a function used by other cards.

The [matching gate](../Tools/Matching/build_and_match.py) lists the exact
entry RVA, size, card ID and pointer field for each callback. It checks each
pointer against an eight-byte PE relocation and rejects competing references
inside a body. For example, CID 13238 selects `event8` at +8 and CID 22919
selects `event28SamePlayer` at +16. CIDs 11481 and 11482 reference
`eventDataBitOne`, but their ordinary registration path to this table remains
unconfirmed. A table entry alone cannot establish an entire card effect.

## Declaration limits

The [context prefix](../include/duel_activation.h) models the first 52 bytes.
The dispatcher supplies two pointers in RCX and RDX. The second can be null.
Observed word accesses give the card ID, player, position, event and choice
at +0, +2, +4, +6 and +38. The 32-bit field at +48 changes meaning by event.
`clearEventData` writes to it. Names, signed types where comparisons allow
more than one interpretation, qualifiers and the complete object layout
remain inferred. The prefix is unsuitable for allocating game objects.

## Repeat the diagnostic locally

Use the x64 MSVC 14.44.35229 tools from the [Steam recipe](../config/recipes/steam_27397970_activation.example.json).
From the repository root, set `$original` to a private 27397970 DLL and run
the following in a fresh output directory under `Work`.

```powershell
New-Item -ItemType Directory Work/activation
cl.exe /nologo /O2 /GS- /GR- /EHsc /Zl /c /Iinclude /FoWork/activation/check.obj Source/steam_27397970/activation_predicates.cpp
link.exe /NOLOGO /DLL /NOENTRY /NODEFAULTLIB /MACHINE:X64 /OPT:REF /OUT:Work/activation/check.dll Work/activation/check.obj
python Tools/Matching/probe_activation.py $original Work/activation/check.dll Work/activation/check.obj
python -m unittest discover -s Tools/Matching -p 'test_probe_activation.py'
```

In the pinned local trial, all 404 bytes agreed across the original bodies,
the independent COFF sections and the linked DLL. Changing the first event
test from 8 to 9 caused the comparison to fail at byte offset 6 of `event8`.
The probe checks complete reachable instructions, internal branches, padding,
fixups and unwind overlaps. It cannot certify source or toolchain provenance.
For a verified build, configure the local activation recipe and run `python Tools/refresh.py`.
The [acceptance policy](MatchingPolicy.md) requires all 15 callbacks to match together
and every other enrolled function to pass in the same integration.
