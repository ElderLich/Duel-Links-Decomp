#pragma once

#include "duel_activation.h"
#include "duel_selection.h"

// Inferred Steam x64 contracts for the proposed callbacks only.
// These prefixes describe accessed fields, not complete native objects.
namespace steam_callbacks
{
using Effect = ActivationContext;
struct EffectInput;

// Retain the enrolled activation prefix. These words have meaning in
// the paths below, but other users can interpret the same storage differently.
static_assert(__builtin_offsetof(Effect, unknown) == 8);
static_assert(__builtin_offsetof(Effect, choice) == 38);
inline unsigned short sideFlag(const Effect& effect) noexcept { return effect.unknown[1]; }
inline unsigned short searchMode(const Effect& effect) noexcept { return effect.unknown[3]; }
inline unsigned short instance(const Effect& effect) noexcept { return effect.unknown[7]; }

using FieldTest = int (*)(const Effect*, int, int);
// The original row forwards both pointers. The last callback is a tail
// transfer, and the callback exception contract remains unknown.
using Admission = int (*)(Effect*, EffectInput*);
using CandidateTest = int (*)(int, int, int, int, const SelectionCard*, const int*);

struct RegistryRow
{
    unsigned char beforeField[16];
    FieldTest fieldTest;
    unsigned char remaining[24];
};

struct AdmissionRow
{
    unsigned char key[8];
    Admission first;
    Admission second;
    Admission third;

