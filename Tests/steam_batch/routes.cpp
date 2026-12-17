#include "routes.hpp"

namespace
{
using namespace steam_routes;
SelectionRow row{};
unsigned count, wrong;
int returned;
int visitors[4], sides[4], ids[4], variants[4];
unsigned masks[4], modes[4], initialMask;
CandidateTest predicates[4];
int* shared;
int parameters[4];
bool supplied[4];
bool checkArray;

int originalRule(int, int, int, int, const SelectionCard*, const int*) noexcept { ++wrong; return -1; }
int secondRule(int, int, int, int, const SelectionCard*, const int*) noexcept { ++wrong; return -2; }
int thirdRule(int, int, int, int, const SelectionCard*, const int*) noexcept { ++wrong; return -3; }
int fourthRule(int, int, int, int, const SelectionCard*, const int*) noexcept { ++wrong; return -4; }
constexpr CandidateTest rowRules[] = {originalRule, secondRule, thirdRule, fourthRule};

void reset(unsigned short cardID, short variant, short parameter, unsigned mask, int result, bool array = false)
{
    row.cardID = cardID;
    row.variant = variant;
    row.parameter = parameter;
    row.mask = mask;
    row.predicate = originalRule;
    initialMask = mask;
    returned = result;
    wrong = count = 0;
    shared = nullptr;
    checkArray = array;
}

// Both the row and shared parameter change between visits.
int capture(int which, int side, int id, int kind, CandidateTest test,
            int* value, unsigned flags, int options) noexcept
{
    if (count >= 4)
    {
        ++wrong;
        return -1;
    }
    visitors[count] = which;
    sides[count] = side;
    ids[count] = id;
    variants[count] = kind;
    predicates[count] = test;
    masks[count] = flags;
    modes[count] = static_cast<unsigned>(options);
    supplied[count] = value != nullptr;
    if (value)
    {
        if (shared && shared != value) ++wrong;
        shared = value;
        if (checkArray && count == 0 && (value[1] != 333 || value[2] != 0)) ++wrong;
        parameters[count] = *value;
        *value = 257 + static_cast<int>(count);
    }
    ++count;
    row.cardID = static_cast<unsigned short>(row.cardID + 5);
    row.variant = static_cast<short>(row.variant - 2);
    row.mask = initialMask ^ (24u * count);
    row.predicate = rowRules[count % 4];
    return returned + static_cast<int>(count) - 1;
}

bool observed(unsigned n, int which, int side, int id, int kind, CandidateTest predicate,
              unsigned mask, unsigned mode, bool hasParameter, int value)
{
    return n < count && visitors[n] == which && sides[n] == side && ids[n] == id &&
        variants[n] == kind && predicates[n] == predicate && masks[n] == mask &&
        modes[n] == mode && hasParameter == supplied[n] && (!hasParameter || parameters[n] == value);
}

bool completed(int reply, unsigned visits)
{
    return !wrong && count == visits && reply == returned + static_cast<int>(visits) - 1;
}
}

namespace steam_callbacks
{
extern "C" int scanGraveyard(int player, int cardID, int kind, CandidateTest test,
                             int* value, unsigned flags, int options) noexcept
{
    return capture(1, player, cardID, kind, test, value, flags, options);
}

extern "C" int scanDeck(int player, int cardID, int kind, CandidateTest test,
                             int* value, unsigned flags, int options) noexcept
{
    return capture(5, player, cardID, kind, test, value, flags, options);
}

}

