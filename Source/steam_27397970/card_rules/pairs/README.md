# Paired selection paths

[Declarations](pairs.hpp) · [Comparison method and limits](../README.md) · [Fixture](../../../../Tests/steam_batch/pairs.cpp)

| Proposed entry | Steam RVA | Steam | Object | COFF | Fixture | Difference | Behavior |
| --- | --- | ---: | ---: | ---: | ---: | --- | --- |
| [visitBothGraveyardRow7461](visit_both_graveyard_row7461.cpp) | 0x757AB0 | 133 | 133 | 27 | 27 | references | Reuse each Graveyard row within its pair. |
| [visitDeckAndGraveyardRow7621](visit_deck_and_graveyard_row7621.cpp) | 0x758AE0 | 116 | 116 | 56 | 56 | references | Use the supplied variant for both Deck and Graveyard scans. |
| [visitBothGraveyardRow7642](visit_both_graveyard_row7642.cpp) | 0x758C30 | 133 | 133 | 27 | 27 | references | Reuse each Graveyard row within its pair. |
| [visitHandRow8594](visit_hand_row8594.cpp) | 0x75EB20 | 134 | 134 | 64 | 64 | references | Check the same hand slot with two variant and mask combinations. |
| [visitBothGraveyardRow8853](visit_both_graveyard_row8853.cpp) | 0x760520 | 131 | 131 | 70 | 70 | references | Reuse each Graveyard row within its pair. |
| [visitBothGraveyardRow9920](visit_both_graveyard_row9920.cpp) | 0x765210 | 125 | 125 | 64 | 64 | references | Reuse each Graveyard row within its pair. |
| [visitExtraDeckAndGraveyardRow11583](visit_extra_deck_and_graveyard_row11583.cpp) | 0x772300 | 110 | 110 | 53 | 54 | references | Visit Extra Deck then Graveyard and reload the row between scans. |
| [visitGraveyardAndBanishedRow11594](visit_graveyard_and_banished_row11594.cpp) | 0x772980 | 118 | 118 | 16 | 16 | references | Visit Graveyard then banished cards and reload the row between scans. |
| [visitBothBanishedRow12074](visit_both_banished_row12074.cpp) | 0x777640 | 125 | 125 | 64 | 64 | references | Reuse each banished cards row within its pair. |
| [visitBothBanishedRow12263](visit_both_banished_row12263.cpp) | 0x778D90 | 133 | 133 | 27 | 27 | references | Reuse each banished cards row within its pair. |
| [visitExtraDeckAndGraveyardRow12283](visit_extra_deck_and_graveyard_row12283.cpp) | 0x77A070 | 114 | 114 | 57 | 57 | references | Visit Extra Deck then Graveyard and reload the row between scans. |
| [visitDeckAndExtraDeckAndGraveyardRow12914](visit_deck_and_extra_deck_and_graveyard_row12914.cpp) | 0x77E1A0 | 156 | 156 | 53 | 53 | references | Visit Deck then Extra Deck then Graveyard and reload the row between scans. |
| [visitDeckAndExtraDeckRow13006](visit_deck_and_extra_deck_row13006.cpp) | 0x77EA90 | 114 | 114 | 53 | 53 | references | Visit Deck then Extra Deck and reload the row between scans. |
| [visitGraveyardAndBanishedRow13067](visit_graveyard_and_banished_row13067.cpp) | 0x77EC00 | 227 | 227 | 31 | 32 | references | Visit both Graveyard modes, reload the row, then visit both banished modes. |
| [visitExtraDeckAndGraveyardRow13109](visit_extra_deck_and_graveyard_row13109.cpp) | 0x77F1E0 | 122 | 122 | 16 | 16 | references | Visit Extra Deck then Graveyard and reload the row between scans. |
| [visitDeckAndExtraDeckRow13476](visit_deck_and_extra_deck_row13476.cpp) | 0x783C10 | 106 | 106 | 52 | 52 | references | Visit Deck then Extra Deck and reload the row between scans. |
| [visitBothGraveyardRow13650](visit_both_graveyard_row13650.cpp) | 0x786000 | 133 | 133 | 27 | 27 | references | Reuse each Graveyard row within its pair. |
| [visitBothGraveyardRow13811](visit_both_graveyard_row13811.cpp) | 0x787EE0 | 133 | 133 | 27 | 27 | references | Reuse each Graveyard row within its pair. |
| [visitBothGraveyardRow14066](visit_both_graveyard_row14066.cpp) | 0x789900 | 133 | 133 | 27 | 27 | references | Reuse each Graveyard row within its pair. |
| [visitGraveyardAndBanishedRow14195](visit_graveyard_and_banished_row14195.cpp) | 0x78AF70 | 118 | 118 | 16 | 16 | references | Visit Graveyard then banished cards and reload the row between scans. |
| [visitGraveyardRow15073](visit_graveyard_row15073.cpp) | 0x796B00 | 115 | 115 | 58 | 58 | references | Scan the Graveyard twice, extending only the first mask. |
| [visitBothGraveyardRow15244](visit_both_graveyard_row15244.cpp) | 0x798330 | 133 | 133 | 27 | 27 | references | Reuse each Graveyard row within its pair. |
| [visitGraveyardAndBanishedRow15971](visit_graveyard_and_banished_row15971.cpp) | 0x79F4E0 | 110 | 110 | 53 | 53 | references | Visit Graveyard then banished cards and reload the row between scans. |
| [visitGraveyardAndBanishedRow17167](visit_graveyard_and_banished_row17167.cpp) | 0x7ACB80 | 224 | 224 | 31 | 31 | references | Visit both Graveyard modes, reload the row, then visit both banished modes. |
| [visitBothGraveyardRow18187](visit_both_graveyard_row18187.cpp) | 0x7ACC60 | 133 | 133 | 27 | 27 | references | Reuse each Graveyard row within its pair. |
| [visitBothBanishedRow17808](visit_both_banished_row17808.cpp) | 0x7B2630 | 133 | 133 | 27 | 27 | references | Reuse each banished cards row within its pair. |
| [visitBothGraveyardRow18006](visit_both_graveyard_row18006.cpp) | 0x7B3780 | 133 | 133 | 27 | 27 | references | Reuse each Graveyard row within its pair. |
| [visitGraveyardAndBanishedRow18726](visit_graveyard_and_banished_row18726.cpp) | 0x7B9C50 | 211 | 211 | 72 | 72 | references | Visit both Graveyard modes, reload the row, then visit both banished modes. |
| [visitGraveyardAndBanishedRow18842](visit_graveyard_and_banished_row18842.cpp) | 0x7BB690 | 227 | 227 | 31 | 32 | references | Visit both Graveyard modes, reload the row, then visit both banished modes. |
| [visitDeckAndGraveyardRow18843](visit_deck_and_graveyard_row18843.cpp) | 0x7BB780 | 118 | 118 | 16 | 16 | references | Visit Deck then Graveyard and reload the row between scans. |
| [visitDeckAndGraveyardRow19024](visit_deck_and_graveyard_row19024.cpp) | 0x7BD310 | 110 | 110 | 53 | 53 | references | Visit Deck then Graveyard and reload the row between scans. |
| [visitBothBanishedRow19178](visit_both_banished_row19178.cpp) | 0x7BE8F0 | 133 | 133 | 27 | 27 | references | Reuse each banished cards row within its pair. |
| [visitGraveyardAndBanishedRow19203](visit_graveyard_and_banished_row19203.cpp) | 0x7BF150 | 118 | 118 | 16 | 16 | references | Visit Graveyard then banished cards and reload the row between scans. |
| [visitGraveyardAndBanishedRow19367](visit_graveyard_and_banished_row19367.cpp) | 0x7C0AE0 | 258 | 258 | 36 | 36 | references | Visit both Graveyard modes, reload the row, then visit both banished modes. |
| [visitGraveyardAndBanishedRow19745](visit_graveyard_and_banished_row19745.cpp) | 0x7C3920 | 224 | 224 | 31 | 31 | references | Visit both Graveyard modes, reload the row, then visit both banished modes. |
| [visitGraveyardAndBanishedRow20062](visit_graveyard_and_banished_row20062.cpp) | 0x7C6AB0 | 211 | 211 | 72 | 72 | references | Visit both Graveyard modes, reload the row, then visit both banished modes. |
| [visitBothGraveyardRow20222](visit_both_graveyard_row20222.cpp) | 0x7C8280 | 125 | 125 | 64 | 64 | references | Reuse each Graveyard row within its pair. |
| [visitBothGraveyardRow20423](visit_both_graveyard_row20423.cpp) | 0x7C9460 | 133 | 133 | 27 | 27 | references | Reuse each Graveyard row within its pair. |
| [visitGraveyardAndBanishedRow20537](visit_graveyard_and_banished_row20537.cpp) | 0x7CA5C0 | 227 | 227 | 31 | 31 | references | Visit both Graveyard modes, reload the row, then visit both banished modes. |
| [visitGraveyardAndBanishedRow21185](visit_graveyard_and_banished_row21185.cpp) | 0x7CD580 | 118 | 118 | 16 | 16 | references | Visit Graveyard then banished cards and reload the row between scans. |
| [visitGraveyardAndBanishedRow21346](visit_graveyard_and_banished_row21346.cpp) | 0x7CDB40 | 118 | 118 | 16 | 16 | references | Visit Graveyard then banished cards and reload the row between scans. |
| [visitGraveyardAndBanishedRow21437](visit_graveyard_and_banished_row21437.cpp) | 0x7CE6E0 | 110 | 110 | 53 | 53 | references | Visit Graveyard then banished cards and reload the row between scans. |
| [visitDeckAndGraveyardRow22241](visit_deck_and_graveyard_row22241.cpp) | 0x7D2890 | 113 | 113 | 56 | 56 | references | Pack the Deck mode, then scan the Graveyard using refreshed fields. |
| [visitDeckAndGraveyardRow23149](visit_deck_and_graveyard_row23149.cpp) | 0x7D5A10 | 118 | 118 | 16 | 16 | references | Visit Deck then Graveyard and reload the row between scans. |
| [visitDeckAndGraveyardRow23675](visit_deck_and_graveyard_row23675.cpp) | 0x7D7110 | 116 | 116 | 59 | 59 | references | Pack the Deck mode, then scan the Graveyard using refreshed fields. |
