# Selection rules

[Declarations](rules.hpp) · [Comparison method and limits](../README.md) · [Fixture](../../../../Tests/steam_batch/rules.cpp)

| Proposed entry | Steam RVA | Steam | Object | COFF | Fixture | Difference | Behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- | --- |
| [applyHandRule3731](apply_hand_rule3731.cpp) | 0x748390 | 101 | 73 | 3 | 3 | other | Check a hand slot with the signed row parameter. |
| [applyGraveyardRule3753](apply_graveyard_rule3753.cpp) | 0x748400 | 103 | 80 | 3 | 3 | other | Scan the Graveyard with the row predicate and an unsigned fallback only for parameter -1. |
| [applyDeckRule4852](apply_deck_rule4852.cpp) | 0x74AB50 | 70 | 70 | 61 | 61 | references | Scan the Deck with a mode derived from a positive row parameter or the supplied fallback. |
| [applyGraveyardRule4923](apply_graveyard_rule4923.cpp) | 0x74AC90 | 103 | 80 | 3 | 3 | other | Scan the Graveyard with the row predicate and an unsigned fallback only for parameter -1. |
| [applyGraveyardRule4965](apply_graveyard_rule4965.cpp) | 0x74AFF0 | 103 | 80 | 3 | 3 | other | Scan the Graveyard with the row predicate and an unsigned fallback only for parameter -1. |
| [applyDeckRule5131](apply_deck_rule5131.cpp) | 0x74B720 | 67 | 67 | 58 | 58 | references | Scan the Deck with the incremented limit in mask bits starting at bit 17. |
| [applyGraveyardRule5606](apply_graveyard_rule5606.cpp) | 0x74F810 | 103 | 80 | 3 | 3 | other | Scan the Graveyard with the row predicate and an unsigned fallback only for parameter -1. |
| [applyBanishedRule5846](apply_banished_rule5846.cpp) | 0x750690 | 103 | 80 | 3 | 3 | other | Scan banished cards with the row predicate and an unsigned fallback only for parameter -1. |
| [applyGraveyardRule3689](apply_graveyard_rule3689.cpp) | 0x750AA0 | 105 | 81 | 3 | 3 | other | Scan the Graveyard with the row parameter in the high half of a packed key. |
| [applyHandRule6281](apply_hand_rule6281.cpp) | 0x751060 | 86 | 86 | 7 | 7 | references | Check a hand slot with the effect choice in mask bits starting at bit 17. |
| [applyHandRule6347](apply_hand_rule6347.cpp) | 0x752180 | 81 | 81 | 7 | 7 | references | Check a hand slot with an active effect and no key. |
| [applyGraveyardRule6644](apply_graveyard_rule6644.cpp) | 0x753950 | 103 | 80 | 3 | 3 | other | Scan the Graveyard with the row predicate and an unsigned fallback only for parameter -1. |
| [applyDeckRule8378](apply_deck_rule8378.cpp) | 0x754B80 | 71 | 71 | 62 | 62 | references | Scan the Deck with the limit in mask bits starting at bit 17. |
| [applyExtraDeckRule6901](apply_extra_deck_rule6901.cpp) | 0x7556C0 | 98 | 70 | 0 | 0 | other | Scan the Extra Deck with mask bits 0x700 set. |
| [applyDeckRule6951](apply_deck_rule6951.cpp) | 0x755C70 | 82 | 82 | 73 | 73 | references | Scan the Deck with a limit capped at twelve after halving the input. |
| [applyDeckRule7107](apply_deck_rule7107.cpp) | 0x756630 | 104 | 81 | 3 | 3 | other | Scan the Deck with the card ID when the row parameter is nonpositive. |
| [applyDeckRule7282](apply_deck_rule7282.cpp) | 0x756E90 | 111 | 79 | 0 | 0 | other | Scan the Deck with a separate mode for 13491. |
| [applyDeckRule7506](apply_deck_rule7506.cpp) | 0x7581A0 | 71 | 71 | 28 | 28 | references | Scan the Deck with a mode derived from a positive row parameter or the supplied fallback. |
| [applyGraveyardRule7555](apply_graveyard_rule7555.cpp) | 0x7585E0 | 76 | 76 | 7 | 7 | references | Scan the Graveyard with an active effect and no key. |
| [applyGraveyardRule7649](apply_graveyard_rule7649.cpp) | 0x758D90 | 113 | 82 | 3 | 3 | other | Scan the Graveyard with the current player as the key. |
| [applyDeckRule8055](apply_deck_rule8055.cpp) | 0x759A00 | 100 | 74 | 3 | 3 | other | Scan the Deck with a zero-extended word key. |
| [applyGraveyardRule8198](apply_graveyard_rule8198.cpp) | 0x75A8A0 | 77 | 77 | 68 | 68 | references | Scan the Graveyard with a limit capped at twelve. |
| [applyGraveyardRule8449](apply_graveyard_rule8449.cpp) | 0x75E640 | 96 | 68 | 3 | 3 | other | Scan the Graveyard with a fixed key of 0xffff. |
| [applyGraveyardRule8527](apply_graveyard_rule8527.cpp) | 0x75E9F0 | 96 | 68 | 3 | 3 | other | Scan the Graveyard with the signed row parameter. |
| [applyExtraDeckRule8576](apply_extra_deck_rule8576.cpp) | 0x75EAB0 | 103 | 80 | 3 | 3 | other | Scan the Extra Deck with the row predicate and an unsigned fallback only for parameter -1. |
| [applyGraveyardRule8664](apply_graveyard_rule8664.cpp) | 0x75F9E0 | 79 | 79 | 70 | 70 | references | Scan the Graveyard with a limit capped at twelve. |
| [applyGraveyardRule8943](apply_graveyard_rule8943.cpp) | 0x760A90 | 79 | 79 | 70 | 70 | references | Scan the Graveyard with a limit capped at twelve. |
| [applyExtraDeckRule9066](apply_extra_deck_rule9066.cpp) | 0x7614F0 | 93 | 65 | 0 | 0 | other | Scan the Extra Deck with the full input key. |
| [applyExtraDeckRule9068](apply_extra_deck_rule9068.cpp) | 0x761550 | 120 | 92 | 3 | 3 | other | Scan the Extra Deck with a packed input split into a key and a mask field. |
| [applyExtraDeckRule9093](apply_extra_deck_rule9093.cpp) | 0x7615D0 | 103 | 80 | 3 | 3 | other | Scan the Extra Deck with the row predicate and an unsigned fallback only for parameter -1. |
| [applyExtraDeckRule9118](apply_extra_deck_rule9118.cpp) | 0x761870 | 97 | 69 | 0 | 0 | other | Scan the Extra Deck with mask bit 11 set. |
| [applyGraveyardRule9448](apply_graveyard_rule9448.cpp) | 0x762B60 | 104 | 81 | 3 | 3 | other | Scan the Graveyard with the card ID when the row parameter is nonpositive. |
| [applyDeckRule9450](apply_deck_rule9450.cpp) | 0x762BD0 | 113 | 86 | 3 | 3 | other | Scan the Deck with all key bits except the one indexed by the low five bits. |
| [applyGraveyardRule9583](apply_graveyard_rule9583.cpp) | 0x763D90 | 96 | 68 | 3 | 3 | other | Scan the Graveyard with the signed row parameter. |
| [applyDeckRule9907](apply_deck_rule9907.cpp) | 0x7650D0 | 96 | 68 | 3 | 3 | other | Scan the Deck with the signed row parameter. |
| [applyDeckRule10023](apply_deck_rule10023.cpp) | 0x765600 | 77 | 77 | 68 | 68 | references | Scan the Deck with a limit capped at twelve. |
| [applyGraveyardRule10223](apply_graveyard_rule10223.cpp) | 0x7679E0 | 114 | 91 | 0 | 0 | other | Scan the Graveyard with all key bits except the one indexed by the low five bits. |
| [applyGraveyardRule10234](apply_graveyard_rule10234.cpp) | 0x767B10 | 105 | 81 | 3 | 3 | other | Scan the Graveyard with the row parameter in the high half of a packed key. |
| [applyExtraDeckRule10292](apply_extra_deck_rule10292.cpp) | 0x768610 | 93 | 65 | 0 | 0 | other | Scan the Extra Deck with the full input key. |
| [applyExtraDeckRule10326](apply_extra_deck_rule10326.cpp) | 0x7688F0 | 101 | 73 | 3 | 3 | other | Scan the Extra Deck with a zero-extended word key. |
| [applyExtraDeckRule10405](apply_extra_deck_rule10405.cpp) | 0x769010 | 98 | 70 | 0 | 0 | other | Scan the Extra Deck with mask bits 0x900 set. |
| [applyExtraDeckRule13985](apply_extra_deck_rule13985.cpp) | 0x769080 | 98 | 70 | 0 | 0 | other | Scan the Extra Deck with mask bits 0x900 set. |
| [applyGraveyardRule10408](apply_graveyard_rule10408.cpp) | 0x769350 | 71 | 71 | 25 | 25 | references | Scan the Graveyard with a side check against the opponent. |
| [applyGraveyardRule10440](apply_graveyard_rule10440.cpp) | 0x769920 | 96 | 68 | 3 | 3 | other | Scan the Graveyard with the signed row parameter. |
| [applyGraveyardRule10455](apply_graveyard_rule10455.cpp) | 0x769A60 | 93 | 65 | 3 | 3 | other | Scan the Graveyard with the signed variant as the key. |
| [applyGraveyardRule10455Alternate](apply_graveyard_rule10455_alternate.cpp) | 0x769C80 | 93 | 65 | 3 | 3 | other | Scan the Graveyard with the signed variant as the key. |
| [applyHandRule10576](apply_hand_rule10576.cpp) | 0x76B5C0 | 120 | 93 | 3 | 3 | other | Check a hand slot with the active effect word when present. |
| [applyDeckRule10699](apply_deck_rule10699.cpp) | 0x76BD00 | 115 | 87 | 3 | 3 | other | Scan the Deck with an alternate predicate and no key for a zero word. |
| [applyDeckRule10798](apply_deck_rule10798.cpp) | 0x76C7E0 | 98 | 70 | 4 | 4 | other | Scan the Deck with the full input key. |
| [applyHandRule10831](apply_hand_rule10831.cpp) | 0x76D0A0 | 98 | 70 | 3 | 3 | other | Check a hand slot with the signed row parameter. |
| [applyHandRule11091](apply_hand_rule11091.cpp) | 0x76DE30 | 101 | 73 | 3 | 3 | other | Check a hand slot with the signed row parameter. |
| [applyExtraDeckRule11107](apply_extra_deck_rule11107.cpp) | 0x76DF60 | 113 | 91 | 3 | 3 | other | Scan the Extra Deck with a packed input split into a key and the mode. |
| [applyExtraDeckRule11188](apply_extra_deck_rule11188.cpp) | 0x76F0F0 | 93 | 65 | 0 | 0 | other | Scan the Extra Deck with the full input key. |
| [applyDeckRule11298](apply_deck_rule11298.cpp) | 0x76FC90 | 96 | 68 | 3 | 3 | other | Scan the Deck with a fixed key of 0. |
| [applyExtraDeckRule11410](apply_extra_deck_rule11410.cpp) | 0x770EB0 | 98 | 70 | 0 | 0 | other | Scan the Extra Deck with mask bits 0x700 set. |
| [applyExtraDeckRule11437](apply_extra_deck_rule11437.cpp) | 0x771100 | 98 | 70 | 4 | 4 | other | Scan the Extra Deck with the full input key. |
| [applyExtraDeckRule11549](apply_extra_deck_rule11549.cpp) | 0x771B90 | 96 | 68 | 3 | 3 | other | Scan the Extra Deck with the signed row parameter. |
| [applyDeckRule11549](apply_deck_rule11549.cpp) | 0x771CF0 | 96 | 68 | 3 | 3 | other | Scan the Deck with the signed row parameter. |
| [applyGraveyardRule11609](apply_graveyard_rule11609.cpp) | 0x772B20 | 53 | 53 | 44 | 44 | references | Scan the Graveyard with a side check against the player. |
| [applyGraveyardRule11610](apply_graveyard_rule11610.cpp) | 0x772BF0 | 104 | 76 | 3 | 3 | other | Scan the Graveyard with the current player as the key. |
| [applyExtraDeckRule11683](apply_extra_deck_rule11683.cpp) | 0x773260 | 79 | 79 | 28 | 28 | references | Scan the Extra Deck with the limit in mask bits starting at bit 17. |
| [applyGraveyardRule11743](apply_graveyard_rule11743.cpp) | 0x774930 | 92 | 64 | 3 | 3 | other | Scan the Graveyard with the current player as the key. |
| [applyExtraDeckRule11841](apply_extra_deck_rule11841.cpp) | 0x775310 | 98 | 70 | 0 | 0 | other | Scan the Extra Deck with mask bits 0x900 set. |
| [applyExtraDeckRule11843](apply_extra_deck_rule11843.cpp) | 0x775560 | 101 | 73 | 3 | 3 | other | Scan the Extra Deck with the signed row parameter. |
| [applyHandRule11885](apply_hand_rule11885.cpp) | 0x775C00 | 79 | 79 | 7 | 7 | references | Check a hand slot with the active effect choice. |
| [applyExtraDeckRule11885](apply_extra_deck_rule11885.cpp) | 0x775DC0 | 89 | 89 | 7 | 7 | references | Scan the Extra Deck with two mask bits cleared when the first extra effect word is set. |
| [applyHandRule11892](apply_hand_rule11892.cpp) | 0x775E20 | 83 | 83 | 7 | 7 | references | Check a hand slot with the active effect choice. |
| [applyExtraDeckRule11892](apply_extra_deck_rule11892.cpp) | 0x775F80 | 89 | 89 | 7 | 7 | references | Scan the Extra Deck with two mask bits cleared when the first extra effect word is set. |
| [applyGraveyardRule11915](apply_graveyard_rule11915.cpp) | 0x776170 | 96 | 68 | 3 | 3 | other | Scan the Graveyard with the signed row parameter. |
| [applyExtraDeckRule12059](apply_extra_deck_rule12059.cpp) | 0x777500 | 116 | 88 | 0 | 0 | other | Scan the Extra Deck with the mode chosen by the top four bits. |
| [applyExtraDeckRule12088](apply_extra_deck_rule12088.cpp) | 0x777850 | 93 | 65 | 0 | 0 | other | Scan the Extra Deck with the full input key. |
| [applyBanishedRule12163](apply_banished_rule12163.cpp) | 0x777DA0 | 98 | 70 | 4 | 4 | other | Scan banished cards with a strictly positive key. |
| [applyExtraDeckRule12171](apply_extra_deck_rule12171.cpp) | 0x778230 | 105 | 79 | 3 | 3 | other | Scan the Extra Deck with a key made from the player byte and an input byte. |
| [applyGraveyardRule12203](apply_graveyard_rule12203.cpp) | 0x7785F0 | 98 | 70 | 3 | 3 | other | Scan the Graveyard with the signed variant as the key. |
| [applyGraveyardRule12223](apply_graveyard_rule12223.cpp) | 0x778AB0 | 60 | 60 | 46 | 46 | references | Scan the Graveyard with a side check against the player. |
| [applyDeckRule12392](apply_deck_rule12392.cpp) | 0x77AA10 | 112 | 84 | 3 | 3 | other | Scan the Deck with a packed input split into a key and the mode. |
| [applyGraveyardRule12412](apply_graveyard_rule12412.cpp) | 0x77AD00 | 70 | 70 | 61 | 61 | references | Scan the Graveyard with the limit in mask bits starting at bit 17. |
| [applyBanishedRule12435](apply_banished_rule12435.cpp) | 0x77AF20 | 96 | 68 | 3 | 3 | other | Scan banished cards with a zero-extended word key. |
| [applyBanishedRule12435Alternate](apply_banished_rule12435_alternate.cpp) | 0x77AF80 | 96 | 68 | 3 | 3 | other | Scan banished cards with a zero-extended word key. |
| [applyGraveyardRule12440](apply_graveyard_rule12440.cpp) | 0x77AFE0 | 65 | 65 | 56 | 56 | references | Scan the Graveyard with the limit in mask bits starting at bit 17. |
| [applyDeckRule12563](apply_deck_rule12563.cpp) | 0x77B8F0 | 96 | 68 | 3 | 3 | other | Scan the Deck with the signed row parameter. |
| [applyBanishedRule12590](apply_banished_rule12590.cpp) | 0x77BA50 | 96 | 68 | 3 | 3 | other | Scan banished cards with the signed row parameter. |
| [applyHandRule12622](apply_hand_rule12622.cpp) | 0x77BEE0 | 102 | 74 | 3 | 3 | other | Check a hand slot with the original mask as key and two extra mask bits. |
| [applyDeckRule12622](apply_deck_rule12622.cpp) | 0x77C140 | 97 | 69 | 3 | 3 | other | Scan the Deck with the original mask as key and two extra mask bits. |
| [applyGraveyardRule12657](apply_graveyard_rule12657.cpp) | 0x77C1B0 | 72 | 72 | 63 | 63 | references | Scan the Graveyard with the limit in mask bits starting at bit 17. |
| [applyDeckRule12661](apply_deck_rule12661.cpp) | 0x77C200 | 113 | 86 | 3 | 3 | other | Scan the Deck with all key bits except the one indexed by the low five bits. |
| [applyDeckRule12684](apply_deck_rule12684.cpp) | 0x77C280 | 77 | 77 | 68 | 68 | references | Scan the Deck with a limit capped at twelve. |
| [applyExtraDeckRule12715](apply_extra_deck_rule12715.cpp) | 0x77C5A0 | 93 | 65 | 0 | 0 | other | Scan the Extra Deck with the full input key. |
| [applyHandRule12757](apply_hand_rule12757.cpp) | 0x77CC90 | 101 | 73 | 3 | 3 | other | Check a hand slot with the signed row parameter. |
| [applyGraveyardRule12804](apply_graveyard_rule12804.cpp) | 0x77D3B0 | 92 | 64 | 3 | 3 | other | Scan the Graveyard with the current player as the key. |
| [applyGraveyardRule12894](apply_graveyard_rule12894.cpp) | 0x77DCD0 | 76 | 76 | 7 | 7 | references | Scan the Graveyard with an active effect and no key. |
| [applyExtraDeckRule12939](apply_extra_deck_rule12939.cpp) | 0x77E720 | 96 | 68 | 3 | 3 | other | Scan the Extra Deck with a fixed key of 0x78. |
| [applyGraveyardRule13170](apply_graveyard_rule13170.cpp) | 0x77F850 | 110 | 82 | 0 | 0 | other | Scan the Graveyard with the full input key. |
| [applyExtraDeckRule13184](apply_extra_deck_rule13184.cpp) | 0x77FAB0 | 98 | 70 | 4 | 4 | other | Scan the Extra Deck with the full input key. |
| [applyExtraDeckRule13432](apply_extra_deck_rule13432.cpp) | 0x781920 | 93 | 65 | 0 | 0 | other | Scan the Extra Deck with the full input key. |
| [applyHandRule13478](apply_hand_rule13478.cpp) | 0x7844E0 | 98 | 70 | 3 | 3 | other | Check a hand slot with the signed variant as the key. |
| [applyGraveyardRule13490](apply_graveyard_rule13490.cpp) | 0x784BF0 | 87 | 87 | 7 | 7 | references | Scan the Graveyard with mode eight only for a supplied six. |
| [applyDeckRule13534](apply_deck_rule13534.cpp) | 0x784F10 | 105 | 80 | 3 | 3 | other | Scan the Deck with the row parameter in the low half of a packed key. |
| [applyGraveyardRule13571](apply_graveyard_rule13571.cpp) | 0x785850 | 109 | 80 | 4 | 4 | other | Scan the Graveyard with a nonnegative key whose second byte is at most six. |
| [applyExtraDeckRule13625](apply_extra_deck_rule13625.cpp) | 0x785FA0 | 93 | 65 | 0 | 0 | other | Scan the Extra Deck with the full input key. |
| [applyHandRule13782](apply_hand_rule13782.cpp) | 0x787550 | 81 | 81 | 7 | 7 | references | Check a hand slot with an active effect and no key. |
| [applyDeckRule13782](apply_deck_rule13782.cpp) | 0x787920 | 72 | 72 | 7 | 7 | references | Scan the Deck with an active effect and no key. |
| [applyExtraDeckRule13851](apply_extra_deck_rule13851.cpp) | 0x7880F0 | 96 | 68 | 3 | 3 | other | Scan the Extra Deck with the signed row parameter. |
| [applyHandRule13853](apply_hand_rule13853.cpp) | 0x788150 | 124 | 97 | 3 | 3 | other | Check a hand slot with the active effect word or zero if absent. |
| [applyExtraDeckRule13864](apply_extra_deck_rule13864.cpp) | 0x788230 | 93 | 65 | 0 | 0 | other | Scan the Extra Deck with the full input key. |
| [applyHandRule13865](apply_hand_rule13865.cpp) | 0x788290 | 124 | 97 | 3 | 3 | other | Check a hand slot with the active effect word or zero if absent. |
| [applyExtraDeckRule13991](apply_extra_deck_rule13991.cpp) | 0x789540 | 98 | 70 | 0 | 0 | other | Scan the Extra Deck with mask bits 0x700 set. |
| [applyDeckRule13991](apply_deck_rule13991.cpp) | 0x7895B0 | 98 | 70 | 3 | 3 | other | Scan the Deck with a packed input split into a key and the variant. |
| [applyGraveyardRule14023](apply_graveyard_rule14023.cpp) | 0x7896E0 | 96 | 68 | 3 | 3 | other | Scan the Graveyard with the signed row parameter. |
| [applyGraveyardRule14118](apply_graveyard_rule14118.cpp) | 0x789A30 | 60 | 60 | 51 | 51 | references | Scan the Graveyard with a side check against the player. |
| [applyExtraDeckRule14124](apply_extra_deck_rule14124.cpp) | 0x789EF0 | 105 | 76 | 3 | 3 | other | Scan the Extra Deck with a two-word key ending in zero. |
| [applyDeckRule14206](apply_deck_rule14206.cpp) | 0x78B270 | 97 | 70 | 0 | 0 | other | Scan the Deck with mode bit nine from the low input bit. |
| [applyHandRule14221](apply_hand_rule14221.cpp) | 0x78B3B0 | 124 | 97 | 3 | 3 | other | Check a hand slot with the active effect word or zero if absent. |
| [applyGraveyardRule14286](apply_graveyard_rule14286.cpp) | 0x78BE20 | 109 | 80 | 4 | 4 | other | Scan the Graveyard with a nonnegative key whose second byte is at most six. |
| [applyGraveyardRule14316](apply_graveyard_rule14316.cpp) | 0x78BF40 | 107 | 75 | 0 | 0 | other | Scan the Graveyard with a separate mode for 14316. |
| [applyHandRule14641](apply_hand_rule14641.cpp) | 0x790CB0 | 124 | 97 | 3 | 3 | other | Check a hand slot with the active effect word or zero if absent. |
| [applyHandRule14642](apply_hand_rule14642.cpp) | 0x790D30 | 124 | 97 | 3 | 3 | other | Check a hand slot with the active effect word or zero if absent. |
| [applyHandRule14678](apply_hand_rule14678.cpp) | 0x7912C0 | 98 | 70 | 3 | 3 | other | Check a hand slot with the signed variant as the key. |
| [applyExtraDeckRule14679](apply_extra_deck_rule14679.cpp) | 0x7915C0 | 93 | 65 | 0 | 0 | other | Scan the Extra Deck with the full input key. |
| [applyGraveyardRule14775](apply_graveyard_rule14775.cpp) | 0x793200 | 102 | 73 | 3 | 3 | other | Scan the Graveyard with a two-word key ending in zero. |
| [applyGraveyardRule14992](apply_graveyard_rule14992.cpp) | 0x795740 | 93 | 65 | 3 | 3 | other | Scan the Graveyard with the signed variant as the key. |
| [applyDeckRule15023](apply_deck_rule15023.cpp) | 0x7964F0 | 96 | 68 | 3 | 3 | other | Scan the Deck with a zero-extended byte key. |
| [applyHandRule15023](apply_hand_rule15023.cpp) | 0x796610 | 105 | 105 | 9 | 9 | references | Check a hand slot with the predicate disabled when the first extra effect word is set. |
| [applyExtraDeckRule15286](apply_extra_deck_rule15286.cpp) | 0x7988D0 | 93 | 65 | 0 | 0 | other | Scan the Extra Deck with the full input key. |
| [applyHandRule15309](apply_hand_rule15309.cpp) | 0x798A70 | 81 | 81 | 7 | 7 | references | Check a hand slot with an active effect and no key. |
| [applyGraveyardRule15319](apply_graveyard_rule15319.cpp) | 0x798C40 | 100 | 72 | 3 | 3 | other | Scan the Graveyard with bit ten added to the low input byte. |
| [applyDeckRule15473](apply_deck_rule15473.cpp) | 0x799A50 | 96 | 68 | 3 | 3 | other | Scan the Deck with the signed row parameter. |
| [applyHandRule15497](apply_hand_rule15497.cpp) | 0x79A110 | 98 | 70 | 3 | 3 | other | Check a hand slot with the signed variant as the key. |
| [applyGraveyardRule15612](apply_graveyard_rule15612.cpp) | 0x79B3B0 | 96 | 68 | 3 | 3 | other | Scan the Graveyard with a fixed key of 4. |
| [applyHandRule15768](apply_hand_rule15768.cpp) | 0x79E0A0 | 120 | 93 | 3 | 3 | other | Check a hand slot with the active effect word when present. |
| [applyExtraDeckRule15850](apply_extra_deck_rule15850.cpp) | 0x79E9B0 | 102 | 74 | 3 | 3 | other | Scan the Extra Deck with a filtered input key. |
| [applyHandRule15853](apply_hand_rule15853.cpp) | 0x79EAC0 | 101 | 73 | 3 | 3 | other | Check a hand slot with the signed row parameter. |
| [applyGraveyardRule15860](apply_graveyard_rule15860.cpp) | 0x79EBD0 | 96 | 68 | 3 | 3 | other | Scan the Graveyard with the signed row parameter. |
| [applyHandRule15973](apply_hand_rule15973.cpp) | 0x79F5D0 | 98 | 70 | 3 | 3 | other | Check a hand slot with the signed variant as the key. |
| [applyGraveyardRule15973](apply_graveyard_rule15973.cpp) | 0x79F6C0 | 93 | 65 | 3 | 3 | other | Scan the Graveyard with the signed variant as the key. |
| [applyGraveyardRule16037](apply_graveyard_rule16037.cpp) | 0x7A0C20 | 105 | 81 | 3 | 3 | other | Scan the Graveyard with the row parameter in the high half of a packed key. |
| [applyExtraDeckRule16095](apply_extra_deck_rule16095.cpp) | 0x7A1250 | 96 | 68 | 3 | 3 | other | Scan the Extra Deck with the signed row parameter. |
| [applyExtraDeckRule16109](apply_extra_deck_rule16109.cpp) | 0x7A16C0 | 100 | 72 | 3 | 3 | other | Scan the Extra Deck with a filtered input key. |
| [applyGraveyardRule16221](apply_graveyard_rule16221.cpp) | 0x7A2220 | 98 | 70 | 3 | 3 | other | Scan the Graveyard with a filtered input key. |
| [applyGraveyardRule16226](apply_graveyard_rule16226.cpp) | 0x7A2370 | 72 | 72 | 7 | 7 | references | Scan the Graveyard with an active effect and no key. |
| [applyExtraDeckRule16237](apply_extra_deck_rule16237.cpp) | 0x7A2C80 | 96 | 68 | 3 | 3 | other | Scan the Extra Deck with a zero-extended word key. |
| [applyExtraDeckRule16256](apply_extra_deck_rule16256.cpp) | 0x7A3140 | 96 | 68 | 3 | 3 | other | Scan the Extra Deck with a zero-extended word key. |
| [applyGraveyardRule16264](apply_graveyard_rule16264.cpp) | 0x7A3920 | 119 | 92 | 3 | 3 | other | Scan the Graveyard with the active effect word or zero if absent. |
| [applyDeckRule16301](apply_deck_rule16301.cpp) | 0x7A43E0 | 96 | 68 | 3 | 3 | other | Scan the Deck with a zero-extended byte key. |
| [applyGraveyardRule16329](apply_graveyard_rule16329.cpp) | 0x7A4800 | 113 | 85 | 0 | 0 | other | Scan the Graveyard with a different predicate and no key for zero. |
| [applyHandRule16394](apply_hand_rule16394.cpp) | 0x7A5430 | 150 | 98 | 3 | 3 | other | Check a hand slot with the active effect choice. |
| [applyHandRule16397](apply_hand_rule16397.cpp) | 0x7A5730 | 81 | 81 | 7 | 7 | references | Check a hand slot with an active effect and no key. |
| [applyGraveyardRule16427](apply_graveyard_rule16427.cpp) | 0x7A5E30 | 72 | 72 | 7 | 7 | references | Scan the Graveyard with an active effect and no key. |
| [applyHandRule16477](apply_hand_rule16477.cpp) | 0x7A6130 | 81 | 81 | 7 | 7 | references | Check a hand slot with an active effect and no key. |
| [applyHandRule16477Alternate](apply_hand_rule16477_alternate.cpp) | 0x7A6210 | 120 | 93 | 3 | 3 | other | Check a hand slot with the active effect word when present. |
| [applyBanishedRule16514](apply_banished_rule16514.cpp) | 0x7A6C70 | 86 | 86 | 36 | 36 | references | Scan banished cards with a limit capped at twelve and zero mapped to twelve. |
| [applyHandRule16626](apply_hand_rule16626.cpp) | 0x7A83E0 | 86 | 86 | 7 | 7 | references | Check a hand slot with the active effect choice. |
| [applyHandRule16999](apply_hand_rule16999.cpp) | 0x7AA960 | 81 | 81 | 7 | 7 | references | Check a hand slot with an active effect and no key. |
| [applyExtraDeckRule17105](apply_extra_deck_rule17105.cpp) | 0x7AC4F0 | 98 | 70 | 0 | 0 | other | Scan the Extra Deck with mask bits 0x900 set. |
| [applyGraveyardRule17134](apply_graveyard_rule17134.cpp) | 0x7AC9A0 | 96 | 68 | 3 | 3 | other | Scan the Graveyard with a fixed key of 5. |
| [applyExtraDeckRule17428](apply_extra_deck_rule17428.cpp) | 0x7AE0B0 | 103 | 75 | 3 | 3 | other | Scan the Extra Deck with a filtered input key. |
| [applyHandRule17434](apply_hand_rule17434.cpp) | 0x7AE6F0 | 120 | 93 | 3 | 3 | other | Check a hand slot with the active effect word when present. |
| [applyExtraDeckRule17469](apply_extra_deck_rule17469.cpp) | 0x7AF380 | 76 | 76 | 7 | 7 | references | Scan the Extra Deck with an active effect and no key. |
| [applyHandRule17621](apply_hand_rule17621.cpp) | 0x7B0780 | 77 | 77 | 7 | 7 | references | Check a hand slot with an active effect and no key. |
| [applyDeckRule17757](apply_deck_rule17757.cpp) | 0x7B1C60 | 110 | 82 | 0 | 0 | other | Scan the Deck with the full input key. |
| [applyGraveyardRule17955](apply_graveyard_rule17955.cpp) | 0x7B3540 | 113 | 85 | 3 | 3 | other | Scan the Graveyard with a zero-extended word key. |
| [applyGraveyardRule18201](apply_graveyard_rule18201.cpp) | 0x7B4B60 | 96 | 68 | 3 | 3 | other | Scan the Graveyard with the signed row parameter. |
| [applyHandRule18207](apply_hand_rule18207.cpp) | 0x7B52E0 | 81 | 81 | 7 | 7 | references | Check a hand slot with an active effect and no key. |
| [applyBanishedRule18221](apply_banished_rule18221.cpp) | 0x7B5720 | 93 | 65 | 0 | 0 | other | Scan banished cards with the full input key. |
| [applyGraveyardRule18375](apply_graveyard_rule18375.cpp) | 0x7B6010 | 113 | 85 | 3 | 3 | other | Scan the Graveyard with a zero-extended word key. |
| [applyGraveyardRule18375Alternate](apply_graveyard_rule18375_alternate.cpp) | 0x7B6090 | 113 | 85 | 3 | 3 | other | Scan the Graveyard with a zero-extended word key. |
| [applyDeckRule18431](apply_deck_rule18431.cpp) | 0x7B6D80 | 76 | 76 | 7 | 7 | references | Scan the Deck with an active effect and no key. |
| [applyDeckRule18494](apply_deck_rule18494.cpp) | 0x7B75F0 | 71 | 71 | 28 | 28 | references | Scan the Deck with a mode derived from a positive row parameter or the supplied fallback. |
| [applyGraveyardRule18511](apply_graveyard_rule18511.cpp) | 0x7B81E0 | 110 | 82 | 0 | 0 | other | Scan the Graveyard with the full input key. |
| [applyGraveyardRule18532](apply_graveyard_rule18532.cpp) | 0x7B8B20 | 110 | 82 | 0 | 0 | other | Scan the Graveyard with the full input key. |
| [applyGraveyardRule18619](apply_graveyard_rule18619.cpp) | 0x7B9180 | 76 | 76 | 7 | 7 | references | Scan the Graveyard with an active effect and no key. |
| [applyExtraDeckRule18668](apply_extra_deck_rule18668.cpp) | 0x7B9710 | 76 | 76 | 7 | 7 | references | Scan the Extra Deck with an active effect and no key. |
| [applyExtraDeckRule18675](apply_extra_deck_rule18675.cpp) | 0x7B9940 | 96 | 68 | 3 | 3 | other | Scan the Extra Deck with a zero-extended word key. |
| [applyHandRule18727](apply_hand_rule18727.cpp) | 0x7B9D30 | 80 | 80 | 7 | 7 | references | Check a hand slot with event data merged into the mask. |
| [applyDeckRule18734](apply_deck_rule18734.cpp) | 0x7B9D80 | 117 | 94 | 3 | 3 | other | Scan the Deck with a packed input split into a key and a mask field. |
| [applyHandRule18813](apply_hand_rule18813.cpp) | 0x7BAA20 | 120 | 93 | 3 | 3 | other | Check a hand slot with the active effect word when present. |
| [applyGraveyardRule18954](apply_graveyard_rule18954.cpp) | 0x7BD050 | 76 | 76 | 7 | 7 | references | Scan the Graveyard with an active effect and no key. |
| [applyHandRule19157](apply_hand_rule19157.cpp) | 0x7BE890 | 81 | 81 | 7 | 7 | references | Check a hand slot with an active effect and no key. |
| [applyHandRule19192](apply_hand_rule19192.cpp) | 0x7BEDB0 | 105 | 105 | 9 | 9 | references | Check a hand slot with the predicate disabled when the first extra effect word is set. |
| [applyHandRule19220](apply_hand_rule19220.cpp) | 0x7C04F0 | 133 | 98 | 3 | 3 | other | Check a hand slot with an inverted effect word restricted to mask 0x34. |
| [applyDeckRule19362](apply_deck_rule19362.cpp) | 0x7C0A80 | 81 | 81 | 37 | 37 | references | Scan the Deck with a limit capped at twelve. |
| [applyGraveyardRule19627](apply_graveyard_rule19627.cpp) | 0x7C2FE0 | 77 | 77 | 68 | 68 | references | Scan the Graveyard with a limit capped at twelve. |
| [applyBanishedRule19921](apply_banished_rule19921.cpp) | 0x7C6580 | 96 | 68 | 3 | 3 | other | Scan banished cards with a zero-extended word key. |
| [applyDeckRule20289](apply_deck_rule20289.cpp) | 0x7C8F80 | 72 | 72 | 7 | 7 | references | Scan the Deck with an active effect and no key. |
| [applyBanishedRule20290](apply_banished_rule20290.cpp) | 0x7C9040 | 96 | 68 | 3 | 3 | other | Scan banished cards with a zero-extended word key. |
| [applyHandRule20321](apply_hand_rule20321.cpp) | 0x7C90A0 | 101 | 73 | 3 | 3 | other | Check a hand slot with the signed row parameter. |
| [applyGraveyardRule20535](apply_graveyard_rule20535.cpp) | 0x7CA570 | 72 | 72 | 7 | 7 | references | Scan the Graveyard with an active effect and no key. |
| [applyDeckRule20597](apply_deck_rule20597.cpp) | 0x7CAC40 | 72 | 72 | 7 | 7 | references | Scan the Deck with an active effect and no key. |
| [applyGraveyardRule20784](apply_graveyard_rule20784.cpp) | 0x7CB4F0 | 113 | 85 | 3 | 3 | other | Scan the Graveyard with a zero-extended word key. |
| [applyGraveyardRule21667](apply_graveyard_rule21667.cpp) | 0x7CF420 | 103 | 80 | 3 | 3 | other | Scan the Graveyard with the row predicate and an unsigned fallback only for parameter -1. |
| [applyHandRule21798](apply_hand_rule21798.cpp) | 0x7CFC70 | 124 | 97 | 3 | 3 | other | Check a hand slot with the active effect word or zero if absent. |
| [applyHandRule22072](apply_hand_rule22072.cpp) | 0x7D14B0 | 104 | 76 | 3 | 3 | other | Check a hand slot with the opposing player as the key. |
| [applyGraveyardRule22075](apply_graveyard_rule22075.cpp) | 0x7D1770 | 113 | 85 | 3 | 3 | other | Scan the Graveyard with a zero-extended byte key. |
| [applyExtraDeckRule22566](apply_extra_deck_rule22566.cpp) | 0x7D3900 | 98 | 70 | 4 | 4 | other | Scan the Extra Deck with the full input key. |
| [applyDeckRule22579](apply_deck_rule22579.cpp) | 0x7D3C00 | 103 | 79 | 3 | 3 | other | Scan the Deck with a packed input split into a key and the mode. |
| [applyExtraDeckRule22929](apply_extra_deck_rule22929.cpp) | 0x7D47D0 | 93 | 65 | 0 | 0 | other | Scan the Extra Deck with the full input key. |
| [applyDeckRule23146](apply_deck_rule23146.cpp) | 0x7D5940 | 72 | 72 | 7 | 7 | references | Scan the Deck with an active effect and no key. |
| [applyExtraDeckRule23526](apply_extra_deck_rule23526.cpp) | 0x7D6F40 | 93 | 65 | 0 | 0 | other | Scan the Extra Deck with the full input key. |
