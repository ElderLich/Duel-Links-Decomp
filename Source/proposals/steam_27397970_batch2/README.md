# Steam 27397970 card functions

These 175 individual C++ files cover 6,261 bytes in the Steam target. All are **proposals**. Their inclusion here adds zero accepted functions or bytes. The [first 31](../steam_27397970/README.md) are separate.

Names marked “export” appear in the original PE export table. All other entry names, field meanings, parameter types and original file boundaries remain inferred. Each source file represents one distinct entry recorded in the Steam function inventory. See the [common header](../steam_27397970/steam_callbacks.hpp) and the additional group headers linked below.

## How to read the results

The pinned Steam x64 DLL has SHA-256 `08a49181719b3596b819a22644338b0fcb364ad940ea9d8a2aaaff84b040ee1a`. Run `python -B Tests/steam_callbacks/run.py` from the repository root with Windows x64 Python and the pinned local MSVC profile to exercise the [test doubles](../../../Tests/steam_cards). Each fixture runs twice in isolation. No original DLL is loaded by the fixture runner.

Normal and strict MSVC builds yielded identical comparisons. Steam and object lengths are in bytes. COFF and fixture columns show the first differing offset in decimal. The linked span starts at the tested function pointer and uses the object section length. It cannot independently establish the original link layout, entry boundary or calling convention. All comparisons retain every reference.

- 3 complete observed spans agreed in isolation, including `zeroAdmission`, `matchesEventFour`, `differentSelectionKey`. Natural key lifetimes remain open for `differentSelectionKey`. The two shorter trials still need independent entry and caller proof.
- 142 differed only in reference fields whose positions agreed with the respective Steam targets. The engine symbols and data placement still require proof.
- 30 have additional differences. These include compiler choices and stack protection. Preserve complete original endpoints and security checks when investigating them.
- Use only the modeled fields of live objects. Multiple views refer to shared storage across separate fixtures. Reconcile them before any combined build. The activation prefix is 52 bytes and at least one helper copies 56. The prefix alone cannot serve as full engine storage. Callback types, secondary input layouts, indirect calls and exception contracts remain open.

## Choices, payments and resolution

[Group declarations](actions/actions.hpp)

| Entry | Steam RVA | Steam | Object | COFF | Fixture | Behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- |
| [zeroAdmission](actions/zero_admission.cpp) | 0x29AE60 | 3 | 3 | equal | equal | Return zero without consulting either input. |
| [resolveWithModeZero](actions/resolve_with_mode_zero.cpp) | 0x4335A0 | 8 | 8 | 4 | 4 | Pass both arguments to the mode resolver in mode 0. |
| [payWithModeZero](actions/pay_with_mode_zero.cpp) | 0x5109D0 | 8 | 8 | 4 | 4 | Run the payment procedure with its third input cleared. |
| [chooseWithMode111](actions/choose_with_mode111.cpp) | 0x3B66D0 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 111. |
| [chooseWithMode124](actions/choose_with_mode124.cpp) | 0x3B66E0 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 124. |
| [chooseWithMode100](actions/choose_with_mode100.cpp) | 0x3B66F0 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 100. |
| [chooseWithMode281](actions/choose_with_mode281.cpp) | 0x3B6700 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 281. |
| [chooseWithMode119](actions/choose_with_mode119.cpp) | 0x3B6710 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 119. |
| [chooseWithMode133](actions/choose_with_mode133.cpp) | 0x3B6720 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 133. |
| [chooseWithMode210](actions/choose_with_mode210.cpp) | 0x3B6730 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 210. |
| [chooseWithMode78](actions/choose_with_mode78.cpp) | 0x3B6750 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 78. |
| [chooseWithMode293](actions/choose_with_mode293.cpp) | 0x3B67A0 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 293. |
| [chooseWithMode58](actions/choose_with_mode58.cpp) | 0x3B67B0 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 58. |
| [chooseWithMode282](actions/choose_with_mode282.cpp) | 0x3B67C0 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 282. |
| [chooseWithMode392](actions/choose_with_mode392.cpp) | 0x3B67D0 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 392. |
| [chooseWithMode101](actions/choose_with_mode101.cpp) | 0x3B67E0 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 101. |
| [matchesEventFour](actions/matches_event_four.cpp) | 0xDBA3D0 | 11 | 11 | equal | equal | Compare the 16-bit event field with 4. |
| [requestModeSixteen](actions/request_mode_sixteen.cpp) | 0x3DAEE0 | 16 | 16 | 5 | 5 | Invoke the helper that can queue mode 16, then return zero. |
| [resolveFixedDamage](actions/resolve_fixed_damage.cpp) | 0x3EE800 | 16 | 16 | 5 | 5 | Invoke the fixed damage helper and return zero. |
| [battleByteIsClear](actions/battle_byte_is_clear.cpp) | 0x701010 | 16 | 16 | 3 | 3 | Check that the battle state byte at offset 2 is zero. |
| [forwardPhaseForSide](actions/forward_phase_for_side.cpp) | 0x7F4610 | 18 | 18 | 3 | 3 | XOR the full player word with the side flag before forwarding the phase test. |
| [requestDefaultResolution](actions/request_default_resolution.cpp) | 0x5DBF10 | 19 | 19 | 8 | 8 | Invoke the two-input resolution helper in mode 0, then return zero. |
| [forwardPaymentRecheck](actions/forward_payment_recheck.cpp) | 0x4F91B0 | 30 | 30 | 3 | 3 | Check for self-dispatch and otherwise forward to the shared recheck. |
| [forwardLifePayment](actions/forward_life_payment.cpp) | 0x4F92A0 | 30 | 30 | 3 | 3 | Check for self-dispatch and otherwise forward to the LP payment helper. |
| [recheckPayment](actions/recheck_payment.cpp) | 0x4F9140 | 98 | 98 | 13 | 13 | Recheck only at stage zero. Return −1 on failure or cancellation, otherwise continue payment. |

