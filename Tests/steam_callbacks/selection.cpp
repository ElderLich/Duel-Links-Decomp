#include "steam_callbacks.hpp"

// These dependencies are test doubles for this fixture only.
namespace steam_callbacks
{
namespace
{
DuelState state;
EffectState current;
Effect source;
Effect selected;
SelectionRow rule;
AdmissionRow checks;
EffectInput* expectedInput;
int sequence;
bool valid;
int early;
int later;
int reply;
unsigned expectedSide;
int expectedParameter;
unsigned expectedMode;
int positions;
unsigned coverage;

void reset() noexcept
{
    sequence = 0;
    valid = true;
    ++coverage;
}

void called(int step, bool correct) noexcept
{
    sequence = sequence * 10 + step;
    if (!correct)
        valid = false;
}

bool same(Effect* effect, EffectInput* input) noexcept
{
    return effect == &source && input == expectedInput;
}

int first(Effect* effect, EffectInput* input) noexcept
{
    called(2, same(effect, input));
    return early;
}

int second(Effect* effect, EffectInput* input) noexcept
{
    called(3, same(effect, input));
    return later;
}

int third(Effect* effect, EffectInput* input) noexcept
{
    called(4, same(effect, input));
    return reply;
}

int candidate(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    // This predicate is passed to the shared helper, never evaluated by a wrapper.
    valid = false;
    return 0;
}
}

DuelState* duelState = &state;
EffectState* effectState = &current;

extern "C" int testField(const Effect* effect, int player, int slot, unsigned mask,
                         int parameter, unsigned flags) noexcept
{
    called(1, effect == &source && player == 1 && slot == 12 &&
              mask == 6210 && parameter == 0 && flags == 0);
    return reply;
}

extern "C" int hasAdmissionException(Effect* effect) noexcept
{
    called(1, effect == &source);
    return early;
}

extern "C" int checkCardCondition(Effect* effect, EffectInput* input) noexcept
{
    called(2, same(effect, input));
    return later;
}

extern "C" int checkHandSlot(unsigned side, int id, int slot, int variant,
                             CandidateTest test, int* value, unsigned mask, unsigned mode) noexcept
{
    called(1, side == expectedSide && id == 65535 && slot == -3 && variant == -32768 &&
              test == rule.predicate && value && *value == expectedParameter &&
              mask == 0x81000011u && mode == expectedMode);
    if (value)
        *value = 113;
    return reply;
}

extern "C" int checkAdmission(Effect* effect, EffectInput* input) noexcept
{
    called(1, same(effect, input));
    // Admission may alter the descriptor. Only the original side should survive.
    effect->player ^= 1;
    effect->cardID = 33;
    return early;
}

extern "C" int selectionVariant(Effect* effect) noexcept
{
    called(2, effect == &source && effect->cardID == 33);
    effect->cardID = 65534;
    return -2;
}

extern "C" int findSelection(Effect* effect, unsigned player, int id, unsigned variant) noexcept
{
    called(3, effect == &source && player == expectedSide && id == 65534 && variant == 0xfffffffeu);
    return later;
}

extern "C" const AdmissionRow* findAdmissionRow(int id, int ordinal) noexcept
{
    called(1, id == source.cardID && ordinal == 1);
    return id == 0 ? nullptr : &checks;
}

extern "C" int countOpenZones(unsigned side, int start, int a, int b, int c, int d, int e, int* count) noexcept
{
    called(1, side == expectedSide && start == 7 && !a && !b && !c && !d && !e && count);
    if (count)
        *count = positions;
    return positions > 0 ? 0 : 99;
}

extern "C" int chooseMode(Effect* effect, EffectInput* input, int mode) noexcept
{
    called(1, same(effect, input) && mode == 0);
    return reply;
}

extern "C" int runPayment(Effect* effect, EffectInput* input, int key) noexcept
{
    called(2, same(effect, input) && key == 0);
    return reply;
}

extern "C" int checkPhase(unsigned side, unsigned id, int mode, int flags) noexcept
{
    called(1, side == expectedSide && id == 65537 && mode == -7 && flags == 37);
    return reply;
}

extern "C" __declspec(dllexport) int runSelectionTests() noexcept
{
    coverage = 0;
    checks.first = first;
    checks.second = second;
    checks.third = third;
    rule.cardID = 65535;
    rule.variant = -32768;
    rule.mask = 0x81000011u;
    selected.choice = 65534;
    const int results[] = {0, 1, -7, 42};
    for (int result : results)
    {
        reply = result;
        reset();
        if (matchesOpposingSpellZone(&source, 1, 12) != result || !valid || sequence != 1)
            return 101;
        for (int present = 0; present != 2; ++present)
        {
            // Opaque identity only. None of the helpers may dereference the input.
            expectedInput = present ? static_cast<EffectInput*>(static_cast<void*>(&selected)) : nullptr;
            reset();
            if (runDefaultChoice(&source, expectedInput) != result || !valid || sequence != 1)
                return 102;
            reset();
            if (runDefaultPayment(&source, expectedInput) != result || !valid || sequence != 2)
                return 103;

            for (int a : results)
            {
                for (int b : results)
                {
                    early = a;
                    later = b;
                    reset();
                    if (admitsWithException(&source, expectedInput) != (a != 0 || b != 0)
                        || !valid || sequence != (a ? 1 : 12))
                        return 104;

                    for (int hasRow = 0; hasRow != 2; ++hasRow)
                    {
                        source.cardID = hasRow ? 65535 : 0;
                        reset();
                        const int got = checkSecondAdmissionRow(&source, expectedInput);
                        const int trace = !hasRow ? 1 : !a ? 12 : !b ? 123 : 1234;
                        if (!valid || sequence != trace || got != (hasRow && a && b ? result : 0))
                            return 105;
                    }

                    for (unsigned side = 0; side < 4; ++side)
                    {
                        source.player = static_cast<unsigned short>(side);
                        source.unknown[1] = static_cast<unsigned short>(present ? 0x8001 : 0x8000);
                        expectedSide = present ? 1u - (side % 2) : side % 2;
                        reset();
                        if (hasAvailableSelection(&source, expectedInput) != (a != 0 && b != 0)
                            || !valid || sequence != (a ? 123 : 1))
                            return 106;
                    }
                }
            }

            current.activeEffect = present ? &selected : nullptr;
            rule.predicate = present ? candidate : nullptr;
            const short parameters[] = {-32768, -2, -1, 0, 32767};
            for (short value : parameters)
            {
                rule.parameter = value;
                for (unsigned player = 0; player != 2; ++player)
                {
                    expectedSide = player;
                    expectedParameter = value;
                    expectedMode = 2;
                    reset();
                    if (checkFixedHandSelection(&rule, player, -3) != result || !valid ||
                        sequence != 1 || rule.parameter != value)
                        return 107;

                    if (value == -1)
                        expectedParameter = present ? 65534 : 0;
                    expectedMode = 0;
                    reset();
                    if (checkStoredHandSelection(&rule, player, -3) != result || !valid ||
                        sequence != 1 || rule.parameter != value)
                        return 108;
                }
            }
        }

        const unsigned sides[] = {0, 1, 2, 0x80000001u};
        for (unsigned player : sides)
        {
            for (unsigned flag : sides)
            {
                state.sideFlag = flag;
                expectedSide = player ^ flag;
                reset();
                if (checkPhaseForSide(player, 65537, -7, 37) != result || !valid || sequence != 1)
                    return 109;
            }
        }
    }

    // Check the whole card-number domain against a separate list of boundaries.
    const unsigned exceptions[] = {20242, 20424, 21178, 22998, 23016};
    for (unsigned id = 0; id <= 65535; ++id)
    {
        source.cardID = static_cast<unsigned short>(id);
        int minimum = 1;
        for (unsigned special : exceptions)
            if (id == special)
                ++minimum;
        for (unsigned side = 0; side < 4; ++side)
        {
            source.player = static_cast<unsigned short>(side & 1);
            source.unknown[1] = static_cast<unsigned short>(0xfffe + (side >> 1));
            expectedSide = side == 1 || side == 2 ? 1u : 0u;
            for (positions = -1; positions <= 2; ++positions)
            {
                reset();
                if (hasSpellTrapSpace(&source) != (positions >= minimum) || !valid || sequence != 1)
                    return 110;
            }
        }
    }
    return coverage == 1049716u ? 0 : 111;
}
}
