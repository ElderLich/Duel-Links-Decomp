#pragma once

#include "steam_callbacks.hpp"

namespace steam_filters
{
using steam_callbacks::Effect;
using steam_callbacks::SelectionRow;
using steam_callbacks::checkHandSlot;
using steam_callbacks::duelState;
using steam_callbacks::scanDeck;
using steam_callbacks::scanGraveyard;
using steam_callbacks::testField;

// These helpers and the entry names are inferred from the Steam callers.
extern "C"
{
int requestFieldDeparture(int, int, int, int, int, int, int) noexcept;
int visitPhasePile(unsigned, unsigned, int, int, int) noexcept;
int visitPhaseRecord(unsigned, unsigned, int, int, int) noexcept;
int visitPhaseBackRow(unsigned, unsigned, int, int, int) noexcept;
int sharedPileCandidate(int, int, int, int, const SelectionCard*, const int*) noexcept;
int handInstanceCandidate(int, int, int, int, const SelectionCard*, const int*) noexcept;
int handCardRuleCandidate(int, int, int, int, const SelectionCard*, const int*) noexcept;

int relaxedMonsterZone(const Effect* effect, int player, int position) noexcept;
int relaxedOpposingMonsterZone(const Effect* effect, int player, int position) noexcept;
int opposingBackRow(const Effect* effect, int player, int position) noexcept;
int opposingFaceUpMonster(const Effect* effect, int player, int position) noexcept;
int restrictedOpposingMonster(const Effect* effect, int player, int position) noexcept;
int otherFieldCard(const Effect* effect, int player, int position) noexcept;
int checkedFieldCard(const Effect* effect, int player, int position) noexcept;
int checkedOpposingFieldCard(const Effect* effect, int player, int position) noexcept;
int otherMonsterChoice(const Effect* effect, int player, int position) noexcept;
int checkedBackRow(const Effect* effect, int player, int position) noexcept;
int relaxedOpposingField(const Effect* effect, int player, int position) noexcept;
int relaxedOwnField(const Effect* effect, int player, int position) noexcept;

int requestFieldToGraveyard(int player, int cardID, int mode) noexcept;
int requestFieldBanish(int player, int cardID, int mode) noexcept;
int requestFieldToHand(int player, int cardID, int mode) noexcept;

int checkGraveyardForSide(unsigned player, unsigned cardID, int mode, int flags) noexcept;
int checkExtraDeckRecord(unsigned player, unsigned cardID, int mode, int flags) noexcept;

int requestFlaggedFieldToGraveyard(int player, int cardID, int mode) noexcept;

int checkBackRowWithoutReversal(unsigned player, unsigned cardID, int mode, int flags) noexcept;

int scanGraveyardWithoutPredicate(const SelectionRow* row, int player) noexcept;
int scanGraveyardWithPileRule(const SelectionRow* row, int player) noexcept;

int checkHandWithPileRule(const SelectionRow* row, unsigned player, int slot) noexcept;
int checkHandByInstance(const SelectionRow* row, unsigned player, int slot) noexcept;
int checkHandByCardRule(const SelectionRow* row, unsigned player, int slot) noexcept;

int scanDeckWithRowKey(const SelectionRow* row, int player, unsigned short value) noexcept;
int scanGraveyardWithRowKey(const SelectionRow* row, int player, unsigned short value) noexcept;
}
}
