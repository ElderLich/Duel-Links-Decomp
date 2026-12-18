# Steam 27397970 callback proposals

Each link opens one complete C++ implementation. The [shared header](steam_callbacks.hpp) declares the callbacks, the external helpers and the observed portions of native structures. Its three inline accessors read fields used by these routines. The file split is for review. Original translation units are unknown.

**All 31 names are inferred from behavior.** For example, [hasSpellTrapSpace](has_spell_trap_space.cpp) requires two available slots for card IDs 20242, 20424, 21178, 22998 and 23016. Other IDs require one. The name describes that check. No original symbol spelling was recovered.

## Reading the comparison

Steam x64 build 27397970 has SHA-256 `08a49181719b3596b819a22644338b0fcb364ad940ea9d8a2aaaff84b040ee1a`. The 31 complete target ranges total 1,857 bytes. **None is enrolled.**

Steam and object sizes are in bytes. COFF and fixture columns give the first differing byte offset from the function start, in decimal. The normal and strict MSVC builds produced the same results. The comparisons include every reference. The linked comparison starts at the function pointer in the isolated test DLL and uses the object section length. This method does not prove a linked boundary or the addresses of the original dependencies.

| Inferred name and file | Steam RVA | Steam size | Object size | COFF | Fixture | Observed behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- |
| [isOtherPlayersTurn](is_other_players_turn.cpp) | 0x6CB010 | 23 | 23 | 9 | 9 | Compare the recorded player with the turn player. |
| [fieldChoiceCode](field_choice_code.cpp) | 0x6CAF40 | 75 | 75 | 12 | 12 | Look up a field test and return 2 only when its scan succeeds. |
| [hasRequiredDeckCards](has_required_deck_cards.cpp) | 0x734150 | 91 | 91 | 19 | 19 | Require a nonzero threshold, enough cards on the chosen side and permission. |
| [searchGraveyardByRule](search_graveyard_by_rule.cpp) | 0x7520E0 | 93 | 65 | 0 | 0 | Run the Graveyard scan with the supplied parameter and a fixed predicate. |
| [hasEligibleHandCards](has_eligible_hand_cards.cpp) | 0x6BA750 | 142 | 141 | 10 | 11 | Check the bypass, the conditional waiver and the eligible hand count. |
| [resolveForRecordedPlayer](resolve_for_recorded_player.cpp) | 0x42AD10 | 9 | 9 | 5 | 5 | Pass the recorded player directly to the resolver. |
| [chooseWithMode348](choose_with_mode348.cpp) | 0x3B6740 | 11 | 11 | 7 | 7 | Forward both inputs with choice mode 348. |
| [resolveWithModeOne](resolve_with_mode_one.cpp) | 0x433590 | 11 | 11 | 7 | 7 | Forward both inputs with resolution mode 1. |
| [destroySelectedPosition](destroy_selected_position.cpp) | 0x3DAED0 | 16 | 16 | 5 | 5 | Request destruction, then return 0 regardless of the helper result. |
| [paymentChoiceCode](payment_choice_code.cpp) | 0x6C2250 | 21 | 21 | 5 | 5 | Convert a successful payment check to 2. |
| [matchesOpposingSpellZone](matches_opposing_spell_zone.cpp) | 0x45D560 | 30 | 30 | 21 | 21 | Pass the opposing Spell, Trap or Field Zone filter to the shared test. |
| [admitsWithException](admits_with_exception.cpp) | 0xDB55A0 | 72 | 67 | 17 | 17 | Short-circuit the card condition when the exception applies. |
| [checkFixedHandSelection](check_fixed_hand_selection.cpp) | 0x7448D0 | 98 | 70 | 3 | 3 | Keep a signed parameter of −1 intact in mode 2. |
| [hasAvailableSelection](has_available_selection.cpp) | 0x6BEEA0 | 108 | 106 | 27 | 27 | Save the side inputs early and read the card ID after choosing a variant. |
| [checkSecondAdmissionRow](check_second_admission_row.cpp) | 0x6CD0E0 | 121 | 122 | 30 | 30 | Find row 1, stop at either failed check and forward the third result. |
| [checkStoredHandSelection](check_stored_hand_selection.cpp) | 0x744F30 | 142 | 107 | 3 | 3 | Replace −1 with the active choice or zero in mode 0. |
| [hasSpellTrapSpace](has_spell_trap_space.cpp) | 0x738470 | 167 | 139 | 9 | 9 | Require one available slot, or two for five specific card IDs. |
| [runDefaultChoice](run_default_choice.cpp) | 0x3B66C0 | 8 | 8 | 4 | 4 | Call the choice helper in mode 0. |
| [runDefaultPayment](run_default_payment.cpp) | 0x4F9990 | 8 | 8 | 4 | 4 | Call the payment helper in mode 0. |
| [checkPhaseForSide](check_phase_for_side.cpp) | 0x7F3020 | 18 | 18 | 3 | 3 | Combine the full side values with XOR before checking the phase. |
| [excludeMatchingLevel](exclude_matching_level.cpp) | 0x742D80 | 28 | 28 | 5 | 5 | Reject a candidate whose Level equals the supplied key. |
| [opposingMonsterZone](opposing_monster_zone.cpp) | 0x455900 | 30 | 30 | 21 | 21 | Apply the opposing Monster Zone filter. |
| [ownMonsterZone](own_monster_zone.cpp) | 0x470C60 | 30 | 30 | 21 | 21 | Apply the own Monster Zone filter. |
| [opposingField](opposing_field.cpp) | 0x470CF0 | 30 | 30 | 21 | 21 | Apply the opposing field filter. |
| [requestHandPayment](request_hand_payment.cpp) | 0x4F4C80 | 55 | 55 | 10 | 10 | Request a discard only for a positive count after the bypass check. |
| [excludeSourceInstance](exclude_source_instance.cpp) | 0x741EB0 | 56 | 58 | 3 | 3 | Decode the candidate instance and compare it with the active source. |
| [requireBothFields](require_both_fields.cpp) | 0x7015B0 | 62 | 60 | 21 | 21 | Check the opposite field first and return 2 only if both tests pass. |
| [checkSourceFlags](check_source_flags.cpp) | 0x6CBC10 | 90 | 78 | 7 | 7 | Check card identity and two field position bits. |
| [searchGraveyard](search_graveyard.cpp) | 0x7447F0 | 103 | 80 | 3 | 3 | Substitute the supplied value for −1 and scan the Graveyard. |
| [searchDeck](search_deck.cpp) | 0x744940 | 103 | 80 | 3 | 3 | Substitute the supplied value for −1 and scan the Deck. |
| [admissionCode](admission_code.cpp) | 0x585F00 | 6 | 6 | equal | equal | Return 2 without reading either input. |

