#include "pairs.hpp"

namespace
{
using namespace steam_pairs;
SelectionRow row{};
unsigned count, wrong;
int returned;
int visitors[4], sides[4], ids[4], slots[4], variants[4];
unsigned masks[4], modes[4], initialMask;
CandidateTest predicates[4];

void reset(unsigned short cardID, short variant, unsigned mask, int result)
{
    row.cardID = cardID;
    row.variant = variant;
    row.mask = mask;
    initialMask = mask;
    returned = result;
    wrong = count = 0;
}

// Change the live row between visits so that caching and reloading differ.
int capture(int which, int side, int id, int slot, int kind, CandidateTest test,
            int* value, unsigned flags, unsigned options) noexcept
{
    if (count >= 4 || value)
    {
        ++wrong;
        return -1;
    }
    visitors[count] = which;
    sides[count] = side;
    ids[count] = id;
    slots[count] = slot;
    variants[count] = kind;
    predicates[count] = test;
    masks[count] = flags;
    modes[count] = options;
    ++count;
    row.cardID = static_cast<unsigned short>(row.cardID + 5);
    row.variant = static_cast<short>(row.variant - 2);
    row.mask = initialMask ^ (24u * count);
    return returned + static_cast<int>(count) - 1;
}

bool observed(unsigned n, int which, int side, int id, int slot, int kind,
              CandidateTest predicate, unsigned mask, unsigned mode)
{
    return n < count && visitors[n] == which && sides[n] == side && ids[n] == id &&
        slots[n] == slot && variants[n] == kind && predicates[n] == predicate &&
        masks[n] == mask && modes[n] == mode;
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
    return capture(1, player, cardID, 0, kind, test,
                   value, flags, static_cast<unsigned>(options));
}

extern "C" int checkHandSlot(unsigned player, int cardID, int slot, int kind, CandidateTest test,
                             int* value, unsigned flags, unsigned options) noexcept
{
    return capture(4, static_cast<int>(player), cardID, slot, kind, test,
                   value, flags, options);
}

extern "C" int scanDeck(int player, int cardID, int kind, CandidateTest test,
                             int* value, unsigned flags, int options) noexcept
{
    return capture(5, player, cardID, 0, kind, test,
                   value, flags, static_cast<unsigned>(options));
}

}

namespace steam_pairs
{
extern "C" int scanBanished(int player, int cardID, int kind, CandidateTest test,
                             int* value, unsigned flags, int options) noexcept
{
    return capture(2, player, cardID, 0, kind, test,
                   value, flags, static_cast<unsigned>(options));
}

extern "C" int scanExtraDeck(int player, int cardID, int kind, CandidateTest test,
                             int* value, unsigned flags, int options) noexcept
{
    return capture(3, player, cardID, 0, kind, test,
                   value, flags, static_cast<unsigned>(options));
}

extern "C" int filterVisitRow7461(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 1;
}

extern "C" int filterVisitRow7642(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 2;
}

extern "C" int filterBanishedRow11498(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 3;
}

extern "C" int filterVisitRow12263(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 4;
}

extern "C" int filterVisitRow13067(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 5;
}

extern "C" int filterBanishedRow10602(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 6;
}

extern "C" int filterBanishedRow19827(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 7;
}

extern "C" int deckPermissionRule(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 8;
}

extern "C" int filterVisitRow14066(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 9;
}

extern "C" int filterVisitRow14195(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 10;
}

extern "C" int filterGraveyardRow15243(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 11;
}

extern "C" int filterVisitRow17167(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 12;
}

extern "C" int filterDeckRow17825(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 13;
}

extern "C" int filterVisitRow19203(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 14;
}

extern "C" int filterVisitRow19745(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 15;
}

extern "C" int filterVisitRow20537(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 16;
}

extern "C" int filterVisitRow21185(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 17;
}

extern "C" int filterVisitRow21346(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 18;
}

extern "C" int filterVisitRow23149(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++wrong;
    return 19;
}

}

