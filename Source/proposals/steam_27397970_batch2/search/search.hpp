#pragma once

#include "steam_callbacks.hpp"

namespace steam_state
{
extern "C" int differentSelectionKey(int, int, int, int, const SelectionCard*, const int*) noexcept;
}

namespace steam_search
{
using steam_callbacks::CandidateTest;
using steam_callbacks::SelectionRow;
using steam_callbacks::checkHandSlot;
using steam_callbacks::scanDeck;
using steam_callbacks::scanGraveyard;
using steam_state::differentSelectionKey;

extern "C"
{
// These wrappers forward the predicate address to the external scanner.
int scanBanished(int, int, int, CandidateTest, int*, unsigned, int) noexcept;
int scanExtraDeck(int, int, int, CandidateTest, int*, unsigned, int) noexcept;

int extraDeckRule(int, int, int, int, const SelectionCard*, const int*) noexcept;
int graveyardCardRule(int, int, int, int, const SelectionCard*, const int*) noexcept;
int deckPermissionRule(int, int, int, int, const SelectionCard*, const int*) noexcept;
int extraDeckMaskedRule(int, int, int, int, const SelectionCard*, const int*) noexcept;
int extraDeckGroupRule(int, int, int, int, const SelectionCard*, const int*) noexcept;
int extraDeckPropertyRule(int, int, int, int, const SelectionCard*, const int*) noexcept;
int deckIdentityRule(int, int, int, int, const SelectionCard*, const int*) noexcept;
int deckFlagRule(int, int, int, int, const SelectionCard*, const int*) noexcept;
int graveyardPairRule(int, int, int, int, const SelectionCard*, const int*) noexcept;

int searchGraveyardMode12(const SelectionRow*, int, unsigned short) noexcept;
int searchBanishedMode68(const SelectionRow*, int, unsigned short) noexcept;
int searchOpposingGraveyard(const SelectionRow*, int, unsigned short) noexcept;
int searchExtraDeckModeTwo(const SelectionRow*, int, unsigned short) noexcept;
int checkHandSlotMode32(const SelectionRow*, unsigned, int) noexcept;
int searchExtraDeckWithRule(const SelectionRow*, int, int) noexcept;
int checkHandSlotModeFour(const SelectionRow*, unsigned, int) noexcept;
int searchGraveyardByCard(const SelectionRow*, int, int) noexcept;
int searchBanishedMode64(const SelectionRow*, int, unsigned short) noexcept;
int searchDeckByPermission(const SelectionRow*, int, int) noexcept;
int searchExtraDeckWithMaskedKey(const SelectionRow*, int, int) noexcept;
int searchExtraDeckByGroup(const SelectionRow*, int, int) noexcept;
int searchOtherBanishedMode68(const SelectionRow*, int, int) noexcept;
int searchExtraDeckByProperty(const SelectionRow*, int, int) noexcept;
int searchOtherBanishedMode64(const SelectionRow*, int, int) noexcept;
int searchDeckByIdentity(const SelectionRow*, int, int) noexcept;
int searchDeckByFlags(const SelectionRow*, int, unsigned short) noexcept;
int searchBanishedMode128(const SelectionRow*, int, unsigned short) noexcept;
int searchBanishedMode132(const SelectionRow*, int, unsigned short) noexcept;
int searchGraveyardByPair(const SelectionRow*, int, int) noexcept;
}
}
