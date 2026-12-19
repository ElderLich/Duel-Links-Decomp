# Admission and phase checks

[Declarations](gates.hpp) · [Comparison method and limits](../README.md) · [Fixture](../../../../Tests/steam_batch/gates.cpp)

| Proposed entry | Steam RVA | Steam | Object | COFF | Fixture | Difference | Behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- | --- |
| [mainPhaseSkill393And520](main_phase_skill393_and520.cpp) | 0x1E30A0 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for rows 393, 520 during either Main Phase. |
| [mainPhaseSkill444](main_phase_skill444.cpp) | 0x1E30E0 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 444 during either Main Phase. |
| [mainPhaseSkill481](main_phase_skill481.cpp) | 0x1E3120 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 481 during either Main Phase. |
| [mainPhaseSkill491](main_phase_skill491.cpp) | 0x1E3160 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 491 during either Main Phase. |
| [mainPhaseSkill492](main_phase_skill492.cpp) | 0x1E31A0 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 492 during either Main Phase. |
| [mainPhaseSkill535](main_phase_skill535.cpp) | 0x1E31E0 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 535 during either Main Phase. |
| [mainPhaseSkill536](main_phase_skill536.cpp) | 0x1E3220 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 536 during either Main Phase. |
| [mainPhaseSkill537](main_phase_skill537.cpp) | 0x1E3260 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 537 during either Main Phase. |
| [mainPhaseSkill538](main_phase_skill538.cpp) | 0x1E32A0 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 538 during either Main Phase. |
| [mainPhaseSkill557](main_phase_skill557.cpp) | 0x1E32E0 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 557 during either Main Phase. |
| [mainPhaseSkill573](main_phase_skill573.cpp) | 0x1E3320 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 573 during either Main Phase. |
| [mainPhaseSkill624](main_phase_skill624.cpp) | 0x1E3360 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 624 during either Main Phase. |
| [mainPhaseSkill677And678](main_phase_skill677_and678.cpp) | 0x1E33A0 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for rows 677, 678 during either Main Phase. |
| [mainPhaseSkill742](main_phase_skill742.cpp) | 0x1E33E0 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 742 during either Main Phase. |
| [mainPhaseSkill796](main_phase_skill796.cpp) | 0x1E3420 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 796 during either Main Phase. |
| [mainPhaseSkill917](main_phase_skill917.cpp) | 0x1E3460 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 917 during either Main Phase. |
| [mainPhaseSkill947](main_phase_skill947.cpp) | 0x1E34A0 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 947 during either Main Phase. |
| [mainPhaseSkill977](main_phase_skill977.cpp) | 0x1E34E0 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 977 during either Main Phase. |
| [mainPhaseSkill1020](main_phase_skill1020.cpp) | 0x1E3520 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 1020 during either Main Phase. |
| [mainPhaseSkill1145](main_phase_skill1145.cpp) | 0x1E3560 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 1145 during either Main Phase. |
| [mainPhaseSkill1184](main_phase_skill1184.cpp) | 0x1E35A0 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 1184 during either Main Phase. |
| [mainPhaseSkill1195And1219And2036And2039](main_phase_skill1195_and1219_and2036_and2039.cpp) | 0x1E35E0 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for rows 1195, 1219, 2036, 2039 during either Main Phase. |
| [mainPhaseSkill554](main_phase_skill554.cpp) | 0x1E6490 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 554 during either Main Phase. |
| [mainPhaseSkill738](main_phase_skill738.cpp) | 0x1E96F0 | 53 | 53 | 7 | 7 | references | Requires a positive result from the skill check for row 738 during either Main Phase. |
| [admitOpposingDirectAttack](admit_opposing_direct_attack.cpp) | 0x6C2070 | 92 | 92 | 10 | 10 | references | Allows an exception or an opposing direct attack with event 18 and the event restriction clear. |
| [admitFlaggedDirectAttack](admit_flagged_direct_attack.cpp) | 0x6C20D0 | 127 | 127 | 10 | 10 | references | Requires attacker status bit nine even when the exception skips the direct attack test. |
| [admitByBanishedCount](admit_by_banished_count.cpp) | 0x706270 | 108 | 108 | 10 | 10 | references | Allows an exception or a card-specific banished count, with no restriction on other IDs. |
| [admitByGraveyardMinimum](admit_by_graveyard_minimum.cpp) | 0x7066C0 | 137 | 137 | 10 | 10 | references | Allows an exception or a Graveyard count at or above the source card minimum. |
| [admitEmptyExtraMonsterZones](admit_empty_extra_monster_zones.cpp) | 0x72B5B0 | 123 | 123 | 10 | 10 | references | Allows an exception or no active card in positions five and six. |
| [admitSmallOpposingHand](admit_small_opposing_hand.cpp) | 0x7300F0 | 76 | 76 | 10 | 10 | references | Allows an exception or an opposing hand of at most three. |
| [admitLargeOpposingHand](admit_large_opposing_hand.cpp) | 0x730140 | 97 | 97 | 10 | 10 | references | Allows an exception or an opposing hand of at least eight for card 6145 or five otherwise. |
| [admitByOpposingHandLimit](admit_by_opposing_hand_limit.cpp) | 0x7301B0 | 134 | 134 | 10 | 10 | references | Allows an exception or an opposing hand within the source card limit. |
| [admitEmptyHandOutsideHand](admit_empty_hand_outside_hand.cpp) | 0x732570 | 89 | 89 | 10 | 10 | references | Allows an exception or an empty hand when the current location is outside the hand. |
| [admitFirstMainPhase](admit_first_main_phase.cpp) | 0x738660 | 45 | 45 | 5 | 5 | references | Allows an exception or the first Main Phase. |
| [admitBattlePhase](admit_battle_phase.cpp) | 0x7388E0 | 45 | 45 | 5 | 5 | references | Allows an exception or the Battle Phase. |
| [admitStandbyOutsideHand](admit_standby_outside_hand.cpp) | 0xDBB3F0 | 97 | 97 | 10 | 10 | references | Allows an exception or events through six in the source player's Standby Phase outside the hand. |
| [admitEitherActiveFieldZone](admit_either_active_field_zone.cpp) | 0xDD3300 | 93 | 93 | 5 | 5 | references | Allows an exception or an active face-up Field Zone on either side. |
| [admitLowerAdjustedLife](admit_lower_adjusted_life.cpp) | 0xDD5190 | 125 | 125 | 10 | 10 | references | Allows an exception or a lower signed life total after adding the context amount. |
| [admitEmptyFieldZone](admit_empty_field_zone.cpp) | 0xDD5810 | 69 | 69 | 10 | 10 | references | Allows an exception or an empty source Field Zone. |
| [admitOccupiedFieldZone](admit_occupied_field_zone.cpp) | 0xDD5860 | 69 | 69 | 10 | 10 | references | Allows an exception or an occupied source Field Zone. |
| [admitOwnFlag15Clear](admit_own_flag15_clear.cpp) | 0xDD5D30 | 71 | 71 | 10 | 10 | references | Allows an exception or the source player flag 15 clear. |
| [admitEmptyExtraDeck](admit_empty_extra_deck.cpp) | 0xDD5F30 | 65 | 65 | 10 | 10 | references | Allows an exception or an empty Extra Deck. |
| [admitOwnFlag14Clear](admit_own_flag14_clear.cpp) | 0xDD6CA0 | 71 | 71 | 10 | 10 | references | Allows an exception or the source player flag 14 clear. |
| [admitLargerAdjustedHand](admit_larger_adjusted_hand.cpp) | 0xDD6EF0 | 116 | 116 | 10 | 10 | references | Allows an exception or a larger hand after counting the current hand location. |
| [admitSmallerAdjustedHand](admit_smaller_adjusted_hand.cpp) | 0xDD6F70 | 116 | 116 | 10 | 10 | references | Allows an exception or a smaller hand after counting the current hand location. |
| [admitMainOrOpposingBattlePhase](admit_main_or_opposing_battle_phase.cpp) | 0xDD7010 | 87 | 87 | 10 | 10 | references | Allows an exception or either Main Phase or the opposing Battle Phase. |
| [admitOwnFlag21Clear](admit_own_flag21_clear.cpp) | 0xDD7ED0 | 71 | 71 | 10 | 10 | references | Allows an exception or the source player flag 21 clear. |
| [admitLargerOpposingGraveyard](admit_larger_opposing_graveyard.cpp) | 0xDDA2E0 | 90 | 90 | 10 | 10 | references | Allows an exception or a larger opposing Graveyard. |
| [admitFirstPlayerLink16882](admit_first_player_link16882.cpp) | 0xDDA4D0 | 118 | 118 | 5 | 5 | references | Allows an exception or a matching link for card 16882 on player zero. |
| [admitEitherOpposingHighFlag](admit_either_opposing_high_flag.cpp) | 0xDDB550 | 85 | 85 | 10 | 10 | references | Allows an exception or either opposing player flag 20 or 21. |
| [admitOpponentFlag21Set](admit_opponent_flag21_set.cpp) | 0xDDC910 | 79 | 79 | 10 | 10 | references | Allows an exception or the other player flag 21 set. |
| [admitOwnFlag4Set](admit_own_flag4_set.cpp) | 0xDDD2F0 | 69 | 69 | 10 | 10 | references | Allows an exception or the source player flag 4 set. |
| [admitOwnFlag19Clear](admit_own_flag19_clear.cpp) | 0xDDD960 | 71 | 71 | 10 | 10 | references | Allows an exception or the source player flag 19 clear. |
| [admitEmptyGraveyard](admit_empty_graveyard.cpp) | 0xDF9BF0 | 65 | 65 | 10 | 10 | references | Allows an exception or an empty source Graveyard. |
| [admitOwnActiveFieldZone](admit_own_active_field_zone.cpp) | 0xE014A0 | 89 | 89 | 10 | 10 | references | Allows an exception or an active face-up source Field Zone. |
| [admitOpposingActiveFieldZone](admit_opposing_active_field_zone.cpp) | 0xE01500 | 99 | 99 | 10 | 10 | references | Allows an exception or an active face-up opposing Field Zone. |
| [admitByOpposingGraveyardMinimum](admit_by_opposing_graveyard_minimum.cpp) | 0xE02000 | 161 | 161 | 10 | 10 | references | Allows an exception or an opposing Graveyard count at or above the source card minimum. |
| [admitOnlyOpposingFieldZone](admit_only_opposing_field_zone.cpp) | 0xE03580 | 108 | 108 | 10 | 10 | references | Allows an exception or an occupied opposing Field Zone and an empty source Field Zone. |
| [admitMainOrBattlePhase](admit_main_or_battle_phase.cpp) | 0xE035F0 | 59 | 59 | 5 | 5 | references | Allows an exception or either Main Phase or the Battle Phase. |
| [admitOpponentFlag14Set](admit_opponent_flag14_set.cpp) | 0xE05E20 | 79 | 79 | 10 | 10 | references | Allows an exception or the other player flag 14 set. |
| [admitAnyOccupiedFieldZone](admit_any_occupied_field_zone.cpp) | 0xE08F80 | 54 | 54 | 5 | 5 | references | Allows an exception or an occupied Field Zone on either side. |
| [admitBothFieldZonesEmpty](admit_both_field_zones_empty.cpp) | 0xE08FC0 | 54 | 54 | 5 | 5 | references | Allows an exception or two empty Field Zones. |
| [admitHandAtMostTwo](admit_hand_at_most_two.cpp) | 0xE091E0 | 66 | 66 | 10 | 10 | references | Allows an exception or a source hand with at most two cards. |
| [admitSecondMainByRules](admit_second_main_by_rules.cpp) | 0xE0A260 | 132 | 132 | 10 | 10 | references | Allows an exception or the card and turn checks followed by a rule-dependent phase or event condition. |
| [admitAdjustedHandOfThree](admit_adjusted_hand_of_three.cpp) | 0xE0C5F0 | 91 | 91 | 10 | 10 | references | Allows an exception or an adjusted source hand of at least three. |
| [admitAfterTurnZero](admit_after_turn_zero.cpp) | 0xE0E610 | 44 | 44 | 5 | 5 | references | Allows an exception or a nonzero turn number. |
| [admitBothOwnHighFlagsClear](admit_both_own_high_flags_clear.cpp) | 0xE0EF30 | 85 | 85 | 10 | 10 | references | Allows an exception or both source player flags 20 and 21 clear. |
| [admitEmptyDeck](admit_empty_deck.cpp) | 0xE0F3E0 | 65 | 65 | 10 | 10 | references | Allows an exception or an empty source Deck. |
| [admitSourceLink19904](admit_source_link19904.cpp) | 0xE0FB80 | 153 | 153 | 10 | 10 | references | Allows an exception or a matching source player link for card 19904. |
| [admitOwnFlag30Clear](admit_own_flag30_clear.cpp) | 0xE10350 | 71 | 71 | 10 | 10 | references | Allows an exception or the source player flag 30 clear. |
| [admitWithoutLink20334](admit_without_link20334.cpp) | 0xE103A0 | 145 | 145 | 10 | 10 | references | Allows an exception or no matching source player link for card 20334. |
| [admitEitherPlayerFlag19](admit_either_player_flag19.cpp) | 0xE10510 | 59 | 59 | 5 | 5 | references | Allows an exception or player flag 19 on either side. |
| [admitSourceStatus25Set](admit_source_status25_set.cpp) | 0xE10700 | 80 | 80 | 10 | 10 | references | Allows an exception or source position status bit 25 set. |
| [admitSourceStatus25Clear](admit_source_status25_clear.cpp) | 0xE10750 | 82 | 82 | 10 | 10 | references | Allows an exception or source position status bit 25 clear. |
| [admitDuelFlag18](admit_duel_flag18.cpp) | 0xE10B00 | 47 | 47 | 5 | 5 | references | Allows an exception or duel flag 18 set. |
| [admitValuedLink20593](admit_valued_link20593.cpp) | 0xE10B30 | 124 | 124 | 5 | 5 | references | Allows an exception or a player zero link for card 20593 with a signed value of at least two. |
| [offerWithEmptyExtraDeck](offer_with_empty_extra_deck.cpp) | 0xE91610 | 65 | 65 | 10 | 10 | references | Allows an exception or an empty Extra Deck in the option table. |
| [offerWithFlag14Clear](offer_with_flag14_clear.cpp) | 0xED1C00 | 71 | 71 | 10 | 10 | references | Allows an exception or the source player flag 14 clear. |
| [offerWithoutLink20334](offer_without_link20334.cpp) | 0xED67C0 | 144 | 144 | 10 | 10 | references | Allows an exception or no source player link for card 20334 in the option table. |
