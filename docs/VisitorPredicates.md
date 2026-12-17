# Nine scalar functions on Steam 27397970

These seven separately reviewed rules accept only the following complete functions. Each recipe uses the pinned x64 tools and has a single C++ input. The names describe the observed operations.

| Rule and recipe | Source | Entry RVA | Bytes | First unequal byte in altered builds |
| --- | --- | --- | ---: | --- |
| [chain-id-x64-v1](../config/recipes/steam_27397970_chain_id.example.json) | [equals6210](../Source/steam_27397970/chain_id.cpp) | 0x724F80 | 12 | 4, 9 |
| [position-column-x64-v1](../config/recipes/steam_27397970_position_column.example.json) | [sameColumn](../Source/steam_27397970/position_column.cpp) | 0x2A8920 | 67 | 46, 4 |
| [field-id-x64-v1](../config/recipes/steam_27397970_field_ids.example.json) | [either5094Or5097](../Source/steam_27397970/field_ids.cpp) | 0x1E4100 | 25 | 2, 10 |
| [field-id-x64-v1](../config/recipes/steam_27397970_field_ids.example.json) | [equals7581](../Source/steam_27397970/field_ids.cpp) | 0x215960 | 12 | 4, 9 |
| [position-score-x64-v1](../config/recipes/steam_27397970_position_score.example.json) | [signedThresholdSix](../Source/steam_27397970/position_score.cpp) | 0x93A8D0 | 11 | 6, 4, 3, 6, 2 |
| [position-column-helper-x64-v1](../config/recipes/steam_27397970_position_column_helper.example.json) | [positionColumn](../Source/steam_27397970/position_column_helper.cpp) | 0x2BBA00 | 83 | 14, 33, 63, 4 |
| [score-complement-x64-v1](../config/recipes/steam_27397970_score_complement.example.json) | [complementWithFloor](../Source/steam_27397970/score_complement.cpp) | 0x8E1710 | 18 | 11, 1, 8, 8, 0 |
| [recursive-filter-x64-v1](../config/recipes/steam_27397970_recursive_filter.example.json) | [atMostSixWithZero](../Source/steam_27397970/recursive_filter.cpp) | 0x8EA540 | 19 | 2, 8, 0, 3, 6, 1 |
| recursive-filter-x64-v1 | [secondNotThirteen](../Source/steam_27397970/recursive_filter.cpp) | 0x95AF20 | 9 | 4, 6, 2, 3 |

## Distinguish the argument contracts

**Chain.** Of two adjacent 48-byte registrations, only index 353 owns the wrapper at +24. At 0x724F98 the wrapper supplies the predicate in R8. The visitor at 0x239550 keeps it in RBP and compares a zero-extended word from +0x5C through ECX. The callback returns an integer. The wrapper tests the resulting count for zero. The low bit selects a player, the position must be below seven and the visitor stops after at most 256 links. Controlled walks checked skipped links, disabled entries and cycles.

**Column.** Slot 52 in the 59-entry table has a single relocated owner at 0x11780E0. The dispatch sites at 0x2ACB5A, 0x2ACD3A, 0x2ACF94, 0x2B0E68, 0x2B1164 and 0x2B2EE1 select through R9. All six were followed from their entries with selectors 51, 52, 53 and 308. Only the low selector byte matters. EDX is signed. Values through four retain their value, five and six give one and three, seven through eleven subtract seven, and higher positions give minus one. A nonzero ECX reflects the result about column two. Using unsigned subtraction preserves 32-bit wrap even at the signed minimum. The comparison uses all of R8D. The 83-byte upstream calculation has a separate rule and independent evidence below.

**Field.** The 2,201 rows beginning at 0x115C2E0 contain 4,320 relocated non-null pointers. Index 413 at +24 reaches 0x215970 through six event dispatch sites. Index 423 at +0 reaches 0x1E4120 through the tail at 0xCF2A. A second possible route through 0xCF40 excludes 423 at 0xCBB0. Both wrappers pass their predicates to 0x2B2670. All eleven replacement comparisons in 0x2474E0 miss. Each of the seven positions therefore uses R15 to call the supplied predicate. The 32-bit lookup result in ECX can include a sign-extended substitute. Narrowing it to a printed ID would change the contract. The two wrappers distinguish positive and nonzero counts respectively.

### Signed position score