## State and event conditions

[Group declarations](state/state.hpp)

| Entry | Steam RVA | Steam | Object | COFF | Fixture | Behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- |
| [isDuelFlagClear](state/is_duel_flag_clear.cpp) | 0x72AE70 | 19 | 19 | 3 | 3 | Tests whether the low bit of the duel flags is clear. |
| [isEndPhase](state/is_end_phase.cpp) | 0x737DF0 | 20 | 20 | 3 | 3 | Tests whether the current phase is the End Phase. |
| [isStepOne](state/is_step_one.cpp) | 0xDDB530 | 20 | 20 | 3 | 3 | Accepts only step value one in the duel state. |
| [hasEffectAmount](state/has_effect_amount.cpp) | 0x6CA230 | 23 | 23 | 5 | 5 | Checks for a nonzero result from the effect amount calculation. |
| [isRecordedPlayersTurn](state/is_recorded_players_turn.cpp) | 0x6CAFF0 | 23 | 23 | 9 | 9 | Compares the recorded player with the turn player. |
| [hasChoices](state/has_choices.cpp) | 0xE0DA30 | 23 | 23 | 5 | 5 | Checks for a nonzero result from the choice calculation. |
| [isMainOrBattlePhase](state/is_main_or_battle_phase.cpp) | 0xDD0510 | 25 | 25 | 3 | 3 | Accepts Main Phase 1, the Battle Phase or Main Phase 2. |
| [requestFieldDestruction](state/request_field_destruction.cpp) | 0x3DB060 | 27 | 27 | 16 | 16 | Requests field destruction with action 16 and mode 2, then returns zero. |
| [canMoveWithModeOne](state/can_move_with_mode_one.cpp) | 0x3A1F40 | 28 | 28 | 10 | 10 | Runs the movement check in mode one and tests its result for nonzero. |
| [candidateHasMarker](state/candidate_has_marker.cpp) | 0x75CEF0 | 28 | 28 | 24 | 24 | Tests the candidate instance against the supplied marker. |
| [acceptsZeroValue](state/accepts_zero_value.cpp) | 0x73C290 | 29 | 29 | 11 | 11 | Checks the recorded player with a fixed value of zero. |
| [matchesPropertyMask](state/matches_property_mask.cpp) | 0x743100 | 29 | 29 | 5 | 5 | Requires a nonempty intersection between the candidate properties and supplied mask. |
| [hasCategoryZero](state/has_category_zero.cpp) | 0xDF1F70 | 29 | 29 | 11 | 11 | Checks for at least one result in category zero for the recorded player. |
| [differentSelectionKey](state/different_selection_key.cpp) | 0x741E40 | 33 | 33 | equal | equal | Rejects the selected instance identified by the supplied integer key. |
| [isOwnStandbyPhase](state/is_own_standby_phase.cpp) | 0x704390 | 35 | 37 | 7 | 7 | Requires the recorded player to be the turn player during the Standby Phase. |
| [lacksMatchingLevel](state/lacks_matching_level.cpp) | 0x7D8290 | 37 | 37 | 9 | 9 | Requires the field check to find no match for the candidate level. |
| [hasMatchingMaterial](state/has_matching_material.cpp) | 0xE07BF0 | 38 | 38 | 11 | 11 | Checks materials at the recorded position with the fixed group test. |
| [isOpposingTurnEventFour](state/is_opposing_turn_event_four.cpp) | 0x72E7E0 | 40 | 45 | 2 | 2 | Requires event four on the turn of the opposing player. |
| [hasRoomForSpellTrap](state/has_room_for_spell_trap.cpp) | 0x704460 | 43 | 39 | 9 | 9 | Checks for an open Spell or Trap Zone for a monster source and delegates other sources. |
| [matchesLevelMask](state/matches_level_mask.cpp) | 0x742CA0 | 45 | 47 | 14 | 14 | Rejects level zero and tests the corresponding bit in the supplied mask. |
| [admitsFirstTurn](state/admits_first_turn.cpp) | 0xDDB410 | 45 | 46 | 5 | 5 | Accepts the admission exception or turn number one. |
| [isOpposingBattleEvent](state/is_opposing_battle_event.cpp) | 0x6C1FA0 | 48 | 48 | 30 | 30 | Requires event 18 with flag 8192 clear and the opposing player recorded in battle state. |
| [checkRelativeValue](state/check_relative_value.cpp) | 0x6C02D0 | 49 | 49 | 10 | 10 | Forwards a nonzero value to the check for the relative player and preserves its result. |
| [admitsMainPhase](state/admits_main_phase.cpp) | 0x6CB030 | 54 | 53 | 5 | 5 | Accepts the admission exception or either Main Phase. |
| [admitsFirstFieldMatch](state/admits_first_field_match.cpp) | 0x6CAF90 | 81 | 81 | 10 | 10 | Accepts the admission exception or a match in the first field row using the recorded search mode. |

