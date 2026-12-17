#include "search.hpp"

namespace steam_search
{
extern "C" int searchExtraDeckByProperty(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant, extraDeckPropertyRule,
                         &parameter, row->mask, 0x1002);
}
}