namespace steam_routes
{
extern "C" int scanBanished(int player, int cardID, int kind, CandidateTest test,
                             int* value, unsigned flags, int options) noexcept
{
    return capture(2, player, cardID, kind, test, value, flags, options);
}

extern "C" int scanExtraDeck(int player, int cardID, int kind, CandidateTest test,
                             int* value, unsigned flags, int options) noexcept
{
    return capture(3, player, cardID, kind, test, value, flags, options);
}

extern "C" int filterRouteRow5775(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 1;
}

extern "C" int filterRouteRow7254(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 2;
}

extern "C" int filterRouteRow7449(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 3;
}

extern "C" int filterVisitRow20537(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 4;
}

extern "C" int filterRouteRow9498(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 5;
}

extern "C" int filterRouteRow10426(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 6;
}

extern "C" int filterRouteRow10568(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 7;
}

extern "C" int filterRouteRow10820(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 8;
}

extern "C" int filterRouteRow11177(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 9;
}

extern "C" int filterRouteRow11188(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 10;
}

extern "C" int filterRouteRow11594(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 11;
}

extern "C" int filterRouteRow12360(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 12;
}

extern "C" int filterRouteRow13478(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 13;
}

extern "C" int filterRouteRow13517(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 14;
}

extern "C" int filterRouteRow13557(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 15;
}

extern "C" int differentSelectionKey(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 16;
}

extern "C" int filterRouteRow13778(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 17;
}

extern "C" int filterRouteRow13789(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 18;
}

extern "C" int filterRouteRow13794(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 19;
}

extern "C" int filterRouteRow14416(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 20;
}

extern "C" int filterRouteRow14566(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 21;
}

extern "C" int filterRouteRow14606(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 22;
}

extern "C" int filterRouteRow14872(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 23;
}

extern "C" int filterRouteRow15032(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 24;
}

extern "C" int filterDeckRow15247(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 25;
}

extern "C" int filterRouteRow15540(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 26;
}

extern "C" int filterRouteRow15549(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 27;
}

extern "C" int filterRouteRow15586(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 28;
}

extern "C" int filterRouteRow16019(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 29;
}

extern "C" int filterRouteRow16421(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 30;
}

extern "C" int filterRouteGraveyardRow17171(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 31;
}

extern "C" int filterRouteDeckRow17171(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 32;
}

extern "C" int filterRouteRow17187(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 33;
}

extern "C" int filterRouteRow17807(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 34;
}

extern "C" int filterRouteRow18191(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 35;
}

extern "C" int filterRouteRow19221(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 36;
}

extern "C" int filterRouteRow19914(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 37;
}

extern "C" int filterRouteRow20801(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 38;
}

extern "C" int filterRouteRow21217(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 39;
}

extern "C" int filterRouteRow21472(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 40;
}

extern "C" int filterRouteRow21483(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 41;
}

extern "C" int filterRouteRow23519(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 42;
}

extern "C" int filterRouteRow24434(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 43;
}

extern "C" int filterRouteRow24435(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 44;
}

}