## Field and selection filters

[Group declarations](filters/filters.hpp)

| Entry | Steam RVA | Steam | Object | COFF | Fixture | Behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- |
| [relaxedMonsterZone](filters/relaxed_monster_zone.cpp) | 0x4558E0 | 30 | 30 | 21 | 21 | Tests a Monster Zone on either side with the relaxed field mask. |
| [relaxedOpposingMonsterZone](filters/relaxed_opposing_monster_zone.cpp) | 0x455920 | 30 | 30 | 21 | 21 | Tests an opposing Monster Zone with the relaxed field mask. |
| [opposingBackRow](filters/opposing_back_row.cpp) | 0x45D540 | 30 | 30 | 21 | 21 | Checks the opposing back row, including the Field Zone. |
| [opposingFaceUpMonster](filters/opposing_face_up_monster.cpp) | 0x461910 | 30 | 30 | 21 | 21 | Applies the opposing Monster Zone filter with the face-up requirement. |
| [restrictedOpposingMonster](filters/restricted_opposing_monster.cpp) | 0x4639D0 | 30 | 30 | 21 | 21 | Applies two additional eligibility checks to an opposing Monster Zone. |
| [otherFieldCard](filters/other_field_card.cpp) | 0x463A70 | 30 | 30 | 21 | 21 | Uses the relaxed field mask with the source-instance restriction on either side. |
| [checkedFieldCard](filters/checked_field_card.cpp) | 0x46EF10 | 30 | 30 | 21 | 21 | Applies the extra eligibility check to a field position on either side. |
| [checkedOpposingFieldCard](filters/checked_opposing_field_card.cpp) | 0x46FE90 | 30 | 30 | 21 | 21 | Applies the extra eligibility check to a position on the opposing field. |
| [otherMonsterChoice](filters/other_monster_choice.cpp) | 0x470C40 | 30 | 30 | 21 | 21 | Checks a Monster Zone on either side with the source-instance restriction. |
| [checkedBackRow](filters/checked_back_row.cpp) | 0x4735D0 | 30 | 30 | 21 | 21 | Applies the extra eligibility check to a back-row position on either side. |
| [relaxedOpposingField](filters/relaxed_opposing_field.cpp) | 0x4773F0 | 30 | 30 | 21 | 21 | Checks the opposing field with the relaxed mask. |
| [relaxedOwnField](filters/relaxed_own_field.cpp) | 0x4804D0 | 30 | 30 | 21 | 21 | Checks the acting side’s field with the relaxed mask. |
| [requestFieldToGraveyard](filters/request_field_to_graveyard.cpp) | 0x7FA0C0 | 40 | 40 | 31 | 31 | Requests the field departure procedure with the Graveyard destination. |
| [requestFieldBanish](filters/request_field_banish.cpp) | 0x7FA140 | 40 | 40 | 31 | 31 | Requests the field departure procedure with the banishment destination. |
| [requestFieldToHand](filters/request_field_to_hand.cpp) | 0x7FA1C0 | 40 | 40 | 31 | 31 | Requests the field departure procedure with the hand destination. |
| [checkGraveyardForSide](filters/check_graveyard_for_side.cpp) | 0x7F38C0 | 41 | 41 | 7 | 7 | Combines the side with the reversal flag before checking the Graveyard. |
| [checkExtraDeckRecord](filters/check_extra_deck_record.cpp) | 0x7F3FD0 | 41 | 41 | 7 | 7 | Combines the side with the reversal flag before checking records for zone 18. |
| [requestFlaggedFieldToGraveyard](filters/request_flagged_field_to_graveyard.cpp) | 0x7FA040 | 46 | 46 | 37 | 37 | Requests the Graveyard route with departure flag 2. |
| [checkBackRowWithoutReversal](filters/check_back_row_without_reversal.cpp) | 0x7F3480 | 51 | 51 | 7 | 7 | Returns 1 on any nonzero side flag. Otherwise it runs the back-row check with mode zero. |
| [scanGraveyardWithoutPredicate](filters/scan_graveyard_without_predicate.cpp) | 0x747FA0 | 55 | 55 | 46 | 46 | Scans the Graveyard in mode 2048 without a predicate or a key. |
| [scanGraveyardWithPileRule](filters/scan_graveyard_with_pile_rule.cpp) | 0x767F60 | 55 | 55 | 41 | 41 | Scans the Graveyard with the shared pile predicate and no key. |
| [checkHandWithPileRule](filters/check_hand_with_pile_rule.cpp) | 0x769610 | 60 | 60 | 36 | 36 | Checks a hand slot with the same predicate as the paired Graveyard scan. |
| [checkHandByInstance](filters/check_hand_by_instance.cpp) | 0x74EF50 | 64 | 64 | 36 | 36 | Checks a hand slot in mode 2 using the instance-aware predicate. |
| [checkHandByCardRule](filters/check_hand_by_card_rule.cpp) | 0x75E1B0 | 64 | 64 | 36 | 36 | Checks a hand slot in mode 1 using the card-specific predicate. |
| [scanDeckWithRowKey](filters/scan_deck_with_row_key.cpp) | 0x744EC0 | 103 | 80 | 3 | 3 | Scans the Deck in mode zero. A signed row parameter of minus one selects the caller’s low 16 bits. |
| [scanGraveyardWithRowKey](filters/scan_graveyard_with_row_key.cpp) | 0x745050 | 103 | 80 | 3 | 3 | Scans the Graveyard in mode zero. A signed row parameter of minus one selects the caller’s low 16 bits. |

