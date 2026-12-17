#include "steam_callbacks.hpp"

// Standalone fixtures for the ten proposals. The recorded order and arguments
// are verified separately from each result.
namespace steam_callbacks
{
namespace
{
DuelState state{};
Effect effect{};
RegistryRow registry{};
SelectionRow selection{};
EffectInput* expectedInput;
int expectedPlayer;
int expectedParameter;
int reply;
int admissionOverride;
int requiredHand;
int waived;
unsigned int requiredDeck;
bool changeSide;
bool rowExists;
unsigned int calls;
bool valid;

void reset() noexcept
{
    calls = 0;
    valid = true;
}

void observe(unsigned int call, bool correct) noexcept
{
    calls = 10 * calls + call;
    valid = valid && correct;
}

bool observed(unsigned int sequence) noexcept
{
    return valid && calls == sequence;
}

int fieldRule(const Effect*, int, int) noexcept
{
    // The test double for the field scan must receive this predicate by identity.
    valid = false;
    return 0;
}
}

DuelState* duelState = &state;

extern "C" const RegistryRow* findEffectRow(Effect* source, int* optional) noexcept
{
    observe(1, source == &effect && !optional);
    return rowExists ? &registry : nullptr;
}

extern "C" int scanField(Effect* source, FieldTest rule, unsigned int excluded,
                         int mode, int all) noexcept
{
    observe(2, source == &effect && rule == fieldRule && excluded == 0 &&
               mode == 0x8002 && all == 0);
    return reply;
}

extern "C" unsigned int deckRequirement(Effect* source) noexcept
{
    observe(1, source == &effect);
    if (changeSide)
        source->unknown[1] ^= 1;
    return requiredDeck;
}

extern "C" int deckPermission() noexcept
{
    observe(2, true);
    return reply;
}

extern "C" int graveyardCandidate(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    // The test checks the supplied visitor address, without evaluating it.
    valid = false;
    return 0;
}

extern "C" int scanGraveyard(int player, int cardID, int variant, CandidateTest rule,
                             int* parameter, unsigned int mask, int mode) noexcept
{
    observe(1, player == expectedPlayer && cardID == 24432 && variant == -2 &&
               rule == graveyardCandidate && parameter && *parameter == expectedParameter &&
               mask == 0xfc000002u && mode == 0x1000);
    if (parameter)
        *parameter = 42;
    return reply;
}

extern "C" int bypassPayment(const Effect* source) noexcept
{
    observe(1, source == &effect);
    return admissionOverride;
}

extern "C" int handRequirement(Effect* source) noexcept
{
    observe(2, source == &effect);
    return requiredHand;
}

extern "C" int hasHandMarker(int player, int location, int key) noexcept
{
    observe(3, player == effect.player && location == 13 && key == 22409);
    return waived;
}

extern "C" int countEligibleHand(int player, int excluded, int mode) noexcept
{
    observe(4, player == expectedPlayer && excluded == 0xff01 && mode == 0);
    return reply;
}

extern "C" int resolveForPlayer(Effect* source, int player) noexcept
{
    observe(1, source == &effect && player == effect.player);
    return reply;
}

extern "C" int chooseMode(Effect* source, EffectInput* input, int mode) noexcept
{
    observe(2, source == &effect && input == expectedInput && mode == 348);
    return reply;
}

extern "C" int resolveMode(Effect* source, EffectInput* input, int mode) noexcept
{
    observe(3, source == &effect && input == expectedInput && mode == 1);
    return reply;
}

extern "C" int requestSelectedDestruction(Effect* source) noexcept
{
    observe(4, source == &effect);
    return reply;
}

extern "C" int checkPayment(Effect* source, EffectInput* input) noexcept
{
    observe(5, source == &effect && input == expectedInput);
    return reply;
}

namespace
{
int testDeck(unsigned int side) noexcept
{
    for (unsigned int flip = 0; flip != 2; ++flip) {
        const unsigned int player = side ^ flip;
        constexpr unsigned int deckRequests[] = {0u, 2u, 0xffffffffu};
        for (const unsigned int amount : deckRequests) {
            constexpr unsigned int deckSizes[] = {1u, 2u, 3u, 0xffffffffu};
            for (const unsigned int available : deckSizes) {
                constexpr int permissionResults[] = {0, 7};
                for (const int permitted : permissionResults) {
                    reset();
                    effect.unknown[1] = static_cast<unsigned short>(0xff00u + flip);
                    state.players[player].deckCount = available;
                    state.players[1 - player].deckCount = ~available;
                    requiredDeck = amount;
                    reply = permitted;
                    changeSide = true;
                    const bool enough = amount && amount <= available;
                    const int actual = hasRequiredDeckCards(&effect);
                    if (actual != (enough && permitted) || !observed(enough ? 12 : 1))
                        return 3;
                }
            }
        }
    }
    return 0;
}

int testHand(int side) noexcept
{
    for (int flip = 0; flip != 2; ++flip) {
        expectedPlayer = side ^ flip;
        effect.unknown[1] = static_cast<unsigned short>(0xfe00 + flip);
        effect.unknown[7] = 0xff01;
        constexpr int handCards[] = {15176, 15177, 15178};
        for (const int cardID : handCards) {
            effect.cardID = static_cast<unsigned short>(cardID);
            constexpr int bypassResults[] = {0, 7};
            for (const int skip : bypassResults) {
                admissionOverride = skip;
                constexpr int handRequests[] = {-1, 0, 2};
                for (const int amount : handRequests) {
                    requiredHand = amount;
                    constexpr int markerResults[] = {0, 1};
                    for (const int marker : markerResults) {
                        waived = marker;
                        constexpr int handCounts[] = {-1, 0, 1, 2, 3};
                        for (const int eligible : handCounts) {
                            reset();
                            reply = eligible;
                            const bool queried = cardID == 15177 && amount != 0;
                            const int minimum = queried && marker ? 0 : amount;
                            if (hasEligibleHandCards(&effect) != (skip || eligible >= minimum))
                                return 5;
                            if (!observed(skip ? 1 : queried ? 1234 : 124))
                                return 6;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
}

extern "C" __declspec(dllexport) int runAdmissionTests() noexcept
{
    for (int side = 0; side != 2; ++side) {
        effect.player = static_cast<unsigned short>(side);
        constexpr unsigned int turns[] = {0u, 1u, 0x10000u};
        for (const unsigned int turn : turns) {
            reset();
            state.turnPlayer = turn;
            if (isOtherPlayersTurn(&effect) != (turn != effect.player) || !observed(0))
                return 1;
        }
        effect.unknown[3] = 0x8002;
        constexpr int lookupStages[] = {0, 1, 2};
        for (const int stage : lookupStages) {
            rowExists = stage != 0;
            registry.fieldTest = stage == 2 ? fieldRule : nullptr;
            constexpr int fieldResults[] = {0, 1, -1, 7};
            for (const int result : fieldResults) {
                reset();
                reply = result;
                if (fieldChoiceCode(&effect) != (stage == 2 && result ? 2 : 0) ||
                    !observed(stage == 2 ? 12 : 1))
                    return 2;
            }
        }

        if (testDeck(static_cast<unsigned int>(side)))
            return 3;
        selection.cardID = 24432;
        selection.variant = -2;
        selection.mask = 0xfc000002u;
        expectedPlayer = side;
        constexpr int parameters[] = {-1, 0, 0x23456789};
        for (const int parameter : parameters) {
            expectedParameter = parameter;
            constexpr int visitorResults[] = {0, 7, -1};
            for (const int result : visitorResults) {
                reset();
                reply = result;
                if (searchGraveyardByRule(&selection, side, parameter) != result ||
                    parameter != expectedParameter || !observed(1))
                    return 4;
            }
        }

        const int error = testHand(side);
        if (error)
            return error;

        // Only the input pointer identity matters. No opaque object is read.
        alignas(16) unsigned char storage[16]{};
        for (int present = 0; present != 2; ++present) {
            expectedInput = present ? static_cast<EffectInput*>(static_cast<void*>(storage)) : nullptr;
            constexpr int helperResults[] = {0, 1, 2, -1, 7};
            for (const int result : helperResults) {
                reset();
                reply = result;
                if (resolveForRecordedPlayer(&effect) != result || !observed(1))
                    return 7;
                if (chooseWithMode348(&effect, expectedInput) != result || !observed(12))
                    return 8;
                if (resolveWithModeOne(&effect, expectedInput) != result || !observed(123))
                    return 9;
                if (destroySelectedPosition(&effect) != 0 || !observed(1234))
                    return 10;
                if (paymentChoiceCode(&effect, expectedInput) != (result ? 2 : 0) || !observed(12345))
                    return 11;
            }
        }
    }
    return 0;
}
}
