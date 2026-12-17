#include "state.hpp"

// Only this isolated fixture supplies implementations of external dependencies.
namespace
{
using namespace steam_state;
DuelStatus status{};
BattleStatus battle{};
Effect source{};
EffectInput* expectedInput;
int calls;
int reply;
int first;
int expectedPlayer;
int expectedKey;
int expectedMarker;
int mask;
bool valid;
bool changeSide;

void reset()
{
    calls = 0;
    valid = true;
}

void observe(int tag, bool correct)
{
    valid = valid && correct;
    calls = calls * 10 + tag;
}

bool observed(int sequence)
{
    return valid && calls == sequence;
}
}

namespace steam_callbacks
{
extern "C" int cardLevel(int player, int zone, int index) noexcept
{
    observe(1, player == expectedPlayer && zone == 15 && index == 23);
    mask = 0;
    return first;
}

extern "C" int hasAdmissionException(Effect* effect) noexcept
{
    observe(1, effect == &source);
    return first;
}

extern "C" int scanField(Effect* effect, FieldTest test, unsigned excluded, int mode, int all) noexcept
{
    observe(2, effect == &source && test == steam_state::matchesFirstFieldRow &&
               excluded == 0 && mode == 0x8002 && all == 0);
    return reply;
}
}

namespace steam_state
{
DuelStatus* duelStatus = &status;
BattleStatus* battleStatus = &battle;

extern "C" int effectAmount(Effect* effect) noexcept
{
    observe(1, effect == &source);
    return reply;
}

extern "C" int choiceCount(Effect* effect) noexcept
{
    observe(2, effect == &source);
    return reply;
}

extern "C" void queueFieldAction(Effect* effect, int action, int mode) noexcept
{
    observe(3, effect == &source && action == 16 && mode == 2);
}

extern "C" int checkMove(Effect* effect, int mode) noexcept
{
    observe(4, effect == &source && mode == 1);
    return reply;
}

extern "C" int instanceHasMarker(int instance, int marker) noexcept
{
    observe(1, instance == expectedKey && marker == expectedMarker);
    return reply;
}

extern "C" int checkPlayerValue(int player, int value) noexcept
{
    observe(2, player == expectedPlayer && value == first);
    return reply;
}

extern "C" unsigned candidatePropertyMask(int player, int zone, int index) noexcept
{
    observe(1, player == expectedPlayer && zone == 15 && index == 23);
    mask = first;
    return static_cast<unsigned>(reply);
}

extern "C" int countByCategory(int player, int category) noexcept
{
    observe(3, player == source.player && !category);
    return reply;
}

extern "C" int countFieldLevel(int player, int level) noexcept
{
    observe(2, player == expectedPlayer && level == first);
    return reply;
}

extern "C" int findMaterial(int player, int position, MaterialTest test) noexcept
{
    observe(4, player == source.player && position == source.position &&
               test == matchesMaterialGroup);
    return reply;
}

extern "C" int matchesMaterialGroup(int) noexcept
{
    valid = false;
    return 0;
}

extern "C" int checkOutsideMonsterZone(Effect* effect, EffectInput* input) noexcept
{
    observe(1, effect == &source && input == expectedInput);
    return reply;
}

extern "C" int findSpellTrapZone(int player) noexcept
{
    observe(2, player == source.player);
    return reply;
}

extern "C" int relativeValue(Effect* effect) noexcept
{
    observe(1, effect == &source);
    if (changeSide)
        source.unknown[1] ^= 1;
    return first;
}

extern "C" int matchesFirstFieldRow(const Effect*, int, int) noexcept
{
    valid = false;
    return 0;
}
}

