#include "queries.hpp"

namespace
{
using namespace steam_queries;

Effect effectStorage;
alignas(16) unsigned char placeholder[32]{};
BasicValues* output;

unsigned player;
unsigned key;
int cardID;
int index;
int zone;
Effect* effect;
EffectInput* input;
int expectedReturn;
int observed;
int calls;

int record(int operation, bool valid)
{
    ++calls;
    observed = valid ? operation : -1;
    return expectedReturn;
}

bool checked(int operation, int value)
{
    const bool success = calls == 1 && observed == operation && expectedReturn == value;
    calls = 0;
    observed = 0;
    return success;
}

bool sameInputs(Effect* source, EffectInput* command)
{
    return source == effect && command == input;
}
}

namespace steam_callbacks
{
extern "C" int chooseMode(Effect* source, EffectInput* command, int mode) noexcept
{
    const int operation = mode == 751 ? 11 : mode == 79 ? 12 : mode == 357 ? 13 : -1;
    return record(operation, sameInputs(source, command));
}

extern "C" int runPayment(Effect* source, EffectInput* command, int mode) noexcept
{
    return record(14, sameInputs(source, command) && mode == 1);
}
}

namespace steam_queries
{
extern "C" void readBasicValues(unsigned side, int area, int offset, BasicValues* values) noexcept
{
    record(1, side == player && area == zone && offset == index && values == output);
}

extern "C" int readCardFace(unsigned side, int area, int offset) noexcept
{
    return record(2, side == player && area == zone && offset == index);
}

extern "C" int classifyCard(int id, int mode) noexcept
{
    return record(3, id == cardID && mode == 0);
}

extern "C" int updateFieldEffects(int mode) noexcept
{
    return record(4, mode == 0);
}

extern "C" int matchInstancePair(unsigned instance, unsigned option, int mode) noexcept
{
    return record(5, instance == key && option == player && mode == 0);
}

extern "C" int lookupSelectionInstance(unsigned side, unsigned selection, int mode) noexcept
{
    return record(6, side == player && selection == key && mode == 0);
}

extern "C" int handPaymentMode(Effect* source, EffectInput* command, int mode) noexcept
{
    return record(7, sameInputs(source, command) && mode == 0);
}

extern "C" int countHandByProperty(unsigned side, int property) noexcept
{
    return record(8, side == player && property == 8);
}

extern "C" int countAttachments(unsigned side, unsigned position, int filter) noexcept
{
    return record(9, side == player && position == key && filter == -1);
}

extern "C" int readCardProperty(int id, int instance) noexcept
{
    return record(10, id == cardID && instance == index);
}

extern "C" int processPayment(Effect* source, EffectInput* command, int mode) noexcept
{
    return record(15, sameInputs(source, command) && mode == 1);
}

extern "C" int resolveSelectionMode(Effect* source, EffectInput* command, int mode) noexcept
{
    return record(16, sameInputs(source, command) && mode == 1);
}

extern "C" int testCardRestriction(int side, unsigned id) noexcept
{
    return record(17, side == -1 && id == static_cast<unsigned>(cardID));
}

extern "C" int testHandSlots(Effect* source, int id, unsigned side) noexcept
{
    return record(18, source == nullptr && id == cardID && side == player);
}

extern "C" int checkZoneAccess(unsigned side, int area, int id) noexcept
{
    return record(19, side == player && area == 13 && id == cardID);
}

extern "C" int isRushContinuous(int id) noexcept
{
    return record(20, id == cardID);
}
}

extern "C" __declspec(dllexport) int runQueriesTests()
{
    using namespace steam_queries;
    calls = 0;
    for (unsigned trial = 0; trial < 4; ++trial)
    {
        player = trial & 1;
        key = 16 + trial;
        cardID = trial == 3 ? 65535 : 5862 + static_cast<int>(trial);
        index = 3 - static_cast<int>(trial);
        zone = 13 + static_cast<int>(trial);
        effect = player ? &effectStorage : nullptr;
        input = trial >= 2 ? static_cast<EffectInput*>(static_cast<void*>(placeholder)) : nullptr;
        output = static_cast<BasicValues*>(static_cast<void*>(placeholder));
        expectedReturn = static_cast<int>(trial) * 47 - 47;

        DLL_DuelGetCardBasicVal(player, zone, index, output);
        if (!checked(1, expectedReturn)) return 1;
        if (!checked(2, DLL_DuelGetCardFace(player, zone, index))) return 2;
        if (!checked(3, defaultCardClass(cardID))) return 3;
        if (!checked(4, processFieldUpdates())) return 4;
        if (!checked(5, checkInstancePair(key, player))) return 5;
        if (!checked(6, findSelectionInstance(player, key))) return 6;
        if (!checked(7, processHandPayment(effect, input))) return 7;
        if (!checked(8, countHandWithPropertyEight(player))) return 8;
        if (!checked(9, countPositionAttachments(player, key))) return 9;
        if (!checked(10, instanceCardProperty(index, cardID))) return 10;
        if (!checked(11, chooseWithMode751(effect, input))) return 11;
        if (!checked(12, chooseWithMode79(effect, input))) return 12;
        if (!checked(13, chooseWithMode357(effect, input))) return 13;
        if (!checked(14, runPaymentWithModeOne(effect, input))) return 14;
        if (!checked(15, payWithModeOne(effect, input))) return 15;
        if (!checked(16, resolveSelectionWithModeOne(effect, input))) return 16;
        if (!checked(17, checkCardAcrossPlayers(static_cast<unsigned>(cardID)))) return 17;
        if (!checked(18, hasMatchingHandSlot(cardID, player))) return 18;
        if (!checked(19, checkHandAccess(player, cardID))) return 19;
        SelectionCard candidate{static_cast<unsigned short>(cardID), 321};
        if (!checked(20, rushContinuousCandidate(2, 4, 6, 8, &candidate, &index))) return 20;
    }
    return 0;
}