namespace
{
constexpr int players[] = {0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1};
constexpr unsigned inputs[] = {0x0u, 0x1u, 0x7u, 0x8u, 0xcu, 0xdu, 0x40u, 0x7fu, 0xffu, 0xffffu, 0x10000u, 0x80000000u, 0xffffffffu, 0x80000001u, 0x12345678u, 0x2u};
constexpr unsigned short cardIDs[] = {17111, 65535, 5862, 6929, 6930, 7029, 5999, 17111, 65535, 5862, 6929, 6930, 7029, 5999, 17111, 65535};
constexpr short kinds[] = {-32768, -1, 0, 32767, 321, -32768, -1, 0, 32767, 321, -32768, -1, 0, 32767, 321, -32768};
constexpr unsigned flags[] = {0x0u, 0x60u, 0xffffffffu, 0x80808080u, 0xfu, 0x51230060u, 0x0u, 0x60u, 0xffffffffu, 0x80808080u, 0xfu, 0x51230060u, 0x0u, 0x60u, 0xffffffffu, 0x80808080u};
constexpr int answers[] = {-77, 0, 1, 91, -77, 0, 1, 91, -77, 0, 1, 91, -77, 0, 1, 91};
constexpr int expected1[] = {17116, 4, 5867, 6934, 6935, 7034, 6004, 17116, 4, 5867, 6934, 6935, 7034, 6004, 17116, 4};
constexpr unsigned expected2[] = {0x18u, 0x78u, 0xffffffe7u, 0x80808098u, 0x17u, 0x51230078u, 0x18u, 0x78u, 0xffffffe7u, 0x80808098u, 0x17u, 0x51230078u, 0x18u, 0x78u, 0xffffffe7u, 0x80808098u};
constexpr unsigned expected3[] = {0x0u, 0x800060u, 0xffffffffu, 0x84808080u, 0x600000fu, 0x57a30060u, 0x20000000u, 0x3f800060u, 0xffffffffu, 0xff808080u, 0xfu, 0x51230060u, 0xff800000u, 0x800060u, 0xffffffffu, 0x81808080u};
constexpr int expected4[] = {32766, -3, -2, 32765, 319, 32766, -3, -2, 32765, 319, 32766, -3, -2, 32765, 319, 32766};
constexpr unsigned expected5[] = {0x1000u, 0x1060u, 0xffffffffu, 0x80809080u, 0x100fu, 0x51231060u, 0x1000u, 0x1060u, 0xffffffffu, 0x80809080u, 0x100fu, 0x51231060u, 0x1000u, 0x1060u, 0xffffffffu, 0x80809080u};
constexpr unsigned expected6[] = {0x1018u, 0x1078u, 0xffffffe7u, 0x80809098u, 0x1017u, 0x51231078u, 0x1018u, 0x1078u, 0xffffffe7u, 0x80809098u, 0x1017u, 0x51231078u, 0x1018u, 0x1078u, 0xffffffe7u, 0x80809098u};
constexpr int expected7[] = {17121, 9, 5872, 6939, 6940, 7039, 6009, 17121, 9, 5872, 6939, 6940, 7039, 6009, 17121, 9};
constexpr int expected8[] = {32764, -5, -4, 32763, 317, 32764, -5, -4, 32763, 317, 32764, -5, -4, 32763, 317, 32764};
constexpr unsigned expected9[] = {0x30u, 0x50u, 0xffffffcfu, 0x808080b0u, 0x3fu, 0x51230050u, 0x30u, 0x50u, 0xffffffcfu, 0x808080b0u, 0x3fu, 0x51230050u, 0x30u, 0x50u, 0xffffffcfu, 0x808080b0u};
constexpr unsigned expected10[] = {0x120000u, 0x120060u, 0xffffffffu, 0x80928080u, 0x12000fu, 0x51330060u, 0x120000u, 0x120060u, 0xffffffffu, 0x80928080u, 0x12000fu, 0x51330060u, 0x120000u, 0x120060u, 0xffffffffu, 0x80928080u};
constexpr unsigned expected11[] = {0x220000u, 0x240060u, 0xffffffffu, 0x80b28080u, 0x3a000fu, 0x513f0060u, 0xa20000u, 0x1200060u, 0xffffffffu, 0x80a08080u, 0x22000fu, 0x51230060u, 0x200000u, 0x240060u, 0xffffffffu, 0x80a68080u};
constexpr unsigned expected12[] = {0x220030u, 0x240050u, 0xffffffcfu, 0x80b280b0u, 0x3a003fu, 0x513f0050u, 0xa20030u, 0x1200050u, 0xffffffcfu, 0x80a080b0u, 0x22003fu, 0x51230050u, 0x200030u, 0x240050u, 0xffffffcfu, 0x80a680b0u};
constexpr unsigned expected13[] = {0x0u, 0x2000000u, 0xe000000u, 0x10000000u, 0x18000000u, 0x1a000000u, 0x80000000u, 0xfe000000u, 0xfe000000u, 0xfe000000u, 0x0u, 0x0u, 0xfe000000u, 0x2000000u, 0xf0000000u, 0x4000000u};
constexpr unsigned expected14[] = {0x4u, 0x2000004u, 0xe000004u, 0x10000004u, 0x18000004u, 0x1a000004u, 0x80000004u, 0xfe000004u, 0xfe000004u, 0xfe000004u, 0x4u, 0x4u, 0xfe000004u, 0x2000004u, 0xf0000004u, 0x4000004u};
}

