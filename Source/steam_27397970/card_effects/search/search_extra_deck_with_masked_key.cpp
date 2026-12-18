#include "search.hpp"

namespace steam_search
{
extern "C" int searchExtraDeckWithMaskedKey(const SelectionRow* row, int player, int parameter) noexcept
{
    parameter &= ~0x30000000;
    const unsigned mask = row->mask | 0x900u;
    return scanExtraDeck(player, row->cardID, row->variant, extraDeckMaskedRule,
                         &parameter, mask, 0x2100);
}
}