The 492 records starting at 0x137F0F0 have a 24-byte stride. Record 267 stores its primary at +8 and the only pointer to the score at +16. Two of the 1,143 alias records reach the same key. The entry at 0x8EC220 forwards the pointer with mode zero. The primary at 0x8EC090 can visit either side. The call at 0x8E3A8D extracts the low byte of a packed word as the side and the high byte as the position. It keeps the larger signed return. The other visitor call at 0x8E39EE requires a different mode.

For every signed 32-bit position at most six, the function returns two. For every larger value it returns one. The caller zero-extends the position, so negative inputs distinguish implementations in tests even though this visitor cannot supply them. The 11-byte complete body ends before five alignment bytes. Its C++ expression is independent of the side and cannot overflow. The two older image checks locate corresponding leaves at 0x929BE0 and 0x919140. Neither receives credit here.

### Column helper

A separate review covers the 83 bytes at 0x2BBA00. Fourteen direct calls cross seven parent ranges. Nine pass two 32-bit values, four zero-extend two words and one sign-extends two bytes. The consumer at 0xACA1A9 tests the sign of the return. The helper keeps positions through 4 unchanged, maps 5 and 6 to 1 and 3, subtracts 7 from positions 7 through 11 and otherwise uses −1. A nonzero side reflects the result around 2. Unsigned subtraction preserves wraparound before the conversion to a signed return on this target.

No absolute pointers or interior entries were found. The two comparison builds contain matching bodies at 0x2B4E10 and 0x2ADE60 with 15 and 16 calls respectively. They do not contribute additional matches. The predicate at 0x2A8920 retains its original scope.

### Score complement

The only direct call is at 0x90DD4E inside 0x902300. The function caps the signed 32-bit input at 999999, then subtracts the capped value from 1000000 using unsigned arithmetic. It returns 1 for any input above the cap. A negative input must survive the signed comparison. The conversion before subtraction preserves the low word even for the most negative input.

The review checked fourteen blocks. Of 2,112 constructed cases, 968 bypassed on zero, 384 already had a score and 320 took the rank bypass. The remaining 440 reached the leaf, including 64 double reads. These controls do not establish reachability from the start of the caller. Older builds use a different final register. The five altered builds change the base, cap, signedness, branch direction and input width in that order.

### Recursive filters

Both functions receive a side, position and index in the low 32 bits of the first three integer registers. The first returns one when the signed position is at most six and the entire index is zero. Negative positions pass that bound. The second returns one unless the position equals thirteen. Both return a full 32-bit zero or one. Unused parameters preserve the calling convention.

Six address loads pass a filter. A seventh compares its identity. Follow argument ten into 0x964790 and argument five into 0x972900. Three self-calls forward an existing filter. Across ten functions, 37 direct transfers lead through this graph and 21 indirect calls consume the filters. Four calls compare the result against a running rank. Other paths test the result or save it first. Seven incidental register values do not extend the call set. In particular, the sole wrapper clears the seventh argument before the apparent extra transfer at 0x8E4DDC.

The gate checks caller hashes, argument producers and consumers, identity tests, callback targets and both return paths. The table gives zero-based mismatch offsets for changed constants, inverted conditions, narrower inputs, unsigned comparison, narrowed index and reordered tests where applicable. Both earlier builds retain these operations. They add a jump on the way to the common call.

## Review and reproduction

- **Q1–Q5.** The source uses ordinary integer operations. No hand-emitted instructions or invented structure layouts are needed. Caller reads and owners are independently checked in the verifier.
- **Q6–Q9.** IDA starts, complete return paths, linked exports and COFF symbols agree. Alignment is excluded. These groupings reflect observed contracts. Original translation units and original symbol names remain unknown. The field comparisons form one inseparable pair and the recursive filters another.
- **Q10–Q12.** Comments explain the non-obvious width and wrapping rules. The source checks, separate compiler `/W3 /WX` and linker `/WX` trials and normal builds passed. The repository contains independently written source and sanitized metadata.
- **Q13–Q14.** The same operations were checked in both older Steam inputs. Only the current build gains these matches. The disjunction has no side effects. The signed subtraction is bounded, and the reflection uses unsigned arithmetic. No equivalent rewrite justifies changing the pinned source without another review.

Run `python Tools/refresh.py` with the private inputs to repeat all nineteen recipes. The verifier binds the original image, caller ranges, source, recipe and generated artifacts. It checks full boundaries and compares every byte without normalizing references. The tests also reject changes to the branch destinations, widths, owners, substitution path, compiler inputs and scope. Longer or shorter code failed separately, including a 70-byte column variant diverging at 16 and a 20-byte field variant diverging at zero. The wrong revision diverged at byte one. None of the dispatchers, visitors or lookup routines earns verified bytes.
