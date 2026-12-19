#pragma once

#include "steam_callbacks.hpp"
#include "actions.hpp"
#include "dispatch.hpp"

namespace steam_dispatch
{
// The lookup walks a table of 16-byte rules. The two masks are evaluated
// in reverse order when the search mode requires both filters.
struct FieldRule
{
    unsigned short cardID;
    unsigned short parameter;
    unsigned flags;
    unsigned additionalMask;
    unsigned primaryMask;
};
static_assert(sizeof(FieldRule) == 16);
static_assert(__builtin_offsetof(FieldRule, parameter) == 2);
static_assert(__builtin_offsetof(FieldRule, flags) == 4);
static_assert(__builtin_offsetof(FieldRule, additionalMask) == 8);
static_assert(__builtin_offsetof(FieldRule, primaryMask) == 12);
}

namespace steam_priority
{
using steam_callbacks::Effect;
using steam_callbacks::EffectInput;
using steam_callbacks::FieldTest;
using steam_callbacks::RegistryRow;
using steam_callbacks::bypassPayment;
using steam_callbacks::checkPayment;
using steam_callbacks::deckPermission;
using steam_callbacks::findEffectRow;
using steam_callbacks::selectionVariant;
using steam_callbacks::sideFlag;
using steam_dispatch::FieldRule;
using steam_dispatch::findFieldRule;
using steam_dispatch::monsterZoneCapacity;

struct ChoiceTable
{
    steam_dispatch::AdmissionPair rows[158];
};

struct ChoiceState
{
    steam_actions::PaymentState payment;
    unsigned detail;
    unsigned char beforeDepth[16];
    unsigned fieldDepth;
};

// This view adds the life total to the previously unnamed player prefix.
struct LifePlayer
{
    unsigned encodedLife;
    unsigned char remaining[sizeof(steam_callbacks::PlayerState) - sizeof(unsigned)];
};

struct LifeState
{
    LifePlayer players[2];
    unsigned char beforeTurn[__builtin_offsetof(steam_callbacks::DuelState, turnPlayer)
                             - 2 * sizeof(LifePlayer)];
    unsigned turnPlayer;
};

static_assert(sizeof(ChoiceTable) == 158 * 24);
static_assert(__builtin_offsetof(ChoiceState, payment) == 0);
static_assert(__builtin_offsetof(ChoiceState, detail) == 3032);
static_assert(__builtin_offsetof(ChoiceState, fieldDepth) == 3052);
static_assert(__builtin_offsetof(LifePlayer, encodedLife) == 0);
static_assert(sizeof(LifePlayer) == 5076);
static_assert(__builtin_offsetof(LifeState, turnPlayer) == 18424);
static_assert(__builtin_offsetof(Effect, unknown) == 8);
static_assert(__builtin_offsetof(Effect, eventData) == 48);

extern const ChoiceTable choiceTable;
extern ChoiceState* choiceState;
extern LifeState* lifeState;
extern const unsigned* lifeMask;

extern "C"
{
int checkFieldMasks(const Effect*, int, int, unsigned, unsigned, int, unsigned) noexcept;
int lifeRequirement(Effect*, int, int*) noexcept;
int checkSelection(Effect*, EffectInput*) noexcept;
unsigned fieldChoiceMask(Effect*, FieldTest) noexcept;
void recordFieldChoice(Effect*, unsigned, int, int) noexcept;
int ordinarySelectionCode(Effect*, EffectInput*) noexcept;
int checkAlternateMove(Effect*, EffectInput*) noexcept;
int selectionReachesCount(Effect*, unsigned, unsigned short, unsigned, int) noexcept;

int matchesFirstFieldRow(const Effect*, int, int) noexcept;
int dispatchChoiceStages(Effect*, EffectInput*);
int checkSelectionAfterLifeCost(Effect*, EffectInput*) noexcept;
int collectFieldChoices(Effect*, EffectInput*) noexcept;
int selectionCodeWithBypass(Effect*, EffectInput*) noexcept;
int meetsDeckSelectionCount(Effect*, EffectInput*) noexcept;
}
}