namespace
{
constexpr int players[] = {0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1};
constexpr unsigned inputs[] = {0x0u, 0x1u, 0x7u, 0x8u, 0xcu, 0xdu, 0x40u, 0x7fu, 0xffu, 0xffffu, 0x10000u, 0x80000000u, 0xffffffffu, 0x80000001u, 0x12345678u, 0x2u};
constexpr unsigned short cardIDs[] = {17111, 65535, 5862, 6929, 6930, 7029, 5999, 17111, 65535, 5862, 6929, 6930, 7029, 5999, 17111, 65535};
constexpr short kinds[] = {-32768, -1, 0, 32767, 321, -32768, -1, 0, 32767, 321, -32768, -1, 0, 32767, 321, -32768};
constexpr short rowParameters[] = {-1, 12, -77, 0, -1, 12, -77, 0, -1, 12, -77, 0, -1, 12, -77, 0};
constexpr unsigned flags[] = {0x0u, 0x60u, 0xffffffffu, 0x80808080u, 0xfu, 0x51230060u, 0x0u, 0x60u, 0xffffffffu, 0x80808080u, 0xfu, 0x51230060u, 0x0u, 0x60u, 0xffffffffu, 0x80808080u};
constexpr int answers[] = {-77, 0, 1, 91, -77, 0, 1, 91, -77, 0, 1, 91, -77, 0, 1, 91};
constexpr int expected1[] = {0, 12, -77, 0, 12, 12, -77, 0, 255, 12, -77, 0, 65535, 12, -77, 0};
constexpr int expected2[] = {17116, 4, 5867, 6934, 6935, 7034, 6004, 17116, 4, 5867, 6934, 6935, 7034, 6004, 17116, 4};
constexpr int expected3[] = {32766, -3, -2, 32765, 319, 32766, -3, -2, 32765, 319, 32766, -3, -2, 32765, 319, 32766};
constexpr unsigned expected4[] = {0x18u, 0x78u, 0xffffffe7u, 0x80808098u, 0x17u, 0x51230078u, 0x18u, 0x78u, 0xffffffe7u, 0x80808098u, 0x17u, 0x51230078u, 0x18u, 0x78u, 0xffffffe7u, 0x80808098u};
constexpr int expected5[] = {-1, 12, -77, 0, -1, 12, -77, 0, -1, 12, -77, 0, -1, 12, -77, 0};
constexpr int expected6[] = {1, 256, 1793, 2048, 3073, 3328, 16385, 32512, 65281, 65280, 1, 0, 65281, 256, 30721, 512};
constexpr int expected7[] = {17121, 9, 5872, 6939, 6940, 7039, 6009, 17121, 9, 5872, 6939, 6940, 7039, 6009, 17121, 9};
constexpr int expected8[] = {32764, -5, -4, 32763, 317, 32764, -5, -4, 32763, 317, 32764, -5, -4, 32763, 317, 32764};
constexpr unsigned expected9[] = {0x30u, 0x50u, 0xffffffcfu, 0x808080b0u, 0x3fu, 0x51230050u, 0x30u, 0x50u, 0xffffffcfu, 0x808080b0u, 0x3fu, 0x51230050u, 0x30u, 0x50u, 0xffffffcfu, 0x808080b0u};
constexpr int expected10[] = {0, 1, 7, 8, 12, 13, 64, 127, 255, 65535, 0, 0, 65535, 1, 22136, 2};
constexpr unsigned expected11[] = {0x200000u, 0x220060u, 0xffffffffu, 0x80b08080u, 0x38000fu, 0x513b0060u, 0xa00000u, 0xfe0060u, 0xffffffffu, 0xfffe8080u, 0x20000fu, 0x51230060u, 0xfffe0000u, 0x220060u, 0xffffffffu, 0x80a48080u};
constexpr unsigned expected12[] = {0x200030u, 0x220050u, 0xffffffcfu, 0x80b080b0u, 0x38003fu, 0x513b0050u, 0xa00030u, 0xfe0050u, 0xffffffcfu, 0xfffe80b0u, 0x20003fu, 0x51230050u, 0xfffe0030u, 0x220050u, 0xffffffcfu, 0x80a480b0u};
constexpr unsigned expected13[] = {0x1018u, 0x1078u, 0xffffffe7u, 0x80809098u, 0x1017u, 0x51231078u, 0x1018u, 0x1078u, 0xffffffe7u, 0x80809098u, 0x1017u, 0x51231078u, 0x1018u, 0x1078u, 0xffffffe7u, 0x80809098u};
constexpr unsigned expected14[] = {0x0u, 0x60u, 0xffffffffu, 0x80808080u, 0xfu, 0x51230060u, 0x0u, 0x60u, 0xffffffffu, 0x80808080u, 0x2000fu, 0x51230060u, 0xfffe0000u, 0x60u, 0xffffffffu, 0x80808080u};
constexpr int expected15[] = {254, 254, 248, 246, 242, 242, 190, 128, 0, 0, 254, 254, 0, 254, 134, 252};
constexpr int expected16[] = {0, 65537, 458752, 524289, 786432, 851969, 4194304, 8323073, 16711680, -65535, 0, 1, -65536, 65537, 1450704896, 131073};
}

