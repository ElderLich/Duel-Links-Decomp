#include "priority.hpp"

// The callbacks and data here are synthetic. They expose argument order,
// callback side effects and state restoration to the isolated tests.
namespace
{
using namespace steam_priority;
Effect source{};
Effect other{};
EffectInput* input;
ChoiceState initial{};
ChoiceState alternate{};
LifeState board{};
LifeState replacement{};
FieldRule field{};
RegistryRow registry{};
unsigned maskKey;
unsigned secondKey;
int calls;
int reply;
int firstReply;
int changes;
int expectedCard;
int expectedSide;
int expectedSlot;
int threshold;
int required;
int nextStage;
int rowKind;
unsigned filter;
unsigned activeAtEntry;
unsigned lifeDuringTest;
unsigned records;
unsigned depth;
bool valid;

void reset()
{
    calls = 0;
    valid = true;
    source.player = 0;
    source.cardID = 5862;
    source.unknown[1] = 0;
    source.unknown[2] = 0;
    input = static_cast<EffectInput*>(static_cast<void*>(&other));
    choiceState = &initial;
    lifeState = &board;
    lifeMask = &maskKey;
    changes = 0;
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

int stageReply(int tag, Effect* effect, EffectInput* value)
{
    observe(tag, effect == &source && value == input && effect->cardID == expectedCard);
    if (changes)
    {
        choiceState = &alternate;
        alternate.payment.stage = nextStage;
        alternate.detail = 90;
    }
    return reply;
}

int firstChoice(Effect* effect, EffectInput* value)
{
    return stageReply(1, effect, value);
}

int secondChoice(Effect* effect, EffectInput* value)
{
    return stageReply(2, effect, value);
}

int wrongChoice(Effect*, EffectInput*)
{
    valid = false;
    return 0;
}

constexpr ChoiceTable sampleChoices()
{
    ChoiceTable table{};
    for (int i = 0; i < 158; ++i)
    {
        auto& row = table.rows[i];
        row.cardID = static_cast<unsigned short>(i < 2 ? 100 + i : i == 2 ? 6929 :
                                                 i == 3 ? 6930 : 7000 + i * 10);
        row.first = firstChoice;
        row.second = secondChoice;
    }
    // A neighbor with a different callback catches a lookup using the wrong row.
    table.rows[4].first = wrongChoice;
    table.rows[4].second = wrongChoice;
    return table;
}

int sampleField(const Effect*, int, int)
{
    valid = false;
    return 0;
}
}

namespace steam_dispatch
{
extern "C" const FieldRule* findFieldRule(int id, int ordinal) noexcept
{
    observe(1, id == source.cardID && ordinal == 0);
    return rowKind ? &field : nullptr;
}

extern "C" int monsterZoneCapacity(unsigned player, unsigned rules) noexcept
{
    observe(3, player == source.player && !rules);
    return reply;
}
}

namespace steam_callbacks
{
extern "C" const RegistryRow* findEffectRow(Effect* effect, int* optional) noexcept
{
    observe(1, effect == &source && !optional);
    return rowKind ? &registry : nullptr;
}

extern "C" int bypassPayment(const Effect* effect) noexcept
{
    observe(1, effect == &source);
    return firstReply;
}

extern "C" int checkPayment(Effect* effect, EffectInput* value) noexcept
{
    observe(5, effect == &source && value == input);
    return reply;
}

extern "C" int deckPermission() noexcept
{
    observe(1, true);
    if (changes)
    {
        source.player ^= 1;
        source.cardID = static_cast<unsigned short>(expectedCard);
    }
    return firstReply;
}

extern "C" int selectionVariant(Effect* effect) noexcept
{
    observe(2, effect == &source && effect->cardID == expectedCard);
    if (changes)
        effect->cardID = 11;
    return -3;
}
}

namespace steam_priority
{
const ChoiceTable choiceTable = sampleChoices();
ChoiceState* choiceState = &initial;
LifeState* lifeState = &board;
const unsigned* lifeMask = &maskKey;

extern "C" int checkFieldMasks(const Effect* effect, int player, int position, unsigned additional,
                               unsigned primary, int parameter, unsigned flags) noexcept
{
    observe(2, effect == &source && player == expectedSide && position == expectedSlot &&
               additional == 0xa0607010u && primary == 0x81040002u &&
               parameter == 65535 && flags == 0x8840220fu);
    return reply;
}

extern "C" int lifeRequirement(Effect* effect, int mode, int* optional) noexcept
{
    observe(1, effect == &source && !mode && !optional);
    if (changes == 2)
        effect->player ^= 1;
    return required;
}

extern "C" int checkSelection(Effect* effect, EffectInput* value) noexcept
{
    observe(2, effect == &source && value == input &&
               (lifeState->players[expectedSide].encodedLife ^ static_cast<unsigned short>(*lifeMask)) == lifeDuringTest);
    if (changes == 1)
    {
        effect->player ^= 1;
        lifeState = &replacement;
        lifeMask = &secondKey;
    }
    return reply;
}

extern "C" unsigned fieldChoiceMask(Effect* effect, FieldTest test) noexcept
{
    observe(2, effect == &source && test == sampleField && choiceState->fieldDepth == depth + 1);
    if (changes == 2)
        choiceState = &alternate;
    return filter;
}

extern "C" void recordFieldChoice(Effect* effect, unsigned player, int position, int mode) noexcept
{
    unsigned current = 0;
    bool matched = false;
    for (unsigned pass = 0; pass <= 1; ++pass)
    {
        const unsigned side = pass == 0 ? activeAtEntry :
                              changes == 1 && (rowKind != 2 || (filter & (0x1fffu << (16 * activeAtEntry))))
                                  ? activeAtEntry : 1 - activeAtEntry;
        for (int slot = 0; slot < 13; ++slot)
        {
            if (rowKind == 2 && !(filter & (1u << (16 * side + slot))))
                continue;
            if (current++ == records)
                matched = side == player && slot == position;
        }
    }
    valid = valid && matched && effect == &source && !mode;
    ++records;
    if (changes == 1)
        lifeState->turnPlayer = 1 - activeAtEntry;
}

extern "C" int ordinarySelectionCode(Effect* effect, EffectInput* value) noexcept
{
    observe(2, effect == &source && value == input);
    return reply;
}

extern "C" int checkAlternateMove(Effect* effect, EffectInput* value) noexcept
{
    observe(4, effect == &source && value == input);
    return reply;
}

extern "C" int selectionReachesCount(Effect* effect, unsigned side, unsigned short id,
                                    unsigned variant, int count) noexcept
{
    observe(3, effect == &source && side == static_cast<unsigned>(expectedSide) &&
               id == expectedCard && variant == 0xfffffffdu && count == threshold);
    return reply;
}
}

namespace
{
int testField()
{
    field.additionalMask = 0xa0607010u;
    field.primaryMask = 0x81040002u;
    field.parameter = 65535;
    field.flags = 0x8840220fu;
    constexpr int results[] = {0, 3, -9};
    constexpr unsigned short cards[] = {5862, 5999, 65535};
    for (unsigned short card : cards)
        for (expectedSide = 0; expectedSide <= 1; ++expectedSide)
            for (expectedSlot = 0; expectedSlot <= 12; ++expectedSlot)
                for (rowKind = 0; rowKind <= 1; ++rowKind)
                    for (int result : results)
                    {
                        reset();
                        source.cardID = card;
                        reply = result;
                        if (matchesFirstFieldRow(&source, expectedSide, expectedSlot) != (rowKind ? reply : 0)
                            || !observed(rowKind ? 12 : 1))
                            return 1;
                    }
    return 0;
}

int testStages()
{
    constexpr unsigned short cards[] = {0, 99, 100, 101, 6928, 6929, 6930, 6931, 7700, 8570, 8571, 65535};
    constexpr int stages[] = {-1, 0, 1, 2, 77};
    constexpr int results[] = {0, 1, -8};
    for (unsigned short card : cards)
        for (int stage : stages)
            for (int result : results)
                for (int change = 0; change < 2; ++change)
                {
                    reset();
                    expectedCard = card;
                    source.cardID = card;
                    initial.payment.stage = stage;
                    initial.detail = 52;
                    nextStage = 9;
                    changes = change;
                    reply = result;
                    if (result < 0)
                        input = nullptr;
                    const bool found = card == 100 || card == 101 || card == 6929 ||
                                       card == 6930 || card == 7700 || card == 8570;
                    const bool invoked = found && (stage == 0 || stage == 1);
                    const int expected = !found || (stage == 1 && result);
                    if (dispatchChoiceStages(&source, input) != expected || !observed(invoked ? stage + 1 : 0))
                        return 2;
                    const bool switched = invoked && changes;
                    const int previous = switched ? nextStage : stage;
                    const int after = invoked && result ? (stage ? 0 : previous + 1) : previous;
                    const unsigned detail = invoked && result ? 0u : (switched ? 90u : 52u);
                    if (choiceState->payment.stage != after || choiceState->detail != detail)
                        return 2;
                    if (switched && (initial.payment.stage != stage || initial.detail != 52))
                        return 2;
                }
    return 0;
}

int testLife()
{
    constexpr int costs[] = {-1, 0, 1, 100, 101};
    constexpr int totals[] = {0, 1, 100, 101, 4000};
    for (int side = 0; side <= 1; ++side)
        for (int cost : costs)
            for (int life : totals)
                for (int waived = 0; waived <= 1; ++waived)
                    for (int change = 0; change < 3; ++change)
                    {
                        reset();
                        changes = change;
                        source.player = static_cast<unsigned short>(0xfffe + side);
                        source.unknown[2] = static_cast<unsigned short>(waived);
                        expectedSide = change == 2 && !waived ? 1 - side : side;
                        required = cost;
                        maskKey = 0xf177b761u;
                        secondKey = 0x9eb69413u;
                        board.players[expectedSide].encodedLife = static_cast<unsigned>(life) ^ static_cast<unsigned short>(maskKey);
                        board.players[1 - expectedSide].encodedLife = 7;
                        replacement.players[1 - expectedSide].encodedLife = 5;
                        const int charge = waived ? 0 : cost;
                        const bool rejected = charge != 0 && life <= charge;
                        lifeDuringTest = static_cast<unsigned>(life - charge);
                        reply = change ? -3 : 7;
                        const int result = checkSelectionAfterLifeCost(&source, input);
                        if (result != (rejected ? 0 : reply) || !observed(waived ? 2 : rejected ? 1 : 12))
                            return 3;
                        const int restored = change == 1 && !rejected ? 1 - expectedSide : expectedSide;
                        if ((lifeState->players[restored].encodedLife ^ static_cast<unsigned short>(*lifeMask)) != static_cast<unsigned>(life))
                            return 3;
                    }
    reset();
    board.players[0].encodedLife = 0x80000000u ^ static_cast<unsigned short>(maskKey);
    source.unknown[2] = 1;
    expectedSide = 0;
    lifeDuringTest = 0;
    reply = 0;
    if (checkSelectionAfterLifeCost(&source, input) || !observed(2) ||
        board.players[0].encodedLife != (0x80000000u ^ static_cast<unsigned short>(maskKey)))
        return 3;
    return 0;
}

int testCollection()
{
    constexpr unsigned filters[] = {0, 1, 0x10011001u, 0xe000e000u, 0xffffffffu};
    for (activeAtEntry = 0; activeAtEntry < 2; ++activeAtEntry)
        for (rowKind = 0; rowKind < 3; ++rowKind)
            for (unsigned bits : filters)
                for (int change = 0; change < 3; ++change)
                {
                    reset();
                    changes = change;
                    filter = bits;
                    depth = 11;
                    initial.fieldDepth = depth;
                    alternate.fieldDepth = 30;
                    board.turnPlayer = activeAtEntry;
                    registry.fieldTest = rowKind == 2 ? sampleField : nullptr;
                    records = 0;
                    if (collectFieldChoices(&source, input) != 1 || !observed(rowKind == 2 ? 12 : 1))
                        return 4;
                    unsigned count = 0;
                    unsigned turn = activeAtEntry;
                    for (unsigned pass = 0; pass < 2; ++pass)
                    {
                        const unsigned current = pass ^ turn;
                        for (unsigned position = 0; position < 13; ++position)
                            if (rowKind != 2 || ((bits >> (16 * current + position)) & 1u))
                                ++count;
                        if (change == 1 && count)
                            turn = 1 - activeAtEntry;
                    }
                    const bool moved = change == 2 && rowKind == 2;
                    if (count != records || initial.fieldDepth != (moved ? 12u : depth) ||
                        alternate.fieldDepth != (moved ? 29u : 30u))
                        return 4;
                }
    return 0;
}

int testBypass()
{
    constexpr int responses[] = {0, 1, -3};
    for (unsigned id = 0; id <= 65535; ++id)
        for (int bypass : responses)
            for (int response : responses)
            {
                reset();
                source.cardID = static_cast<unsigned short>(id);
                source.player = static_cast<unsigned short>(id % 2);
                firstReply = bypass;
                reply = response;
                const bool space = id == 8381 || id == 8889 || id == 12811 || id == 13536;
                const int sequence = !bypass ? 12 : space ? 13 : id == 15309 ? 14 : id == 17032 ? 15 : 1;
                const int expected = !bypass ? reply : sequence == 1 || reply ? 2 : 0;
                if (selectionCodeWithBypass(&source, input) != expected || !observed(sequence))
                    return 5;
            }
    return 0;
}

int testCount()
{
    constexpr int replies[] = {0, 1, -3};
    constexpr unsigned short pairs[] = {8899, 9412, 9827, 10975, 23007, 23837, 23868};
    for (unsigned id = 0; id <= 65535; ++id)
        for (int result : replies)
            for (int permission : replies)
            {
                reset();
                changes = result != 0;
                source.cardID = static_cast<unsigned short>(changes ? 1u : id);
                expectedCard = static_cast<int>(id);
                source.player = static_cast<unsigned short>(id % 2);
                source.unknown[1] = static_cast<unsigned short>(permission ? 0x8001 : 0x8000);
                expectedSide = permission ? 1 - source.player : source.player;
                firstReply = permission;
                reply = result;
                source.eventData = result ? 17u : 0u;
                threshold = id == 7166 ? 4 : id == 14344 ? static_cast<int>(source.eventData) : 1;
                for (unsigned short pair : pairs)
                    if (id == pair)
                        threshold = 2;
                const bool scan = permission && threshold;
                const int expected = scan && reply;
                if (meetsDeckSelectionCount(&source, input) != expected || !observed(scan ? 123 : 1))
                    return 6;
            }
    return 0;
}
}

extern "C" __declspec(dllexport) int runPriorityTests() noexcept
{
    int failure = testField();
    if (!failure)
        failure = testStages();
    if (!failure)
        failure = testLife();
    if (!failure)
        failure = testCollection();
    if (!failure)
        failure = testBypass();
    if (!failure)
        failure = testCount();
    return failure;
}
