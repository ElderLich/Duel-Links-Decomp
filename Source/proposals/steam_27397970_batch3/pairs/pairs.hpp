#pragma once

#include "steam_callbacks.hpp"

namespace steam_pairs
{
using steam_callbacks::CandidateTest;
using steam_callbacks::SelectionRow;
using steam_callbacks::checkHandSlot;
using steam_callbacks::scanDeck;
using steam_callbacks::scanGraveyard;

// Names refer to representative registered keys. A caller supplies the row.
// Each paired scan captures the fields used for that pair before dispatch.
extern "C"
{
int scanBanished(int, int, int, CandidateTest, int*, unsigned, int) noexcept;
int scanExtraDeck(int, int, int, CandidateTest, int*, unsigned, int) noexcept;

int filterVisitRow7461(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterVisitRow7642(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterBanishedRow11498(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterVisitRow12263(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterVisitRow13067(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterBanishedRow10602(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterBanishedRow19827(int, int, int, int, const SelectionCard*, const int*) noexcept;
int deckPermissionRule(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterVisitRow14066(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterVisitRow14195(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterGraveyardRow15243(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterVisitRow17167(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterDeckRow17825(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterVisitRow19203(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterVisitRow19745(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterVisitRow20537(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterVisitRow21185(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterVisitRow21346(int, int, int, int, const SelectionCard*, const int*) noexcept;
int filterVisitRow23149(int, int, int, int, const SelectionCard*, const int*) noexcept;

int visitBothGraveyardRow7461(const SelectionRow* row, int player, int) noexcept;
int visitDeckAndGraveyardRow7621(const SelectionRow* row, int player, int variant) noexcept;
int visitBothGraveyardRow7642(const SelectionRow* row, int player, int) noexcept;
int visitHandRow8594(const SelectionRow* row, unsigned player, int slot) noexcept;
int visitBothGraveyardRow8853(const SelectionRow* row, int player, unsigned value) noexcept;
int visitBothGraveyardRow9920(const SelectionRow* row, int player, int) noexcept;
int visitExtraDeckAndGraveyardRow11583(const SelectionRow* row, int player, int) noexcept;
int visitGraveyardAndBanishedRow11594(const SelectionRow* row, int player, int) noexcept;
int visitBothBanishedRow12074(const SelectionRow* row, int player, int) noexcept;
int visitBothBanishedRow12263(const SelectionRow* row, int player, int) noexcept;
int visitExtraDeckAndGraveyardRow12283(const SelectionRow* row, int player, int) noexcept;
int visitDeckAndExtraDeckAndGraveyardRow12914(const SelectionRow* row, int player, int) noexcept;
int visitDeckAndExtraDeckRow13006(const SelectionRow* row, int player, int) noexcept;
int visitGraveyardAndBanishedRow13067(const SelectionRow* row, int player, int) noexcept;
int visitExtraDeckAndGraveyardRow13109(const SelectionRow* row, int player, int) noexcept;
int visitDeckAndExtraDeckRow13476(const SelectionRow* row, int player, int) noexcept;
int visitBothGraveyardRow13650(const SelectionRow* row, int player, int) noexcept;
int visitBothGraveyardRow13811(const SelectionRow* row, int player, int) noexcept;
int visitBothGraveyardRow14066(const SelectionRow* row, int player, int) noexcept;
int visitGraveyardAndBanishedRow14195(const SelectionRow* row, int player, int) noexcept;
int visitGraveyardRow15073(const SelectionRow* row, int player, int) noexcept;
int visitBothGraveyardRow15244(const SelectionRow* row, int player, int) noexcept;
int visitGraveyardAndBanishedRow15971(const SelectionRow* row, int player, int) noexcept;
int visitGraveyardAndBanishedRow17167(const SelectionRow* row, int player, int) noexcept;
int visitBothGraveyardRow18187(const SelectionRow* row, int player, int) noexcept;
int visitBothBanishedRow17808(const SelectionRow* row, int player, int) noexcept;
int visitBothGraveyardRow18006(const SelectionRow* row, int player, int) noexcept;
int visitGraveyardAndBanishedRow18726(const SelectionRow* row, int player, int) noexcept;
int visitGraveyardAndBanishedRow18842(const SelectionRow* row, int player, int) noexcept;
int visitDeckAndGraveyardRow18843(const SelectionRow* row, int player, int) noexcept;
int visitDeckAndGraveyardRow19024(const SelectionRow* row, int player, int) noexcept;
int visitBothBanishedRow19178(const SelectionRow* row, int player, int) noexcept;
int visitGraveyardAndBanishedRow19203(const SelectionRow* row, int player, int) noexcept;
int visitGraveyardAndBanishedRow19367(const SelectionRow* row, int player, unsigned short value) noexcept;
int visitGraveyardAndBanishedRow19745(const SelectionRow* row, int player, int) noexcept;
int visitGraveyardAndBanishedRow20062(const SelectionRow* row, int player, int) noexcept;
int visitBothGraveyardRow20222(const SelectionRow* row, int player, int) noexcept;
int visitBothGraveyardRow20423(const SelectionRow* row, int player, int) noexcept;
int visitGraveyardAndBanishedRow20537(const SelectionRow* row, int player, int) noexcept;
int visitGraveyardAndBanishedRow21185(const SelectionRow* row, int player, int) noexcept;
int visitGraveyardAndBanishedRow21346(const SelectionRow* row, int player, int) noexcept;
int visitGraveyardAndBanishedRow21437(const SelectionRow* row, int player, int) noexcept;
int visitDeckAndGraveyardRow22241(const SelectionRow* row, int player, unsigned short value) noexcept;
int visitDeckAndGraveyardRow23149(const SelectionRow* row, int player, int) noexcept;
int visitDeckAndGraveyardRow23675(const SelectionRow* row, int player, unsigned char value) noexcept;
}
}
