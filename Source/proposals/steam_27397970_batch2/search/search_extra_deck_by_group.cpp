#include "search.hpp"

namespace steam_search
{
extern "C" int searchExtraDeckByGroup(const SelectionRow* row, int player, int parameter) noexcept
{
    const unsigned mask = row->mask | 0x900u;
    return scanExtraDeck(player, row->cardID, row->variant, extraDeckGroupRule,
                         &parameter, mask, 0x2100);
}
}