Seventeen routines differ only within reference fields. Thirteen also differ in length. The six bytes of `admissionCode` agree in isolation, but the original entry lacks the export or unwind start required by the verifier. Changing its result to 1 fails both the test and the byte check at offset 1. No differences were masked or patched.

## Tests and open questions

Run `python -B Tests/steam_callbacks/run.py` from the repository root with Windows x64 Python and the pinned local MSVC profile. The [four test groups](../../../Tests/steam_callbacks) link test doubles for unresolved dependencies. Each group runs twice. They check the proposed logic, including call order, side selection and return values. They cannot establish a full card effect or legal activation.

- Layouts describe prefixes and fields reached on the examined paths. The two state pointers must reference valid storage. The active effect can be absent. `checkSourceFlags` expects a position in 0–12. The native path has no independent bounds check.
- `excludeMatchingLevel` requires a valid key. Once a second admission row is found, the callbacks reached on it must be callable. Original types, exception contracts, lifetimes and cookie handling remain open.
- Preserve all three chained unwind spans of `hasEligibleHandCards` together, totaling 142 bytes. Ten entries lack unwind records. Independently establish their starts before seeking approval.
- Steam reads the card ID after selecting the variant in `hasAvailableSelection`. Steam also tests for a positive discard count in `requestHandPayment`. The corresponding CN paths differ. These proposals follow Steam.