## Shared queries and dispatch

[Group declarations](dispatch/dispatch.hpp)

| Entry | Steam RVA | Steam | Object | COFF | Fixture | Behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- |
| [availableMonsterZones](dispatch/available_monster_zones.cpp) | 0x2B76B0 | 7 | 7 | 3 | 3 | Count available Monster Zones using the default rules. |
| [effectSourceCardID](dispatch/effect_source_card_id.cpp) | 0x6D29D0 | 7 | 7 | 3 | 3 | Ask for the source card number without a group filter. |
| [fieldCardID](dispatch/field_card_id.cpp) | 0x245FF0 | 8 | 8 | 4 | 4 | Resolve the card number at a field position in the default mode. |
| [checkPackedActivation](dispatch/check_packed_activation.cpp) | 0x6D3FC0 | 8 | 8 | 4 | 4 | Evaluate a packed activation request in mode zero. |
| [countMatchingGraveyardCards](dispatch/count_matching_graveyard_cards.cpp) | 0x327700 | 11 | 11 | 7 | 7 | Count eligible Graveyard cards without excluding a particular name. |
| [checkDeckAccess](dispatch/check_deck_access.cpp) | 0x60EF90 | 13 | 13 | 9 | 9 | Check Deck access without supplying a card number. |
| [DLL_DuelGetThisCardEffectID](dispatch/dll_duel_get_this_card_effect_id.cpp) (export) | 0x003CD0 | 14 | 14 | 10 | 10 | Read the effect ID without requesting its auxiliary output. |
| [fieldMonsterLevel](dispatch/field_monster_level.cpp) | 0x2864C0 | 15 | 15 | 11 | 11 | Query the current Level without a precomputed field record. |
| [countMatchingFieldMonsters](dispatch/count_matching_field_monsters.cpp) | 0x2B2120 | 17 | 17 | 13 | 13 | Count field matches with the unrestricted filter in mode one. |
| [DLL_DuelGetFldMonstOrgLevel](dispatch/dll_duel_get_fld_monst_org_level.cpp) (export) | 0x003FB0 | 18 | 18 | 14 | 14 | Query the original Level of a field monster. |
| [fieldMonsterType](dispatch/field_monster_type.cpp) | 0x28B3A0 | 18 | 18 | 14 | 14 | Query the field monster Type using the default adjustment mode. |
| [applyRelatedEffect](dispatch/apply_related_effect.cpp) | 0x3EEE10 | 22 | 22 | 11 | 11 | Process the related effect in mode one and return zero. |
| [countDistinctSelectedNames](dispatch/count_distinct_selected_names.cpp) | 0x6EA130 | 22 | 22 | 13 | 14 | Count distinct names using the current identities of selected cards. |
| [hasMatchingAttachment](dispatch/has_matching_attachment.cpp) | 0x2393F0 | 23 | 23 | 5 | 5 | Require a positive count of matching attachments. |
| [availableZonesForPlayer](dispatch/available_zones_for_player.cpp) | 0x2B76C0 | 23 | 23 | 2 | 2 | Count Monster Zones on the requested field and account for a different acting player. |
| [selectedLevelMask](dispatch/selected_level_mask.cpp) | 0x6EA3B0 | 23 | 23 | 14 | 14 | Collect selected Levels as a mask without the optional per-Level counts. |
| [readFieldStats](dispatch/read_field_stats.cpp) | 0x27D9C0 | 25 | 25 | 16 | 16 | Populate the field statistics record with both optional modes cleared. |
| [checkCardPermission](dispatch/check_card_permission.cpp) | 0x60B500 | 25 | 25 | 16 | 16 | Check the action with no position restriction and the same card number in both roles. |
| [isFieldEffectMonster](dispatch/is_field_effect_monster.cpp) | 0x240280 | 26 | 26 | 8 | 8 | Require a positive field monster classification in mode zero. |
| [scanEffectField](dispatch/scan_effect_field.cpp) | 0x58ACC0 | 27 | 27 | 18 | 18 | Run the field scan using the effect's stored search mode. |
| [effectFieldTest](dispatch/effect_field_test.cpp) | 0x589F80 | 30 | 30 | 7 | 8 | Return the registered field test, or no test when the row is absent. |
| [resolveGuardedSelection](dispatch/resolve_guarded_selection.cpp) | 0x4E45F0 | 30 | 30 | 3 | 3 | Guard against a self-reference before delegating the selection. |
| [applyStoredFieldAction](dispatch/apply_stored_field_action.cpp) | 0x51B210 | 49 | 49 | 35 | 36 | Request the field action at the stored position and return one. |
| [testSecondFieldRule](dispatch/test_second_field_rule.cpp) | 0x4B8FC0 | 67 | 67 | 32 | 32 | Forward the second field rule to the shared evaluator, including a missing rule. |
| [checkFirstAdmissionPair](dispatch/check_first_admission_pair.cpp) | 0x6CCC70 | 102 | 102 | 27 | 27 | Check the first admission pair in order and preserve the second result. |