extern "C" __declspec(dllexport) int runPairsTests()
{
    using namespace steam_pairs;
    int failures = 0;
    for (unsigned trial = 0; trial < 16; ++trial)
    {
        const int player = players[trial];
        const unsigned input = inputs[trial];
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothGraveyardRow7461(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow7461, flags[trial], 0x8u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow7461, flags[trial], 0x9u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitDeckAndGraveyardRow7621(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], 0, static_cast<int>(input), nullptr, flags[trial], 0x2u) ||
            !observed(1, 1, player, expected1[trial], 0, static_cast<int>(input), nullptr, expected2[trial], 0x4u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothGraveyardRow7642(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow7642, flags[trial], 0x1001u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow7642, flags[trial], 0x1000u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitHandRow8594(&row, static_cast<unsigned>(player), static_cast<int>(input)), 2) ||
            !observed(0, 4, player, cardIDs[trial], static_cast<int>(input), 8207, nullptr, 0xeu, 0x1u) ||
            !observed(1, 4, player, expected1[trial], static_cast<int>(input), 70, nullptr, 0x2u, 0x1u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothGraveyardRow8853(&row, player, input), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], nullptr, expected3[trial], 0x1001u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], nullptr, expected3[trial], 0x1000u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothGraveyardRow9920(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0x8004u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0x8005u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitExtraDeckAndGraveyardRow11583(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 3, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0x80u) ||
            !observed(1, 1, player, expected1[trial], 0, expected4[trial], nullptr, expected2[trial], 0x4u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardAndBanishedRow11594(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow11498, flags[trial], 0xcu) ||
            !observed(1, 2, player, expected1[trial], 0, expected4[trial], filterBanishedRow11498, expected2[trial], 0x44u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothBanishedRow12074(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 2, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0x0u) ||
            !observed(1, 2, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0x1u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothBanishedRow12263(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 2, player, cardIDs[trial], 0, kinds[trial], filterVisitRow12263, flags[trial], 0x0u) ||
            !observed(1, 2, player, cardIDs[trial], 0, kinds[trial], filterVisitRow12263, flags[trial], 0x1u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitExtraDeckAndGraveyardRow12283(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 3, player, cardIDs[trial], 0, kinds[trial], nullptr, expected5[trial], 0x80u) ||
            !observed(1, 1, player, expected1[trial], 0, expected4[trial], nullptr, expected2[trial], 0x4u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitDeckAndExtraDeckAndGraveyardRow12914(&row, player, static_cast<int>(input)), 3) ||
            !observed(0, 5, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0x2u) ||
            !observed(1, 3, player, expected1[trial], 0, expected4[trial], nullptr, expected6[trial], 0x80u) ||
            !observed(2, 1, player, expected7[trial], 0, expected8[trial], nullptr, expected9[trial], 0x4u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitDeckAndExtraDeckRow13006(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0x2u) ||
            !observed(1, 3, player, expected1[trial], 0, expected4[trial], nullptr, expected6[trial], 0x80u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardAndBanishedRow13067(&row, player, static_cast<int>(input)), 4) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow13067, flags[trial], 0x4u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow13067, flags[trial], 0x5u) ||
            !observed(2, 2, player, expected7[trial], 0, expected8[trial], filterVisitRow13067, expected9[trial], 0x40u) ||
            !observed(3, 2, player, expected7[trial], 0, expected8[trial], filterVisitRow13067, expected9[trial], 0x41u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitExtraDeckAndGraveyardRow13109(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 3, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow10602, expected5[trial], 0x40u) ||
            !observed(1, 1, player, expected1[trial], 0, expected4[trial], filterBanishedRow10602, expected2[trial], 0x4u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitDeckAndExtraDeckRow13476(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0x0u) ||
            !observed(1, 3, player, expected1[trial], 0, expected4[trial], nullptr, expected2[trial], 0x0u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothGraveyardRow13650(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow19827, flags[trial], 0xcu) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow19827, flags[trial], 0xdu)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothGraveyardRow13811(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], deckPermissionRule, flags[trial], 0x0u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], deckPermissionRule, flags[trial], 0x1u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothGraveyardRow14066(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow14066, flags[trial], 0x8u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow14066, flags[trial], 0x9u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardAndBanishedRow14195(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow14195, flags[trial], 0x0u) ||
            !observed(1, 2, player, expected1[trial], 0, expected4[trial], filterVisitRow14195, expected2[trial], 0x40u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardRow15073(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], nullptr, expected10[trial], 0x8u) ||
            !observed(1, 1, player, expected1[trial], 0, expected4[trial], nullptr, expected2[trial], 0x9u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothGraveyardRow15244(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterGraveyardRow15243, flags[trial], 0x1001u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], filterGraveyardRow15243, flags[trial], 0x1000u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardAndBanishedRow15971(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0x4u) ||
            !observed(1, 2, player, expected1[trial], 0, expected4[trial], nullptr, expected2[trial], 0x40u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardAndBanishedRow17167(&row, player, static_cast<int>(input)), 4) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow17167, flags[trial], 0x0u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow17167, flags[trial], 0x1u) ||
            !observed(2, 2, player, expected7[trial], 0, expected8[trial], filterVisitRow17167, expected9[trial], 0x40u) ||
            !observed(3, 2, player, expected7[trial], 0, expected8[trial], filterVisitRow17167, expected9[trial], 0x41u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothGraveyardRow18187(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow17167, flags[trial], 0x4u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow17167, flags[trial], 0x5u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothBanishedRow17808(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 2, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow19827, flags[trial], 0x40u) ||
            !observed(1, 2, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow19827, flags[trial], 0x41u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothGraveyardRow18006(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow10602, flags[trial], 0x4u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow10602, flags[trial], 0x5u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardAndBanishedRow18726(&row, player, static_cast<int>(input)), 4) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0xcu) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0xdu) ||
            !observed(2, 2, player, expected7[trial], 0, expected8[trial], nullptr, expected9[trial], 0x44u) ||
            !observed(3, 2, player, expected7[trial], 0, expected8[trial], nullptr, expected9[trial], 0x45u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardAndBanishedRow18842(&row, player, static_cast<int>(input)), 4) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow19827, flags[trial], 0x4u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow19827, flags[trial], 0x5u) ||
            !observed(2, 2, player, expected7[trial], 0, expected8[trial], filterBanishedRow19827, expected9[trial], 0x40u) ||
            !observed(3, 2, player, expected7[trial], 0, expected8[trial], filterBanishedRow19827, expected9[trial], 0x41u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitDeckAndGraveyardRow18843(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], 0, kinds[trial], filterDeckRow17825, flags[trial], 0x80u) ||
            !observed(1, 1, player, expected1[trial], 0, expected4[trial], filterDeckRow17825, expected2[trial], 0x8004u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitDeckAndGraveyardRow19024(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0x80u) ||
            !observed(1, 1, player, expected1[trial], 0, expected4[trial], nullptr, expected2[trial], 0x8004u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothBanishedRow19178(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 2, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow19827, flags[trial], 0x840u) ||
            !observed(1, 2, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow19827, flags[trial], 0x841u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardAndBanishedRow19203(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow19203, flags[trial], 0x4u) ||
            !observed(1, 2, player, expected1[trial], 0, expected4[trial], filterVisitRow19203, expected2[trial], 0x40u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardAndBanishedRow19367(&row, player, static_cast<unsigned short>(input)), 4) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow19827, expected11[trial], 0x0u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow19827, expected11[trial], 0x1u) ||
            !observed(2, 2, player, expected7[trial], 0, expected8[trial], filterBanishedRow19827, expected12[trial], 0x40u) ||
            !observed(3, 2, player, expected7[trial], 0, expected8[trial], filterBanishedRow19827, expected12[trial], 0x41u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardAndBanishedRow19745(&row, player, static_cast<int>(input)), 4) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow19745, flags[trial], 0x0u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow19745, flags[trial], 0x1u) ||
            !observed(2, 2, player, expected7[trial], 0, expected8[trial], filterVisitRow19745, expected9[trial], 0x40u) ||
            !observed(3, 2, player, expected7[trial], 0, expected8[trial], filterVisitRow19745, expected9[trial], 0x41u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardAndBanishedRow20062(&row, player, static_cast<int>(input)), 4) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0x8004u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0x8005u) ||
            !observed(2, 2, player, expected7[trial], 0, expected8[trial], nullptr, expected9[trial], 0x240u) ||
            !observed(3, 2, player, expected7[trial], 0, expected8[trial], nullptr, expected9[trial], 0x241u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothGraveyardRow20222(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0x40u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0x41u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitBothGraveyardRow20423(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow19827, flags[trial], 0x8000u) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], filterBanishedRow19827, flags[trial], 0x8001u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardAndBanishedRow20537(&row, player, static_cast<int>(input)), 4) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow20537, flags[trial], 0xcu) ||
            !observed(1, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow20537, flags[trial], 0xdu) ||
            !observed(2, 2, player, expected7[trial], 0, expected8[trial], filterVisitRow20537, expected9[trial], 0x44u) ||
            !observed(3, 2, player, expected7[trial], 0, expected8[trial], filterVisitRow20537, expected9[trial], 0x45u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardAndBanishedRow21185(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow21185, flags[trial], 0x4u) ||
            !observed(1, 2, player, expected1[trial], 0, expected4[trial], filterVisitRow21185, expected2[trial], 0x40u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardAndBanishedRow21346(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], filterVisitRow21346, flags[trial], 0x4u) ||
            !observed(1, 2, player, expected1[trial], 0, expected4[trial], filterVisitRow21346, expected2[trial], 0x40u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitGraveyardAndBanishedRow21437(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 1, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], 0x0u) ||
            !observed(1, 2, player, expected1[trial], 0, expected4[trial], nullptr, expected2[trial], 0x40u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitDeckAndGraveyardRow22241(&row, player, static_cast<unsigned short>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], expected13[trial]) ||
            !observed(1, 1, player, expected1[trial], 0, expected4[trial], nullptr, expected2[trial], 0x4u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitDeckAndGraveyardRow23149(&row, player, static_cast<int>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], 0, kinds[trial], filterVisitRow23149, flags[trial], 0x2u) ||
            !observed(1, 1, player, expected1[trial], 0, expected4[trial], filterVisitRow23149, expected2[trial], 0x4u)) ++failures;
        reset(cardIDs[trial], kinds[trial], flags[trial], answers[trial]);
        if (!completed(visitDeckAndGraveyardRow23675(&row, player, static_cast<unsigned char>(input)), 2) ||
            !observed(0, 5, player, cardIDs[trial], 0, kinds[trial], nullptr, flags[trial], expected14[trial]) ||
            !observed(1, 1, player, expected1[trial], 0, expected4[trial], nullptr, expected2[trial], 0xcu)) ++failures;
    }
    return failures;
}
