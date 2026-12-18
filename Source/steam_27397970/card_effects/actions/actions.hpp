#pragma once

#include "steam_callbacks.hpp"

namespace steam_actions
{
using steam_callbacks::Effect;
using steam_callbacks::EffectInput;
using steam_callbacks::chooseMode;
using steam_callbacks::duelState;
using steam_callbacks::resolveMode;

// Only the accessed portions of these two separate engine objects are known.
struct BattleState
{
    unsigned char beforeGate[2];
    unsigned char gate;
};

struct PaymentState
{
    steam_callbacks::EffectState prefix;
    unsigned char beforeStage[308];
    int stage;
};

static_assert(__builtin_offsetof(BattleState, gate) == 2);
static_assert(__builtin_offsetof(PaymentState, stage) == 3028);
static_assert(__builtin_offsetof(Effect, event) == 6);

extern BattleState* battleState;
extern PaymentState* paymentState;

extern "C"
{
int processPayment(Effect*, EffectInput*, int) noexcept;
void queueModeSixteen(Effect*) noexcept;
int applyFixedDamage(Effect*) noexcept;
int phaseForPlayer(unsigned, int, unsigned) noexcept;
int resolveAction(Effect*, EffectInput*, unsigned) noexcept;
int lifePayment(Effect*, EffectInput*) noexcept;
int recheckAction(Effect*, EffectInput*) noexcept;
int shouldStopPayment(Effect*) noexcept;
void stopPayment(Effect*) noexcept;
int continuePayment(Effect*, EffectInput*) noexcept;

int zeroAdmission(const Effect*, const EffectInput*) noexcept;
int resolveWithModeZero(Effect* effect, EffectInput* input) noexcept;
int payWithModeZero(Effect* effect, EffectInput* input) noexcept;
int chooseWithMode111(Effect* effect, EffectInput* input) noexcept;
int chooseWithMode124(Effect* effect, EffectInput* input) noexcept;
int chooseWithMode100(Effect* effect, EffectInput* input) noexcept;
int chooseWithMode281(Effect* effect, EffectInput* input) noexcept;
int chooseWithMode119(Effect* effect, EffectInput* input) noexcept;
int chooseWithMode133(Effect* effect, EffectInput* input) noexcept;
int chooseWithMode210(Effect* effect, EffectInput* input) noexcept;
int chooseWithMode78(Effect* effect, EffectInput* input) noexcept;
int chooseWithMode293(Effect* effect, EffectInput* input) noexcept;
int chooseWithMode58(Effect* effect, EffectInput* input) noexcept;
int chooseWithMode282(Effect* effect, EffectInput* input) noexcept;
int chooseWithMode392(Effect* effect, EffectInput* input) noexcept;
int chooseWithMode101(Effect* effect, EffectInput* input) noexcept;
int matchesEventFour(const Effect* effect, const EffectInput*) noexcept;
int requestModeSixteen(Effect* effect) noexcept;
int resolveFixedDamage(Effect* effect) noexcept;
int battleByteIsClear(const Effect*, const EffectInput*) noexcept;
int forwardPhaseForSide(unsigned player, int cardID, unsigned mode) noexcept;
int requestDefaultResolution(Effect* effect, EffectInput* input) noexcept;
int forwardPaymentRecheck(Effect* effect, EffectInput* input) noexcept;
int forwardLifePayment(Effect* effect, EffectInput* input) noexcept;
int recheckPayment(Effect* effect, EffectInput* input) noexcept;
}
}
