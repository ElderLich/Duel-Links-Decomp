#include "search.hpp"

// The visitors record every argument and overwrite the local key.
// No predicate may be evaluated by the wrapper itself.
namespace
{
using namespace steam_search;
// Identify the visitors by the zone numbers supplied to their predicates.
constexpr int hand = 13;
constexpr int extra = 14;
constexpr int deck = 15;
constexpr int graveyard = 16;
constexpr int banished = 17;
SelectionRow row{};
int side;
int result;
int value;
int slotIndex;
int expectedVisitor;
int expectedMode;
int expectedKey;
unsigned expectedMask;
CandidateTest expectedTest;
bool valid;
int calls;

int rowTest(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 0;
}

void expect(int kind, int mode, int parameter, CandidateTest test, unsigned mask)
{
    valid = true;
    calls = 0;
    expectedVisitor = kind;
    expectedMode = mode;
    expectedKey = parameter;
    expectedTest = test;
    expectedMask = mask;
}

int record(int kind, int player, int id, int variant, CandidateTest test,
           int* key, unsigned mask, int mode)
{
    ++calls;
    valid = valid && kind == expectedVisitor && test == expectedTest && player == side &&
            id == 63571 && variant == -123 && key && *key == expectedKey &&
            mask == expectedMask && mode == expectedMode;
    if (key)
        *key = 101;
    return result;
}

bool passed(int answer)
{
    return valid && calls == 1 && answer == result;
}
}

namespace steam_callbacks
{
extern "C" int checkHandSlot(unsigned player, int id, int slot, int variant,
                             CandidateTest test, int* key, unsigned mask, unsigned mode) noexcept
{
    valid = valid && slot == slotIndex;
    return record(hand, static_cast<int>(player), id, variant, test, key, mask,
                  static_cast<int>(mode));
}

extern "C" int scanDeck(int player, int id, int variant, CandidateTest test,
                        int* key, unsigned mask, int mode) noexcept
{
    return record(deck, player, id, variant, test, key, mask, mode);
}

extern "C" int scanGraveyard(int player, int id, int variant, CandidateTest test,
                             int* key, unsigned mask, int mode) noexcept
{
    return record(graveyard, player, id, variant, test, key, mask, mode);
}
}

namespace steam_state
{
extern "C" int differentSelectionKey(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 10;
}
}

namespace steam_search
{
extern "C" int scanExtraDeck(int player, int id, int variant, CandidateTest test,
                             int* key, unsigned mask, int mode) noexcept
{
    return record(extra, player, id, variant, test, key, mask, mode);
}

extern "C" int scanBanished(int player, int id, int variant, CandidateTest test,
                            int* key, unsigned mask, int mode) noexcept
{
    return record(banished, player, id, variant, test, key, mask, mode);
}

extern "C" int extraDeckRule(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 1;
}

extern "C" int graveyardCardRule(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 2;
}

extern "C" int deckPermissionRule(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 3;
}

extern "C" int extraDeckMaskedRule(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 4;
}

extern "C" int extraDeckGroupRule(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 5;
}

extern "C" int extraDeckPropertyRule(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 6;
}

extern "C" int deckIdentityRule(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 7;
}

extern "C" int deckFlagRule(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 8;
}

extern "C" int graveyardPairRule(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 9;
}
}