extern "C" __declspec(dllexport) int runRoutesTests()
{
    using namespace steam_routes;
    int failures = 0;
    for (unsigned trial = 0; trial < 16; ++trial)
    {
        const int player = players[trial];
        const unsigned input = inputs[trial];
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeDeckAndGraveyardRow3518(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x4u, true, expected1[trial]) ||
            !observed(1, 1, player, expected2[trial], expected3[trial], rowRules[1], expected4[trial], 0xcu, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow4857(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x1001u, true, expected1[trial]) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x1000u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeDeckAndGraveyardRow4745(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x2u, true, expected1[trial]) ||
            !observed(1, 1, player, expected2[trial], expected3[trial], rowRules[1], expected4[trial], 0x4u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow5775(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow5775, flags[trial], 0x8u, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow5775, flags[trial], 0x9u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeBanishedRow6941(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 2, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x40u, true, expected1[trial]) ||
            !observed(1, 2, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x41u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow7010(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x4u, true, expected1[trial]) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x5u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow7254(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow7254, flags[trial], 0xcu, true, expected5[trial]) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow7254, flags[trial], 0xdu, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeBanishedRow7449(&row, player, static_cast<unsigned char>(input)), 2) ||
            !observed(0, 2, player, cardIDs[trial], kinds[trial], filterRouteRow7449, flags[trial], 0x0u, true, expected6[trial]) ||
            !observed(1, 2, player, cardIDs[trial], kinds[trial], filterRouteRow7449, flags[trial], 0x1u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow3493(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterVisitRow20537, flags[trial], 0x8u, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterVisitRow20537, flags[trial], 0x9u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeBanishedRow9498(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 2, player, cardIDs[trial], kinds[trial], filterRouteRow9498, flags[trial], 0x44u, true, static_cast<int>(input)) ||
            !observed(1, 2, player, cardIDs[trial], kinds[trial], filterRouteRow9498, flags[trial], 0x45u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow9606(&row, player, static_cast<unsigned short>(input)), 4) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x0u, true, expected1[trial]) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x1u, true, 257) ||
            !observed(2, 2, player, expected7[trial], expected8[trial], rowRules[2], expected9[trial], 0x40u, true, 258) ||
            !observed(3, 2, player, expected7[trial], expected8[trial], rowRules[2], expected9[trial], 0x41u, true, 259)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow10203(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x0u, true, expected1[trial]) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x1u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeDeckRow10426(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], filterRouteRow10426, flags[trial], 0x0u, true, static_cast<int>(input)) ||
            !observed(1, 5, player, expected2[trial], expected3[trial], filterRouteRow10426, expected4[trial], 0x1u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow10568(&row, player, static_cast<int>(input)), 4) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow10568, flags[trial], 0xcu, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow10568, flags[trial], 0xdu, true, 257) ||
            !observed(2, 2, 258, expected7[trial], expected8[trial], filterRouteRow10568, expected9[trial], 0x44u, true, 258) ||
            !observed(3, 2, 258, expected7[trial], expected8[trial], filterRouteRow10568, expected9[trial], 0x45u, true, 259)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow10799(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x4u, true, expected1[trial]) ||
            !observed(1, 2, player, expected2[trial], expected3[trial], rowRules[1], expected4[trial], 0x40u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow10820(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow10820, flags[trial], 0x44u, true, static_cast<int>(input)) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow10820, flags[trial], 0x45u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow11177(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow11177, flags[trial], 0x0u, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow11177, flags[trial], 0x1u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow11188(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow11188, flags[trial], 0x0u, true, static_cast<int>(input)) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow11188, flags[trial], 0x1u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow11416(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow10568, flags[trial], 0x8u, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow10568, flags[trial], 0x9u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow11594(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow11594, flags[trial], 0xcu, true, static_cast<int>(input)) ||
            !observed(1, 2, player, expected2[trial], expected3[trial], filterRouteRow11594, expected4[trial], 0x44u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow11852(&row, player, static_cast<int>(input)), 4) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow10568, flags[trial], 0x0u, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow10568, flags[trial], 0x1u, true, 257) ||
            !observed(2, 2, 258, expected7[trial], expected8[trial], filterRouteRow10568, expected9[trial], 0x40u, true, 258) ||
            !observed(3, 2, 258, expected7[trial], expected8[trial], filterRouteRow10568, expected9[trial], 0x41u, true, 259)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow12074(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x1u, true, expected1[trial]) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x0u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow12126(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow10820, flags[trial], 0x8000u, true, static_cast<int>(input)) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow10820, flags[trial], 0x8001u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow12360(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow12360, flags[trial], 0x8u, true, expected5[trial]) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow12360, flags[trial], 0x9u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeDeckAndGraveyardRow13478(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], filterRouteRow13478, flags[trial], 0x2u, true, expected10[trial]) ||
            !observed(1, 1, player, expected2[trial], expected3[trial], filterRouteRow13478, expected4[trial], 0x4u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeDeckAndGraveyardRow13517(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], filterRouteRow13517, flags[trial], 0x4u, true, static_cast<int>(input)) ||
            !observed(1, 1, player, expected2[trial], expected3[trial], filterRouteRow13517, expected4[trial], 0xcu, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeDeckAndGraveyardRow13557(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], filterRouteRow13557, flags[trial], 0x4u, true, static_cast<int>(input)) ||
            !observed(1, 1, player, expected2[trial], expected3[trial], filterRouteRow13557, expected4[trial], 0xcu, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow13667(&row, player, static_cast<unsigned short>(input)), 4) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow10568, expected11[trial], 0x0u, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow10568, expected11[trial], 0x1u, true, 257) ||
            !observed(2, 2, 258, expected7[trial], expected8[trial], filterRouteRow10568, expected12[trial], 0x40u, true, 258) ||
            !observed(3, 2, 258, expected7[trial], expected8[trial], filterRouteRow10568, expected12[trial], 0x41u, true, 259)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeDeckAndGraveyardRow13723(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], nullptr, flags[trial], 0x2u, false, 0) ||
            !observed(1, 1, player, expected2[trial], expected3[trial], differentSelectionKey, expected4[trial], 0x4u, true, expected10[trial])) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeDeckAndExtraDeckRow13778(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], filterRouteRow13778, flags[trial], 0x2u, true, static_cast<int>(input)) ||
            !observed(1, 3, player, expected2[trial], expected3[trial], filterRouteRow13778, expected13[trial], 0x80u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeDeckAndGraveyardRow13789(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], filterRouteRow13789, flags[trial], 0x4u, true, expected10[trial]) ||
            !observed(1, 1, player, expected2[trial], expected3[trial], filterRouteRow13789, expected4[trial], 0xcu, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow13794(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow13794, flags[trial], 0x0u, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow13794, flags[trial], 0x1u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeDeckAndGraveyardRow14140(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], filterRouteRow13478, flags[trial], 0x4u, true, expected10[trial]) ||
            !observed(1, 1, player, expected2[trial], expected3[trial], filterRouteRow13478, expected4[trial], 0xcu, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow14384(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], differentSelectionKey, flags[trial], 0x8u, true, static_cast<int>(input)) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], differentSelectionKey, flags[trial], 0x9u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow14416(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow14416, flags[trial], 0x0u, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow14416, flags[trial], 0x1u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeExtraDeckAndGraveyardRow14566(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 3, player, cardIDs[trial], kinds[trial], filterRouteRow14566, flags[trial], 0x0u, true, expected10[trial]) ||
            !observed(1, 1, player, expected2[trial], expected3[trial], filterRouteRow14566, expected4[trial], 0x4u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow14606(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow14606, flags[trial], 0x1001u, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow14606, flags[trial], 0x1000u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow14872(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow14872, flags[trial], 0xcu, true, static_cast<int>(input)) ||
            !observed(1, 2, player, expected2[trial], expected3[trial], filterRouteRow14872, expected4[trial], 0x44u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow15032(&row, player, static_cast<int>(input)), 4) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow15032, flags[trial], 0x0u, true, static_cast<int>(input)) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow15032, flags[trial], 0x1u, true, 257) ||
            !observed(2, 2, player, expected7[trial], expected8[trial], filterRouteRow15032, expected9[trial], 0x40u, true, 258) ||
            !observed(3, 2, player, expected7[trial], expected8[trial], filterRouteRow15032, expected9[trial], 0x41u, true, 259)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow15249(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterDeckRow15247, flags[trial], 0x2000u, true, static_cast<int>(input)) ||
            !observed(1, 2, player, expected2[trial], expected3[trial], filterDeckRow15247, expected4[trial], 0x440u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeDeckAndGraveyardRow15539(&row, player, input), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], filterRouteRow13478, expected14[trial], 0x4u, true, expected10[trial]) ||
            !observed(1, 1, player, expected2[trial], expected3[trial], filterRouteRow13478, expected14[trial], 0xcu, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial], true);
        if (!completed(routeDeckAndGraveyardRow15540(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], filterRouteRow15540, 0x2u, 0x2u, true, 205) ||
            !observed(1, 1, player, expected2[trial], 11324, nullptr, 0xeu, 0x4u, false, 0)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow15549(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow15549, flags[trial], 0xcu, true, static_cast<int>(input)) ||
            !observed(1, 2, player, expected2[trial], expected3[trial], filterRouteRow15549, expected4[trial], 0x44u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow15586(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow15586, flags[trial], 0x8000u, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow15586, flags[trial], 0x8001u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow16019(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow16019, flags[trial], 0x4u, true, static_cast<int>(input)) ||
            !observed(1, 2, player, expected2[trial], expected3[trial], filterRouteRow16019, expected4[trial], 0x40u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow16039(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], differentSelectionKey, flags[trial], 0x4u, true, expected10[trial]) ||
            !observed(1, 2, player, expected2[trial], expected3[trial], differentSelectionKey, expected4[trial], 0x40u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeDeckAndExtraDeckRow16421(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], filterRouteRow16421, flags[trial], 0x80u, true, static_cast<int>(input)) ||
            !observed(1, 3, player, expected2[trial], expected3[trial], filterRouteRow16421, expected4[trial], 0x200u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow17171(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteGraveyardRow17171, flags[trial], 0x8u, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteGraveyardRow17171, flags[trial], 0x9u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeDeckAndExtraDeckRow17171(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], filterRouteDeckRow17171, flags[trial], 0x0u, true, expected10[trial]) ||
            !observed(1, 3, player, expected2[trial], expected3[trial], filterRouteDeckRow17171, expected4[trial], 0x0u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow17187(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow17187, flags[trial], 0x1001u, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow17187, flags[trial], 0x1000u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow17762(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow14872, flags[trial], 0x1001u, true, 6) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow14872, flags[trial], 0x1000u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow17807(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow17807, flags[trial], 0xcu, true, static_cast<int>(input)) ||
            !observed(1, 2, player, expected2[trial], expected3[trial], filterRouteRow17807, expected4[trial], 0x44u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeBanishedRow18158(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 2, player, cardIDs[trial], kinds[trial], filterRouteRow14872, flags[trial], 0x44u, true, 6) ||
            !observed(1, 2, player, cardIDs[trial], kinds[trial], filterRouteRow14872, flags[trial], 0x45u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeBanishedRow18191(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 2, player, cardIDs[trial], kinds[trial], filterRouteRow18191, flags[trial], 0x0u, true, player) ||
            !observed(1, 2, player, cardIDs[trial], kinds[trial], filterRouteRow18191, flags[trial], 0x1u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow18313(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], rowRules[0], flags[trial], 0x5u, true, expected1[trial]) ||
            !observed(1, 2, player, expected2[trial], expected3[trial], rowRules[1], expected4[trial], 0x41u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow19221(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow19221, flags[trial], 0xcu, true, static_cast<int>(input)) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow19221, flags[trial], 0xdu, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow19623(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow14872, flags[trial], 0x4u, true, expected15[trial]) ||
            !observed(1, 2, player, expected2[trial], expected3[trial], filterRouteRow14872, expected4[trial], 0x40u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow19914(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow19914, flags[trial], 0x0u, true, expected10[trial]) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow19914, flags[trial], 0x1u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardRow20801(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow20801, flags[trial], 0x0u, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow20801, flags[trial], 0x1u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeDeckAndExtraDeckRow21217(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], filterRouteRow21217, flags[trial], 0x0u, true, static_cast<int>(input)) ||
            !observed(1, 3, player, expected2[trial], expected3[trial], filterRouteRow21217, expected4[trial], 0x0u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeDeckAndGraveyardRow21472(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], kinds[trial], filterRouteRow21472, flags[trial], 0x2u, true, expected10[trial]) ||
            !observed(1, 1, player, expected2[trial], expected3[trial], filterRouteRow21472, expected4[trial], 0x4u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow21483(&row, player, static_cast<int>(input)), 4) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow21483, flags[trial], 0x0u, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow21483, flags[trial], 0x1u, true, 257) ||
            !observed(2, 2, 258, expected7[trial], expected8[trial], filterRouteRow21483, expected9[trial], 0x40u, true, 258) ||
            !observed(3, 2, 258, expected7[trial], expected8[trial], filterRouteRow21483, expected9[trial], 0x41u, true, 259)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow23519(&row, player, static_cast<int>(input)), 4) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow23519, flags[trial], 0x8004u, true, player) ||
            !observed(1, 1, player, cardIDs[trial], kinds[trial], filterRouteRow23519, flags[trial], 0x8005u, true, 257) ||
            !observed(2, 2, 258, expected7[trial], expected8[trial], filterRouteRow23519, expected9[trial], 0x240u, true, 258) ||
            !observed(3, 2, 258, expected7[trial], expected8[trial], filterRouteRow23519, expected9[trial], 0x241u, true, 259)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeBanishedRow24434(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 2, player, cardIDs[trial], kinds[trial], filterRouteRow24434, flags[trial], 0x44u, true, expected16[trial]) ||
            !observed(1, 2, player, cardIDs[trial], kinds[trial], filterRouteRow24434, flags[trial], 0x45u, true, 257)) ++failures;
        reset(cardIDs[trial], kinds[trial], rowParameters[trial], flags[trial], answers[trial]);
        if (!completed(routeGraveyardAndBanishedRow24435(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], kinds[trial], filterRouteRow24435, flags[trial], 0x4u, true, expected10[trial]) ||
            !observed(1, 2, player, expected2[trial], expected3[trial], filterRouteRow24435, expected4[trial], 0x40u, true, 257)) ++failures;
    }
    return failures;
}
