#pragma once

#include "steam_callbacks.hpp"

namespace steam_queries
{
using steam_callbacks::Effect;
using steam_callbacks::EffectInput;
using steam_callbacks::chooseMode;
using steam_callbacks::runPayment;

struct BasicValues;

extern "C"
{
// Inferred external interfaces for the Steam helpers.
void readBasicValues(unsigned, int, int, BasicValues*) noexcept;
int readCardFace(unsigned, int, int) noexcept;
int classifyCard(int, int) noexcept;
int updateFieldEffects(int) noexcept;
int matchInstancePair(unsigned, unsigned, int) noexcept;
int lookupSelectionInstance(unsigned, unsigned, int) noexcept;
int handPaymentMode(Effect*, EffectInput*, int) noexcept;
int countHandByProperty(unsigned, int) noexcept;
int countAttachments(unsigned, unsigned, int) noexcept;
int readCardProperty(int, int) noexcept;
int processPayment(Effect*, EffectInput*, int) noexcept;
int resolveSelectionMode(Effect*, EffectInput*, int) noexcept;
int testCardRestriction(int, unsigned) noexcept;
int testHandSlots(Effect*, int, unsigned) noexcept;
int checkZoneAccess(unsigned, int, int) noexcept;
int isRushContinuous(int) noexcept;

// Only the two DLL entry names are observed exports.
void DLL_DuelGetCardBasicVal(unsigned player, int zone, int index, BasicValues* output) noexcept;
int DLL_DuelGetCardFace(unsigned player, int zone, int index) noexcept;
int defaultCardClass(int cardID) noexcept;
int processFieldUpdates() noexcept;
int checkInstancePair(unsigned instance, unsigned option) noexcept;
int findSelectionInstance(unsigned player, unsigned key) noexcept;
int processHandPayment(Effect* effect, EffectInput* input) noexcept;
int countHandWithPropertyEight(unsigned player) noexcept;
int countPositionAttachments(unsigned player, unsigned position) noexcept;
int instanceCardProperty(int instance, int cardID) noexcept;
int chooseWithMode751(Effect* effect, EffectInput* input) noexcept;
int chooseWithMode79(Effect* effect, EffectInput* input) noexcept;
int chooseWithMode357(Effect* effect, EffectInput* input) noexcept;
int runPaymentWithModeOne(Effect* effect, EffectInput* input) noexcept;
int payWithModeOne(Effect* effect, EffectInput* input) noexcept;
int resolveSelectionWithModeOne(Effect* effect, EffectInput* input) noexcept;
int checkCardAcrossPlayers(unsigned cardID) noexcept;
int hasMatchingHandSlot(int cardID, unsigned player) noexcept;
int checkHandAccess(unsigned player, int cardID) noexcept;
int rushContinuousCandidate(int, int, int, int, const SelectionCard* card, const int*) noexcept;
}
}
