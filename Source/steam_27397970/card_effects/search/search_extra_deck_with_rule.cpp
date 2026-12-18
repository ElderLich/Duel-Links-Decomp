#include "search.hpp"

namespace steam_search
{
extern "C" int searchExtraDeckWithRule(const SelectionRow* row, int player, int parameter) noexcept
{
    const unsigned mask = row->mask | 0x700u;
    return scanExtraDeck(player, row->cardID, row->variant, extraDeckRule,
                         &parameter, mask, 0x100);
}
}
