# Steam property readers

The [three readers](../Source/steam_27397970/record_properties.cpp) return zero for a null record. Otherwise each returns one if its bit is set and zero if clear. The names describe the tested bits. No gameplay meaning has been assigned to them.

| Reader | Steam 27397970 | Bit at record +64 | Observed calls |
| --- | --- | ---: | ---: |
| hasProperty29 | 0xCCF940 | 29 | 3 |
| hasProperty30 | 0xCCF960 | 30 | 1 |
| hasProperty31 | 0xCCF980 | 31 | 2 |

## Evidence for the declaration

Six direct calls in the 60,689-byte dispatcher at 0xD431D0 use results of two lookup wrappers. Both reach the same lookup at 0xCC92A0. The dispatcher's four unwind regions and seven internal switch tables were checked together. No interior calls or relocated pointers were found in the three slots. Static checks cannot exclude every computed route.

Each predicate reads four bytes. A separate consumer at 0xCC97E9 reads eight at the same offset. The observed 80-byte stride covers 2,750 records and a terminal key of 65535. Only key 7171 has a nonzero upper half of the field. The [shared declaration](../include/duel_property_record.h) describes this field and leaves the rest unnamed. Other source types can give identical answers. The tested split and 32-bit declarations changed the emitted code.

## Verification

One [recipe](../config/recipes/steam_27397970_record_properties.example.json) compiles all three definitions. The verifier checks the complete original, object and linked bodies, input identities, null branches, bit numbers, returns, export order, neighboring functions and alignment. The linked group spans 88 bytes. Only the three 24-byte bodies count.

The normal and strict builds each exercised 133,824 inputs per reader including every row, null and paired upper halves. Changing one reader at a time to bit 28 first differed at offset 12 in each body. Each changed implementation failed over 65,000 input cases. The checker rejected 1,203 controls and passed all 16 valid artifact combinations. An independent review rejected 2,064 additional controls.

Two earlier Steam revisions have identical groups at 0xCB69C0 and 0xCA0960. The lookup tables contained 2,701 and 2,646 records including their terminal rows. The reviewed scope covers only the three functions in build 27397970.
