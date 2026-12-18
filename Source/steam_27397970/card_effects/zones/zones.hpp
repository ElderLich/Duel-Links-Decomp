#pragma once

#include "steam_callbacks.hpp"

namespace steam_zones
{
using steam_callbacks::Effect;
using steam_callbacks::testField;

// These inferred names describe the ordinary filter path. The shared helper
// also supports mask collection and reversal of the acting side.
extern "C"
{
int checkedOpposingMonster(const Effect*, int, int) noexcept;
int monsterOnEitherSide(const Effect*, int, int) noexcept;
int checkedMonsterZone(const Effect*, int, int) noexcept;
int monsterWithCardTypeChecks(const Effect*, int, int) noexcept;
int restrictedFaceUpOpponent(const Effect*, int, int) noexcept;
int flaggedFaceUpOpponent(const Effect*, int, int) noexcept;
int checkedFaceUpMonster(const Effect*, int, int) noexcept;
int opposingMonsterWithPositionCheck(const Effect*, int, int) noexcept;
int otherBackRowCard(const Effect*, int, int) noexcept;
int otherCardOnEitherSide(const Effect*, int, int) noexcept;
int checkedOtherBackRowCard(const Effect*, int, int) noexcept;
int checkedOpposingBackRow(const Effect*, int, int) noexcept;
int standardFaceUpOpponent(const Effect*, int, int) noexcept;
int otherOwnBackRowWithTypeCheck(const Effect*, int, int) noexcept;
int checkedOtherFieldCard(const Effect*, int, int) noexcept;
int checkedFaceUpOpponent(const Effect*, int, int) noexcept;
int standardFlaggedFaceUpOpponent(const Effect*, int, int) noexcept;
int standardOwnMonster(const Effect*, int, int) noexcept;
int otherOwnBackRowCard(const Effect*, int, int) noexcept;
int faceDownOpposingField(const Effect*, int, int) noexcept;
int relaxedOtherBackRowCard(const Effect*, int, int) noexcept;
int fieldCardWithInstanceCheck(const Effect*, int, int) noexcept;
int relaxedFaceUpOpponent(const Effect*, int, int) noexcept;
int standardCheckedFaceUpOpponent(const Effect*, int, int) noexcept;
int standardFieldOnEitherSide(const Effect*, int, int) noexcept;
int fieldWithCombinedChecks(const Effect*, int, int) noexcept;
int fieldWithPairedChecks(const Effect*, int, int) noexcept;
int faceUpOwnMonster(const Effect*, int, int) noexcept;
int relaxedFaceUpMonster(const Effect*, int, int) noexcept;
int opposingFieldWithExtraCheck(const Effect*, int, int) noexcept;
int opposingFieldWithSearchCheck(const Effect*, int, int) noexcept;
int ownMonsterWithOverlayCheck(const Effect*, int, int) noexcept;
int monsterWithOverlayCheck(const Effect*, int, int) noexcept;
int otherFieldWithSearchCheck(const Effect*, int, int) noexcept;
}
}
