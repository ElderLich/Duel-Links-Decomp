# Field predicates

[Declarations](fields.hpp) · [Comparison method and limits](../README.md) · [Fixture](../../../../Tests/steam_batch/fields.cpp)

| Proposed entry | Steam RVA | Steam | Object | COFF | Fixture | Difference | Behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- | --- |
| [requestMode342](request_mode342.cpp) | 0x3B6780 | 11 | 11 | 7 | 7 | references | Forwards both effect inputs to the mode 342 prompt. |
| [requestMode101InMonsterZone](request_mode101_in_monster_zone.cpp) | 0x3CC490 | 24 | 24 | 14 | 14 | references | Prompts in mode 101 for source positions 0 through 6 and returns one otherwise. |
| [advanceTwoStageChoice](advance_two_stage_choice.cpp) | 0x3CDF40 | 128 | 128 | 7 | 7 | references | Handles the conditional mode 281 prompt and advances to an optional second choice before resetting the stage. |
| [promptForCurrentFieldInstance](prompt_for_current_field_instance.cpp) | 0x3CDFC0 | 119 | 119 | 30 | 30 | references | Skips mode 101 for event two, invalid positions, a changed source instance or a set status bit. |
| [ownMonsterWithSearchCheck](own_monster_with_search_check.cpp) | 0x450EB0 | 30 | 30 | 21 | 21 | references | Applies the search mask to the acting side's Monster Zones. |
| [matchesFaceDownCardLinkedToSource](matches_face_down_card_linked_to_source.cpp) | 0x4552D0 | 104 | 104 | 45 | 45 | references | Requires a link to the source from a face-down card in the acting back row. |
| [testMonsterForSideChoice](test_monster_for_side_choice.cpp) | 0x455340 | 73 | 73 | 38 | 38 | references | Uses different Monster Zone filters for choices one and two and rejects any other choice. |
| [opposingMonsterWithTypeChecks](opposing_monster_with_type_checks.cpp) | 0x455880 | 30 | 30 | 21 | 21 | references | Tests opposing Monster Zones with eligibility and card type checks. |
| [faceDownOpposingMonster](face_down_opposing_monster.cpp) | 0x455940 | 30 | 30 | 21 | 21 | references | Tests for a face-down card in an opposing Monster Zone. |
| [relaxedCheckedOpposingMonster](relaxed_checked_opposing_monster.cpp) | 0x455960 | 30 | 30 | 21 | 21 | references | Uses the relaxed Monster Zone filter with the extra opposing eligibility check. |
| [checkedFaceDownOpposingCard](checked_face_down_opposing_card.cpp) | 0x457A20 | 30 | 30 | 21 | 21 | references | Applies the extra eligibility check to a face-down card on the opposing field. |
| [checkedOtherFaceDownBackRow](checked_other_face_down_back_row.cpp) | 0x457A40 | 30 | 30 | 21 | 21 | references | Tests face-down back row cards with eligibility and source instance checks. |
| [relaxedCheckedMonster](relaxed_checked_monster.cpp) | 0x45D580 | 30 | 30 | 21 | 21 | references | Applies relaxed eligibility checks to Monster Zones on either side. |
| [matchesTurnPlayerTarget](matches_turn_player_target.cpp) | 0x463540 | 127 | 127 | 37 | 38 | references | Checks the turn player against a face-up monster using the fixed target parameters. |
| [opposingFaceUpMonsterWithStanceCheck](opposing_face_up_monster_with_stance_check.cpp) | 0x4639F0 | 30 | 30 | 21 | 21 | references | Adds position and eligibility checks to the opposing face-up Monster Zone filter. |
| [hasPositiveMonsterClass](has_positive_monster_class.cpp) | 0x464330 | 98 | 98 | 37 | 37 | references | Requires a positive monster classification after the relaxed face-up filter. |
| [standardCheckedFaceUpMonster](standard_checked_face_up_monster.cpp) | 0x4643C0 | 30 | 30 | 21 | 21 | references | Combines the standard and extra checks for face-up monsters on either side. |
| [matchesFaceUpOpponentAtLevelFour](matches_face_up_opponent_at_level_four.cpp) | 0x4699B0 | 102 | 102 | 37 | 37 | references | Requires level four after the standard opposing face-up monster filter. |
| [matchesMonsterWithFlagFour](matches_monster_with_flag_four.cpp) | 0x46BE30 | 98 | 98 | 35 | 35 | references | Tests bit four of the field flags after the standard Monster Zone check. |
| [opposingFaceUpMonsterWithExtraRestrictions](opposing_face_up_monster_with_extra_restrictions.cpp) | 0x46BEA0 | 30 | 30 | 21 | 21 | references | Uses the restricted face-up opposing Monster Zone mask with the extra eligibility check. |
| [matchesOwnMonsterOutsideSecondBattleSlot](matches_own_monster_outside_second_battle_slot.cpp) | 0x46BEC0 | 126 | 126 | 37 | 38 | references | Excludes the second recorded battle position after the acting-side Monster Zone check. |
| [matchesRecordedMonsterLevel](matches_recorded_monster_level.cpp) | 0x46BF40 | 110 | 110 | 45 | 45 | references | Requires a nonzero recorded level and compares it with the resolved level after the face-up monster check. |
| [matchesFaceDownMonsterOutsideSearch](matches_face_down_monster_outside_search.cpp) | 0x46F630 | 122 | 122 | 45 | 45 | references | Adds the source and card restriction check outside search mode after the initial field filter. |
| [faceDownOpposingBackRow](face_down_opposing_back_row.cpp) | 0x46F6B0 | 30 | 30 | 21 | 21 | references | Tests a face-down card in the opposing back row. |
| [standardCheckedFaceUpBackRow](standard_checked_face_up_back_row.cpp) | 0x46FEB0 | 30 | 30 | 21 | 21 | references | Combines standard and extra checks for a face-up back row card. |
| [opposingMonsterWithCombinedChecks](opposing_monster_with_combined_checks.cpp) | 0x470C20 | 30 | 30 | 21 | 21 | references | Applies the paired restrictions and an extra check to opposing Monster Zones. |
| [matchesOpposingFieldType](matches_opposing_field_type.cpp) | 0x470CA0 | 40 | 40 | 23 | 23 | references | Normalizes the opposing field filter with eligibility and card type checks to zero or one. |
| [faceUpMonsterWithSearchCheck](face_up_monster_with_search_check.cpp) | 0x470CD0 | 30 | 30 | 21 | 21 | references | Uses search and eligibility checks for a face-up monster on either side. |
| [matchesListedFaceUpMonster](matches_listed_face_up_monster.cpp) | 0x470D10 | 112 | 112 | 45 | 45 | references | Applies the position list check only in search mode after the restricted face-up filter. |
| [checkedOwnFaceUpMonster](checked_own_face_up_monster.cpp) | 0x471120 | 30 | 30 | 21 | 21 | references | Applies the extra eligibility check to a face-up monster on the acting side. |
| [fieldOnEitherSide](field_on_either_side.cpp) | 0x471140 | 30 | 30 | 21 | 21 | references | Applies the basic whole-field mask without restricting either side. |
| [testZoneForRecordedCard](test_zone_for_recorded_card.cpp) | 0x471230 | 85 | 85 | 29 | 29 | references | Tests Monster Zones for key 5894 and the back row for 5897, otherwise delegating to the general field rule. |
| [matchesSourceAttachmentOfTypeFour](matches_source_attachment_of_type_four.cpp) | 0x471290 | 133 | 133 | 48 | 48 | references | Looks for a type four attachment with the source card ID in a qualifying Monster Zone. |
| [canChangeCheckedOpponentPosition](can_change_checked_opponent_position.cpp) | 0x471580 | 110 | 110 | 45 | 46 | references | Checks the position change for a face-up opposing monster after the additional eligibility filter. |
| [matchesFirstLinkedMonster](matches_first_linked_monster.cpp) | 0x4715F0 | 119 | 119 | 45 | 45 | references | Checks the first linked player and position after the face-up filter and rejects the missing link sentinel. |
| [matchesEventMonsterPosition](matches_event_monster_position.cpp) | 0x472330 | 113 | 113 | 45 | 45 | references | Compares a Monster Zone with the player and position packed in event 15. |
| [opposingFieldWithCombinedChecks](opposing_field_with_combined_checks.cpp) | 0x473840 | 30 | 30 | 21 | 21 | references | Combines paired restrictions with an extra eligibility check on the opposing field. |
| [opposingMonsterWithExtraRestrictions](opposing_monster_with_extra_restrictions.cpp) | 0x476000 | 30 | 30 | 21 | 22 | references | Uses the restricted opposing Monster Zone mask with an additional eligibility check. |
| [checkedOpposingFieldForSearch](checked_opposing_field_for_search.cpp) | 0x4760E0 | 30 | 30 | 21 | 21 | references | Tests the opposing field with search and eligibility checks. |
| [otherFaceUpBackRow](other_face_up_back_row.cpp) | 0x477410 | 30 | 30 | 21 | 21 | references | Applies standard and source instance checks to a face-up back row card. |
| [checkedOwnMonster](checked_own_monster.cpp) | 0x47D050 | 30 | 30 | 21 | 21 | references | Uses the extra eligibility check for the acting side's Monster Zones. |
| [opposingFaceUpMonsterWithStatus](opposing_face_up_monster_with_status.cpp) | 0x47D070 | 30 | 30 | 21 | 21 | references | Requests the additional status bit on a face-up opposing monster. |
| [checkedFaceUpOpposingField](checked_face_up_opposing_field.cpp) | 0x47D150 | 30 | 30 | 21 | 21 | references | Uses the standard and extra checks for a face-up opposing field card. |
| [checkedOtherFaceUpBackRow](checked_other_face_up_back_row.cpp) | 0x47D190 | 30 | 30 | 21 | 21 | references | Adds the eligibility check to the face-up back row mask with a source instance check. |
| [opposingMonsterWithEligibilityCheck](opposing_monster_with_eligibility_check.cpp) | 0x47D1D0 | 30 | 30 | 21 | 21 | references | Applies the extra eligibility check to an opposing Monster Zone. |
| [testMonsterWithAttachment8338](test_monster_with_attachment8338.cpp) | 0x47D290 | 76 | 76 | 32 | 32 | references | Returns the attachment check for card 8338 when the acting-side Monster Zone filter passes. |
| [matchesStandardFieldZone](matches_standard_field_zone.cpp) | 0x47EE50 | 60 | 60 | 32 | 32 | references | Tests only position 12 and returns a Boolean result from the standard field check. |
| [testRestrictedFaceDownBackRow](test_restricted_face_down_back_row.cpp) | 0x47EE90 | 133 | 133 | 66 | 66 | references | For cards 15344 and 23325, and card 7153 in mode two, rejects position 12 and flagged slots before the back row test. |
| [checkedFaceDownField](checked_face_down_field.cpp) | 0x480D20 | 30 | 30 | 21 | 21 | references | Uses standard and extra checks for a face-down card on either field. |
| [standardFaceDownOpposingBackRow](standard_face_down_opposing_back_row.cpp) | 0x480E20 | 30 | 30 | 21 | 22 | references | Applies the standard check to a face-down opposing back row card. |
| [flaggedOpposingMonsterWithStanceCheck](flagged_opposing_monster_with_stance_check.cpp) | 0x481540 | 30 | 30 | 21 | 22 | references | Requires a status bit in addition to the restricted face-up opposing position filter. |
| [matchesRestrictedOpposingMonster](matches_restricted_opposing_monster.cpp) | 0x488DF0 | 40 | 40 | 23 | 23 | references | Normalizes the restricted opposing Monster Zone filter to zero or one. |
| [testMonsterBySourceSide](test_monster_by_source_side.cpp) | 0x48A290 | 47 | 47 | 17 | 18 | references | Delegates source-side positions to a separate rule and tests other positions with the flagged face-up mask. |
| [matchesFaceDownMonsterForCard7933](matches_face_down_monster_for_card7933.cpp) | 0x48A2C0 | 122 | 122 | 45 | 45 | references | After the face-down monster check, card 7933 also requires a nonzero signed result at most seven. |
| [standardFaceUpOpposingBackRow](standard_face_up_opposing_back_row.cpp) | 0x491850 | 30 | 30 | 21 | 21 | references | Applies the standard check to a face-up opposing back row card. |
| [matchesOwnFaceUpSpellType](matches_own_face_up_spell_type.cpp) | 0x492B20 | 95 | 95 | 37 | 37 | references | Requires the back row type test after the acting-side face-up Spell filter. |
| [matchesOwnSpellLinkedFromSource](matches_own_spell_linked_from_source.cpp) | 0x494E40 | 104 | 104 | 45 | 45 | references | Requires a source link to the candidate after the acting-side Spell filter. |
| [checkedFaceUpField](checked_face_up_field.cpp) | 0x494EB0 | 30 | 30 | 21 | 21 | references | Uses standard and extra checks for a face-up field card on either side. |
| [matchesOwnBackRowType](matches_own_back_row_type.cpp) | 0x496C70 | 95 | 95 | 37 | 37 | references | Requires the back row type test after the acting-side back row filter. |
| [monsterWithExtraRestrictions](monster_with_extra_restrictions.cpp) | 0x496CD0 | 30 | 30 | 21 | 21 | references | Applies the restricted Monster Zone mask with an extra eligibility check. |
| [matchesUnlinkedOpposingSetCard](matches_unlinked_opposing_set_card.cpp) | 0x497B30 | 104 | 104 | 45 | 46 | references | Excludes cards linked to the source after the opposing face-down main back row test. |
| [faceUpMonsterOnEitherSide](face_up_monster_on_either_side.cpp) | 0x49B5F0 | 30 | 30 | 21 | 21 | references | Applies the basic face-up Monster Zone mask on either side. |
| [testBackRowBySelectionCount](test_back_row_by_selection_count.cpp) | 0x49C090 | 78 | 78 | 31 | 31 | references | Selects the face-up, face-down or unrestricted back row mask at counts two and five. |
| [matchesBattlePairInPhaseThree](matches_battle_pair_in_phase_three.cpp) | 0x49C0E0 | 129 | 129 | 32 | 32 | references | Requires phase three and one of the recorded battle positions, ignoring the second when its flag is set. |
| [matchesOpposingMonsterWithFlagFour](matches_opposing_monster_with_flag_four.cpp) | 0x49C170 | 100 | 100 | 35 | 36 | references | Tests bit four of the field flags after the opposing Monster Zone check. |
| [matchesFieldZoneWithTypeCheck](matches_field_zone_with_type_check.cpp) | 0x49D080 | 60 | 60 | 32 | 32 | references | Tests only position 12 and returns a Boolean result from the card type field check. |
| [matchesOtherFaceUpCardWithoutExclusion](matches_other_face_up_card_without_exclusion.cpp) | 0x49EA20 | 115 | 115 | 37 | 37 | references | Rejects excluded positions after the other face-up field test, passing whether the context count is positive. |
| [opposingMonsterWithOverlayCheck](opposing_monster_with_overlay_check.cpp) | 0x49F930 | 30 | 30 | 21 | 21 | references | Uses the relaxed opposing Monster Zone mask with an overlay check. |
| [matchesFaceUpOpponentWithoutExclusion](matches_face_up_opponent_without_exclusion.cpp) | 0x4A1C80 | 115 | 115 | 37 | 37 | references | Rejects excluded positions after the opposing face-up field test, passing whether the context count is positive. |
| [canChangeFaceUpOpponentPosition](can_change_face_up_opponent_position.cpp) | 0x4A4CF0 | 110 | 110 | 45 | 46 | references | Checks the position change for a face-up opposing monster after the basic filter. |
| [matchesFaceUpBackRowOutsideSearch](matches_face_up_back_row_outside_search.cpp) | 0x4A73A0 | 120 | 120 | 45 | 45 | references | Adds the face-up back row check outside search mode after the initial field filter. |
| [matchesSpecialZoneOutsideSearch](matches_special_zone_outside_search.cpp) | 0x4A7D50 | 120 | 120 | 45 | 45 | references | Adds the special zone check outside search mode after the initial field filter. |
| [ownSpecialZoneWithStandardCheck](own_special_zone_with_standard_check.cpp) | 0x4AAA60 | 30 | 30 | 21 | 21 | references | Uses the special zone class and the standard check on the acting side. |
| [canChangeRelaxedOpponentPosition](can_change_relaxed_opponent_position.cpp) | 0x4ADAC0 | 110 | 110 | 45 | 45 | references | Checks the position change for a face-up opposing monster after the relaxed filter. |
| [relaxedFaceUpOpponentWithTypeCheck](relaxed_face_up_opponent_with_type_check.cpp) | 0x4B3AD0 | 30 | 30 | 21 | 21 | references | Applies the relaxed opposing face-up Monster Zone mask with a card type check. |
| [matchesFaceDownOpponentStance](matches_face_down_opponent_stance.cpp) | 0x4B8CE0 | 40 | 40 | 23 | 23 | references | Normalizes the opposing face-down Monster Zone filter with the position check to zero or one. |
| [matchesFaceUpCard24407](matches_face_up_card24407.cpp) | 0x4B8D10 | 107 | 107 | 37 | 37 | references | Compares the field card identity with card 24407 after the face-up Monster Zone check. |
