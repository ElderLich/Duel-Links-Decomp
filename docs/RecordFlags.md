# Four Steam flag classifiers

All four classifiers read a 32-bit mask at offset 16 of an [80-byte lookup record](../include/duel_property_record.h). They return zero on null. Their names describe the observed bits. The underlying card categories and original type names remain uncertain.

| Inferred name | Steam 27397970 | Body | Direct calls | Counts of 0, 1 and 2 across the 2,751 rows |
| --- | --- | ---: | ---: | ---: |
| classifySpecialFlag | 0xCCF620 | 140 bytes | 4 | 1,075 / 1,566 / 110 |
| classifyFlag16 | 0xCCF760 | 149 bytes | 1 | 2,541 / 170 / 40 |
| classifyFlag13 | 0xCCF800 | 149 bytes | 2 | 2,694 / 26 / 31 |
| classifyFlag15 | 0xCCF8A0 | 149 bytes | 15 | 2,687 / 55 / 9 |

The table includes the sentinel for testing the fields. The special reader accepts bit 12. If that bit is clear it can still accept a mask confined to bits 0 through 4 when the group field at offset 8 overlaps 0xFE01798A. It returns 2 if there are additional flags beyond the selected bit and 1 otherwise. An empty mask can therefore yield 1.

The fixed readers require one specified bit. They return 2 for a mask with additional bits. A lone selected bit reaches the common low-five-bit check. With bit 13, 15 or 16 set, that check always short-circuits and returns 1. The subsequent group read cannot execute for these three selectors. All 27 observed occurrences of the group mask use the same preceding low-five check. The variable-index neighbour and a separate generic C++ instantiation also support this operation. With low selectors the group read can change the result. Those synthetic cases establish no additional Steam entry.

## Verification

The [source](../Source/steam_27397970/record_flags.cpp) uses unsigned partial sums to count the flags. All four original bodies contain the reduction. A shared implementation produced additional object sections outside the approved profile. The [recipe](../config/recipes/steam_27397970_record_flags.example.json) binds exactly four code sections and the updated header. The earlier property and group readers keep their offsets at 64 and 8.

The complete COFF bodies and linked spans matched under normal and strict builds. One review ran 201,408 cases per reader and profile. Another ran 539,973 per reader. Removing the low-five check preserved the three fixed results but shortened each body to 112 bytes. Changing the alternate mask affected all four bodies and only the special reader's behavior. Changing the selected bit or the count threshold also failed the behavior checks. Restoring the source restored equality.

The independent caller review separated the 22 calls above from the 19 calls to the intervening 166-byte variable-index reader at 0xCCF6B0. That function remains outside this rule. The checker rejected 14,836 invalid combinations including coordinated single-bit changes in both streams. All 16 clean pairings passed. Only body bytes count, leaving the 33 bytes of linked alignment outside the total.
