# Position and movement callbacks

[Declarations](moves.hpp) · [Comparison method and limits](../README.md) · [Fixture](../../../../Tests/steam_batch/moves.cpp)

| Proposed entry | Steam RVA | Steam | Object | COFF | Fixture | Difference | Behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- | --- |
| [countFieldCard](count_field_card.cpp) | 0x2AD1A0 | 45 | 45 | 36 | 36 | references | Counts matching cards for one player with location 18 as the reference. |
| [countFieldCardExceptPosition](count_field_card_except_position.cpp) | 0x2AD1D0 | 69 | 69 | 60 | 60 | references | Counts matching cards while excluding a specified player position. |
| [countFieldCardBothSides](count_field_card_both_sides.cpp) | 0x2AD220 | 52 | 52 | 43 | 43 | references | Counts matching field cards without restricting the player. |
| [countFieldCardByRule](count_field_card_by_rule.cpp) | 0x2AD260 | 49 | 49 | 40 | 40 | references | Counts matching cards for one player with the supplied rule and parameter. |
| [countFieldCardByRuleExceptPosition](count_field_card_by_rule_except_position.cpp) | 0x2AD2A0 | 76 | 76 | 67 | 67 | references | Combines a rule and parameter with a packed position exclusion. |
| [countBothSidesByRule](count_both_sides_by_rule.cpp) | 0x2AD2F0 | 55 | 55 | 46 | 46 | references | Counts field cards on both sides with the supplied rule and parameter. |
| [countFieldCardFromZone](count_field_card_from_zone.cpp) | 0x2AD330 | 36 | 36 | 27 | 27 | references | Uses a separate reference player and zone when counting field cards. |
| [countFieldCardFromZoneExceptPosition](count_field_card_from_zone_except_position.cpp) | 0x2AD360 | 63 | 63 | 54 | 54 | references | Uses a reference player and zone while excluding a position on the searched side. |
| [countBothSidesFromZone](count_both_sides_from_zone.cpp) | 0x2AD3A0 | 49 | 49 | 40 | 40 | references | Counts both sides using the supplied reference player and zone. |
| [countFieldCardFromZoneByRule](count_field_card_from_zone_by_rule.cpp) | 0x2AD3E0 | 46 | 46 | 37 | 37 | references | Applies a rule and parameter to a field count with a separate reference zone. |
| [countBothSidesFromZoneByRule](count_both_sides_from_zone_by_rule.cpp) | 0x2AD410 | 56 | 56 | 47 | 47 | references | Uses the supplied reference zone and rule to count both sides. |
| [countFieldCardWithRule5](count_field_card_with_rule5.cpp) | 0x2AD450 | 52 | 52 | 43 | 43 | references | Counts matching cards for one player using rule 5 and the supplied parameter. |
| [countFieldCardWithRule7](count_field_card_with_rule7.cpp) | 0x2AD490 | 52 | 52 | 43 | 43 | references | Counts matching cards for one player using rule 7 and the supplied parameter. |
| [countFieldCardByToggle](count_field_card_by_toggle.cpp) | 0x2AD4D0 | 59 | 59 | 50 | 50 | references | Counts with rule one for zero and rule two for any nonzero toggle. |
| [countFieldCardWithRule3](count_field_card_with_rule3.cpp) | 0x2AD510 | 52 | 52 | 43 | 43 | references | Counts matching cards for one player using rule 3 and the supplied parameter. |
| [countFieldCardWithRule19](count_field_card_with_rule19.cpp) | 0x2AD550 | 49 | 49 | 40 | 40 | references | Counts matching cards for one player using rule 19. |
| [findFieldCardPosition](find_field_card_position.cpp) | 0x2ADAF0 | 49 | 49 | 40 | 40 | references | Requests the first matching position for one player. |
| [findFieldCardExceptPosition](find_field_card_except_position.cpp) | 0x2ADB30 | 73 | 73 | 64 | 64 | references | Requests the first matching position with an optional position exclusion. |
| [findFieldCardWithRule26](find_field_card_with_rule26.cpp) | 0x2ADB80 | 79 | 79 | 70 | 70 | references | Requests the first matching position using rule 26 and an optional exclusion. |
| [filteredMonsterZoneMask](filtered_monster_zone_mask.cpp) | 0x2B8E30 | 82 | 54 | 3 | 3 | other | Reads the available Monster Zone mask with the fixed filter and supplied parameter. |
| [countFilteredMonsterZones](count_filtered_monster_zones.cpp) | 0x2B8E90 | 45 | 45 | 36 | 36 | references | Counts open Monster Zones with the fixed zone filter. |
| [countMonsterZoneSpace](count_monster_zone_space.cpp) | 0x2B8EC0 | 41 | 41 | 32 | 32 | references | Returns the basic open Monster Zone count. |
| [countMonsterZonesWithParameter](count_monster_zones_with_parameter.cpp) | 0x2B8EF0 | 41 | 41 | 32 | 32 | references | Counts open Monster Zones with the supplied parameter. |
| [countMonsterZonesInMask](count_monster_zones_in_mask.cpp) | 0x2B8F20 | 64 | 64 | 55 | 55 | references | Passes the complemented mask and adds the opposing flag for different players. |
| [monsterZoneMaskModeOne](monster_zone_mask_mode_one.cpp) | 0x2B8F60 | 82 | 54 | 3 | 3 | other | Returns the Monster Zone mask in mode one. |
| [unrestrictedMonsterZoneMaskModeOne](unrestricted_monster_zone_mask_mode_one.cpp) | 0x2B8FC0 | 85 | 57 | 3 | 3 | other | Reads the mode one mask with the selector set to minus one. |
| [monsterZoneMaskByToggle](monster_zone_mask_by_toggle.cpp) | 0x2B9020 | 84 | 56 | 3 | 3 | other | Selects zero or minus one from the toggle before reading the mode one mask. |
| [countMonsterZonesModeOne](count_monster_zones_mode_one.cpp) | 0x2B9080 | 45 | 45 | 36 | 37 | references | Counts open Monster Zones in mode one. |
| [countMonsterZonesBySelector](count_monster_zones_by_selector.cpp) | 0x2B90B0 | 45 | 45 | 36 | 37 | references | Counts open Monster Zones in mode one using the supplied selector and parameter. |
| [monsterZoneMaskModeTwo](monster_zone_mask_mode_two.cpp) | 0x2B9300 | 82 | 54 | 3 | 3 | other | Returns the mode two Monster Zone mask for the given parameter. |
| [openBackRowMask](open_back_row_mask.cpp) | 0x2C1940 | 81 | 53 | 3 | 3 | other | Reads the zone mask for the back row starting at position seven. |
| [filteredBackRowMask](filtered_back_row_mask.cpp) | 0x2C19A0 | 81 | 53 | 3 | 3 | other | Reads the back row mask with the supplied flags. |
| [backRowMaskWithParameter](back_row_mask_with_parameter.cpp) | 0x2C1A00 | 82 | 54 | 3 | 3 | other | Reads the back row mask using both the parameter and flags. |
| [zoneMaskFromEleven](zone_mask_from_eleven.cpp) | 0x2C1B90 | 81 | 53 | 3 | 3 | other | Reads the available zone mask for selector eleven. |
| [fieldOrHandMaskFor4957](field_or_hand_mask_for4957.cpp) | 0x361130 | 92 | 92 | 66 | 66 | references | Uses the two-sided count for card 4957 to choose the hand mask and returns 16 for positions up to six. |
| [handMaskFor4957](hand_mask_for4957.cpp) | 0x3626A0 | 77 | 77 | 51 | 51 | references | Uses the two-sided count for card 4957 to choose the hand mask, returning zero elsewhere. |
| [opponentLacksCard11179](opponent_lacks_card11179.cpp) | 0x6237B0 | 69 | 69 | 52 | 52 | references | Tests for a zero count of card 11179 on the opposite side. |
| [countFieldCardWithValidLowWord](count_field_card_with_valid_low_word.cpp) | 0x647A20 | 63 | 63 | 47 | 47 | references | Counts only positive inputs whose low word is at least 3000. |
| [relativeOpponentLacksCard11179](relative_opponent_lacks_card11179.cpp) | 0x6C43E0 | 80 | 80 | 63 | 63 | references | Checks for a zero count of card 11179 opposite the side adjusted by the effect. |
| [variantFlaggedFieldToGraveyard](variant_flagged_field_to_graveyard.cpp) | 0x7F9F20 | 46 | 46 | 37 | 37 | references | Requests the alternate field route to the Graveyard with flag 2. |
| [variantFieldToGraveyard](variant_field_to_graveyard.cpp) | 0x7F9F50 | 46 | 46 | 37 | 37 | references | Requests the alternate field route to the Graveyard. |
| [variantFieldBanish](variant_field_banish.cpp) | 0x7F9F80 | 46 | 46 | 37 | 37 | references | Requests the alternate field route to banishment. |
| [variantFieldToHand](variant_field_to_hand.cpp) | 0x7F9FB0 | 46 | 46 | 37 | 37 | references | Requests the alternate field route to the hand. |
| [variantFieldToZone15](variant_field_to_zone15.cpp) | 0x7F9FE0 | 46 | 46 | 37 | 37 | references | Requests the alternate field route to zone 15. |
| [variantFieldToZone14](variant_field_to_zone14.cpp) | 0x7FA010 | 46 | 46 | 37 | 37 | references | Requests the alternate field route to zone 14. |
| [flaggedFieldToGraveyardWhenNormal](flagged_field_to_graveyard_when_normal.cpp) | 0x7FA070 | 72 | 72 | 7 | 7 | references | Requests the field route to the Graveyard with flag 2 only when the side flag is clear. |
| [fieldToGraveyardWhenReversed](field_to_graveyard_when_reversed.cpp) | 0x7FA0F0 | 66 | 66 | 7 | 7 | references | Requests the field route to the Graveyard only when the side flag is set. |
| [fieldBanishWhenNormal](field_banish_when_normal.cpp) | 0x7FA170 | 66 | 66 | 7 | 7 | references | Requests the field route to banishment only when the side flag is clear. |
| [fieldToHandWhenReversed](field_to_hand_when_reversed.cpp) | 0x7FA1F0 | 66 | 66 | 7 | 7 | references | Requests the field route to the hand only when the side flag is set. |
| [requestFieldToZone15](request_field_to_zone15.cpp) | 0x7FA240 | 40 | 40 | 31 | 31 | references | Requests the field route to zone 15. |
| [fieldToZone15WhenReversed](field_to_zone15_when_reversed.cpp) | 0x7FA270 | 66 | 66 | 7 | 7 | references | Requests the field route to zone 15 only when the side flag is set. |
| [requestFieldToZone14](request_field_to_zone14.cpp) | 0x7FA2C0 | 40 | 40 | 31 | 31 | references | Requests the field route to zone 14. |
| [variantWholeFieldToGraveyard](variant_whole_field_to_graveyard.cpp) | 0x7FA2F0 | 49 | 49 | 40 | 40 | references | Requests the alternate field whole field route to the Graveyard with flag 2. |
| [variantFlaggedBackRowToGraveyard](variant_flagged_back_row_to_graveyard.cpp) | 0x7FA330 | 49 | 49 | 40 | 40 | references | Requests the alternate field back row route to the Graveyard with flag 2. |
| [variantBackRowToGraveyard](variant_back_row_to_graveyard.cpp) | 0x7FA370 | 49 | 49 | 40 | 40 | references | Requests the alternate field back row route to the Graveyard. |
| [variantBackRowBanish](variant_back_row_banish.cpp) | 0x7FA3B0 | 49 | 49 | 40 | 40 | references | Requests the alternate field back row route to banishment. |
| [flaggedBackRowToGraveyard](flagged_back_row_to_graveyard.cpp) | 0x7FA3F0 | 49 | 49 | 40 | 40 | references | Requests the field back row route to the Graveyard with flag 2. |
| [requestBackRowToGraveyard](request_back_row_to_graveyard.cpp) | 0x7FA430 | 43 | 43 | 34 | 34 | references | Requests the field back row route to the Graveyard. |
| [backRowToGraveyardWhenReversed](back_row_to_graveyard_when_reversed.cpp) | 0x7FA460 | 69 | 69 | 7 | 7 | references | Requests the field back row route to the Graveyard only when the side flag is set. |
| [requestBackRowToHand](request_back_row_to_hand.cpp) | 0x7FA4B0 | 43 | 43 | 34 | 34 | references | Requests the field back row route to the hand. |
| [variantFieldWithFlag1024](variant_field_with_flag1024.cpp) | 0x7FA4E0 | 43 | 43 | 34 | 34 | references | Requests the alternate field route to zone 0 with flag 1024. |
| [variantFieldWithHighFlag](variant_field_with_high_flag.cpp) | 0x7FA510 | 43 | 43 | 34 | 34 | references | Requests the alternate field route to zone 0 with flag 0x2000000. |
| [requestFieldWithHighFlag](request_field_with_high_flag.cpp) | 0x7FA540 | 43 | 43 | 34 | 34 | references | Requests the field route to zone 0 with flag 0x2000000. |
| [fieldWithFlag1024WhenNormal](field_with_flag1024_when_normal.cpp) | 0x7FA570 | 69 | 69 | 7 | 7 | references | Requests the field route to zone 0 with flag 1024 only when the side flag is clear. |
| [variantFlaggedLinkToGraveyard](variant_flagged_link_to_graveyard.cpp) | 0x7FB030 | 46 | 46 | 37 | 37 | references | Requests the alternate linked card route to the Graveyard with flag 2. |
| [variantLinkToGraveyard](variant_link_to_graveyard.cpp) | 0x7FB060 | 46 | 46 | 37 | 37 | references | Requests the alternate linked card route to the Graveyard. |
| [variantLinkBanish](variant_link_banish.cpp) | 0x7FB090 | 46 | 46 | 37 | 37 | references | Requests the alternate linked card route to banishment. |
| [flaggedLinkToGraveyard](flagged_link_to_graveyard.cpp) | 0x7FB0C0 | 46 | 46 | 37 | 37 | references | Requests the linked card route to the Graveyard with flag 2. |
| [flaggedLinkToGraveyardWhenNormal](flagged_link_to_graveyard_when_normal.cpp) | 0x7FB0F0 | 72 | 72 | 7 | 7 | references | Requests the linked card route to the Graveyard with flag 2 only when the side flag is clear. |
| [requestLinkToGraveyard](request_link_to_graveyard.cpp) | 0x7FB140 | 40 | 40 | 31 | 31 | references | Requests the linked card route to the Graveyard. |
| [requestLinkBanish](request_link_banish.cpp) | 0x7FB170 | 40 | 40 | 31 | 31 | references | Requests the linked card route to banishment. |
| [requestLinkToHand](request_link_to_hand.cpp) | 0x7FB1A0 | 40 | 40 | 31 | 31 | references | Requests the linked card route to the hand. |
| [linkToHandWhenNormal](link_to_hand_when_normal.cpp) | 0x7FB1D0 | 66 | 66 | 7 | 7 | references | Requests the linked card route to the hand only when the side flag is clear. |
| [requestLinkToZone15](request_link_to_zone15.cpp) | 0x7FB220 | 40 | 40 | 31 | 31 | references | Requests the linked card route to zone 15. |
| [variantRangeElevenLinkToGraveyard](variant_range_eleven_link_to_graveyard.cpp) | 0x7FB250 | 49 | 49 | 40 | 40 | references | Requests the alternate linked card range eleven route to the Graveyard with flag 2. |
| [variantLinkWithHighFlag](variant_link_with_high_flag.cpp) | 0x7FB290 | 43 | 43 | 34 | 34 | references | Requests the alternate linked card route to zone 0 with flag 0x2000000. |
| [sourcePlayerLacksCard7088](source_player_lacks_card7088.cpp) | 0x10900C0 | 64 | 64 | 47 | 47 | references | Tests the source player for a zero count of card 7088. |
| [sourcePlayerHasCard4095](source_player_has_card4095.cpp) | 0x113A870 | 64 | 64 | 47 | 47 | references | Tests the source player for a positive count of card 4095. |
