# Selection callbacks

[Declarations](selectors.hpp) · [Comparison method and limits](../README.md) · [Fixture](../../../../Tests/steam_batch/selectors.cpp)

| Proposed entry | Steam RVA | Steam | Object | COFF | Fixture | Difference | Behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- | --- |
| [selectDeckRow4913](select_deck_row4913.cpp) | 0x74AC50 | 60 | 60 | 51 | 51 | references | Scan the Deck. Pack the supplied value into the high seven mode bits. |
| [selectDeckRow4962](select_deck_row4962.cpp) | 0x74AFB0 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectDeckRow4969](select_deck_row4969.cpp) | 0x74B060 | 61 | 61 | 52 | 52 | references | Scan the Deck. Pack the supplied value into the high seven mode bits. |
| [checkHandRow4988](check_hand_row4988.cpp) | 0x74B1A0 | 60 | 60 | 36 | 37 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow5654](select_graveyard_row5654.cpp) | 0x74FA70 | 48 | 48 | 39 | 39 | references | Scan the Graveyard. Use the player supplied as the third argument. |
| [checkHandRow5837](check_hand_row5837.cpp) | 0x7505D0 | 64 | 64 | 36 | 37 | references | Check a hand slot. Use mode 0x20 with a fixed predicate. |
| [checkHandRow7322](check_hand_row7322.cpp) | 0x750610 | 64 | 64 | 36 | 37 | references | Check a hand slot. Use mode 0x22 with a fixed predicate. |
| [checkHandRow6753](check_hand_row6753.cpp) | 0x750650 | 64 | 64 | 36 | 37 | references | Check a hand slot. Use mode 2 with a fixed predicate. |
| [checkHandRow6293](check_hand_row6293.cpp) | 0x751130 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 1 with a fixed predicate. |
| [selectGraveyardRow6453](select_graveyard_row6453.cpp) | 0x752670 | 85 | 85 | 12 | 12 | references | Scan the Graveyard. Set the active effect card ID to the row card ID. |
| [checkHandRow6736](check_hand_row6736.cpp) | 0x754060 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 2 with a fixed predicate. |
| [selectGraveyardRow6951](select_graveyard_row6951.cpp) | 0x755C30 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow7134](select_graveyard_row7134.cpp) | 0x756740 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [selectExtraDeckRow7162](select_extra_deck_row7162.cpp) | 0x7568B0 | 43 | 43 | 34 | 34 | references | Scan the Extra Deck. Use the supplied variant instead of the row variant. |
| [selectExtraDeckRow7262](select_extra_deck_row7262.cpp) | 0x756D40 | 64 | 64 | 10 | 10 | references | Scan the Extra Deck. Set mask bits 0x700 before the scan. |
| [selectExtraDeckRow7381](select_extra_deck_row7381.cpp) | 0x756F80 | 64 | 64 | 10 | 10 | references | Scan the Extra Deck. Set mask bits 0x700 before the scan. |
| [checkHandRow7382](check_hand_row7382.cpp) | 0x757150 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 2 with a fixed predicate. |
| [selectExtraDeckRow7382](select_extra_deck_row7382.cpp) | 0x7575B0 | 55 | 55 | 41 | 41 | references | Scan the Extra Deck. Use mode 0 with a fixed predicate. |
| [selectDeckRow5097](select_deck_row5097.cpp) | 0x757710 | 82 | 82 | 11 | 11 | references | Scan the Deck. Select the predicate from bits five through seven of the row mask. |
| [selectGraveyardRow7419](select_graveyard_row7419.cpp) | 0x757910 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [selectDeckRow7508](select_deck_row7508.cpp) | 0x7582C0 | 55 | 55 | 41 | 42 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectExtraDeckRow7920](select_extra_deck_row7920.cpp) | 0x7597D0 | 55 | 55 | 46 | 46 | references | Scan the Extra Deck. Use mode 0x110 with no predicate. |
| [selectBanishedRow8027](select_banished_row8027.cpp) | 0x759810 | 55 | 55 | 46 | 46 | references | Scan banished cards. Use mode 0x41 with no predicate. |
| [checkHandRow8073](check_hand_row8073.cpp) | 0x759B20 | 55 | 55 | 46 | 46 | references | Check a hand slot. Use mode 0x10 with no predicate. |
| [checkHandRow8089](check_hand_row8089.cpp) | 0x759BF0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 1 with a fixed predicate. |
| [selectGraveyardRow8150](select_graveyard_row8150.cpp) | 0x75A420 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x4000 with a fixed predicate. |
| [checkHandRow8197](check_hand_row8197.cpp) | 0x75A860 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 1 with a fixed predicate. |
| [checkHandRow8222](check_hand_row8222.cpp) | 0x75C6D0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 1 with a fixed predicate. |
| [selectGraveyardRow8222](select_graveyard_row8222.cpp) | 0x75C710 | 78 | 78 | 10 | 10 | references | Scan the Graveyard. Set the active effect card ID to 8222. |
| [selectGraveyardRow8393](select_graveyard_row8393.cpp) | 0x75CFB0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [checkHandRow8402](check_hand_row8402.cpp) | 0x75E290 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x22 with a fixed predicate. |
| [selectDeckRow15584](select_deck_row15584.cpp) | 0x75E4B0 | 46 | 46 | 37 | 37 | references | Scan the Deck. Negate the supplied variant with 32-bit wraparound. |
| [selectDeckRow8428](select_deck_row8428.cpp) | 0x75E600 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow8472](select_graveyard_row8472.cpp) | 0x75E6E0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [checkHandRow8504](check_hand_row8504.cpp) | 0x75E760 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x22 with a fixed predicate. |
| [checkHandRow8641](check_hand_row8641.cpp) | 0x75F1F0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 1 with a fixed predicate. |
| [selectGraveyardRow8827](select_graveyard_row8827.cpp) | 0x760080 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [selectGraveyardRow8843](select_graveyard_row8843.cpp) | 0x760170 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [selectExtraDeckRow8988](select_extra_deck_row8988.cpp) | 0x761300 | 64 | 64 | 10 | 10 | references | Scan the Extra Deck. Set mask bits 0x700 before the scan. |
| [checkHandRow9050](check_hand_row9050.cpp) | 0x7613D0 | 55 | 55 | 46 | 46 | references | Check a hand slot. Use mode 0x80 with no predicate. |
| [selectDeckRow9161](select_deck_row9161.cpp) | 0x7618E0 | 59 | 59 | 10 | 10 | references | Scan the Deck. Use mode 0x6000000 with a fixed predicate. |
| [selectGraveyardRow9208](select_graveyard_row9208.cpp) | 0x761AD0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 1 with a fixed predicate. |
| [selectBanishedRow9527](select_banished_row9527.cpp) | 0x7638E0 | 59 | 59 | 10 | 10 | references | Scan banished cards. Use mode 0x40 with a fixed predicate. |
| [selectDeckRow9530](select_deck_row9530.cpp) | 0x763CD0 | 58 | 58 | 49 | 49 | references | Scan the Deck. Use the player supplied as the third argument. |
| [checkHandRow9667](check_hand_row9667.cpp) | 0x7647F0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 2 with a fixed predicate. |
| [checkHandRow9752](check_hand_row9752.cpp) | 0x764AD0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x40 with a fixed predicate. |
| [selectDeckRow9755](select_deck_row9755.cpp) | 0x764C50 | 59 | 59 | 45 | 45 | references | Scan the Deck. Pass the original mask by pointer as well as by value. |
| [selectExtraDeckRow9774](select_extra_deck_row9774.cpp) | 0x764E70 | 55 | 55 | 46 | 46 | references | Scan the Extra Deck. Merge the supplied value into the selection mask. |
| [selectGraveyardRow9918](select_graveyard_row9918.cpp) | 0x7651D0 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow10047](select_graveyard_row10047.cpp) | 0x765AD0 | 59 | 59 | 10 | 11 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [checkHandRow10121](check_hand_row10121.cpp) | 0x767120 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x20 with a fixed predicate. |
| [selectGraveyardRow10189](select_graveyard_row10189.cpp) | 0x767690 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [selectExtraDeckRow10213](select_extra_deck_row10213.cpp) | 0x7678C0 | 58 | 58 | 10 | 10 | references | Scan the Extra Deck. Set mask bits 0x700 before the scan. |
| [selectDeckRow10215](select_deck_row10215.cpp) | 0x7679A0 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectExtraDeckRow10277](select_extra_deck_row10277.cpp) | 0x768240 | 64 | 64 | 10 | 10 | references | Scan the Extra Deck. Set mask bits 0x900 before the scan. |
| [checkHandRow10286](check_hand_row10286.cpp) | 0x7683C0 | 60 | 60 | 36 | 36 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectDeckRow10318](select_deck_row10318.cpp) | 0x7687E0 | 55 | 55 | 46 | 46 | references | Scan the Deck. Use mode 0x200 with no predicate. |
| [selectGraveyardRow10535](select_graveyard_row10535.cpp) | 0x76A1A0 | 63 | 63 | 9 | 9 | references | Scan the Graveyard. Choose the mode by comparing both players. |
| [selectGraveyardRow10552](select_graveyard_row10552.cpp) | 0x76A2E0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [selectBanishedRow10602](select_banished_row10602.cpp) | 0x76B640 | 59 | 59 | 10 | 10 | references | Scan banished cards. Use mode 0x40 with a fixed predicate. |
| [checkHandRow10683](check_hand_row10683.cpp) | 0x76BAC0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x40 with a fixed predicate. |
| [selectGraveyardRow10693](select_graveyard_row10693.cpp) | 0x76BB00 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [checkHandRow6407](check_hand_row6407.cpp) | 0x76D060 | 60 | 60 | 36 | 36 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectExtraDeckRow10958](select_extra_deck_row10958.cpp) | 0x76D410 | 89 | 89 | 80 | 80 | references | Scan the Extra Deck. Merge both packed fields with the row mask. |
| [checkHandRow11036](check_hand_row11036.cpp) | 0x76D790 | 60 | 60 | 36 | 36 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectExtraDeckRow11177](select_extra_deck_row11177.cpp) | 0x76EBD0 | 59 | 59 | 10 | 10 | references | Scan the Extra Deck. Use mode 0x1002 with a fixed predicate. |
| [selectExtraDeckRow11188](select_extra_deck_row11188.cpp) | 0x76F6D0 | 55 | 55 | 41 | 41 | references | Scan the Extra Deck. Use mode 0 with a fixed predicate. |
| [checkHandRow11202](check_hand_row11202.cpp) | 0x76F7F0 | 64 | 64 | 36 | 37 | references | Check a hand slot. Use mode 0x80 with a fixed predicate. |
| [selectGraveyardRow11203](select_graveyard_row11203.cpp) | 0x76F830 | 54 | 54 | 10 | 10 | references | Scan the Graveyard. Use the supplied variant instead of the row variant. |
| [selectExtraDeckRow11329](select_extra_deck_row11329.cpp) | 0x770480 | 55 | 55 | 46 | 46 | references | Scan the Extra Deck. Use mode 0x42 with no predicate. |
| [selectExtraDeckRow11330](select_extra_deck_row11330.cpp) | 0x7704C0 | 55 | 55 | 46 | 46 | references | Scan the Extra Deck. Use mode 0x80 with no predicate. |
| [selectDeckRow11371](select_deck_row11371.cpp) | 0x770880 | 59 | 59 | 10 | 10 | references | Scan the Deck. Use mode 4 with a fixed predicate. |
| [selectExtraDeckRow11371](select_extra_deck_row11371.cpp) | 0x770940 | 59 | 59 | 10 | 10 | references | Scan the Extra Deck. Use mode 0x80 with a fixed predicate. |
| [selectBanishedRow11412](select_banished_row11412.cpp) | 0x770F20 | 55 | 55 | 46 | 46 | references | Scan banished cards. Use mode 0x48 with no predicate. |
| [selectDeckRow11452](select_deck_row11452.cpp) | 0x771390 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow11470](select_graveyard_row11470.cpp) | 0x771430 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x8000 with a fixed predicate. |
| [selectExtraDeckRow11747](select_extra_deck_row11747.cpp) | 0x771470 | 55 | 55 | 46 | 46 | references | Scan the Extra Deck. Use mode 0x40 with no predicate. |
| [selectBanishedRow11498](select_banished_row11498.cpp) | 0x7717C0 | 59 | 59 | 10 | 10 | references | Scan banished cards. Use mode 0x44 with a fixed predicate. |
| [selectDeckRow11554](select_deck_row11554.cpp) | 0x771E40 | 59 | 59 | 10 | 10 | references | Scan the Deck. Use mode 4 with a fixed predicate. |
| [checkHandRow11584](check_hand_row11584.cpp) | 0x7723B0 | 60 | 60 | 36 | 36 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectDeckRow10992](select_deck_row10992.cpp) | 0x772AE0 | 55 | 55 | 46 | 46 | references | Scan the Deck. Use mode 0x204 with no predicate. |
| [selectDeckRow11651](select_deck_row11651.cpp) | 0x773E20 | 55 | 55 | 46 | 46 | references | Scan the Deck. Use mode 0x300 with no predicate. |
| [selectGraveyardRow11758](select_graveyard_row11758.cpp) | 0x774A20 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectDeckRow11759](select_deck_row11759.cpp) | 0x774A60 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [checkHandRow11761](check_hand_row11761.cpp) | 0x774B30 | 60 | 60 | 36 | 36 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectDeckRow11762](select_deck_row11762.cpp) | 0x774BF0 | 59 | 59 | 10 | 10 | references | Scan the Deck. Use mode 0x100 with a fixed predicate. |
| [selectExtraDeckRow11831](select_extra_deck_row11831.cpp) | 0x7751E0 | 59 | 59 | 10 | 10 | references | Scan the Extra Deck. Use mode 0x800 with a fixed predicate. |
| [selectGraveyardRow11841](select_graveyard_row11841.cpp) | 0x7754A0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [checkHandRow11933](check_hand_row11933.cpp) | 0x776590 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x20 with a fixed predicate. |
| [selectDeckRow12001](select_deck_row12001.cpp) | 0x776D40 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectDeckRow12009](select_deck_row12009.cpp) | 0x776DB0 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow12092](select_graveyard_row12092.cpp) | 0x7779A0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [selectDeckRow12093](select_deck_row12093.cpp) | 0x7779E0 | 59 | 59 | 10 | 10 | references | Scan the Deck. Use mode 4 with a fixed predicate. |
| [selectGraveyardRow12168](select_graveyard_row12168.cpp) | 0x777E10 | 77 | 77 | 58 | 58 | references | Scan the Graveyard. Merge the supplied value into the selection mask. |
| [selectExtraDeckRow12174](select_extra_deck_row12174.cpp) | 0x7782A0 | 55 | 55 | 41 | 42 | references | Scan the Extra Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow12179](select_graveyard_row12179.cpp) | 0x778360 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [checkHandRow12208](check_hand_row12208.cpp) | 0x778880 | 60 | 60 | 36 | 36 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow12213](select_graveyard_row12213.cpp) | 0x7789E0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [selectDeckRow12250](select_deck_row12250.cpp) | 0x778BC0 | 59 | 59 | 10 | 10 | references | Scan the Deck. Use mode 4 with a fixed predicate. |
| [selectGraveyardRow12254](select_graveyard_row12254.cpp) | 0x778C50 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [selectDeckRow12254](select_deck_row12254.cpp) | 0x778CD0 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow12272](select_graveyard_row12272.cpp) | 0x77A030 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [selectGraveyardRow12330](select_graveyard_row12330.cpp) | 0x77A170 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [selectDeckRow12337](select_deck_row12337.cpp) | 0x77A280 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [checkHandRow12339](check_hand_row12339.cpp) | 0x77A4F0 | 60 | 60 | 36 | 36 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [checkHandRow12395](check_hand_row12395.cpp) | 0x77AC80 | 64 | 64 | 36 | 37 | references | Check a hand slot. Use mode 0x20 with a fixed predicate. |
| [selectGraveyardRow12396](select_graveyard_row12396.cpp) | 0x77ACC0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [checkHandRow12477](check_hand_row12477.cpp) | 0x77B410 | 60 | 60 | 36 | 36 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow12590](select_graveyard_row12590.cpp) | 0x77B950 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [selectBanishedRow12588Mode68](select_banished_row12588_mode68.cpp) | 0x77BC70 | 59 | 59 | 10 | 10 | references | Scan banished cards. Use mode 0x44 with a fixed predicate. |
| [selectBanishedRow12588Mode64](select_banished_row12588_mode64.cpp) | 0x77BCB0 | 59 | 59 | 10 | 10 | references | Scan banished cards. Use mode 0x40 with a fixed predicate. |
| [selectDeckRow12721](select_deck_row12721.cpp) | 0x77C700 | 59 | 59 | 10 | 10 | references | Scan the Deck. Use mode 0x200 with a fixed predicate. |
| [selectExtraDeckRow12767](select_extra_deck_row12767.cpp) | 0x77CAE0 | 55 | 55 | 41 | 41 | references | Scan the Extra Deck. Use mode 0 with a fixed predicate. |
| [selectDeckRow12786](select_deck_row12786.cpp) | 0x77CB30 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectDeckRow11089](select_deck_row11089.cpp) | 0x77D410 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [checkHandRow12915](check_hand_row12915.cpp) | 0x77E240 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x80 with a fixed predicate. |
| [selectGraveyardRow12929](select_graveyard_row12929.cpp) | 0x77E2B0 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow13003](select_graveyard_row13003.cpp) | 0x77EA50 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [selectGraveyardRow13082](select_graveyard_row13082.cpp) | 0x77ECF0 | 63 | 63 | 9 | 9 | references | Scan the Graveyard. Choose the mode by comparing both players. |
| [selectDeckRow13100](select_deck_row13100.cpp) | 0x77EE00 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectExtraDeckRow13133](select_extra_deck_row13133.cpp) | 0x77F260 | 59 | 59 | 10 | 10 | references | Scan the Extra Deck. Use mode 0x40 with a fixed predicate. |
| [selectDeckRow13232](select_deck_row13232.cpp) | 0x77FFB0 | 55 | 55 | 46 | 46 | references | Scan the Deck. Use mode 0x208 with no predicate. |
| [selectGraveyardRow13394](select_graveyard_row13394.cpp) | 0x781400 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [selectDeckRow13429](select_deck_row13429.cpp) | 0x781750 | 59 | 59 | 10 | 10 | references | Scan the Deck. Use mode 4 with a fixed predicate. |
| [selectGraveyardRow13438](select_graveyard_row13438.cpp) | 0x781B10 | 71 | 71 | 10 | 11 | references | Scan the Graveyard. Choose the mode by comparing both players. |
| [selectExtraDeckRow13477](select_extra_deck_row13477.cpp) | 0x784080 | 55 | 55 | 41 | 41 | references | Scan the Extra Deck. Use mode 0 with a fixed predicate. |
| [selectDeckRow13506](select_deck_row13506.cpp) | 0x784D30 | 59 | 59 | 10 | 10 | references | Scan the Deck. Use mode 0x100 with a fixed predicate. |
| [selectDeckRow13554](select_deck_row13554.cpp) | 0x785060 | 62 | 62 | 53 | 53 | references | Scan the Deck. Merge the supplied value into the selection mask. |
| [selectDeckRow13872](select_deck_row13872.cpp) | 0x788420 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [checkHandRow13913](check_hand_row13913.cpp) | 0x788820 | 60 | 60 | 36 | 36 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow13913](select_graveyard_row13913.cpp) | 0x788860 | 56 | 56 | 47 | 47 | references | Scan the Graveyard. Retain only requested mask bits between positions one and three. |
| [selectDeckRow13967](select_deck_row13967.cpp) | 0x7890D0 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow13976](select_graveyard_row13976.cpp) | 0x789400 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [selectGraveyardRow13988](select_graveyard_row13988.cpp) | 0x789470 | 68 | 68 | 7 | 7 | references | Scan the Graveyard. Use the choice as the variant and select a predicate by its zero test. |
| [selectGraveyardRow14056](select_graveyard_row14056.cpp) | 0x789820 | 64 | 64 | 55 | 55 | references | Scan the Graveyard. Choose the mode by comparing both players. |
| [checkHandRow14107](check_hand_row14107.cpp) | 0x7899F0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x40 with a fixed predicate. |
| [checkHandRow10948](check_hand_row10948.cpp) | 0x78ABE0 | 60 | 60 | 36 | 36 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow14196](select_graveyard_row14196.cpp) | 0x78B110 | 66 | 66 | 10 | 10 | references | Scan the Graveyard. Use the fixed predicate only for a zero choice. |
| [selectGraveyardRow14268](select_graveyard_row14268.cpp) | 0x78B6A0 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectDeckRow14269](select_deck_row14269.cpp) | 0x78B6E0 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [checkHandRow14312](check_hand_row14312.cpp) | 0x78B970 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x20 with a fixed predicate. |
| [selectExtraDeckRow14335](select_extra_deck_row14335.cpp) | 0x78BC00 | 55 | 55 | 41 | 41 | references | Scan the Extra Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow14354](select_graveyard_row14354.cpp) | 0x78C0E0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 1 with a fixed predicate. |
| [selectDeckRow14416](select_deck_row14416.cpp) | 0x78CA60 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [checkHandRow14440](check_hand_row14440.cpp) | 0x78CAA0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 2 with a fixed predicate. |
| [selectExtraDeckRow14441](select_extra_deck_row14441.cpp) | 0x78CAE0 | 59 | 59 | 10 | 10 | references | Scan the Extra Deck. Use mode 0x42 with a fixed predicate. |
| [selectBanishedRow14474](select_banished_row14474.cpp) | 0x78F1A0 | 59 | 59 | 10 | 10 | references | Scan banished cards. Use mode 0x40 with a fixed predicate. |
| [selectDeckRow14474](select_deck_row14474.cpp) | 0x78F220 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow14482](select_graveyard_row14482.cpp) | 0x78F260 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [selectDeckRow14506](select_deck_row14506.cpp) | 0x78F620 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectDeckRow14770](select_deck_row14770.cpp) | 0x792CE0 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow14804](select_graveyard_row14804.cpp) | 0x793BA0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x2000 with a fixed predicate. |
| [selectGraveyardRow14807](select_graveyard_row14807.cpp) | 0x793BE0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [checkHandRow14927](check_hand_row14927.cpp) | 0x7948F0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 2 with a fixed predicate. |
| [selectGraveyardRow14934](select_graveyard_row14934.cpp) | 0x794C70 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectDeckRow14953](select_deck_row14953.cpp) | 0x795190 | 55 | 55 | 41 | 42 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [checkHandRow14978](check_hand_row14978.cpp) | 0x795570 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 2 with a fixed predicate. |
| [selectBanishedRow15028](select_banished_row15028.cpp) | 0x796680 | 55 | 55 | 46 | 46 | references | Scan banished cards. Use mode 1 with no predicate. |
| [checkHandRow15045](check_hand_row15045.cpp) | 0x796A80 | 60 | 60 | 36 | 36 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectExtraDeckRow15066](select_extra_deck_row15066.cpp) | 0x796AC0 | 55 | 55 | 46 | 46 | references | Scan the Extra Deck. Use mode 0x100 with no predicate. |
| [selectGraveyardRow15121](select_graveyard_row15121.cpp) | 0x7977F0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [selectGraveyardRow15232](select_graveyard_row15232.cpp) | 0x797D60 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow15243](select_graveyard_row15243.cpp) | 0x798210 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [selectExtraDeckRow15243](select_extra_deck_row15243.cpp) | 0x7982F0 | 55 | 55 | 41 | 41 | references | Scan the Extra Deck. Use mode 0 with a fixed predicate. |
| [selectDeckRow15247](select_deck_row15247.cpp) | 0x798540 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow15312](select_graveyard_row15312.cpp) | 0x798BA0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [selectExtraDeckRow15337](select_extra_deck_row15337.cpp) | 0x798D20 | 55 | 55 | 46 | 46 | references | Scan the Extra Deck. Use mode 0x201 with no predicate. |
| [selectGraveyardRow15370](select_graveyard_row15370.cpp) | 0x798FF0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [checkHandRow15407](check_hand_row15407.cpp) | 0x7993F0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x20 with a fixed predicate. |
| [checkHandRow15478](check_hand_row15478.cpp) | 0x799C50 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 1 with a fixed predicate. |
| [selectBanishedRow15478](select_banished_row15478.cpp) | 0x799C90 | 59 | 59 | 10 | 10 | references | Scan banished cards. Use mode 0x40 with a fixed predicate. |
| [selectGraveyardRow15528](select_graveyard_row15528.cpp) | 0x79A720 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [checkHandRow15531](check_hand_row15531.cpp) | 0x79A860 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 1 with a fixed predicate. |
| [checkHandRow15693](check_hand_row15693.cpp) | 0x79CD40 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 1 with a fixed predicate. |
| [selectGraveyardRow15738](select_graveyard_row15738.cpp) | 0x79D370 | 102 | 102 | 50 | 50 | references | Scan the Graveyard. Clear the requested pair of mask bits for choices 1, 7 and 8. |
| [checkHandRow15780](check_hand_row15780.cpp) | 0x79E600 | 60 | 60 | 36 | 37 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectDeckRow15841](select_deck_row15841.cpp) | 0x79E970 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectDeckRow15874](select_deck_row15874.cpp) | 0x79ED50 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow15886](select_graveyard_row15886.cpp) | 0x79EF10 | 59 | 59 | 10 | 11 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [checkHandRow15956](check_hand_row15956.cpp) | 0x79F370 | 60 | 60 | 36 | 36 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectDeckRow15982](select_deck_row15982.cpp) | 0x79F820 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectDeckRow15986](select_deck_row15986.cpp) | 0x79F920 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectDeckRow16012](select_deck_row16012.cpp) | 0x7A0440 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow16038](select_graveyard_row16038.cpp) | 0x7A0DF0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [selectGraveyardRow16233](select_graveyard_row16233.cpp) | 0x7A2AE0 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [checkHandRow16237](check_hand_row16237.cpp) | 0x7A2C40 | 60 | 60 | 36 | 36 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectDeckRow16258](select_deck_row16258.cpp) | 0x7A31A0 | 55 | 55 | 46 | 46 | references | Scan the Deck. Use mode 1 with no predicate. |
| [checkHandRow16301](check_hand_row16301.cpp) | 0x7A43A0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 1 with a fixed predicate. |
| [selectExtraDeckRow16377](select_extra_deck_row16377.cpp) | 0x7A4B90 | 59 | 59 | 10 | 10 | references | Scan the Extra Deck. Use mode 2 with a fixed predicate. |
| [selectDeckRow16397](select_deck_row16397.cpp) | 0x7A55C0 | 77 | 77 | 31 | 31 | references | Scan the Deck. Use mode zero for card 17111 and four otherwise. |
| [selectGraveyardRow16406](select_graveyard_row16406.cpp) | 0x7A5A90 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [selectDeckRow16482](select_deck_row16482.cpp) | 0x7A6300 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [checkHandRow16489](check_hand_row16489.cpp) | 0x7A6410 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x20 with a fixed predicate. |
| [selectGraveyardRow16490](select_graveyard_row16490.cpp) | 0x7A6450 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [selectDeckRow16490](select_deck_row16490.cpp) | 0x7A6490 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow16540](select_graveyard_row16540.cpp) | 0x7A7010 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [checkHandRow16541](check_hand_row16541.cpp) | 0x7A71D0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x20 with a fixed predicate. |
| [selectExtraDeckRow16541](select_extra_deck_row16541.cpp) | 0x7A7210 | 60 | 60 | 11 | 11 | references | Scan the Extra Deck. Merge the supplied value into the selection mask. |
| [checkHandRow16544](check_hand_row16544.cpp) | 0x7A7340 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x20 with a fixed predicate. |
| [selectGraveyardRow16548](select_graveyard_row16548.cpp) | 0x7A7440 | 55 | 55 | 41 | 42 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow16552](select_graveyard_row16552.cpp) | 0x7A7A50 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [checkHandRow16555](check_hand_row16555.cpp) | 0x7A8030 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x20 with a fixed predicate. |
| [selectGraveyardRow16563](select_graveyard_row16563.cpp) | 0x7A8150 | 77 | 77 | 23 | 23 | references | Scan the Graveyard. Cap the supplied value at twelve before packing it into the mask. |
| [selectGraveyardRow16569](select_graveyard_row16569.cpp) | 0x7A8220 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x2000 with a fixed predicate. |
| [selectDeckRow16621](select_deck_row16621.cpp) | 0x7A83A0 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectExtraDeckRow16856](select_extra_deck_row16856.cpp) | 0x7A99A0 | 64 | 64 | 10 | 10 | references | Scan the Extra Deck. Set mask bits 0x700 before the scan. |
| [selectExtraDeckRow16859](select_extra_deck_row16859.cpp) | 0x7A99E0 | 65 | 65 | 56 | 56 | references | Scan the Extra Deck. Choose the mode by comparing both players. |
| [selectGraveyardRow16899](select_graveyard_row16899.cpp) | 0x7AA320 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [selectGraveyardRow17010](select_graveyard_row17010.cpp) | 0x7AAB60 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x10000 with a fixed predicate. |
| [selectDeckRow17050](select_deck_row17050.cpp) | 0x7AB7B0 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow17115](select_graveyard_row17115.cpp) | 0x7AC660 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x8000 with a fixed predicate. |
| [checkHandRow17134](check_hand_row17134.cpp) | 0x7AC960 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x20 with a fixed predicate. |
| [selectDeckRow17258](select_deck_row17258.cpp) | 0x7AD0D0 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectDeckRow17361](select_deck_row17361.cpp) | 0x7ADC60 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow17385](select_graveyard_row17385.cpp) | 0x7ADDB0 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectDeckRow17428](select_deck_row17428.cpp) | 0x7AE070 | 59 | 59 | 10 | 10 | references | Scan the Deck. Use mode 4 with a fixed predicate. |
| [selectGraveyardRow17659](select_graveyard_row17659.cpp) | 0x7B0E30 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectDeckRow17825](select_deck_row17825.cpp) | 0x7B2AA0 | 59 | 59 | 10 | 10 | references | Scan the Deck. Use mode 0x80 with a fixed predicate. |
| [checkHandRow17834](check_hand_row17834.cpp) | 0x7B2FA0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x20 with a fixed predicate. |
| [selectGraveyardRow18017](select_graveyard_row18017.cpp) | 0x7B3810 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x8000 with a fixed predicate. |
| [selectGraveyardRow18183](select_graveyard_row18183.cpp) | 0x7B4760 | 54 | 54 | 45 | 45 | references | Scan the Graveyard. Use the supplied variant instead of the row variant. |
| [selectExtraDeckRow18196](select_extra_deck_row18196.cpp) | 0x7B4B20 | 55 | 55 | 46 | 46 | references | Scan the Extra Deck. Use mode 0x1003 with no predicate. |
| [selectDeckRow18213](select_deck_row18213.cpp) | 0x7B53C0 | 59 | 59 | 10 | 10 | references | Scan the Deck. Use mode 0x100 with a fixed predicate. |
| [selectGraveyardRow18227](select_graveyard_row18227.cpp) | 0x7B58F0 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectBanishedRow18318](select_banished_row18318.cpp) | 0x7B5930 | 55 | 55 | 46 | 46 | references | Scan banished cards. Use mode 0x45 with no predicate. |
| [checkHandRow18311](check_hand_row18311.cpp) | 0x7B5A90 | 60 | 60 | 36 | 36 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectBanishedRow18311](select_banished_row18311.cpp) | 0x7B5AD0 | 59 | 59 | 10 | 10 | references | Scan banished cards. Use mode 0x40 with a fixed predicate. |
| [checkHandRow18390](check_hand_row18390.cpp) | 0x7B61F0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 1 with a fixed predicate. |
| [selectGraveyardRow18436](select_graveyard_row18436.cpp) | 0x7B71F0 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectDeckRow18436](select_deck_row18436.cpp) | 0x7B7270 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectDeckRow18481](select_deck_row18481.cpp) | 0x7B7410 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [checkHandRow18520](check_hand_row18520.cpp) | 0x7B8660 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 2 with a fixed predicate. |
| [selectGraveyardRow18628](select_graveyard_row18628.cpp) | 0x7B9290 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [selectGraveyardRow18629](select_graveyard_row18629.cpp) | 0x7B9360 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow18675](select_graveyard_row18675.cpp) | 0x7B9900 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x1000 with a fixed predicate. |
| [selectDeckRow18725](select_deck_row18725.cpp) | 0x7B9C10 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [checkHandRow18737](check_hand_row18737.cpp) | 0x7B9EC0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 2 with a fixed predicate. |
| [selectExtraDeckRow18828](select_extra_deck_row18828.cpp) | 0x7BAAA0 | 55 | 55 | 46 | 47 | references | Scan the Extra Deck. Use mode 0x800 with no predicate. |
| [selectGraveyardRow18927](select_graveyard_row18927.cpp) | 0x7BCB60 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow18940](select_graveyard_row18940.cpp) | 0x7BCCB0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [selectGraveyardRow18954](select_graveyard_row18954.cpp) | 0x7BD0A0 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [checkHandRow19189](check_hand_row19189.cpp) | 0x7BEB60 | 60 | 60 | 36 | 36 | references | Check a hand slot. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow19388](select_graveyard_row19388.cpp) | 0x7C0D40 | 55 | 55 | 46 | 46 | references | Scan the Graveyard. Use the player supplied as the third argument. |
| [selectDeckRow19410](select_deck_row19410.cpp) | 0x7C14C0 | 59 | 59 | 10 | 10 | references | Scan the Deck. Use mode 4 with a fixed predicate. |
| [selectGraveyardRow19489](select_graveyard_row19489.cpp) | 0x7C22E0 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [checkHandRow19562](check_hand_row19562.cpp) | 0x7C2EF0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 1 with a fixed predicate. |
| [selectGraveyardRow19749](select_graveyard_row19749.cpp) | 0x7C3E10 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectBanishedRow19827](select_banished_row19827.cpp) | 0x7C43D0 | 59 | 59 | 10 | 10 | references | Scan banished cards. Use mode 0x40 with a fixed predicate. |
| [selectDeckRow19906](select_deck_row19906.cpp) | 0x7C5A30 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow20037](select_graveyard_row20037.cpp) | 0x7C6B90 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x6000 with a fixed predicate. |
| [selectExtraDeckRow20187](select_extra_deck_row20187.cpp) | 0x7C7AC0 | 55 | 55 | 41 | 41 | references | Scan the Extra Deck. Use mode 0 with a fixed predicate. |
| [checkHandRow20233](check_hand_row20233.cpp) | 0x7C8590 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x80 with a fixed predicate. |
| [selectDeckRow20282](select_deck_row20282.cpp) | 0x7C8AB0 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectDeckRow20461](select_deck_row20461.cpp) | 0x7C96D0 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectExtraDeckRow20479](select_extra_deck_row20479.cpp) | 0x7C9AA0 | 59 | 59 | 10 | 10 | references | Scan the Extra Deck. Use mode 0x400 with a fixed predicate. |
| [selectGraveyardRow20502](select_graveyard_row20502.cpp) | 0x7C9C10 | 59 | 59 | 10 | 11 | references | Scan the Graveyard. Use mode 0x10 with a fixed predicate. |
| [selectGraveyardRow20995](select_graveyard_row20995.cpp) | 0x7CCD50 | 55 | 55 | 46 | 46 | references | Scan the Graveyard. Use mode 0x51 with no predicate. |
| [selectDeckRow21465](select_deck_row21465.cpp) | 0x7CE300 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectDeckRow21435](select_deck_row21435.cpp) | 0x7CE6A0 | 59 | 59 | 10 | 10 | references | Scan the Deck. Use mode 0x100 with a fixed predicate. |
| [selectGraveyardRow21593](select_graveyard_row21593.cpp) | 0x7CF070 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 4 with a fixed predicate. |
| [selectGraveyardRow21594](select_graveyard_row21594.cpp) | 0x7CF1D0 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 0x10 with a fixed predicate. |
| [selectGraveyardRow21595](select_graveyard_row21595.cpp) | 0x7CF210 | 59 | 59 | 10 | 10 | references | Scan the Graveyard. Use mode 8 with a fixed predicate. |
| [selectGraveyardRow21754](select_graveyard_row21754.cpp) | 0x7CF7F0 | 55 | 55 | 46 | 46 | references | Scan the Graveyard. Use mode 0x801 with no predicate. |
| [selectGraveyardRow21842](select_graveyard_row21842.cpp) | 0x7D09E0 | 55 | 55 | 41 | 41 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectDeckRow21934](select_deck_row21934.cpp) | 0x7D0B10 | 62 | 62 | 53 | 53 | references | Scan the Deck. Pack the supplied value into the high seven mode bits. |
| [selectExtraDeckRow21937](select_extra_deck_row21937.cpp) | 0x7D0B50 | 59 | 59 | 10 | 10 | references | Scan the Extra Deck. Use mode 0x1103 with a fixed predicate. |
| [selectDeckRow22139](select_deck_row22139.cpp) | 0x7D2210 | 55 | 55 | 41 | 41 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectGraveyardRow22442](select_graveyard_row22442.cpp) | 0x7D2CA0 | 59 | 59 | 10 | 11 | references | Scan the Graveyard. Use mode 1 with a fixed predicate. |
| [selectExtraDeckRow23003](select_extra_deck_row23003.cpp) | 0x7D4E00 | 59 | 59 | 10 | 10 | references | Scan the Extra Deck. Use mode 0x101 with a fixed predicate. |
| [selectGraveyardRow23371](select_graveyard_row23371.cpp) | 0x7D6170 | 55 | 55 | 41 | 42 | references | Scan the Graveyard. Use mode 0 with a fixed predicate. |
| [selectDeckRow23551](select_deck_row23551.cpp) | 0x7D7060 | 55 | 55 | 41 | 42 | references | Scan the Deck. Use mode 0 with a fixed predicate. |
| [selectExtraDeckRow23871](select_extra_deck_row23871.cpp) | 0x7D7A30 | 55 | 55 | 46 | 46 | references | Scan the Extra Deck. Use mode 0x200 with no predicate. |
| [checkHandRow24323](check_hand_row24323.cpp) | 0x7D86D0 | 64 | 64 | 36 | 36 | references | Check a hand slot. Use mode 0x40 with a fixed predicate. |
