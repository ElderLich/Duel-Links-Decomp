# Steam 27397970 registry conditions

The [five C++ functions](../Source/steam_27397970/registry_conditions.cpp)
share one [recipe](../config/recipes/steam_27397970_registry.example.json) and
the existing [activation prefix](../include/duel_activation.h). The approved
`registry-condition-x64-v1` rule covers these five entries together. They
total 187 bytes. The table positions below are zero-based.

| Inferred name | Table | Row | Entry RVA | Bytes | First difference A | First difference B |
| --- | --- | ---: | --- | ---: | ---: | ---: |
| event32SamePlayer | 0 | 199 | `0xdbc050` | 31 | 4 | 12 |
| positionAtMostFour | 3 primary | 2955 | `0xdfe7c0` | 11 | 6 | 6 |
| event22MainPosition | 1 | 3325 | `0xdf9930` | 28 | 6 | 15 |
| event12OpponentFlags | 0 | 130 | `0xdb9a20` | 58 | 4 | 39 |
| event27OpposingPlayers | 0 | 739 | `0x737720` | 59 | 4 | 38 |

## Entry and caller evidence

The lookup at `0x589b20` selects ordered 48-byte records. The dispatcher
at `0x58b450` takes the pointer at offset 24 and calls it at `0x58b50f`.
It supplies two context arguments and consumes a 32-bit result. The five
functions read only the first pointer. The second parameter type is inferred
from the shared dispatch path. A positive response can still be subject to
further checks.

| Field | Offset | Width | Separate producer RVA | Separate reader RVA |
| --- | ---: | ---: | --- | --- |
| player | 2 | 16 | `0xef5b1e` | `0x589b8c` |
| position | 4 | 16 | `0xef5b3e` | `0x589b7f` |
| event | 6 | 16 | `0xef5b47` | `0x3b68fc` |
| eventData | 48 | 32 | `0xef5b4c` | `0x3b6b24` |

Widths are in bits. The event initialization also covers the next word.
The modeled 52-byte prefix leaves the containing object size unresolved.
The position test reads an unsigned word. The separately enrolled
[slot 22 test](PositionPredicates.md) accepts signed negative integers.

The names describe the observed comparisons. The event 12 and 27 checks
use unsigned subtraction for the opposing player so that inputs beyond
one wrap in 32 bits and fail comparison with a one-bit value. The event
22 mask selects five position bits before the unsigned bound check.
Separate flag tests retain short-circuit evaluation. The inferred
translation unit groups functions with one caller contract. Original
source names, file organization and compiler settings remain unknown.

## Boundary and verification

[The gate](../Tools/Matching/build_and_match.py) pins the full image and
the exact five-function manifest. It requires a unique key at each reviewed
index, one DIR64 owner per function at offset 24 and no additional relocated
pointer into the function or its trailing padding. Each entry also agrees
with a separate single-chunk IDA boundary. The leaf decoder checks every
reachable instruction and all return paths. Unknown fields, calls, writes,
loops, external transfers and overlapping metadata fail the check.

Each emitted COFF code section must define one unrelocated function.
The linked comparison DLL has one code section and only the five expected
exports. Every original byte must match both outputs. Enrollment and full
integration reopen the object and DLL to verify the receipt. The public
[snapshot](../config/integration.json) contains the sanitized results.

Configure the pinned tool paths using the [matching guide](../Tools/Matching/README.md).
The first command below uses synthetic fixtures. The remaining commands
require private inputs.

```powershell
python -m unittest discover -s Tools/Matching -p 'test_registry_conditions.py' -v
python Tools/Matching/build_and_match.py run config/recipes/steam_27397970_registry.local.json --report Results/registry.json
python Tools/refresh.py
```

Two separate altered builds compiled and linked. Both produced five
mismatches. Control A increased each event number or position limit by
one. Control B moved the event 32 player bit to 8, lowered the position
limit to 3, moved the event 22 shift to 11 and changed the event 12 and
27 flag bits to 17 and 25. The table reports zero-based first differences.
The separate warning build used MSVC /W3 /WX and linker /WX. All seven
enrolled recipe pairs completed without warnings.

A cross-build check found all five counterparts by key, table role and
pointer field on Steam 26718015. The corresponding ranges moved and
preserved all 187 bytes. The older unsigned position check lacks the
preceding padding required by this rule. The comparison adds no historical
enrollments. Only Steam 27397970 is eligible for this manifest.
