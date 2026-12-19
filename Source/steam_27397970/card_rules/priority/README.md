# Field tests, choice stages and payment checks

[Declarations](priority.hpp) · [Comparison method and limits](../README.md) · [Fixture](../../../../Tests/steam_batch/priority.cpp)

| Proposed entry | Steam RVA | Steam | Object | COFF | Fixture | Difference | Behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- | --- |
| [collectFieldChoices](collect_field_choices.cpp) | 0x3C83A0 | 200 | 200 | 30 | 30 | other | Record eligible positions in turn-player order, including both fields when no filter exists. |
| [dispatchChoiceStages](dispatch_choice_stages.cpp) | 0x3C85E0 | 235 | 235 | 27 | 27 | references | Look up the two choice stages and advance or clear them on successful replies. |
| [matchesFirstFieldRow](matches_first_field_row.cpp) | 0x4B8F40 | 113 | 113 | 29 | 29 | references | When lookup supplies a field row, pass its two masks and parameters to the evaluator. A registration alone does not establish a successful lookup. |
| [checkSelectionAfterLifeCost](check_selection_after_life_cost.cpp) | 0x6C3610 | 247 | 247 | 39 | 39 | references | Reject an unaffordable nonzero cost. Test selection using a temporary life total and restore the original amount. A flag can waive the cost. |
| [meetsDeckSelectionCount](meets_deck_selection_count.cpp) | 0x6C3710 | 230 | 216 | 2 | 2 | other | Check permission and require the active row to meet its selection threshold. The default is one. |
| [selectionCodeWithBypass](selection_code_with_bypass.cpp) | 0xDD31C0 | 203 | 203 | 17 | 17 | references | Delegate to ordinary selection unless payment is bypassed. The bypass switch returns 2 by default. |