namespace
{
int testEach()
{
    const unsigned short supplied = static_cast<unsigned short>(value);
    const int parameter = row.parameter == -1 ? supplied : row.parameter;
    const unsigned mask = row.mask;
    const unsigned player = static_cast<unsigned>(side);
    expect(graveyard, 12, parameter, row.predicate, mask);
    if (!passed(searchGraveyardMode12(&row, side, supplied)))
        return 1;
    expect(banished, 68, parameter, row.predicate, mask);
    if (!passed(searchBanishedMode68(&row, side, supplied)))
        return 2;
    expect(graveyard, 4097, parameter, row.predicate, mask);
    if (!passed(searchOpposingGraveyard(&row, side, supplied)))
        return 3;
    expect(extra, 2, parameter, row.predicate, mask);
    if (!passed(searchExtraDeckModeTwo(&row, side, supplied)))
        return 4;
    expect(hand, 32, row.parameter, row.predicate, mask);
    if (!passed(checkHandSlotMode32(&row, player, slotIndex)))
        return 5;
    expect(extra, 256, value, extraDeckRule, mask | 1792u);
    if (!passed(searchExtraDeckWithRule(&row, side, value)))
        return 6;
    expect(hand, 4, row.parameter, row.predicate, mask);
    if (!passed(checkHandSlotModeFour(&row, player, slotIndex)))
        return 7;
    expect(graveyard, 0, value, graveyardCardRule, mask);
    if (!passed(searchGraveyardByCard(&row, side, value)))
        return 8;
    expect(banished, 64, parameter, row.predicate, mask);
    if (!passed(searchBanishedMode64(&row, side, supplied)))
        return 9;
    expect(deck, 0, value, deckPermissionRule, mask);
    if (!passed(searchDeckByPermission(&row, side, value)))
        return 10;
    const int stripped = (value & 0x0fffffff) | (value & (-1073741824));
    expect(extra, 8448, stripped, extraDeckMaskedRule, mask | 2304u);
    if (!passed(searchExtraDeckWithMaskedKey(&row, side, value)))
        return 11;
    expect(extra, 8448, value, extraDeckGroupRule, mask | 2304u);
    if (!passed(searchExtraDeckByGroup(&row, side, value)))
        return 12;
    expect(banished, 68, value, differentSelectionKey, mask);
    if (!passed(searchOtherBanishedMode68(&row, side, value)))
        return 13;
    expect(extra, 4098, value, extraDeckPropertyRule, mask);
    if (!passed(searchExtraDeckByProperty(&row, side, value)))
        return 14;
    expect(banished, 64, value, differentSelectionKey, mask);
    if (!passed(searchOtherBanishedMode64(&row, side, value)))
        return 15;
    expect(deck, 0, value, deckIdentityRule, mask);
    if (!passed(searchDeckByIdentity(&row, side, value)))
        return 16;
    expect(deck, 0, supplied, deckFlagRule, mask);
    if (!passed(searchDeckByFlags(&row, side, supplied)))
        return 17;
    expect(banished, 128, parameter, row.predicate, mask);
    if (!passed(searchBanishedMode128(&row, side, supplied)))
        return 18;
    expect(banished, 132, parameter, row.predicate, mask);
    if (!passed(searchBanishedMode132(&row, side, supplied)))
        return 19;
    expect(graveyard, 0, value, graveyardPairRule, mask);
    if (!passed(searchGraveyardByPair(&row, side, value)))
        return 20;
    return 0;
}
}

extern "C" __declspec(dllexport) int runSearchTests() noexcept
{
    constexpr short parameters[] = {-32768, -2, -1, 0, 32767};
    constexpr unsigned masks[] = {0, 0x80000022u, 0xffffffffu};
    constexpr int keys[] = {0, 4673, 65535, 0x12345678, 0x23456789, 0x71234567, -1};
    constexpr int replies[] = {0, 7, -9};
    row.cardID = 63571;
    row.variant = -123;
    for (side = 0; side <= 1; ++side)
    {
        row.predicate = side ? rowTest : nullptr;
        slotIndex = side ? 57 : -3;
        for (short parameter : parameters)
        {
            row.parameter = parameter;
            for (unsigned flags : masks)
            {
                row.mask = flags;
                for (int supplied : keys)
                {
                    value = supplied;
                    for (int answer : replies)
                    {
                        result = answer;
                        const int failure = testEach();
                        if (failure)
                            return failure;
                        if (row.parameter != parameter || row.mask != flags || value != supplied)
                            return 21;
                    }
                }
            }
        }
    }
    return 0;
}
