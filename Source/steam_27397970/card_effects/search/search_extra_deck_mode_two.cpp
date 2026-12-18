#include "search.hpp"

namespace steam_search
{
extern "C" int searchExtraDeckModeTwo(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = row->parameter == -1 ? value : row->parameter;
    return scanExtraDeck(player, row->cardID, row->variant, row->predicate,
                         &parameter, row->mask, 2);
}
}
