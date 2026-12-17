#include "steam_callbacks.hpp"

// Standalone controls for the field and payment proposals. These definitions supply
// dependencies only to the isolated test DLL. No runtime library is required.
namespace steam_callbacks
{
namespace
{
    DuelState board;
    EffectState context;
    Effect effect;
    int calls;
    int reply;
    int excluded;
    int count;
    int overrideResult;
    int ownResult;
    unsigned expectedMask;
    int expectedParameter;
    int expectedMode;
    bool valid;

    void resetCalls()
    {
        calls = 0;
        valid = true;
    }

    int candidate(int, int, int, int, const SelectionCard*, const int*) noexcept
    {
        return 9;
    }

    int inspectScan(int player, int card, int variant, CandidateTest test,
                    int* key, unsigned mask, int mode) noexcept
    {
        ++calls;
        valid = valid && player == effect.player && card == 61023 &&
                variant == -123 && test == (effect.player ? candidate : nullptr) && key &&
                *key == expectedParameter && mask == 0x81234567u && mode == expectedMode;
        if (key)
            *key = 11;
        return reply;
    }
}

DuelState* duelState = &board;
EffectState* effectState = &context;

extern "C" int cardLevel(int player, int zone, int index) noexcept
{
    ++calls;
    valid = valid && player == effect.player && zone == 15 && index == 23;
    excluded = 5;
    return reply;
}

extern "C" int testField(const Effect* source, int player, int position,
                         unsigned mask, int first, unsigned second) noexcept
{
    ++calls;
    valid = valid && source == &effect && player == 1 - effect.player &&
            position == 7 && mask == expectedMask && first == 0 && second == 0;
    return reply;
}

extern "C" int bypassPayment(const Effect* source) noexcept
{
    valid = valid && source == &effect && calls == 0;
    ++calls;
    return overrideResult;
}

extern "C" int discardCount(const Effect* source) noexcept
{
    valid = valid && source == &effect && calls == 1;
    ++calls;
    return count;
}

extern "C" void requestDiscard(int player, int amount, int mode) noexcept
{
    valid = valid && calls == 2 && player == effect.player && amount == count && mode == 0;
    ++calls;
}

extern "C" int hasFieldChoice(const Effect* source, int player) noexcept
{
    valid = valid && source == &effect &&
            player == (calls == 0 ? 1 - effect.player : effect.player);
    ++calls;
    return calls == 1 ? reply : ownResult;
}

extern "C" int scanDeck(int player, int card, int variant, CandidateTest test,
                        int* key, unsigned mask, int mode) noexcept
{
    valid = valid && expectedMode == 4;
    return inspectScan(player, card, variant, test, key, mask, mode);
}

extern "C" int scanGraveyard(int player, int card, int variant, CandidateTest test,
                             int* key, unsigned mask, int mode) noexcept
{
    valid = valid && expectedMode == 4096;
    return inspectScan(player, card, variant, test, key, mask, mode);
}

extern "C" __declspec(dllexport) int runFieldTests() noexcept
{
    const int answers[] = {0, 5, -7};
    const int amounts[] = {-1, 0, 1, 2};
    const short parameters[] = {-32768, -2, -1, 0, 32767};
    const unsigned masks[] = {4114, 16401, 4210};
    const unsigned flagTests[] = {0, 0x20000000, 0x40000000, 0x80000000u, 0xffffffffu};
    SelectionRow row{};
    row.cardID = 61023;
    row.variant = -123;
    row.mask = 0x81234567u;

    for (unsigned short side = 0; side < 2; ++side)
    {
        effect.player = side;
        const unsigned short suppliedKey = side ? 65535 : 4673;
        row.predicate = side ? candidate : nullptr;
        for (int answer : answers)
        {
            reply = answer;
            resetCalls();
            excluded = 0;
            if (excludeMatchingLevel(side, 15, 23, 0, nullptr, &excluded) != (answer != 5)
                || !valid || calls != 1)
                return 20;

            for (int index = 0; index < 3; ++index)
            {
                resetCalls();
                expectedMask = masks[index];
                const int result = index == 0 ? opposingMonsterZone(&effect, 1 - side, 7)
                                 : index == 1 ? ownMonsterZone(&effect, 1 - side, 7)
                                              : opposingField(&effect, 1 - side, 7);
                if (result != answer || !valid || calls != 1)
                    return 21 + index;
            }

            overrideResult = answer;
            for (int amount : amounts)
            {
                resetCalls();
                count = amount;
                const int expectedCalls = answer ? 1 : (amount > 0 ? 3 : 2);
                if (requestHandPayment(&effect, nullptr) != 1 || !valid || calls != expectedCalls)
                    return 24;
            }

            for (int own : answers)
            {
                resetCalls();
                ownResult = own;
                const int expected = answer && own ? 2 : 0;
                if (requireBothFields(&effect, nullptr) != expected || !valid ||
                    calls != (answer ? 2 : 1))
                    return 26;
            }

            for (short parameter : parameters)
            {
                row.parameter = parameter;
                expectedParameter = parameter == -1 ? suppliedKey : parameter;
                resetCalls();
                expectedMode = 4096;
                if (searchGraveyard(&row, side, suppliedKey) != answer || !valid ||
                    calls != 1 || row.parameter != parameter)
                    return 28;
                resetCalls();
                expectedMode = 4;
                if (searchDeck(&row, side, suppliedKey) != answer || !valid ||
                    calls != 1 || row.parameter != parameter)
                    return 29;
            }
        }

        context.activeEffect = nullptr;
        if (excludeSourceInstance(0, 0, 0, 0, nullptr, nullptr) != 1)
            return 25;
        context.activeEffect = &effect;
        effect.unknown[7] = static_cast<unsigned short>(510 + side);
        SelectionCard card{};
        for (unsigned value = 0; value < 65536; ++value)
        {
            card.flags = static_cast<unsigned short>(value);
            const int expected = (value & 0xff01u) != 0xff00u + side;
            if (excludeSourceInstance(0, 0, 0, 0, &card, nullptr) != expected)
                return 25;
        }

        effect.cardID = 24425;
        effect.player = static_cast<unsigned short>(0xfffe + side);
        effect.unknown[7] = static_cast<unsigned short>(0xfffe + side);
        effect.position = static_cast<unsigned short>(12 * side);
        auto& slot = board.players[side].positions[effect.position];
        for (unsigned short id = 24424; id <= 24425; ++id)
        {
            board.instances[510 + side].cardID = id;
            for (unsigned flags : flagTests)
            {
                slot.flags = flags;
                for (unsigned status = 0; status < 4; ++status)
                {
                    slot.status = status;
                    const int expected = id == 24425 && (flags == 0x40000000 || flags == 0xffffffffu)
                                         && (status == 1 || status == 3);
                    if (checkSourceFlags(&effect, nullptr) != expected)
                        return 27;
                }
            }
        }
        slot.flags = 0;
    }
    return 0;
}
}