namespace
{
int testState()
{
    constexpr unsigned counters[] = {0, 1, 2, 3, 4, 5, 6, 65536, 0xffffffffu};
    constexpr unsigned short sides[] = {0, 1, 2, 65535};
    constexpr unsigned short events[] = {3, 4, 5, 18, 40};
    constexpr int exceptions[] = {0, 1, -3};
    for (unsigned value : counters)
    {
        status.flags = value;
        status.step = value;
        status.turnNumber = value;
        status.phase = value;
        if (isDuelFlagClear(nullptr, nullptr) != (value % 2 == 0))
            return 1;
        if (isEndPhase(nullptr, nullptr) != (value == 5))
            return 2;
        if (isStepOne(nullptr, nullptr) != (value == 1))
            return 3;
        if (isMainOrBattlePhase(nullptr, nullptr) != (value == 2 || value == 3 || value == 4))
            return 7;
        for (unsigned turn : counters)
        {
            status.turnPlayer = turn;
            for (unsigned short side : sides)
            {
                source.player = side;
                if (isRecordedPlayersTurn(&source, nullptr) != (turn == side))
                    return 5;
                if (isOwnStandbyPhase(&source, nullptr) != (turn == side && value == 1))
                    return 15;
                for (unsigned short event : events)
                {
                    source.event = event;
                    if (isOpposingTurnEventFour(&source, nullptr) != (turn + side == 1 && event == 4))
                        return 18;
                }
            }
        }
        for (int exception : exceptions)
        {
            first = exception;
            reset();
            if (admitsFirstTurn(&source, nullptr) != (first || value == 1) || !observed(1))
                return 21;
            reset();
            if (admitsMainPhase(&source, nullptr) != (first || value == 2 || value == 4) || !observed(1))
                return 24;
        }
    }

    // Distinguish the three one-valued fields even when their values diverge.
    status.turnNumber = 1;
    status.step = 2;
    status.phase = 5;
    status.flags = 1;
    first = 0;
    if (isStepOne(nullptr, nullptr))
        return 3;
    if (!admitsFirstTurn(&source, nullptr))
        return 21;
    if (admitsMainPhase(&source, nullptr))
        return 24;
    if (!isEndPhase(nullptr, nullptr))
        return 2;
    return 0;
}

int testBattle()
{
    constexpr unsigned short sides[] = {0, 1, 2, 129, 65535};
    constexpr signed char participants[] = {-128, -1, 0, 1, 2, 127};
    constexpr unsigned short events[] = {17, 18, 19, 40};
    constexpr unsigned data[] = {0, 4096, 8192, 16384, 0xffffdfffu, 0xffffffffu};
    for (unsigned short side : sides)
    {
        source.player = side;
        for (signed char participant : participants)
        {
            battle.player = participant;
            for (unsigned short event : events)
            {
                source.event = event;
                for (unsigned bits : data)
                {
                    source.eventData = bits;
                    const int expected = side + participant == 1 && event == 18 && ((bits >> 13) & 1u) == 0;
                    if (isOpposingBattleEvent(&source, nullptr) != expected)
                        return 22;
                }
            }
        }
    }
    return 0;
}

int testActions()
{
    constexpr int results[] = {0, 1, -1, 7};
    constexpr unsigned short sides[] = {0, 1, 65535};
    constexpr unsigned short positions[] = {0, 6, 7, 12, 65535};
    Effect input{};
    source.unknown[3] = 0x8002;
    for (unsigned short side : sides)
    {
        source.player = side;
        for (int result : results)
        {
            reply = result;
            reset();
            if (hasEffectAmount(&source, nullptr) != (reply != 0) || !observed(1))
                return 4;
            if (hasChoices(&source, nullptr) != (reply != 0) || !observed(12))
                return 6;
            if (requestFieldDestruction(&source, nullptr) != 0 || !observed(123))
                return 8;
            if (canMoveWithModeOne(&source, nullptr) != (reply != 0) || !observed(1234))
                return 9;

            reset();
            first = 0;
            expectedPlayer = side;
            if (acceptsZeroValue(&source, nullptr) != (reply != 0) || !observed(2))
                return 11;
            if (hasCategoryZero(&source, nullptr) != (reply != 0) || !observed(23))
                return 13;
            for (unsigned short position : positions)
            {
                source.position = position;
                reset();
                if (hasMatchingMaterial(&source, nullptr) != (reply != 0) || !observed(4))
                    return 17;
                for (int present = 0; present < 2; ++present)
                {
                    expectedInput = present ? static_cast<EffectInput*>(static_cast<void*>(&input)) : nullptr;
                    reset();
                    const bool monster = position < 7;
                    const int expected = monster ? static_cast<int>(reply > -1) : reply;
                    if (hasRoomForSpellTrap(&source, expectedInput) != expected || !observed(monster ? 2 : 1))
                        return 19;
                }
            }
            for (int value : results)
            {
                first = value;
                reset();
                if (admitsFirstFieldMatch(&source, nullptr) != (value || reply) || !observed(value ? 1 : 12))
                    return 25;
                for (int reverse = 0; reverse < 2; ++reverse)
                {
                    for (int change = 0; change < 2; ++change)
                    {
                        changeSide = change != 0;
                        expectedPlayer = (side + reverse + change) % 2;
                        source.unknown[1] = static_cast<unsigned short>(0xfffe + reverse);
                        reset();
                        if (checkRelativeValue(&source, nullptr) != (value ? result : 0) || !observed(value ? 12 : 1))
                            return 23;
                    }
                }
            }
        }
    }
    return 0;
}

int testVisitors()
{
    SelectionCard card{};
    card.cardID = 24203;
    for (unsigned value = 0; value < 65536; ++value)
    {
        card.flags = static_cast<unsigned short>(value);
        expectedKey = static_cast<int>(value / 256 * 2 + value % 2);
        expectedMarker = value % 2 ? 42 : -7;
        reply = static_cast<int>(value % 3) - 1;
        reset();
        if (candidateHasMarker(1, 15, 23, expectedMarker, &card, nullptr) != reply || !observed(1))
            return 10;
        int other = expectedKey + 512;
        if (differentSelectionKey(1, 15, 23, 0, &card, &expectedKey) ||
            !differentSelectionKey(1, 15, 23, 0, &card, &other))
            return 14;
    }

    constexpr int levels[] = {0, 1, 2, 4, 31, 32, 33, 63, -1};
    constexpr int results[] = {0, 1, -1, 7};
    constexpr int patterns[] = {0, 1, 2, 4, 16, -2147483647 - 1, -1};
    for (int side = 0; side < 2; ++side)
    {
        expectedPlayer = side;
        for (int value : patterns)
        {
            for (int level : levels)
            {
                first = level;
                mask = value;
                reset();
                const unsigned bit = 1u << (static_cast<unsigned>(level) % 32u);
                const int expected = level && (static_cast<unsigned>(value) & bit);
                if (matchesLevelMask(side, 15, 23, 0, nullptr, &mask) != expected || !observed(1))
                    return 20;
                for (int result : results)
                {
                    reply = result;
                    reset();
                    if (lacksMatchingLevel(side, 15, 23, 0, nullptr, nullptr) != (reply == 0) || !observed(12))
                        return 16;
                }
            }
            first = value;
            for (int property : patterns)
            {
                reply = property;
                mask = ~value;
                reset();
                if (matchesPropertyMask(side, 15, 23, 0, nullptr, &mask) != ((value & property) != 0) || !observed(1))
                    return 12;
            }
        }
    }
    return 0;
}
}

extern "C" __declspec(dllexport) int runStateTests() noexcept
{
    int failure = testState();
    if (!failure)
        failure = testBattle();
    if (!failure)
        failure = testActions();
    if (!failure)
        failure = testVisitors();
    return failure;
}
