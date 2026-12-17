#pragma once

#include "steam_callbacks.hpp"

namespace steam_moves
{
using steam_callbacks::Effect;
using steam_callbacks::duelState;
using steam_callbacks::sideFlag;
using steam_callbacks::countOpenZones;

// A negative position disables the exclusion. Otherwise each part is one byte.
inline int excludedSlot(int player, int position) noexcept
{
    if (position < 0)
        return -1;
    return (player & 255) | ((position & 255) << 8);
}

extern "C"
{
int requestFieldDeparture(int, int, int, int, int, int, int) noexcept;
int requestLinkedDeparture(int, int, int, int, int, int, int) noexcept;
int queryFieldCard(int, int, unsigned, int, int, int, unsigned, int) noexcept;

int variantFlaggedFieldToGraveyard(int player, int cardID, int mode) noexcept;
int variantFieldToGraveyard(int player, int cardID, int mode) noexcept;
int variantFieldBanish(int player, int cardID, int mode) noexcept;
int variantFieldToHand(int player, int cardID, int mode) noexcept;
int variantFieldToZone15(int player, int cardID, int mode) noexcept;
int variantFieldToZone14(int player, int cardID, int mode) noexcept;
int flaggedFieldToGraveyardWhenNormal(int player, int cardID, int mode) noexcept;
int fieldToGraveyardWhenReversed(int player, int cardID, int mode) noexcept;
int fieldBanishWhenNormal(int player, int cardID, int mode) noexcept;
int fieldToHandWhenReversed(int player, int cardID, int mode) noexcept;
int requestFieldToZone15(int player, int cardID, int mode) noexcept;
int fieldToZone15WhenReversed(int player, int cardID, int mode) noexcept;
int requestFieldToZone14(int player, int cardID, int mode) noexcept;
int variantWholeFieldToGraveyard(int player, int cardID, int mode) noexcept;
int variantFlaggedBackRowToGraveyard(int player, int cardID, int mode) noexcept;
int variantBackRowToGraveyard(int player, int cardID, int mode) noexcept;
int variantBackRowBanish(int player, int cardID, int mode) noexcept;
int flaggedBackRowToGraveyard(int player, int cardID, int mode) noexcept;
int requestBackRowToGraveyard(int player, int cardID, int mode) noexcept;
int backRowToGraveyardWhenReversed(int player, int cardID, int mode) noexcept;
int requestBackRowToHand(int player, int cardID, int mode) noexcept;
int variantFieldWithFlag1024(int player, int cardID, int mode) noexcept;
int variantFieldWithHighFlag(int player, int cardID, int mode) noexcept;
int requestFieldWithHighFlag(int player, int cardID, int mode) noexcept;
int fieldWithFlag1024WhenNormal(int player, int cardID, int mode) noexcept;
int variantFlaggedLinkToGraveyard(int player, int cardID, int mode) noexcept;
int variantLinkToGraveyard(int player, int cardID, int mode) noexcept;
int variantLinkBanish(int player, int cardID, int mode) noexcept;
int flaggedLinkToGraveyard(int player, int cardID, int mode) noexcept;
int flaggedLinkToGraveyardWhenNormal(int player, int cardID, int mode) noexcept;
int requestLinkToGraveyard(int player, int cardID, int mode) noexcept;
int requestLinkBanish(int player, int cardID, int mode) noexcept;
int requestLinkToHand(int player, int cardID, int mode) noexcept;
int linkToHandWhenNormal(int player, int cardID, int mode) noexcept;
int requestLinkToZone15(int player, int cardID, int mode) noexcept;
int variantRangeElevenLinkToGraveyard(int player, int cardID, int mode) noexcept;
int variantLinkWithHighFlag(int player, int cardID, int mode) noexcept;
int countFieldCard(int player, int cardID) noexcept;
int countFieldCardExceptPosition(int player, int cardID, int position) noexcept;
int countFieldCardBothSides(int cardID) noexcept;
int countFieldCardByRule(int player, int cardID, int rule, int parameter) noexcept;
int countFieldCardByRuleExceptPosition(int player, int cardID, int position, int rule, int parameter) noexcept;
int countBothSidesByRule(int cardID, int rule, int parameter) noexcept;
int countFieldCardFromZone(int player, int cardID, int reference, int zone) noexcept;
int countFieldCardFromZoneExceptPosition(int player, int cardID, int reference, int zone, int position) noexcept;
int countBothSidesFromZone(int cardID, int reference, int zone) noexcept;
int countFieldCardFromZoneByRule(int player, int cardID, int reference, int zone, int rule, int parameter) noexcept;
int countBothSidesFromZoneByRule(int cardID, int reference, int zone, int rule, int parameter) noexcept;
int countFieldCardWithRule5(int player, int cardID, int parameter) noexcept;
int countFieldCardWithRule7(int player, int cardID, int parameter) noexcept;
int countFieldCardByToggle(int player, int cardID, int toggle) noexcept;
int countFieldCardWithRule3(int player, int cardID, int parameter) noexcept;
int countFieldCardWithRule19(int player, int cardID) noexcept;
int findFieldCardPosition(int player, int cardID) noexcept;
int findFieldCardExceptPosition(int player, int cardID, int position) noexcept;
int findFieldCardWithRule26(int player, int cardID, int position) noexcept;
int fieldOrHandMaskFor4957(int, int position) noexcept;
int handMaskFor4957(int, int position) noexcept;
int opponentLacksCard11179(int player) noexcept;
int countFieldCardWithValidLowWord(int player, int cardID) noexcept;
int relativeOpponentLacksCard11179(const Effect* effect) noexcept;
int sourcePlayerLacksCard7088(const Effect* effect) noexcept;
int sourcePlayerHasCard4095(const Effect* effect) noexcept;
int filteredMonsterZoneMask(int player, int parameter) noexcept;
int countFilteredMonsterZones(int player) noexcept;
int countMonsterZoneSpace(int player) noexcept;
int countMonsterZonesWithParameter(int player, int parameter) noexcept;
int countMonsterZonesInMask(int source, int player, unsigned mask) noexcept;
int monsterZoneMaskModeOne(int player) noexcept;
int unrestrictedMonsterZoneMaskModeOne(int player) noexcept;
int monsterZoneMaskByToggle(int player, int toggle, int parameter) noexcept;
int countMonsterZonesModeOne(int player) noexcept;
int countMonsterZonesBySelector(int player, int selector, int parameter) noexcept;
int monsterZoneMaskModeTwo(int player, int parameter) noexcept;
int openBackRowMask(int player) noexcept;
int filteredBackRowMask(int player, int flags) noexcept;
int backRowMaskWithParameter(int player, int parameter, int flags) noexcept;
int zoneMaskFromEleven(int player) noexcept;
}
}