## Additional engine queries

[Group declarations](queries/queries.hpp)

| Entry | Steam RVA | Steam | Object | COFF | Fixture | Behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- |
| [DLL_DuelGetCardBasicVal](queries/dll_duel_get_card_basic_val.cpp) (export) | 0x003BD0 | 5 | 5 | 1 | 1 | Forward the location and output buffer to the basic value reader. |
| [DLL_DuelGetCardFace](queries/dll_duel_get_card_face.cpp) (export) | 0x004360 | 5 | 5 | 1 | 1 | Read the face state at the supplied location. |
| [defaultCardClass](queries/default_card_class.cpp) | 0x22FF10 | 7 | 7 | 3 | 3 | Classify the card in mode zero. |
| [processFieldUpdates](queries/process_field_updates.cpp) | 0x6B64F0 | 7 | 7 | 3 | 3 | Run the field update scan in mode zero. |
| [checkInstancePair](queries/check_instance_pair.cpp) | 0x38E320 | 8 | 8 | 4 | 4 | Check an instance and option with the third argument cleared. |
| [findSelectionInstance](queries/find_selection_instance.cpp) | 0x397A20 | 8 | 8 | 4 | 4 | Look up a selected instance using mode zero. |
| [processHandPayment](queries/process_hand_payment.cpp) | 0x511AD0 | 8 | 8 | 4 | 4 | Pass both payment inputs with mode zero. |
| [countHandWithPropertyEight](queries/count_hand_with_property_eight.cpp) | 0x5F6520 | 10 | 10 | 6 | 6 | Count hand cards whose property field equals eight. |
| [countPositionAttachments](queries/count_position_attachments.cpp) | 0x239250 | 11 | 11 | 7 | 7 | Count attachments without filtering by key. |
| [instanceCardProperty](queries/instance_card_property.cpp) | 0x32DE00 | 11 | 11 | 7 | 8 | Read a card property with the card ID ahead of the instance. |
| [chooseWithMode751](queries/choose_with_mode751.cpp) | 0x3B6760 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 751. |
| [chooseWithMode79](queries/choose_with_mode79.cpp) | 0x3B6770 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 79. |
| [chooseWithMode357](queries/choose_with_mode357.cpp) | 0x3B6790 | 11 | 11 | 7 | 7 | Forward both inputs with prompt 357. |
| [runPaymentWithModeOne](queries/run_payment_with_mode_one.cpp) | 0x4F99A0 | 11 | 11 | 7 | 7 | Run the payment check with its third argument set to one. |
| [payWithModeOne](queries/pay_with_mode_one.cpp) | 0x510520 | 11 | 11 | 7 | 7 | Run the payment procedure with its third argument set to one. |
| [resolveSelectionWithModeOne](queries/resolve_selection_with_mode_one.cpp) | 0x6735A0 | 11 | 11 | 7 | 7 | Pass both inputs to the selection handler in mode one. |
| [checkCardAcrossPlayers](queries/check_card_across_players.cpp) | 0x2C2A70 | 12 | 12 | 8 | 8 | Test the card restriction without specifying a player. |
| [hasMatchingHandSlot](queries/has_matching_hand_slot.cpp) | 0x6EADE0 | 12 | 12 | 8 | 8 | Test hand slots without a source effect. |
| [checkHandAccess](queries/check_hand_access.cpp) | 0x60EFB0 | 13 | 13 | 9 | 9 | Check access to zone 13 for this card. |
| [rushContinuousCandidate](queries/rush_continuous_candidate.cpp) | 0x7CB7D0 | 13 | 13 | 9 | 9 | Check Rush continuous membership by the candidate card ID. |