    int evaluate(Effect* effect, EffectInput* input) const
    {
        if (!first(effect, input))
            return 0;
        if (!second(effect, input))
            return 0;
        return third(effect, input);
    }
};

struct SelectionRow
{
    unsigned short cardID;
    short variant;
    short parameter;
    unsigned char beforeMask[10];
    unsigned mask;
    unsigned char beforePredicate[4];
    CandidateTest predicate;
};

static_assert(sizeof(RegistryRow) == 48 && __builtin_offsetof(RegistryRow, fieldTest) == 16);
static_assert(sizeof(AdmissionRow) == 32 && __builtin_offsetof(AdmissionRow, first) == 8);
static_assert(__builtin_offsetof(AdmissionRow, second) == 16);
static_assert(__builtin_offsetof(AdmissionRow, third) == 24);
static_assert(sizeof(SelectionRow) == 32);
static_assert(__builtin_offsetof(SelectionRow, variant) == 2);
static_assert(__builtin_offsetof(SelectionRow, parameter) == 4);
static_assert(__builtin_offsetof(SelectionRow, mask) == 16);
static_assert(__builtin_offsetof(SelectionRow, predicate) == 24);

struct FieldPosition
{
    unsigned char beforeFlags[16];
    unsigned flags;
    unsigned status;
    unsigned char remaining[4];
};

struct PlayerState
{
    unsigned char beforeDeck[16];
    unsigned deckCount;
    unsigned char beforeField[72];
    FieldPosition positions[13];
    unsigned char remaining[4620];
};

struct InstanceRecord
{
    unsigned short cardID;
    unsigned char remaining[6];
};

struct DuelState
{
    PlayerState players[2];
    unsigned char beforeInstances[52];
    InstanceRecord instances[512];
    unsigned char beforeTurn[4124];
    unsigned turnPlayer;
    unsigned char beforeSide[84];
    unsigned sideFlag;
};

struct EffectState
{
    unsigned char beforeActive[2712];
    Effect* activeEffect;
};

static_assert(sizeof(FieldPosition) == 28 && sizeof(PlayerState) == 5076);
static_assert(__builtin_offsetof(PlayerState, deckCount) == 16);
static_assert(__builtin_offsetof(PlayerState, positions) + __builtin_offsetof(FieldPosition, flags) == 108);
static_assert(__builtin_offsetof(PlayerState, positions) + __builtin_offsetof(FieldPosition, status) == 112);
static_assert(sizeof(InstanceRecord) == 8);
static_assert(__builtin_offsetof(DuelState, instances) == 10204);
static_assert(__builtin_offsetof(DuelState, turnPlayer) == 18424);
static_assert(__builtin_offsetof(DuelState, sideFlag) == 18512);
static_assert(__builtin_offsetof(EffectState, activeEffect) == 2712);

extern DuelState* duelState;
extern EffectState* effectState;

// External Steam dependencies. Link targets and original types remain open.
extern "C"
{
const RegistryRow* findEffectRow(Effect*, int*) noexcept;
int scanField(Effect*, FieldTest, unsigned, int, int) noexcept;
unsigned deckRequirement(Effect*) noexcept;
int deckPermission() noexcept;
int scanGraveyard(int, int, int, CandidateTest, int*, unsigned, int) noexcept;
int graveyardCandidate(int, int, int, int, const SelectionCard*, const int*) noexcept;
int bypassPayment(const Effect*) noexcept;
int handRequirement(Effect*) noexcept;
int hasHandMarker(int, int, int) noexcept;
int countEligibleHand(int, int, int) noexcept;
int resolveForPlayer(Effect*, int) noexcept;
int chooseMode(Effect*, EffectInput*, int) noexcept;
int resolveMode(Effect*, EffectInput*, int) noexcept;
int requestSelectedDestruction(Effect*) noexcept;
int checkPayment(Effect*, EffectInput*) noexcept;

int testField(const Effect*, int, int, unsigned, int, unsigned) noexcept;
int hasAdmissionException(Effect*) noexcept;
int checkCardCondition(Effect*, EffectInput*) noexcept;
int checkHandSlot(unsigned, int, int, int, CandidateTest, int*, unsigned, unsigned) noexcept;
int checkAdmission(Effect*, EffectInput*) noexcept;
int selectionVariant(Effect*) noexcept;
int findSelection(Effect*, unsigned, int, unsigned) noexcept;
const AdmissionRow* findAdmissionRow(int, int) noexcept;
int countOpenZones(unsigned, int, int, int, int, int, int, int*) noexcept;
int runPayment(Effect*, EffectInput*, int) noexcept;
int checkPhase(unsigned, unsigned, int, int) noexcept;

int cardLevel(int, int, int) noexcept;
int discardCount(const Effect*) noexcept;
void requestDiscard(int, int, int) noexcept;
int hasFieldChoice(const Effect*, int) noexcept;
int scanDeck(int, int, int, CandidateTest, int*, unsigned, int) noexcept;

// Proposed entries. C linkage identifies the inferred names in the objects.
int isOtherPlayersTurn(Effect*) noexcept;
int fieldChoiceCode(Effect*) noexcept;
int hasRequiredDeckCards(Effect*) noexcept;
int searchGraveyardByRule(const SelectionRow*, int, int) noexcept;
int hasEligibleHandCards(Effect*) noexcept;
int resolveForRecordedPlayer(Effect*) noexcept;
int chooseWithMode348(Effect*, EffectInput*) noexcept;
int resolveWithModeOne(Effect*, EffectInput*) noexcept;
int destroySelectedPosition(Effect*) noexcept;
int paymentChoiceCode(Effect*, EffectInput*) noexcept;

int matchesOpposingSpellZone(const Effect*, int, int) noexcept;
int admitsWithException(Effect*, EffectInput*) noexcept;
int checkFixedHandSelection(const SelectionRow*, unsigned, int) noexcept;
int hasAvailableSelection(Effect*, EffectInput*) noexcept;
int checkSecondAdmissionRow(Effect*, EffectInput*);
int checkStoredHandSelection(const SelectionRow*, unsigned, int) noexcept;
int hasSpellTrapSpace(Effect*) noexcept;
int runDefaultChoice(Effect*, EffectInput*) noexcept;
int runDefaultPayment(Effect*, EffectInput*) noexcept;
int checkPhaseForSide(unsigned, unsigned, int, int) noexcept;

int excludeMatchingLevel(int, int, int, int, const SelectionCard*, const int*) noexcept;
int opposingMonsterZone(const Effect*, int, int) noexcept;
int ownMonsterZone(const Effect*, int, int) noexcept;
int opposingField(const Effect*, int, int) noexcept;
int requestHandPayment(const Effect*, const EffectInput*) noexcept;
int excludeSourceInstance(int, int, int, int, const SelectionCard*, const int*) noexcept;
int requireBothFields(const Effect*, const EffectInput*) noexcept;
int checkSourceFlags(const Effect*, const EffectInput*) noexcept;
int searchGraveyard(const SelectionRow*, int, unsigned short) noexcept;
int searchDeck(const SelectionRow*, int, unsigned short) noexcept;

unsigned admissionCode(const Effect*, const EffectInput*) noexcept;
}
}
