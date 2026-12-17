#pragma once

#include "steam_callbacks.hpp"

namespace steam_state
{
using steam_callbacks::Effect;
using steam_callbacks::EffectInput;
using steam_callbacks::PlayerState;
using steam_callbacks::InstanceRecord;
using steam_callbacks::cardLevel;
using steam_callbacks::hasAdmissionException;
using steam_callbacks::scanField;
using steam_callbacks::searchMode;
using steam_callbacks::sideFlag;

// A view of the same players and instances with additional observed state
// in the spans left unnamed by the earlier callbacks.
struct DuelStatus
{
    PlayerState players[2];
    unsigned flags;
    unsigned char beforeInstances[48];
    InstanceRecord instances[512];
    unsigned char beforeTurn[4124];
    unsigned turnPlayer;
    unsigned char beforeNumber[8];
    unsigned turnNumber;
    unsigned char beforePhase[4];
    unsigned phase;
    unsigned step;
};

struct BattleStatus
{
    signed char player;
};

static_assert(__builtin_offsetof(DuelStatus, flags) == 10152);
static_assert(__builtin_offsetof(DuelStatus, instances) == __builtin_offsetof(steam_callbacks::DuelState, instances));
static_assert(__builtin_offsetof(DuelStatus, turnPlayer) == __builtin_offsetof(steam_callbacks::DuelState, turnPlayer));
static_assert(__builtin_offsetof(DuelStatus, turnNumber) == 18436);
static_assert(__builtin_offsetof(DuelStatus, phase) == 18444);
static_assert(__builtin_offsetof(DuelStatus, step) == 18448);
static_assert(__builtin_offsetof(BattleStatus, player) == 0);

extern DuelStatus* duelStatus;
extern BattleStatus* battleStatus;

using MaterialTest = int (*)(int);

// External dependencies. Signatures are inferred from the Steam calls.
extern "C"
{
int effectAmount(Effect*) noexcept;
int choiceCount(Effect*) noexcept;
void queueFieldAction(Effect*, int, int) noexcept;
int checkMove(Effect*, int) noexcept;
int instanceHasMarker(int, int) noexcept;
int checkPlayerValue(int, int) noexcept;
unsigned candidatePropertyMask(int, int, int) noexcept;
int countByCategory(int, int) noexcept;
int countFieldLevel(int, int) noexcept;
int findMaterial(int, int, MaterialTest) noexcept;
int matchesMaterialGroup(int) noexcept;
int checkOutsideMonsterZone(Effect*, EffectInput*) noexcept;
int findSpellTrapZone(int) noexcept;
int relativeValue(Effect*) noexcept;
int matchesFirstFieldRow(const Effect*, int, int) noexcept;

int isDuelFlagClear(Effect*, EffectInput*) noexcept;
int isEndPhase(Effect*, EffectInput*) noexcept;
int isStepOne(Effect*, EffectInput*) noexcept;
int hasEffectAmount(Effect*, EffectInput*) noexcept;
int isRecordedPlayersTurn(Effect*, EffectInput*) noexcept;
int hasChoices(Effect*, EffectInput*) noexcept;
int isMainOrBattlePhase(Effect*, EffectInput*) noexcept;
int requestFieldDestruction(Effect*, EffectInput*) noexcept;
int canMoveWithModeOne(Effect*, EffectInput*) noexcept;
int candidateHasMarker(int, int, int, int, const SelectionCard*, const int*) noexcept;
int acceptsZeroValue(Effect*, EffectInput*) noexcept;
int matchesPropertyMask(int, int, int, int, const SelectionCard*, const int*) noexcept;
int hasCategoryZero(Effect*, EffectInput*) noexcept;
int differentSelectionKey(int, int, int, int, const SelectionCard*, const int*) noexcept;
int isOwnStandbyPhase(Effect*, EffectInput*) noexcept;
int lacksMatchingLevel(int, int, int, int, const SelectionCard*, const int*) noexcept;
int hasMatchingMaterial(Effect*, EffectInput*) noexcept;
int isOpposingTurnEventFour(Effect*, EffectInput*) noexcept;
int hasRoomForSpellTrap(Effect*, EffectInput*) noexcept;
int matchesLevelMask(int, int, int, int, const SelectionCard*, const int*) noexcept;
int admitsFirstTurn(Effect*, EffectInput*) noexcept;
int isOpposingBattleEvent(Effect*, EffectInput*) noexcept;
int checkRelativeValue(Effect*, EffectInput*) noexcept;
int admitsMainPhase(Effect*, EffectInput*) noexcept;
int admitsFirstFieldMatch(Effect*, EffectInput*) noexcept;
}
}