## Zone predicates

[Group declarations](zones/zones.hpp)

| Entry | Steam RVA | Steam | Object | COFF | Fixture | Behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- |
| [checkedOpposingMonster](zones/checked_opposing_monster.cpp) | 0x4558A0 | 30 | 30 | 21 | 21 | Adds an eligibility check for an opposing Monster Zone. |
| [monsterOnEitherSide](zones/monster_on_either_side.cpp) | 0x4558C0 | 30 | 30 | 21 | 21 | Applies the ordinary Monster Zone filter on either side. |
| [checkedMonsterZone](zones/checked_monster_zone.cpp) | 0x4579E0 | 30 | 30 | 21 | 21 | Adds an eligibility check for a Monster Zone on either side. |
| [monsterWithCardTypeChecks](zones/monster_with_card_type_checks.cpp) | 0x457A00 | 30 | 30 | 21 | 21 | Uses the Monster Zone mask with the card-type-dependent checks. |
| [restrictedFaceUpOpponent](zones/restricted_face_up_opponent.cpp) | 0x45D630 | 30 | 30 | 21 | 21 | Includes the face-up and additional position checks for an opposing monster. |
| [flaggedFaceUpOpponent](zones/flagged_face_up_opponent.cpp) | 0x45D650 | 30 | 30 | 21 | 21 | Requests a face-up opposing monster with field status bit 9 set. |
| [checkedFaceUpMonster](zones/checked_face_up_monster.cpp) | 0x4639B0 | 30 | 30 | 21 | 21 | Requests an extra eligibility check for a face-up monster on either side. |
| [opposingMonsterWithPositionCheck](zones/opposing_monster_with_position_check.cpp) | 0x463A10 | 30 | 30 | 21 | 21 | Adds the position check to the opposing Monster Zone filter. |
| [otherBackRowCard](zones/other_back_row_card.cpp) | 0x463A30 | 30 | 30 | 21 | 21 | Applies the source-instance restriction to the back row on either side. |
| [otherCardOnEitherSide](zones/other_card_on_either_side.cpp) | 0x463A50 | 30 | 30 | 21 | 21 | Checks a field position on either side with the source-instance restriction. |
| [checkedOtherBackRowCard](zones/checked_other_back_row_card.cpp) | 0x464310 | 30 | 30 | 21 | 21 | Combines the back-row eligibility and source-instance checks. |
| [checkedOpposingBackRow](zones/checked_opposing_back_row.cpp) | 0x4643A0 | 30 | 30 | 21 | 21 | Adds the eligibility check to the opposing back-row filter. |
| [standardFaceUpOpponent](zones/standard_face_up_opponent.cpp) | 0x46A100 | 30 | 30 | 21 | 21 | Checks a face-up opposing monster with the standard field mask. |
| [otherOwnBackRowWithTypeCheck](zones/other_own_back_row_with_type_check.cpp) | 0x46EEF0 | 30 | 30 | 21 | 21 | Requests the acting side’s back row with type and source-instance restrictions. |
| [checkedOtherFieldCard](zones/checked_other_field_card.cpp) | 0x46FE70 | 30 | 30 | 21 | 21 | Includes both field eligibility and source-instance checks on either side. |
| [checkedFaceUpOpponent](zones/checked_face_up_opponent.cpp) | 0x470420 | 30 | 30 | 21 | 21 | Checks a face-up opposing monster with the additional eligibility test. |
| [standardFlaggedFaceUpOpponent](zones/standard_flagged_face_up_opponent.cpp) | 0x470C80 | 30 | 30 | 21 | 21 | Adds the standard field check to the face-up opposing monster and status bit 9 tests. |
| [standardOwnMonster](zones/standard_own_monster.cpp) | 0x470D80 | 30 | 30 | 21 | 21 | Uses the standard Monster Zone mask for the acting side. |
| [otherOwnBackRowCard](zones/other_own_back_row_card.cpp) | 0x471320 | 30 | 30 | 21 | 21 | Checks the acting side’s back row with the source-instance restriction. |
| [faceDownOpposingField](zones/face_down_opposing_field.cpp) | 0x4735F0 | 30 | 30 | 21 | 21 | Requests a face-down card on the opposing field. |
| [relaxedOtherBackRowCard](zones/relaxed_other_back_row_card.cpp) | 0x475630 | 30 | 30 | 21 | 21 | Combines the relaxed back-row mask and the source-instance restriction. |
| [fieldCardWithInstanceCheck](zones/field_card_with_instance_check.cpp) | 0x475650 | 30 | 30 | 21 | 21 | Requests a position on either field with the source-instance check. |
| [relaxedFaceUpOpponent](zones/relaxed_face_up_opponent.cpp) | 0x47D170 | 30 | 30 | 21 | 21 | Uses the relaxed mask for a face-up opposing monster. |
| [standardCheckedFaceUpOpponent](zones/standard_checked_face_up_opponent.cpp) | 0x47D1B0 | 30 | 30 | 21 | 21 | Includes standard and additional checks for a face-up opposing monster. |
| [standardFieldOnEitherSide](zones/standard_field_on_either_side.cpp) | 0x47E4C0 | 30 | 30 | 21 | 21 | Uses the ordinary field mask on either side. |
| [fieldWithCombinedChecks](zones/field_with_combined_checks.cpp) | 0x47E4E0 | 30 | 30 | 21 | 21 | Applies the extra eligibility test and the paired checks on either field. |
| [fieldWithPairedChecks](zones/field_with_paired_checks.cpp) | 0x47FD60 | 30 | 30 | 21 | 22 | Requests the paired checks for a field position on either side. |
| [faceUpOwnMonster](zones/face_up_own_monster.cpp) | 0x4803C0 | 30 | 30 | 21 | 21 | Checks a face-up monster on the acting side. |
| [relaxedFaceUpMonster](zones/relaxed_face_up_monster.cpp) | 0x4803E0 | 30 | 30 | 21 | 21 | Uses the relaxed mask for a face-up monster on either side. |
| [opposingFieldWithExtraCheck](zones/opposing_field_with_extra_check.cpp) | 0x4956A0 | 30 | 30 | 21 | 21 | Requests the extra eligibility test for an opposing field position. |
| [opposingFieldWithSearchCheck](zones/opposing_field_with_search_check.cpp) | 0x495BF0 | 30 | 30 | 21 | 21 | Uses the opposing field mask with the search-mode-dependent check. |
| [ownMonsterWithOverlayCheck](zones/own_monster_with_overlay_check.cpp) | 0x49BE40 | 30 | 30 | 21 | 21 | Includes the overlay count check for a monster on the acting side. |
| [monsterWithOverlayCheck](zones/monster_with_overlay_check.cpp) | 0x49D0C0 | 30 | 30 | 21 | 21 | Includes the overlay count check for a monster on either side. |
| [otherFieldWithSearchCheck](zones/other_field_with_search_check.cpp) | 0x49F370 | 30 | 30 | 21 | 21 | Combines search-mode and source-instance checks on either field. |

