# Identity and printed card fields

[Declarations](printed.hpp) · [Comparison method and limits](../README.md) · [Fixture](../../../../Tests/steam_batch/printed.cpp)

| Proposed entry | Steam RVA | Steam | Object | COFF | Fixture | Difference | Behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- | --- |
| [hasRace10](has_race10.cpp) | 0xACC0 | 68 | 68 | 2 | 2 | references | Require race code 10. Out-of-range IDs use printed row zero. |
| [hasDeckAttribute2](has_deck_attribute2.cpp) | 0xDAE0 | 99 | 99 | 8 | 8 | references | Read the ID from the selected deck slot. Require attribute code 2. Out-of-range IDs use printed row zero. |
| [hasDeckAttribute1](has_deck_attribute1.cpp) | 0xDB50 | 99 | 99 | 8 | 8 | references | Read the ID from the selected deck slot. Require attribute code 1. Out-of-range IDs use printed row zero. |
| [hasDeckAttribute5](has_deck_attribute5.cpp) | 0xDBC0 | 99 | 99 | 8 | 8 | references | Read the ID from the selected deck slot. Require attribute code 5. Out-of-range IDs use printed row zero. |
| [hasDeckAttribute3](has_deck_attribute3.cpp) | 0xDC30 | 99 | 99 | 8 | 8 | references | Read the ID from the selected deck slot. Require attribute code 3. Out-of-range IDs use printed row zero. |
| [hasDeckAttribute4](has_deck_attribute4.cpp) | 0xDCA0 | 99 | 99 | 8 | 8 | references | Read the ID from the selected deck slot. Require attribute code 4. Out-of-range IDs use printed row zero. |
| [hasDeckAttribute6](has_deck_attribute6.cpp) | 0xDD10 | 99 | 99 | 8 | 8 | references | Read the ID from the selected deck slot. Require attribute code 6. Out-of-range IDs use printed row zero. |
| [hasDeckAttribute7](has_deck_attribute7.cpp) | 0xDD80 | 99 | 99 | 8 | 8 | references | Read the ID from the selected deck slot. Require attribute code 7. Out-of-range IDs use printed row zero. |
| [hasDeckRace18](has_deck_race18.cpp) | 0xDEF0 | 100 | 100 | 8 | 8 | references | Read the ID from the selected deck slot. Require race code 18. Out-of-range IDs use printed row zero. |
| [hasDeckRace15](has_deck_race15.cpp) | 0xDF60 | 100 | 100 | 8 | 8 | references | Read the ID from the selected deck slot. Require race code 15. Out-of-range IDs use printed row zero. |
| [hasDeckRace10](has_deck_race10.cpp) | 0xE030 | 100 | 100 | 8 | 8 | references | Read the ID from the selected deck slot. Require race code 10. Out-of-range IDs use printed row zero. |
| [hasDeckRace9](has_deck_race9.cpp) | 0xE0A0 | 100 | 100 | 8 | 8 | references | Read the ID from the selected deck slot. Require race code 9. Out-of-range IDs use printed row zero. |
| [hasDeckRace7](has_deck_race7.cpp) | 0xE110 | 100 | 100 | 8 | 8 | references | Read the ID from the selected deck slot. Require race code 7. Out-of-range IDs use printed row zero. |
| [checkDeckIdentity4842](check_deck_identity4842.cpp) | 0xE9C0 | 42 | 42 | 24 | 24 | references | Read the ID from the selected deck slot. Forward the identity comparison with card 4842. |
| [hasDeckRace23](has_deck_race23.cpp) | 0xEA20 | 100 | 100 | 8 | 8 | references | Read the ID from the selected deck slot. Require race code 23. Out-of-range IDs use printed row zero. |
| [checkDeckIdentity9198](check_deck_identity9198.cpp) | 0xEB00 | 42 | 42 | 24 | 24 | references | Read the ID from the selected deck slot. Forward the identity comparison with card 9198. |
| [checkDeckIdentity15857](check_deck_identity15857.cpp) | 0xEB30 | 42 | 42 | 24 | 24 | references | Read the ID from the selected deck slot. Forward the identity comparison with card 15857. |
| [checkDeckIdentity16147](check_deck_identity16147.cpp) | 0xEB60 | 42 | 42 | 24 | 24 | references | Read the ID from the selected deck slot. Forward the identity comparison with card 16147. |
| [checkDeckIdentity17259](check_deck_identity17259.cpp) | 0xEB90 | 42 | 42 | 24 | 24 | references | Read the ID from the selected deck slot. Forward the identity comparison with card 17259. |
| [checkDeckIdentity17873](check_deck_identity17873.cpp) | 0xEBC0 | 42 | 42 | 24 | 24 | references | Read the ID from the selected deck slot. Forward the identity comparison with card 17873. |
| [hasDeckRace16](has_deck_race16.cpp) | 0xECD0 | 100 | 100 | 8 | 8 | references | Read the ID from the selected deck slot. Require race code 16. Out-of-range IDs use printed row zero. |
| [hasDeckRace12](has_deck_race12.cpp) | 0xF040 | 100 | 100 | 8 | 8 | references | Read the ID from the selected deck slot. Require race code 12. Out-of-range IDs use printed row zero. |
| [checkDeckIdentity15193](check_deck_identity15193.cpp) | 0xF1B0 | 42 | 42 | 24 | 24 | references | Read the ID from the selected deck slot. Forward the identity comparison with card 15193. |
| [checkDeckIdentity15599](check_deck_identity15599.cpp) | 0xF920 | 42 | 42 | 24 | 24 | references | Read the ID from the selected deck slot. Forward the identity comparison with card 15599. |
| [checkDeckIdentity4909](check_deck_identity4909.cpp) | 0xFA10 | 42 | 42 | 24 | 24 | references | Read the ID from the selected deck slot. Forward the identity comparison with card 4909. |
| [checkDeckIdentity15441](check_deck_identity15441.cpp) | 0xFB00 | 42 | 42 | 24 | 24 | references | Read the ID from the selected deck slot. Forward the identity comparison with card 15441. |
| [checkDeckIdentity15209](check_deck_identity15209.cpp) | 0xFB30 | 42 | 42 | 24 | 24 | references | Read the ID from the selected deck slot. Forward the identity comparison with card 15209. |
| [checkDeckIdentity15908](check_deck_identity15908.cpp) | 0xFCD0 | 42 | 42 | 24 | 24 | references | Read the ID from the selected deck slot. Forward the identity comparison with card 15908. |
| [hasDeckIcon2](has_deck_icon2.cpp) | 0x10930 | 100 | 100 | 8 | 8 | references | Read the ID from the selected deck slot. Require icon code 2. Out-of-range IDs use printed row zero. |
| [hasDeckRace2](has_deck_race2.cpp) | 0x119A0 | 100 | 100 | 8 | 8 | references | Read the ID from the selected deck slot. Require race code 2. Out-of-range IDs use printed row zero. |
| [hasHandAttribute2](has_hand_attribute2.cpp) | 0x11A10 | 99 | 99 | 8 | 9 | references | Read the ID from the selected hand slot. Require attribute code 2. Out-of-range IDs use printed row zero. |
| [hasHandAttribute1](has_hand_attribute1.cpp) | 0x11A80 | 99 | 99 | 8 | 9 | references | Read the ID from the selected hand slot. Require attribute code 1. Out-of-range IDs use printed row zero. |
| [hasHandIcon3](has_hand_icon3.cpp) | 0x11BB0 | 100 | 100 | 8 | 8 | references | Read the ID from the selected hand slot. Require icon code 3. Out-of-range IDs use printed row zero. |
| [hasHandIcon2](has_hand_icon2.cpp) | 0x11C20 | 100 | 100 | 8 | 8 | references | Read the ID from the selected hand slot. Require icon code 2. Out-of-range IDs use printed row zero. |
| [checkHandIdentity16808](check_hand_identity16808.cpp) | 0x16280 | 42 | 42 | 24 | 24 | references | Read the ID from the selected hand slot. Forward the identity comparison with card 16808. |
| [hasGraveyardKind14](has_graveyard_kind14.cpp) | 0x22C60 | 99 | 99 | 8 | 8 | references | Read the ID from the selected graveyard slot. Require kind code 14. Out-of-range IDs use printed row zero. |
| [hasGraveyardKind13](has_graveyard_kind13.cpp) | 0x22CD0 | 99 | 99 | 8 | 8 | references | Read the ID from the selected graveyard slot. Require kind code 13. Out-of-range IDs use printed row zero. |
| [hasGraveyardIcon3](has_graveyard_icon3.cpp) | 0x22D40 | 100 | 100 | 8 | 8 | references | Read the ID from the selected graveyard slot. Require icon code 3. Out-of-range IDs use printed row zero. |
| [hasGraveyardIcon2](has_graveyard_icon2.cpp) | 0x22DB0 | 100 | 100 | 8 | 8 | references | Read the ID from the selected graveyard slot. Require icon code 2. Out-of-range IDs use printed row zero. |
| [hasIcon2](has_icon2.cpp) | 0x24F40 | 68 | 68 | 2 | 2 | references | Require icon code 2. Out-of-range IDs use printed row zero. |
| [checkIdentity4088](check_identity4088.cpp) | 0x24F90 | 10 | 10 | 6 | 6 | references | Forward the identity comparison with card 4088. |
| [checkIdentity4758](check_identity4758.cpp) | 0x24FA0 | 10 | 10 | 6 | 6 | references | Forward the identity comparison with card 4758. |
| [checkIdentity5069](check_identity5069.cpp) | 0x24FB0 | 10 | 10 | 6 | 6 | references | Forward the identity comparison with card 5069. |
| [hasRace15](has_race15.cpp) | 0x24FC0 | 68 | 68 | 2 | 2 | references | Require race code 15. Out-of-range IDs use printed row zero. |
| [hasRace18](has_race18.cpp) | 0x25010 | 68 | 68 | 2 | 2 | references | Require race code 18. Out-of-range IDs use printed row zero. |
| [hasRace6](has_race6.cpp) | 0x25060 | 68 | 68 | 2 | 2 | references | Require race code 6. Out-of-range IDs use printed row zero. |
| [hasRace2](has_race2.cpp) | 0x250B0 | 68 | 68 | 2 | 2 | references | Require race code 2. Out-of-range IDs use printed row zero. |
| [hasRace4](has_race4.cpp) | 0x25100 | 68 | 68 | 2 | 2 | references | Require race code 4. Out-of-range IDs use printed row zero. |
| [hasRace1](has_race1.cpp) | 0x25240 | 68 | 68 | 2 | 2 | references | Require race code 1. Out-of-range IDs use printed row zero. |
| [hasRace23](has_race23.cpp) | 0x25290 | 68 | 68 | 2 | 2 | references | Require race code 23. Out-of-range IDs use printed row zero. |
| [hasRace32](has_race32.cpp) | 0x252E0 | 68 | 68 | 2 | 2 | references | Require race code 32. Out-of-range IDs use printed row zero. |
| [hasRace29](has_race29.cpp) | 0x25330 | 68 | 68 | 2 | 2 | references | Require race code 29. Out-of-range IDs use printed row zero. |
| [hasAttribute1Race17](has_attribute1_race17.cpp) | 0x25730 | 124 | 124 | 2 | 2 | references | Require attribute code 1 and race code 17. Out-of-range IDs use printed row zero. |
| [hasAttribute2Race7](has_attribute2_race7.cpp) | 0x25EA0 | 124 | 124 | 2 | 2 | references | Require attribute code 2 and race code 7. Out-of-range IDs use printed row zero. |
| [hasRace7](has_race7.cpp) | 0x25F20 | 68 | 68 | 2 | 2 | references | Require race code 7. Out-of-range IDs use printed row zero. |
| [hasRace21](has_race21.cpp) | 0x261C0 | 68 | 68 | 2 | 2 | references | Require race code 21. Out-of-range IDs use printed row zero. |
| [hasAttribute5Race3](has_attribute5_race3.cpp) | 0x26210 | 124 | 124 | 2 | 2 | references | Require attribute code 5 and race code 3. Out-of-range IDs use printed row zero. |
| [hasRace3](has_race3.cpp) | 0x26400 | 68 | 68 | 2 | 2 | references | Require race code 3. Out-of-range IDs use printed row zero. |
| [checkIdentity4007](check_identity4007.cpp) | 0x26EA0 | 10 | 10 | 6 | 6 | references | Forward the identity comparison with card 4007. |
| [hasIcon6](has_icon6.cpp) | 0x27770 | 68 | 68 | 2 | 2 | references | Require icon code 6. Out-of-range IDs use printed row zero. |
| [checkIdentity5222](check_identity5222.cpp) | 0x278B0 | 10 | 10 | 6 | 6 | references | Forward the identity comparison with card 5222. |
| [hasRace8Attribute3](has_race8_attribute3.cpp) | 0x284F0 | 124 | 124 | 2 | 2 | references | Require race code 8 and attribute code 3. Out-of-range IDs use printed row zero. |
| [hasRace23Attribute3](has_race23_attribute3.cpp) | 0x28820 | 124 | 124 | 2 | 2 | references | Require race code 23 and attribute code 3. Out-of-range IDs use printed row zero. |
| [hasRace8](has_race8.cpp) | 0x288A0 | 68 | 68 | 2 | 2 | references | Require race code 8. Out-of-range IDs use printed row zero. |
| [hasAttribute1Race15](has_attribute1_race15.cpp) | 0x289F0 | 124 | 124 | 2 | 2 | references | Require attribute code 1 and race code 15. Out-of-range IDs use printed row zero. |
| [hasRace15Attribute4](has_race15_attribute4.cpp) | 0x29110 | 124 | 124 | 2 | 2 | references | Require race code 15 and attribute code 4. Out-of-range IDs use printed row zero. |
| [hasRace14Attribute1](has_race14_attribute1.cpp) | 0x29780 | 124 | 124 | 2 | 2 | references | Require race code 14 and attribute code 1. Out-of-range IDs use printed row zero. |
| [hasKindClass10Attribute6](has_kind_class10_attribute6.cpp) | 0x2BD90 | 135 | 135 | 2 | 2 | references | Require kind table column 1 equal to 10 and attribute code 6. Out-of-range IDs use printed row zero. |
| [hasRace15Attribute2](has_race15_attribute2.cpp) | 0x2C3F0 | 124 | 124 | 2 | 2 | references | Require race code 15 and attribute code 2. Out-of-range IDs use printed row zero. |
| [hasKindClass18Attribute5](has_kind_class18_attribute5.cpp) | 0x2C970 | 135 | 135 | 2 | 2 | references | Require kind table column 1 equal to 18 and attribute code 5. Out-of-range IDs use printed row zero. |
| [hasKindClass18Attribute2](has_kind_class18_attribute2.cpp) | 0x2CA00 | 135 | 135 | 2 | 2 | references | Require kind table column 1 equal to 18 and attribute code 2. Out-of-range IDs use printed row zero. |
| [hasAttribute5Race7](has_attribute5_race7.cpp) | 0x2E040 | 124 | 124 | 2 | 2 | references | Require attribute code 5 and race code 7. Out-of-range IDs use printed row zero. |
| [hasKindClass3Attribute2](has_kind_class3_attribute2.cpp) | 0x2E690 | 135 | 135 | 2 | 2 | references | Require kind table column 1 equal to 3 and attribute code 2. Out-of-range IDs use printed row zero. |
| [hasRace32Attribute2](has_race32_attribute2.cpp) | 0x2EAF0 | 124 | 124 | 2 | 2 | references | Require race code 32 and attribute code 2. Out-of-range IDs use printed row zero. |
| [hasRace22Attribute5](has_race22_attribute5.cpp) | 0x2EB70 | 124 | 124 | 2 | 2 | references | Require race code 22 and attribute code 5. Out-of-range IDs use printed row zero. |
| [hasRace23Attribute4](has_race23_attribute4.cpp) | 0x2F280 | 124 | 124 | 2 | 2 | references | Require race code 23 and attribute code 4. Out-of-range IDs use printed row zero. |
| [hasKindClass18Attribute4](has_kind_class18_attribute4.cpp) | 0x2F300 | 135 | 135 | 2 | 2 | references | Require kind table column 1 equal to 18 and attribute code 4. Out-of-range IDs use printed row zero. |
| [hasAttribute4Race4](has_attribute4_race4.cpp) | 0x2F7F0 | 124 | 124 | 2 | 2 | references | Require attribute code 4 and race code 4. Out-of-range IDs use printed row zero. |
| [hasKindClass12Attribute2](has_kind_class12_attribute2.cpp) | 0x30350 | 135 | 135 | 2 | 2 | references | Require kind table column 1 equal to 12 and attribute code 2. Out-of-range IDs use printed row zero. |
| [hasKindClass3Attribute3](has_kind_class3_attribute3.cpp) | 0x30EE0 | 135 | 135 | 2 | 2 | references | Require kind table column 1 equal to 3 and attribute code 3. Out-of-range IDs use printed row zero. |
| [hasAttribute2Race18](has_attribute2_race18.cpp) | 0x31D80 | 124 | 124 | 2 | 2 | references | Require attribute code 2 and race code 18. Out-of-range IDs use printed row zero. |
| [hasKindClass3Attribute1](has_kind_class3_attribute1.cpp) | 0x31FB0 | 135 | 135 | 2 | 2 | references | Require kind table column 1 equal to 3 and attribute code 1. Out-of-range IDs use printed row zero. |
| [hasAttribute1Race7](has_attribute1_race7.cpp) | 0x320B0 | 124 | 124 | 2 | 2 | references | Require attribute code 1 and race code 7. Out-of-range IDs use printed row zero. |
| [hasAttribute1Race3](has_attribute1_race3.cpp) | 0x32820 | 124 | 124 | 2 | 2 | references | Require attribute code 1 and race code 3. Out-of-range IDs use printed row zero. |
| [checkIdentity14950](check_identity14950.cpp) | 0x32970 | 10 | 10 | 6 | 6 | references | Forward the identity comparison with card 14950. |
| [hasKindClass12Attribute3](has_kind_class12_attribute3.cpp) | 0x33630 | 135 | 135 | 2 | 2 | references | Require kind table column 1 equal to 12 and attribute code 3. Out-of-range IDs use printed row zero. |
| [checkIdentity4041](check_identity4041.cpp) | 0x33730 | 10 | 10 | 6 | 7 | references | Forward the identity comparison with card 4041. |
| [checkIdentity4766](check_identity4766.cpp) | 0x33740 | 10 | 10 | 6 | 7 | references | Forward the identity comparison with card 4766. |
| [checkIdentity11133](check_identity11133.cpp) | 0x342F0 | 10 | 10 | 6 | 6 | references | Forward the identity comparison with card 11133. |
| [checkIdentity11087](check_identity11087.cpp) | 0x343F0 | 10 | 10 | 6 | 6 | references | Forward the identity comparison with card 11087. |
| [checkIdentity14137](check_identity14137.cpp) | 0x34B10 | 10 | 10 | 6 | 6 | references | Forward the identity comparison with card 14137. |
| [checkIdentity11022](check_identity11022.cpp) | 0x34D30 | 10 | 10 | 6 | 6 | references | Forward the identity comparison with card 11022. |
| [checkIdentity10933](check_identity10933.cpp) | 0x34E90 | 10 | 10 | 6 | 7 | references | Forward the identity comparison with card 10933. |
| [hasKindFlag2Attribute6](has_kind_flag2_attribute6.cpp) | 0x35100 | 135 | 135 | 2 | 2 | references | Require kind table column 2 equal to 2 and attribute code 6. Out-of-range IDs use printed row zero. |
| [checkIdentity20287](check_identity20287.cpp) | 0x353E0 | 10 | 10 | 6 | 6 | references | Forward the identity comparison with card 20287. |
| [hasAttribute2Race32](has_attribute2_race32.cpp) | 0x36160 | 124 | 124 | 2 | 2 | references | Require attribute code 2 and race code 32. Out-of-range IDs use printed row zero. |
| [checkIdentity18825](check_identity18825.cpp) | 0x364F0 | 10 | 10 | 6 | 6 | references | Forward the identity comparison with card 18825. |
| [hasRace22](has_race22.cpp) | 0x369E0 | 68 | 68 | 2 | 2 | references | Require race code 22. Out-of-range IDs use printed row zero. |
| [hasKind13Icon3](has_kind13_icon3.cpp) | 0x2E0C40 | 124 | 124 | 2 | 2 | references | Require kind code 13 and icon code 3. Out-of-range IDs use printed row zero. |
| [checkIdentity4998](check_identity4998.cpp) | 0xE04D50 | 10 | 10 | 6 | 6 | references | Forward the identity comparison with card 4998. |
| [checkIdentity4999](check_identity4999.cpp) | 0xE04D60 | 10 | 10 | 6 | 6 | references | Forward the identity comparison with card 4999. |