## Selection searches

[Group declarations](search/search.hpp)

| Entry | Steam RVA | Steam | Object | COFF | Fixture | Behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- |
| [searchGraveyardMode12](search/search_graveyard_mode12.cpp) | 0x744710 | 103 | 80 | 3 | 3 | Scan the Graveyard with the row predicate and mode 12. |
| [searchBanishedMode68](search/search_banished_mode68.cpp) | 0x744780 | 103 | 80 | 3 | 3 | Scan banished cards with the row predicate and mode 68. |
| [searchOpposingGraveyard](search/search_opposing_graveyard.cpp) | 0x744860 | 103 | 80 | 3 | 3 | Scan the opposing Graveyard with the row predicate and mode 4097. |
| [searchExtraDeckModeTwo](search/search_extra_deck_mode_two.cpp) | 0x7449B0 | 103 | 80 | 3 | 3 | Scan the Extra Deck with the row predicate and mode two. |
| [checkHandSlotMode32](search/check_hand_slot_mode32.cpp) | 0x7452B0 | 98 | 70 | 3 | 3 | Check the supplied hand slot with the signed row parameter and mode 32. |
| [searchExtraDeckWithRule](search/search_extra_deck_with_rule.cpp) | 0x746930 | 98 | 70 | 0 | 0 | Apply the fixed Extra Deck predicate with mask bits 8 through 10 enabled. |
| [checkHandSlotModeFour](search/check_hand_slot_mode_four.cpp) | 0x74AD00 | 98 | 70 | 3 | 3 | Check the supplied hand slot with the signed row parameter and mode four. |
| [searchGraveyardByCard](search/search_graveyard_by_card.cpp) | 0x74E970 | 93 | 65 | 0 | 0 | Scan the Graveyard using the card rule and the full supplied key. |
| [searchBanishedMode64](search/search_banished_mode64.cpp) | 0x74E9D0 | 103 | 80 | 3 | 3 | Scan banished cards with the row predicate and mode 64. |
| [searchDeckByPermission](search/search_deck_by_permission.cpp) | 0x754A50 | 93 | 65 | 0 | 0 | Pass the full key and the permission predicate to the Deck scan. |
| [searchExtraDeckWithMaskedKey](search/search_extra_deck_with_masked_key.cpp) | 0x76B550 | 105 | 77 | 3 | 3 | Clear key bits 28 and 29 before the Extra Deck scan. |
| [searchExtraDeckByGroup](search/search_extra_deck_by_group.cpp) | 0x76D4D0 | 98 | 70 | 0 | 0 | Apply the group predicate with the full key and mask bits 8 and 11 enabled. |
| [searchOtherBanishedMode68](search/search_other_banished_mode68.cpp) | 0x7714B0 | 93 | 65 | 0 | 0 | Exclude the supplied instance key from a mode 68 banished card search. |
| [searchExtraDeckByProperty](search/search_extra_deck_by_property.cpp) | 0x7731A0 | 93 | 65 | 0 | 0 | Check Extra Deck candidates with the property predicate and mode 4098. |
| [searchOtherBanishedMode64](search/search_other_banished_mode64.cpp) | 0x778AF0 | 93 | 65 | 0 | 0 | Exclude the supplied instance key from a mode 64 banished card search. |
| [searchDeckByIdentity](search/search_deck_by_identity.cpp) | 0x78F100 | 93 | 65 | 0 | 0 | Apply the identity predicate to the Deck with the full supplied key. |
| [searchDeckByFlags](search/search_deck_by_flags.cpp) | 0x79A010 | 96 | 68 | 3 | 3 | Pass the unsigned 16-bit value to the Deck scan with the flag predicate. |
| [searchBanishedMode128](search/search_banished_mode128.cpp) | 0x7A1E00 | 103 | 80 | 3 | 3 | Scan banished cards with the row predicate and mode 128. |
| [searchBanishedMode132](search/search_banished_mode132.cpp) | 0x7D70A0 | 103 | 80 | 3 | 3 | Scan banished cards with the row predicate and mode 132. |
| [searchGraveyardByPair](search/search_graveyard_by_pair.cpp) | 0x7D8960 | 93 | 65 | 0 | 0 | Pass the full supplied key to a Graveyard scan with the pair predicate. |
